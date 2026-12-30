#!/usr/bin/env python3
"""Compare reachable x86 return operands on the build host to the ABI model."""

import argparse
from collections import Counter
import inspect
import json
from pathlib import Path
import subprocess
import sys

if __package__:
    from . import audit_abi_signatures as abi
else:
    import audit_abi_signatures as abi


def walk(start, size, decode, incoming=None, switch=None, tails=None):
    """Collect reachable near returns. Never follow calls into other routines."""
    pending = [start]
    def edge(source, target):
        pending.append(target)
        if incoming is not None:
            incoming.setdefault(target, set()).add(source)

    ends = {}
    occupied = set()
    issues = set()
    seen = set()
    while pending:
        pc = pending.pop()
        if pc in seen:
            continue
        seen.add(pc)
        if not start <= pc < start + size:
            issues.add("outside-span")
            continue
        instruction = decode(pc)
        if instruction is None:
            issues.add("decode")
            continue
        length, kind, operand = instruction
        if length <= 0 or pc + length > start + size:
            issues.add("truncated")
            continue
        span = range(pc, pc + length)
        if not occupied.isdisjoint(span):
            issues.add("overlap")
            continue
        occupied.update(span)
        if kind == "return":
            ends[pc] = operand
        elif kind == "unsupported":
            issues.add("unsupported")
        else:
            if kind in ("branch", "jump"):
                if switch and pc == switch[0] and kind == "jump" and operand is None:
                    for dest in switch[1]:
                        edge(pc, dest)
                elif operand is None:
                    issues.add("indirect")
                elif tails is not None and kind == "jump" and not start <= operand < start + size:
                    tails.add(operand)
                else:
                    edge(pc, operand)
            if kind != "jump":
                edge(pc, pc + length)
    if not ends:
        issues.add("no-return")
    return {"exits": sorted(ends.items()), "issues": sorted(issues)}


def walk_leaf(start, decode, max_steps=128):
    """Walk a bounded, call-free unlanded tail target inside executable code."""
    pending = [start]
    ends = {}
    occupied = set()
    seen = set()
    while pending:
        pc = pending.pop()
        if pc in seen:
            continue
        if len(seen) >= max_steps:
            return None
        seen.add(pc)
        instruction = decode(pc)
        if instruction is None:
            return None
        length, kind, operand = instruction
        if length <= 0:
            return None
        span = range(pc, pc + length)
        if not occupied.isdisjoint(span):
            return None
        occupied.update(span)
        if kind == "return":
            ends[pc] = operand
        elif kind == "next":
            pending.append(pc + length)
        elif kind in ("branch", "jump"):
            if operand is None:
                return None
            pending.append(operand)
            if kind != "jump":
                pending.append(pc + length)
        else:
            return None
    return sorted(ends.items()) if ends else None


def is_msvc_cdecl_export(name):
    """Accept plain MSVC C++ non-member __cdecl PE export names (?A@B@@YA...Z)."""
    if not name or not name.startswith("?") or not name.endswith("Z"):
        return False
    head, sep, tail = name[1:].partition("@@")
    if not sep or not tail.startswith("YA") or len(tail) < 5:
        return False
    parts = head.split("@")
    return all(p and (p[0].isalpha() or p[0] == "_")
               and all(c.isalnum() or c == "_" for c in p) for p in parts)


def verify_cdecl_export(start, decode, max_steps=512):
    """Cross-check a PE-exported MSVC @@YA (__cdecl) function's own bounded CFG."""
    pending = [start]
    ends = {}
    occupied = set()
    seen = set()
    while pending:
        pc = pending.pop()
        if pc in seen:
            continue
        if len(seen) >= max_steps:
            return None
        seen.add(pc)
        instruction = decode(pc)
        if instruction is None:
            return None
        length, kind, operand = instruction
        if length <= 0:
            return None
        span = range(pc, pc + length)
        if not occupied.isdisjoint(span):
            return None
        occupied.update(span)
        if kind == "return":
            if operand != 0:
                return None
            ends[pc] = 0
        elif kind in ("next", "call"):
            pending.append(pc + length)
        elif kind in ("branch", "jump"):
            if operand is None:
                return None
            pending.append(operand)
            if kind != "jump":
                pending.append(pc + length)
        else:
            return None
    return sorted(ends.items()) if ends else None


