"""Remote half of audit_decomp_quality.py --refresh-sizes. Run only on ocean.

Input is a list of entry VAs, never annotations, lengths or AOT boundaries.
Fail closed on unsupported control flow. Return metadata only, no binary bytes.
"""
import hashlib
import json
from pathlib import Path
import struct
import sys

import capstone as cs
import pefile

DRIVER = Path("/opt/dsf-re/bin/Driver.exe")
WINDOW = 4096
BRANCHES = frozenset("""
    jmp ja jae jb jbe je jg jge jl jle jne jno jnp jns jo jp js
    loop loope loopne jcxz jecxz
""".split())


def require(condition, reason):
    if not condition:
        raise ValueError(reason)


def check_alignment(md, data, begin, end):
    """Check VC9 npad, including the short jump over longer padding."""
    pos = begin
    for ins in md.disasm(data, begin):
        if ins.mnemonic == "jmp":
            require(ins.operands[0].type == cs.CS_OP_IMM and ins.operands[0].imm == end,
                    "jump escapes alignment gap")
        elif ins.mnemonic != "nop":
            require((ins.mnemonic, ins.op_str) in {
                ("mov", "edi, edi"), ("lea", "ecx, [ecx]"), ("lea", "esp, [esp]"),
                ("lea", "ebx, [ebx]")}, f"unexplained gap at {pos:#x}")
        pos += ins.size
    require(pos == end, "invalid alignment gap")


def switch(ins, history, start, data):
    """VC9 cmp/ja/[movzx byte-map]/jmp [index*4+table]."""
    mem = ins.operands[0].mem
    table = mem.disp - start
    require(not mem.base and mem.scale == 4 and 0 < table < len(data), "unknown jump")
    register = mem.index
    mapping = None
    if history[-1].mnemonic == "movzx":
        move = history.pop()
        dst, src = move.operands
        require(dst.reg == register and src.type == cs.CS_OP_MEM and src.size == 1, "map")
        register = src.mem.base
        mapping = src.mem.disp - start
    cmp_ins, guard = history[-2:]
    require(cmp_ins.mnemonic == "cmp" and guard.mnemonic == "ja", "no switch bound")
    left, right = cmp_ins.operands
    require(left.reg == register and right.type == cs.CS_OP_IMM, "switch index")
    count = right.imm + 1
    require(0 < count <= len(data), "bad switch bound")
    end = table + 4 * count
    if mapping is not None:
        end = mapping + count
        require(table < mapping and end <= len(data), "invalid byte map")
        count = 1 + max(data[mapping:end])
        require(table + 4 * count == mapping, "inconsistent jump table size")
    targets = struct.unpack_from(f"<{count}I", data, table)
    require(all(start <= t < start + table for t in targets), "non-local switch case")
    return targets, table, end


def measure(pe, md, start, allow_tail=True):
    data = pe.get_data(start - pe.OPTIONAL_HEADER.ImageBase, WINDOW)
    todo = [start]
    seen = {}
    table = None
    tails = set()
    while todo:
        pc = todo.pop()
        history = []
        while pc not in seen:
            pos = pc - start
            require(0 <= pos < len(data), "branch outside probe window")
            ins = next(md.disasm(data[pos:pos + 15], pc, 1), None)
            require(ins, f"invalid path at {pc:#x}")
            if ins.mnemonic == "int3":
                # __debugbreak can be a branch target or a fallthrough. Resume
                # decoding on this path, but never cross CC padding, including
                # a single byte before the next aligned function.
                require(pc != start and ins.size == 1 and pos + 1 < len(data)
                        and data[pos + 1] != 0xCC and (pc + 1) % 16 != 0,
                        f"invalid path at {pc:#x}")
            seen[pc] = ins
            pc += ins.size
            if ins.group(cs.CS_GRP_CALL):
                # Near calls also carry BRANCH_RELATIVE. Only follow their return path.
                require(ins.mnemonic == "call", "unsupported call")
            elif ins.group(cs.CS_GRP_RET):
                require(ins.mnemonic == "ret", "unsupported return")
                break
            elif ins.group(cs.CS_GRP_JUMP) or ins.group(cs.CS_GRP_BRANCH_RELATIVE):
                require(ins.mnemonic in BRANCHES and len(ins.operands) == 1, "unsupported branch")
                operand = ins.operands[0]
                if operand.type == cs.CS_OP_IMM:
                    target = operand.imm
                    if start <= target < start + len(data):
                        todo.append(target)
                    else:
                        require(allow_tail and ins.mnemonic == "jmp" and target % 16 == 0,
                                "unsupported external branch")
                        tails.add(target)
                else:
                    require(ins.mnemonic == "jmp" and operand.type == cs.CS_OP_MEM and
                            table is None, "unsupported indirect branch")
                    targets, table, end = switch(ins, history, start, data)
                    todo.extend(targets)
                if ins.mnemonic == "jmp":
                    break
            elif ins.mnemonic != "int3":
                require(not ins.group(cs.CS_GRP_INT) and not ins.group(cs.CS_GRP_IRET)
                        and ins.mnemonic not in ("hlt", "ud0", "ud1", "ud2", "xabort", "rsm"),
                        f"unsupported transfer at {ins.address:#x}")
            history.append(ins)

    last = seen[max(seen)]
    code = last.address + last.size - start
    require(last.mnemonic in ("ret", "jmp"), "no final terminator")
    result = {"code": code}
    pos = start
    gap = 0
    for pc, ins in sorted(seen.items()):
        require(pc >= pos, "overlapping instructions")
        if pc > pos:
            check_alignment(md, data[pos-start:pc-start], pos, pc)
            gap += pc - pos
        pos = pc + ins.size
    if gap:
        result["gap"] = gap
    if table is not None:
        require(table == (code + 3) & ~3, "gap before switch data")
        check_alignment(md, data[code:table], start + code, start + table)
        result["table"] = end - table
    else:
        end = code
    if tails and table is None:
        require(len(tails) == 1, "multiple external jumps")
        tail = tails.pop()
        require(last.mnemonic == "jmp" and last.operands[0].imm == tail, "split tail")
        other = measure(pe, md, tail, False)
        require("table" not in other, "complex tail")
        result.update(tail=f"0x{tail:08X}", target_bytes=other["code"] - other.get("gap", 0))
    padding = (-(start + end)) % 16
    require(data[end:end + padding] == b"\xcc" * padding, "non-padding after body")
    result["pad"] = padding
    return result


def main():
    pe = pefile.PE(str(DRIVER), fast_load=True)
    md = cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_32)
    md.detail = True
    rows = {}
    for va in json.load(sys.stdin):
        try:
            rows[va] = measure(pe, md, int(va, 16))
        except Exception as exc:
            raise ValueError(f"{va}: {exc}") from exc
    print(json.dumps({"sha256": hashlib.sha256(DRIVER.read_bytes()).hexdigest().upper(),
                      "functions": rows}))


if __name__ == "__main__":
    main()