def walk_unlanded(start, decode, known_cleanups=None, resolve_switch=None,
                  max_steps=512, max_depth=16, _memo=None, _active=None, _depth=0,
                  known_exits=None):
    """Walk an unlanded tail target with exact ESP/EBP stack-balance proof.

    `decode(pc)` returns `(length, kind, operand, stack_op)`:
      - ("return", cleanup_int, None)
      - ("unsupported", None, None)
      - ("branch"|"jump", dest_pc_or_None, None)
      - ("call", (call_kind, target_or_cleanup), None) where call_kind is one of:
          "direct" (target pc), "iat" (PE-decorated _Name@N stdcall bytes),
          "seh_prolog4" (None), "seh_epilog4" (None), "unknown" (None)
      - ("next", None, (op_kind, val)) where op_kind is one of:
          "delta", "set_ebp", "clobber_ebp", "from_ebp", "leave", "align", "unknown"
    """
    if known_cleanups is None:
        known_cleanups = {}
    if _memo is None:
        _memo = {}
    if _active is None:
        _active = set()

    def inner(addr, depth):
        if addr in known_cleanups:
            return [(addr, known_cleanups[addr])], False
        if known_exits and addr in known_exits:
            return known_exits[addr], False
        if addr in _memo:
            return _memo[addr], False
        if addr in _active or depth > max_depth:
            return None, True
        _active.add(addr)
        try:
            def run_pass(self_k):
                pending = [(addr, 0, None)]
                state_at = {}
                occupied = set()
                incoming = {}
                ends = {}
                guard_chains = []
                saw_self = False
                failed = False
                tainted = False

                def add_edge(src, dst, esp, ebp):
                    incoming.setdefault(dst, set()).add(src)
                    pending.append((dst, esp, ebp))

                while pending:
                    pc, esp, ebp = pending.pop(0)
                    prev = state_at.get(pc)
                    if prev is not None:
                        if prev == (esp, ebp):
                            continue
                        mesp = prev[0] if prev[0] == esp else None
                        mebp = prev[1] if prev[1] == ebp else None
                        if (mesp, mebp) == prev:
                            continue
                        state_at[pc] = (mesp, mebp)
                        esp, ebp = mesp, mebp
                    else:
                        if len(state_at) >= max_steps:
                            return None, False, {}, tainted
                        state_at[pc] = (esp, ebp)

                    decoded = decode(pc)
                    if decoded is None:
                        return None, False, {}, tainted
                    length, kind, operand, stack_op = decoded
                    if length <= 0:
                        return None, False, {}, tainted
                    if pc not in occupied:
                        span = range(pc, pc + length)
                        if not occupied.isdisjoint(span):
                            return None, False, {}, tainted
                        occupied.update(span)

                    if kind == "return":
                        if esp != 0:
                            failed = True
                        else:
                            ends[pc] = operand
                        continue
                    if kind == "unsupported":
                        return None, False, {}, tainted
                    if kind == "call":
                        call_kind, arg = operand
                        if call_kind == "seh_prolog4":
                            if esp != -8:
                                return None, False, {}, tainted
                            add_edge(pc, pc + length, None, -4)
                            continue
                        if call_kind == "seh_epilog4":
                            if ebp is None:
                                return None, False, {}, tainted
                            add_edge(pc, pc + length, ebp + 4, None)
                            continue

                        callee_cleanup = None
                        if call_kind == "direct":
                            if arg == addr:
                                saw_self = True
                                if self_k is None:
                                    failed = True
                                    continue
                                callee_cleanup = self_k
                            else:
                                cexits, ctaint = inner(arg, depth + 1)
                                tainted = tainted or ctaint
                                if cexits is not None:
                                    cset = {n for _, n in cexits}
                                    if len(cset) == 1:
                                        callee_cleanup = next(iter(cset))
                                    else:
                                        return None, False, {}, tainted
                        elif call_kind == "iat":
                            callee_cleanup = arg

                        if callee_cleanup is not None:
                            new_esp = None if esp is None else esp + callee_cleanup
                            add_edge(pc, pc + length, new_esp, ebp)
                        elif ebp is not None:
                            add_edge(pc, pc + length, None, ebp)
                        else:
                            return None, False, {}, tainted
                        continue

                    if kind in ("branch", "jump"):
                        if operand is None:
                            if kind == "jump" and resolve_switch is not None:
                                sw = resolve_switch(pc, incoming)
                                if sw is not None:
                                    targets, chain, data_spans = sw
                                    for lo, hi in data_spans:
                                        if not occupied.isdisjoint(range(lo, hi)):
                                            return None, False, {}, tainted
                                    guard_chains.append((chain, data_spans))
                                    for dest in targets:
                                        add_edge(pc, dest, esp, ebp)
                                    continue
                            return None, False, {}, tainted
                        add_edge(pc, operand, esp, ebp)
                        if kind != "jump":
                            add_edge(pc, pc + length, esp, ebp)
                        continue

                    if kind != "next" or stack_op is None:
                        return None, False, {}, tainted
                    op_kind, val = stack_op
                    new_esp, new_ebp = esp, ebp
                    if op_kind == "delta":
                        new_esp = None if esp is None else esp + val
                    elif op_kind == "set_ebp":
                        new_ebp = esp
                    elif op_kind == "clobber_ebp":
                        new_esp = None if esp is None else esp + val
                        new_ebp = None
                    elif op_kind == "from_ebp":
                        new_esp = None if ebp is None else ebp + val
                    elif op_kind == "leave":
                        new_esp = None if ebp is None else ebp + 4
                        new_ebp = None
                    elif op_kind == "align":
                        new_esp = None
                    else:
                        return None, False, {}, tainted
                    add_edge(pc, pc + length, new_esp, new_ebp)

                if failed or not ends:
                    return None, saw_self, ends, tainted
                for chain, data_spans in guard_chains:
                    for child, parent in zip(chain, chain[1:]):
                        if child == addr or incoming.get(child) != {parent}:
                            return None, False, {}, tainted
                    for lo, hi in data_spans:
                        if not occupied.isdisjoint(range(lo, hi)):
                            return None, False, {}, tainted
                return sorted(ends.items()), saw_self, ends, tainted

            res, saw_self, base_exits, tainted = run_pass(None)
            if res is None and saw_self and base_exits:
                pops = {n for _, n in base_exits.items()}
                if len(pops) == 1:
                    k = next(iter(pops))
                    res2, _, _, tainted2 = run_pass(k)
                    tainted = tainted or tainted2
                    if res2 is not None and {n for _, n in res2} == {k}:
                        res = res2
            if res is not None or not tainted:
                _memo[addr] = res
            return res, tainted
        finally:
            _active.remove(addr)

    result, _ = inner(start, _depth)
    return result


def check_switch(start, end, table, mapping, count, read, evidence, bases):
    """Require a packed, fully accounted table at the end of the matched span."""
    if not start < table < end or not 0 < count <= end - start:
        raise ValueError("invalid switch bounds")
    limit = end
    slots = count
    if mapping is not None:
        if not table < mapping < end or mapping + count != end:
            raise ValueError("invalid remap extent")
        indices = set(read(mapping, count))
        slots = len(indices)
        if indices != set(range(slots)):
            raise ValueError("sparse remap")
        limit = mapping
    if table + 4 * slots != limit:
        raise ValueError("invalid table extent")
    expected = [("switch_base", site, addr) for site, addr in bases]
    targets = set()
    for pc in range(table, limit, 4):
        target = int.from_bytes(read(pc, 4), "little")
        if not start <= target < table:
            raise ValueError("target outside code")
        expected.append(("switch_entry", pc, target))
        targets.add(target)
    if sorted(expected) != sorted(evidence):
        raise ValueError("switch relocation discrepancy")
    return sorted(targets)


def expand(start, size, decode, instructions, incoming, read, evidence, cs, tails=None):
    """Accept one guarded dword table with an optional unsigned byte remap."""
    def require(condition):
        if not condition:
            raise ValueError("unsupported switch shape")

    def register(arg):
        return arg.reg if arg.type == cs.CS_OP_REG and arg.size == 4 else None

    def previous(pc, edges):
        require(pc != start and len(edges.get(pc, ())) == 1)
        op = instructions[next(iter(edges[pc]))]
        require(op.address + op.size == pc and not any(op.prefix))
        return op

    jumps = [op for op in instructions.values() if op.mnemonic == "jmp"
             and len(op.operands) == 1 and op.operands[0].type != cs.CS_OP_IMM]
    require(len(jumps) == 1)
    jump = jumps[0]
    arg = jump.operands[0]
    require(not any(jump.prefix) and arg.type == cs.CS_OP_MEM and arg.size == 4)
    mem = arg.mem
    require(mem.index and not mem.base and not mem.segment and mem.scale == 4)
    table, index = mem.disp, mem.index
    bases = []

    def add_base(op, addr):
        require(op.disp_size == 4 and op.disp_offset + 4 == op.size)
        bases.append((op.address + op.disp_offset, addr))

    add_base(jump, table)
    chain = [jump.address]
    op = previous(jump.address, incoming)
    mapping = None
    if op.mnemonic == "movzx":
        dst, src = op.operands
        require(register(dst) == index and src.type == cs.CS_OP_MEM and src.size == 1)
        mem = src.mem
        require(not mem.segment and bool(mem.base) != bool(mem.index) and mem.scale == 1)
        mapping, index = mem.disp, mem.base or mem.index
        add_base(op, mapping)
        chain.append(op.address)
        op = previous(op.address, incoming)
    require(op.mnemonic == "ja" and op.operands[0].type == cs.CS_OP_IMM
            and op.operands[0].imm != op.address + op.size)
    guard = previous(op.address, incoming)
    require(guard.mnemonic == "cmp" and register(guard.operands[0]) == index
            and guard.operands[1].type == cs.CS_OP_IMM)
    chain.extend([op.address, guard.address])
    count = guard.operands[1].imm + 1
    targets = check_switch(start, start + size, table, mapping, count, read, evidence, bases)
    edges = {}
    result = walk(start, table - start, decode, edges, (jump.address, targets), tails)
    # No case edge may bypass the unsigned range check or remap.
    for pc, parent in zip(chain, chain[1:]):
        require(previous(pc, edges).address == parent)
    result["switch"] = dict(address=jump.address, table=table, mapping=mapping,
                            inputs=count, targets=targets)
    return result


def resolve_tails(rows, tails_by_key, leaf_walk=None, max_depth=16):
    """Resolve direct unconditional tail-jumps to matched spans or verified unlanded targets."""
    leaf_cache = {}
    resolved = {}
    for key, row in rows.items():
        targets = tails_by_key.get(key)
        if not targets:
            resolved[key] = row
            continue
        exits = set(row["exits"])
        issues = set(row["issues"]) - {"no-return"}
        visited = {key}
        followed = set()
        pending = [(target, 1) for target in sorted(targets)]
        while pending:
            target, depth = pending.pop(0)
            tkey = f"0x{target:08X}"
            if tkey in rows:
                if tkey in visited:
                    continue
                if depth > max_depth:
                    issues.add("tail-depth")
                    continue
                visited.add(tkey)
                followed.add(target)
                callee = rows[tkey]
                exits.update(callee["exits"])
                issues.update(set(callee["issues"]) - {"no-return"})
                for nxt in sorted(tails_by_key.get(tkey, ())):
                    pending.append((nxt, depth + 1))
            else:
                if leaf_walk is not None:
                    if target not in leaf_cache:
                        leaf_cache[target] = leaf_walk(target)
                    leaf_exits = leaf_cache[target]
                else:
                    leaf_exits = None
                if leaf_exits is not None:
                    followed.add(target)
                    exits.update(leaf_exits)
                else:
                    issues.add("outside-span")
        if not exits:
            issues.add("no-return")
        if not set(row["exits"]).issubset(exits):
            raise ValueError(f"lost return path at {key}")
        updated = dict(row, exits=sorted(exits), issues=sorted(issues))
        if followed:
            updated["tails"] = sorted(followed)
        resolved[key] = updated
    return resolved


def measure(path, digest, ranges, switches):
    """Runs on the build host. Return addresses and cleanup values only."""
    import hashlib
    import json
    import capstone as cs
    import pefile

    with open(path, "rb") as stream:
        data = stream.read()
    if hashlib.sha256(data).hexdigest() != digest:
        raise ValueError("unexpected executable digest")
    pe = pefile.PE(data=data, fast_load=True)
    pe.parse_data_directories(
        directories=[
            pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"],
            pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_EXPORT"],
        ]
    )
    base = pe.OPTIONAL_HEADER.ImageBase
    if base != 0x400000 or pe.FILE_HEADER.Machine != 0x14C:
        raise ValueError("expected the i386 image")
    md = cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_32)
    md.detail = True
    sections = [(base + s.VirtualAddress, s.get_data()) for s in pe.sections
                if s.Characteristics & 0x20000000]
    ro_sections = [(base + s.VirtualAddress, s.get_data()) for s in pe.sections
                   if not (s.Characteristics & 0x80000000)]

    # Only PE-decorated stdcall imports (_Name@N, N % 4 == 0) have machine-encoded cleanup.
    iat_stdcall = {}
    if hasattr(pe, "DIRECTORY_ENTRY_IMPORT"):
        for entry in pe.DIRECTORY_ENTRY_IMPORT:
            for imp in entry.imports:
                if not imp.name:
                    continue
                sym = imp.name.decode("utf-8", errors="replace")
                if sym.startswith("_") and "@" in sym:
                    tail = sym.rsplit("@", 1)[1]
                    if tail.isdigit() and int(tail) % 4 == 0:
                        iat_stdcall[imp.address] = int(tail)

    ESP = cs.x86.X86_REG_ESP
    SP = cs.x86.X86_REG_SP
    EBP = cs.x86.X86_REG_EBP
    BP = cs.x86.X86_REG_BP

    def read_ro(pc, n):
        for origin, buf in ro_sections:
            if origin <= pc and pc + n <= origin + len(buf):
                off = pc - origin
                return buf[off:off + n]
        return None

    def is_exec(pc):
        return any(origin <= pc < origin + len(buf) for origin, buf in sections)

    def disasm_exec(pc):
        for origin, buf in sections:
            if origin <= pc < origin + len(buf):
                off = pc - origin
                op = next(md.disasm(buf[off:off + 15], pc, count=1), None)
                if op is None or off + op.size > len(buf):
                    return None
                return op
        return None

    def decode_at(pc, sec_origin, sec_code, record=False):
        offset = pc - sec_origin
        if offset < 0 or offset >= len(sec_code):
            return None
        op = next(md.disasm(sec_code[offset:offset + 15], pc, count=1), None)
        if op is None or offset + op.size > len(sec_code):
            return None
        if record:
            instructions[pc] = op
        if op.id == cs.x86.X86_INS_RET and op.bytes[0] in (0xC2, 0xC3):
            return op.size, "return", int.from_bytes(op.bytes[1:], "little")
        if op.group(cs.CS_GRP_CALL):
            return op.size, "unsupported" if op.mnemonic == "lcall" else "call", None
        if op.group(cs.CS_GRP_JUMP) or op.mnemonic.startswith("loop"):
            if op.mnemonic == "ljmp":
                return op.size, "unsupported", None
            target = op.operands[0] if len(op.operands) == 1 else None
            dest = target.imm if target and target.type == cs.CS_OP_IMM else None
            return op.size, "jump" if op.mnemonic == "jmp" else "branch", dest
        if (any(op.group(group) for group in (cs.CS_GRP_RET, cs.CS_GRP_IRET, cs.CS_GRP_INT))
                or op.mnemonic in ("ud2", "hlt", "lcall", "xbegin", "sysenter", "sysexit")):
            return op.size, "unsupported", None
        return op.size, "next", None

    def decode_exec(pc):
        for sec_origin, sec_code in sections:
            if sec_origin <= pc < sec_origin + len(sec_code):
                return decode_at(pc, sec_origin, sec_code)
        return None

    seh_prolog_cache = {}
    seh_epilog_cache = {}

    def is_seh_prolog4(addr):
        if addr in seh_prolog_cache:
            return seh_prolog_cache[addr]
        ins = []
        pc = addr
        ok = False
        for _ in range(25):
            op = disasm_exec(pc)
            if op is None:
                break
            ins.append(op)
            if op.id == cs.x86.X86_INS_RET and bytes(op.bytes) == b"\xc3":
                txts = [f"{o.mnemonic} {o.op_str}".strip() for o in ins]
                ok = (len(txts) >= 12
                      and txts[1] == "push dword ptr fs:[0]"
                      and txts[2] == "mov eax, dword ptr [esp + 0x10]"
                      and txts[3] == "mov dword ptr [esp + 0x10], ebp"
                      and txts[4] == "lea ebp, [esp + 0x10]"
                      and txts[5] == "sub esp, eax"
                      and txts[-2] == "mov dword ptr fs:[0], eax"
                      and txts[-1] == "ret")
                break
            pc += op.size
        seh_prolog_cache[addr] = ok
        return ok

    def is_seh_epilog4(addr):
        if addr in seh_epilog_cache:
            return seh_epilog_cache[addr]
        ins = []
        pc = addr
        ok = False
        for _ in range(15):
            op = disasm_exec(pc)
            if op is None:
                break
            ins.append(op)
            if op.id == cs.x86.X86_INS_RET and bytes(op.bytes) == b"\xc3":
                txts = [f"{o.mnemonic} {o.op_str}".strip() for o in ins]
                ok = txts in (
                    [
                        "mov ecx, dword ptr [ebp - 0x10]",
                        "mov dword ptr fs:[0], ecx",
                        "pop ecx",
                        "pop edi",
                        "pop edi",
                        "pop esi",
                        "pop ebx",
                        "mov esp, ebp",
                        "pop ebp",
                        "push ecx",
                        "ret",
                    ],
                    [
                        "mov ecx, dword ptr [ebp - 0x10]",
                        "mov dword ptr fs:[0], ecx",
                        "pop ecx",
                        "pop edi",
                        "pop esi",
                        "pop ebx",
                        "leave",
                        "push ecx",
                        "ret",
                    ],
                )
                break
            pc += op.size
        seh_epilog_cache[addr] = ok
        return ok

    def stack_effect(op):
        _, writes = op.regs_access()
        w_esp = ESP in writes or SP in writes
        w_ebp = EBP in writes or BP in writes
        if not w_esp:
            if not w_ebp:
                return ("delta", 0)
            if (op.mnemonic == "mov" and not any(op.prefix) and len(op.operands) == 2
                    and op.operands[0].type == cs.CS_OP_REG and op.operands[0].reg == EBP
                    and op.operands[1].type == cs.CS_OP_REG and op.operands[1].reg == ESP):
                return ("set_ebp", 0)
            return ("clobber_ebp", 0)
        mn = op.mnemonic
        if mn == "push" and 0x66 not in op.prefix and not w_ebp:
            if op.operands and op.operands[0].type == cs.CS_OP_REG and op.operands[0].size == 2:
                return ("unknown", None)
            return ("delta", -4)
        if mn == "pop" and 0x66 not in op.prefix and len(op.operands) == 1:
            dst = op.operands[0]
            if dst.type == cs.CS_OP_REG and (dst.reg in (ESP, SP) or dst.size == 2):
                return ("unknown", None)
            return ("clobber_ebp", 4) if w_ebp else ("delta", 4)
        if mn == "pushfd" and not any(op.prefix) and not w_ebp:
            return ("delta", -4)
        if mn == "popfd" and not any(op.prefix) and not w_ebp:
            return ("delta", 4)
        if mn == "pushad" and not any(op.prefix) and not w_ebp:
            return ("delta", -32)
        if mn == "popad" and not any(op.prefix):
            return ("clobber_ebp", 32)
        if mn in ("add", "sub") and not any(op.prefix) and not w_ebp and len(op.operands) == 2:
            dst, src = op.operands
            if dst.type == cs.CS_OP_REG and dst.reg == ESP and src.type == cs.CS_OP_IMM:
                imm = ((src.imm + 0x80000000) & 0xFFFFFFFF) - 0x80000000
                return ("delta", imm if mn == "add" else -imm)
        if mn == "lea" and not any(op.prefix) and not w_ebp and len(op.operands) == 2:
            dst, src = op.operands
            if dst.type == cs.CS_OP_REG and dst.reg == ESP and src.type == cs.CS_OP_MEM:
                mem = src.mem
                if not mem.index and not mem.segment:
                    if mem.base == ESP:
                        return ("delta", mem.disp)
                    if mem.base == EBP:
                        return ("from_ebp", mem.disp)
        if mn == "mov" and not any(op.prefix) and not w_ebp and len(op.operands) == 2:
            dst, src = op.operands
            if (dst.type == cs.CS_OP_REG and dst.reg == ESP
                    and src.type == cs.CS_OP_REG and src.reg == EBP):
                return ("from_ebp", 0)
        if mn == "leave" and not any(op.prefix):
            return ("leave", 0)
        if mn == "and" and not any(op.prefix) and not w_ebp and len(op.operands) == 2:
            dst, src = op.operands
            if dst.type == cs.CS_OP_REG and dst.reg == ESP and src.type == cs.CS_OP_IMM:
                return ("align", 0)
        return ("unknown", None)

    op_cache = {}

    def get_op(pc):
        if pc not in op_cache:
            op_cache[pc] = disasm_exec(pc)
        return op_cache[pc]

    def decode_stack(pc):
        op = get_op(pc)
        if op is None:
            return None
        if op.id == cs.x86.X86_INS_RET and op.bytes[0] in (0xC2, 0xC3):
            return op.size, "return", int.from_bytes(op.bytes[1:], "little"), None
        if op.group(cs.CS_GRP_CALL):
            if op.mnemonic == "lcall":
                return op.size, "unsupported", None, None
            tgt = op.operands[0] if len(op.operands) == 1 else None
            if tgt and tgt.type == cs.CS_OP_IMM:
                dest = tgt.imm
                if is_seh_prolog4(dest):
                    return op.size, "call", ("seh_prolog4", None), None
                if is_seh_epilog4(dest):
                    return op.size, "call", ("seh_epilog4", None), None
                return op.size, "call", ("direct", dest), None
            if tgt and tgt.type == cs.CS_OP_MEM and tgt.size == 4:
                m = tgt.mem
                if not m.base and not m.index and not m.segment and m.disp in iat_stdcall:
                    return op.size, "call", ("iat", iat_stdcall[m.disp]), None
            return op.size, "call", ("unknown", None), None
        if op.group(cs.CS_GRP_JUMP) or op.mnemonic.startswith("loop"):
            if op.mnemonic == "ljmp":
                return op.size, "unsupported", None, None
            target = op.operands[0] if len(op.operands) == 1 else None
            dest = target.imm if target and target.type == cs.CS_OP_IMM else None
            return op.size, "jump" if op.mnemonic == "jmp" else "branch", dest, None
        if (any(op.group(group) for group in (cs.CS_GRP_RET, cs.CS_GRP_IRET, cs.CS_GRP_INT))
                or op.mnemonic in ("ud2", "hlt", "lcall", "xbegin", "sysenter", "sysexit")):
            return op.size, "unsupported", None, None
        return op.size, "next", None, stack_effect(op)

    def resolve_local_switch(jump_pc, incoming):
        jump = get_op(jump_pc)
        if jump is None or jump.mnemonic != "jmp" or any(jump.prefix) or len(jump.operands) != 1:
            return None
        arg = jump.operands[0]
        if arg.type != cs.CS_OP_MEM or arg.size != 4:
            return None
        mem = arg.mem
        if not mem.index or mem.base or mem.segment or mem.scale != 4:
            return None
        table, index = mem.disp, mem.index

        def prev_linear(pc):
            preds = incoming.get(pc)
            if not preds or len(preds) != 1:
                return None
            paddr = next(iter(preds))
            pop = get_op(paddr)
            if pop is None or pop.address + pop.size != pc or any(pop.prefix):
                return None
            return pop

        chain = [jump_pc]
        op = prev_linear(jump_pc)
        if op is None:
            return None
        mapping = None
        if op.mnemonic == "movzx":
            if len(op.operands) != 2:
                return None
            dst, src = op.operands
            if not (dst.type == cs.CS_OP_REG and dst.size == 4 and dst.reg == index
                    and src.type == cs.CS_OP_MEM and src.size == 1):
                return None
            sm = src.mem
            if sm.segment or (bool(sm.base) == bool(sm.index)) or sm.scale != 1:
                return None
            mapping, index = sm.disp, sm.base or sm.index
            chain.append(op.address)
            op = prev_linear(op.address)
            if op is None:
                return None
        if (op.id != cs.x86.X86_INS_JA or len(op.operands) != 1
                or op.operands[0].type != cs.CS_OP_IMM
                or op.operands[0].imm == op.address + op.size):
            return None
        chain.append(op.address)
        guard = prev_linear(op.address)
        if (guard is None or guard.mnemonic != "cmp" or len(guard.operands) != 2
                or guard.operands[0].type != cs.CS_OP_REG or guard.operands[0].size != 4
                or guard.operands[0].reg != index
                or guard.operands[1].type != cs.CS_OP_IMM):
            return None
        max_idx = guard.operands[1].imm & 0xFFFFFFFF
        if max_idx >= 256:
            return None
        chain.append(guard.address)
        count = max_idx + 1
        slots = count
        data_spans = []
        if mapping is not None:
            mbuf = read_ro(mapping, count)
            if mbuf is None:
                return None
            indices = set(mbuf)
            slots = len(indices)
            if indices != set(range(slots)):
                return None
            data_spans.append((mapping, mapping + count))
        tbuf = read_ro(table, slots * 4)
        if tbuf is None:
            return None
        data_spans.append((table, table + slots * 4))
        targets = set()
        for i in range(slots):
            dest = int.from_bytes(tbuf[i * 4:(i + 1) * 4], "little")
            if not is_exec(dest):
                return None
            targets.add(dest)
        return sorted(targets), chain, data_spans

    rows = {}
    tails_by_key = {}
    for key, size in ranges.items():
        start = int(key, 16)
        (origin, code), = [(addr, buf) for addr, buf in sections
                           if addr <= start and start + size <= addr + len(buf)]
        expanded = key in switches
        instructions, incoming, tails = {}, {}, set()

        def decode(pc):
            return decode_at(pc, origin, code, expanded)

        row = walk(start, size, decode, incoming if expanded else None,
                   tails=None if expanded else tails)
        if expanded:
            def read(addr, n):
                return code[addr - origin:addr - origin + n]

            if row["issues"] not in (["indirect"], ["indirect", "no-return"]):
                raise ValueError(f"unexpected switch control flow at {key}")
            full = expand(start, size, decode, instructions, incoming, read,
                          switches[key], cs, tails)
            if not set(row["exits"]).issubset(full["exits"]):
                raise ValueError(f"lost return path at {key}")
            row = full
        rows[key] = row
        if tails:
            tails_by_key[key] = tails

    # Seed verified landed cleanups (including Tier 1/2 resolved spans) for Tier 3 calls.
    tier2 = resolve_tails(rows, tails_by_key, lambda addr: walk_leaf(addr, decode_exec))
    known_cleanups = {}
    for key, row in tier2.items():
        if not row["issues"] and row["exits"]:
            pops = {n for _, n in row["exits"]}
            if len(pops) == 1:
                known_cleanups[int(key, 16)] = next(iter(pops))

    # Tier 4 Rule G: PE-exported MSVC non-member __cdecl (?...@...@@YA...Z) symbols
    # in executable sections, cross-checked against their own bounded x86 ret-0 CFG.
    landed_starts = {int(k, 16) for k in ranges}
    export_cdecl_exits = {}
    if hasattr(pe, "DIRECTORY_ENTRY_EXPORT"):
        for sym in pe.DIRECTORY_ENTRY_EXPORT.symbols:
            if not sym.name or sym.forwarder:
                continue
            name = sym.name.decode("utf-8", errors="replace")
            va = base + sym.address
            if (is_msvc_cdecl_export(name) and is_exec(va)
                    and va not in landed_starts and va not in export_cdecl_exits):
                exits = verify_cdecl_export(va, decode_exec)
                if exits is not None:
                    export_cdecl_exits[va] = exits

    unlanded_memo = {}

    def walk_target(addr):
        leaf = walk_leaf(addr, decode_exec)
        if leaf is not None:
            return leaf
        return walk_unlanded(addr, decode_stack, known_cleanups, resolve_local_switch,
                             _memo=unlanded_memo, known_exits=export_cdecl_exits)

    rows = resolve_tails(rows, tails_by_key, walk_target)
    print(json.dumps(rows, sort_keys=True))


def collect(config, ranges, switches):
    compiler = config["compiler"]
    script = "\n".join(inspect.getsource(f)
                       for f in (walk, walk_leaf, is_msvc_cdecl_export, verify_cdecl_export,
                                 walk_unlanded, check_switch, expand, resolve_tails, measure))
    args = (compiler["remote_binary"], config["sha256"].lower(), ranges, switches)
    script += f"\nmeasure(*{args!r})\n"
    command = ["ssh", "-T", compiler["remote_host"], compiler["remote_python"], "-B", "-"]
    return json.loads(subprocess.check_output(command, input=script.encode("utf-8")))


def switch_sites(root, config, progress, path):
    if __package__:
        from . import verify_relocs as verifier
    else:
        import verify_relocs as verifier

    snapshot = json.loads(path.read_bytes())
    digest = config["sha256"].lower()
    sources = list((root / "decomp/src").rglob("*.cpp"))
    records = progress["functions"]
    if (snapshot["verifier_version"] != verifier.VERIFIER_VERSION
            or snapshot["summary"]["sha256"].lower() != digest
            or snapshot["input_digest"] != verifier.input_digest(root, sources, digest)
            or snapshot["functions"].keys() != records.keys()):
        raise ValueError("stale or incompatible relocation report")
    sites = {}
    for s in snapshot["sites"]:
        if not s["kind"].startswith("switch"):
            continue
        key = s["function"]
        if not (s["status"] == s["target_status"] == "verified"
                and s["owner_va"] == key and s["owner"] == records[key]["symbol"]
                and s["owner_file"] == records[key]["file"]
                and s["source"] == s["section"] == ".text"
                and s["relocation"] == 6 and s["addend"] == 0 and s["base"] == s["target"]
                and s["evidence"] == "function-relative offset"
                and not (s["errors"] or s["target_errors"] or s["binding_error"] or s["review"])):
            raise ValueError(f"unverified switch evidence at {key}")
        sites.setdefault(key, []).append((s["kind"], int(s["va"], 16), int(s["target"], 16)))
    return sites


def ranges_for(progress, marked):
    records = progress["functions"]
    if not records or set(records) != set(marked) or progress["tracked_funcs"] != len(records):
        raise ValueError("marker and progress inventories disagree")
    ranges = {}
    end = 0
    for key, row in sorted(records.items()):
        start = int(key, 16)
        size = row["orig_size"]
        if (key != f"0x{start:08X}" or row["va"] != key or start < end
                or type(size) is not int or size <= 0 or size != row["compiled_size"]
                or row["exact"] is not True or row["byte_diffs"] != 0
                or row["file"] != marked[key].site.rsplit(":", 1)[0]):
            raise ValueError(f"invalid or overlapping matched span at {key}")
        ranges[key] = size
        end = start + size
    return ranges


def compare(marked, observations):
    if set(marked) != set(observations):
        raise ValueError("incomplete remote return inventory")
    rows = {}
    for key, f in sorted(marked.items()):
        item = observations[key]
        popped = sorted({n for _, n in item["exits"]})
        if len(popped) > 1 or (popped and f.cleanup is not None and popped != [f.cleanup]):
            status = "mismatch"
        elif item["issues"] or not popped:
            status = "incomplete"
        elif f.cleanup is None:
            status = "unknown"
        else:
            status = "agree"
        rows[key] = dict(status=status, predicted=f.cleanup, source=f.site, signature=f.signature,
                         exits=item["exits"], issues=item["issues"])
        if "switch" in item:
            rows[key]["switch"] = item["switch"]
        if "tails" in item:
            rows[key]["tails"] = item["tails"]
    return rows


def audit(root, relocations=None):
    digest = abi.input_digest(root)
    config = json.loads((root / "builds/compiler-flags.json").read_bytes())
    progress = json.loads((root / "progress/matches.json").read_bytes())
    source = abi.Audit()
    source.scan(root)
    if source.errors:
        raise ValueError(f"ABI parse errors: {sorted(source.errors)}")
    marked = {}
    for f in source.functions:
        if f.va is None:
            continue
        key = f"0x{f.va:08X}"
        if key in marked:
            raise ValueError(f"multiple definitions at {key}")
        marked[key] = f
    ranges = ranges_for(progress, marked)
    switches = switch_sites(root, config, progress, relocations) if relocations else {}
    rows = compare(marked, collect(config, ranges, switches))
    if abi.input_digest(root, observed_includes=source.includes) != digest:
        raise ValueError("ABI inputs changed during audit")
    return dict(input_digest=digest, executable_sha256=config["sha256"].lower(),
                counts=Counter(row["status"] for row in rows.values()), functions=rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--json", action="store_true", help="write the complete report to stdout")
    parser.add_argument("--check", action="store_true", help="require agreement at every marked VA")
    parser.add_argument("--relocations", type=Path, help="use paired relocation evidence for guarded switches")
    args = parser.parse_args()
    report = audit(abi.ROOT, args.relocations)
    if args.json:
        print(json.dumps(report, indent=2, sort_keys=True))
    else:
        print(json.dumps(report["counts"], sort_keys=True))
        for key, row in report["functions"].items():
            if row["status"] in ("mismatch", "unknown"):
                observed = sorted({n for _, n in row["exits"]})
                print(key, row["signature"], "predicted", row["predicted"], "observed", observed)
    return int(args.check and report["counts"]["agree"] != len(report["functions"]))


if __name__ == "__main__":
    sys.exit(main())
