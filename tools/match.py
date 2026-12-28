#!/usr/bin/env python3
"""
dsf-re Byte-Exact Matching Compiler & Verifier (MSVC 2008 SP1 on `dsf-build`).

Parses `// FUNCTION: DRIVER 0xXXXXXXXX [SIZE 0xNN]` annotations in any C++ source file,
compiles remotely on `dsf-build` via `/opt/dsf-re/bin/cl9.sh` (emitting `.obj` + `/FAsc` `.cod`),
maps each annotated source function to its exact COFF symbol via `/FAsc` line markers,
and verifies BOTH:
  - Relocation-masked byte-for-byte equality (`EXACT MATCH`) against `/opt/dsf-re/bin/Driver.exe`
  - Normalized instruction-level `Fuzzy Match %` (`fz`) via Capstone

Usage:
  python tools/match.py <file.cpp> [--va 0x...] [--json] [--cod out.cod] [--disasm] [--flags "..."] [-I dir]
"""
from __future__ import annotations

import argparse
import base64
import io
import json
import re
import subprocess
import sys
import tarfile
import time
import os
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
FLAGS_MANIFEST = REPO / "builds" / "compiler-flags.json"
AOT_INDEX = Path(__file__).resolve().parents[1] / "work" / "aot" / "index.json"
EXPORTS_FUNCS = REPO / "work" / "exports" / "functions.jsonl"

FUNC_ANNO_RE = re.compile(
    r"//\s*FUNCTION:\s*DRIVER\s+(0x[0-9A-Fa-f]+)(?:\s+SIZE\s+(0x[0-9A-Fa-f]+|\d+))?",
    re.IGNORECASE,
)

# Remote Python evaluator run on `dsf-build` using /opt/dsf-re/venv/bin/python
REMOTE_EVAL_PY = r'''
import base64, difflib, io, json, os, re, struct, subprocess, sys, tarfile, tempfile
import pefile, capstone

def evaluate(payload, td):
    src_rel = payload["src_rel"]
    flags = payload["flags"]
    annos = payload["annos"]
    want_cod = payload.get("want_cod", False)
    want_disasm = payload.get("want_disasm", False)
    extra_includes = payload.get("include_dirs", [])

    # Convert POSIX relative paths to Windows-style relative paths for cl.exe under wibo
    src_win = src_rel.replace("/", "\\")
    inc_flags = ["/I" + d.replace("/", "\\") for d in extra_includes]
    cmd = [
        "/opt/dsf-re/bin/cl9.sh",
        *flags,
        *inc_flags,
        "/FAsc",
        "/Faout.cod",
        "/Foout.obj",
        src_win,
    ]
    proc = subprocess.run(cmd, cwd=td, capture_output=True, text=True)
    if proc.returncode != 0 or not os.path.exists(os.path.join(td, "out.obj")):
        return {
            "compile_ok": False,
            "returncode": proc.returncode,
            "stdout": proc.stdout,
            "stderr": proc.stderr,
        }

    with open(os.path.join(td, "out.cod"), "r", encoding="latin1", errors="replace") as listing:
        cod_text = listing.read()
    with open(os.path.join(td, "out.obj"), "rb") as obj:
        raw = obj.read()

    # 1. Parse COFF sections, relocations, and external/static function symbols
    mach, nsec, ts, sym_off, nsym, opt_sz, chars = struct.unpack_from("<HHIIIHH", raw, 0)
    secs = []
    pos = 20 + opt_sz
    for _ in range(nsec):
        name = raw[pos:pos+8].rstrip(b"\x00").decode("latin1")
        vsz, vaddr, rsz, rptr, relptr, lptr, nrel, nlin, sch = struct.unpack_from("<IIIIIIHHI", raw, pos+8)
        rels = []
        for r in range(nrel):
            rv, symi, rtype = struct.unpack_from("<IIH", raw, relptr + r * 10)
            rels.append((rv, symi, rtype))
        secs.append((name, raw[rptr:rptr+rsz], rels))
        pos += 40

    strtab_off = sym_off + nsym * 18
    def get_sym_name(o):
        z, stroff = struct.unpack_from("<II", raw, o)
        if z == 0:
            end = raw.index(b"\x00", strtab_off + stroff)
            return raw[strtab_off+stroff:end].decode("latin1")
        return raw[o:o+8].rstrip(b"\x00").decode("latin1")

    sym_names_by_idx = {}
    obj_funcs = {}  # sym_name -> (bytes, rels, sym_offset_in_sec)
    i = 0
    while i < nsym:
        o = sym_off + i * 18
        val, secnum, typ, sclass, naux = struct.unpack_from("<IhHBB", raw, o + 8)
        sname = get_sym_name(o)
        sym_names_by_idx[i] = sname
        if secnum > 0 and sclass in (2, 3) and typ == 0x20:
            sec_name, data, rels = secs[secnum - 1]
            # Filter relocations relative to function start `val`
            obj_funcs[sname] = (secnum - 1, val, data, rels)
        i += 1 + naux

    # Compute exact per-function byte slices within each section (needed if /Gy isn't splitting static fns)
    by_sec = {}
    for sname, (sidx, val, data, rels) in obj_funcs.items():
        by_sec.setdefault(sidx, []).append((val, sname))
    func_slices = {}
    for sidx, entries in by_sec.items():
        entries.sort()
        _, sec_data, sec_rels = secs[sidx]
        for k, (start, sname) in enumerate(entries):
            end = entries[k + 1][0] if (k + 1) < len(entries) else len(sec_data)
            fbytes = sec_data[start:end]
            # Strip trailing 0xCC int3 alignment padding emitted inside shared sections
            # (only strip trailing 0xCC beyond original length if needed; keep full slice first)
            frels = [(rv - start, sym_names_by_idx.get(symi, ""), rtype)
                     for (rv, symi, rtype) in sec_rels if start <= rv < end]
            func_slices[sname] = (fbytes, frels)

    # 2. Parse .cod listing to map each COFF symbol to its starting source line in `src_win`
    # VC9 /FAsc emits:
    #   PUBLIC ?Foo@Bar@@...
    #   _TEXT SEGMENT
    #   ; Line 42
    #   ?Foo@Bar@@... PROC
    src_base = os.path.basename(src_rel).lower()
    sym_to_line = {}
    sym_cod_blocks = {}
    cur_file = ""
    cur_line = None
    cur_proc = None
    cur_block = []
    for cl in cod_text.splitlines():
        mf = re.match(r"^;\s*File\s+(.+)$", cl)
        if mf:
            cur_file = os.path.basename(mf.group(1).strip().replace("\\", "/")).lower()
            continue
        ml = re.match(r"^;\s*(?:Line\s+(\d+)|(\d+)\s*:)", cl)
        if ml:
            cur_line = int(ml.group(1) or ml.group(2))
            if cur_proc is not None and cur_proc not in sym_to_line and cur_file == src_base:
                sym_to_line[cur_proc] = cur_line
            if cur_proc is not None:
                cur_block.append(cl)
            continue
        mp = re.match(r"^(\S+)\s+PROC\b", cl)
        if mp:
            cur_proc = mp.group(1)
            cur_block = [cl]
            continue
        me = re.match(r"^(\S+)\s+ENDP\b", cl)
        if me and cur_proc is not None:
            cur_block.append(cl)
            sym_cod_blocks[cur_proc] = "\n".join(cur_block)
            cur_proc = None
            cur_block = []
            continue
        if cur_proc is not None:
            cur_block.append(cl)

    # 3. Load Driver.exe & Capstone
    pe = pefile.PE("/opt/dsf-re/bin/Driver.exe", fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)

    REG32 = {"eax","ebx","ecx","edx","esi","edi"}
    REG16 = {"ax","bx","cx","dx","si","di"}
    REG8  = {"al","bl","cl","dl","ah","bh","ch","dh"}
    XMM   = {f"xmm{i}" for i in range(8)}

    def norm_ins(ins, has_reloc):
        m = ins.mnemonic
        ops = ins.op_str
        if m.startswith("j") or m == "call":
            if has_reloc or re.match(r"^0x[0-9a-f]+$", ops):
                return f"{m} <TARGET>"
        if has_reloc:
            ops = re.sub(r"0x[0-9a-f]+", "<REL>", ops)
        # Normalize GP/XMM register names for fuzzy matching (keep esp/ebp/st(i) exact)
        def rep_tok(mt):
            w = mt.group(0)
            if w in REG32: return "r32"
            if w in REG16: return "r16"
            if w in REG8: return "r8"
            if w in XMM: return "xmm"
            return w
        ops = re.sub(r"\b[a-z0-9]+\b", rep_tok, ops)
        return f"{m} {ops}".strip()

    def disasm_list(code_bytes, start_va, reloc_offsets):
        out = []
        for ins in md.disasm(code_bytes, start_va):
            off = ins.address - start_va
            has_r = any((off <= r < off + ins.size) for r in reloc_offsets)
            out.append({
                "off": off,
                "va": f"0x{ins.address:08X}",
                "hex": ins.bytes.hex(),
                "text": f"{ins.mnemonic} {ins.op_str}".strip(),
                "norm": norm_ins(ins, has_r),
                "has_reloc": has_r,
            })
        return out

    # Match each annotation line -> closest PROC line >= anno.line (within next 20 lines)
    used_syms = set()
    results = []
    for anno in annos:
        va_int = int(anno["va"], 16)
        orig_size = anno["size"]
        anno_line = anno["line"]

        best_sym = None
        best_dist = 999999
        for sname, sline in sym_to_line.items():
            if sname in used_syms or sname not in func_slices:
                continue
            if sline >= anno_line and (sline - anno_line) < best_dist:
                best_dist = sline - anno_line
                best_sym = sname
        # Fallback: allow symbol line within -2 lines if compiler tagged signature line above
        if best_sym is None or best_dist > 25:
            for sname, sline in sym_to_line.items():
                if sname in used_syms or sname not in func_slices:
                    continue
                d = abs(sline - anno_line)
                if d < best_dist and d <= 25:
                    best_dist = d
                    best_sym = sname

        if best_sym is None:
            results.append({
                "va": f"0x{va_int:08X}",
                "orig_size": orig_size,
                "status": "NOT_FOUND",
                "exact": False,
                "fuzzy_pct": 0.0,
                "symbol": None,
                "error": f"No COFF PROC mapped near line {anno_line}",
            })
            continue

        used_syms.add(best_sym)
        cbytes, crels = func_slices[best_sym]
        # Strip trailing 0xCC alignment padding if compiled > orig_size and tail is all 0xCC
        while len(cbytes) > orig_size and cbytes[-1] == 0xCC:
            cbytes = cbytes[:-1]
        orig_bytes = pe.get_data(va_int - base, orig_size)
        # Also trim trailing 0xCC from orig_bytes ONLY if both sides had alignment pad? No, Ghidra size is exact.

        reloc_byte_mask = set()
        reloc_starts = set()
        for rv, rsym, rtype in crels:
            if rv < len(cbytes):
                reloc_starts.add(rv)
                for k in range(4):
                    if rv + k < len(cbytes):
                        reloc_byte_mask.add(rv + k)

        exact_len = (len(cbytes) == len(orig_bytes))
        byte_diffs = 0
        if exact_len:
            for idx_b in range(len(cbytes)):
                if idx_b not in reloc_byte_mask and cbytes[idx_b] != orig_bytes[idx_b]:
                    byte_diffs += 1
        else:
            byte_diffs = abs(len(cbytes) - len(orig_bytes)) + sum(
                1 for idx_b in range(min(len(cbytes), len(orig_bytes)))
                if idx_b not in reloc_byte_mask and cbytes[idx_b] != orig_bytes[idx_b]
            )

        exact = exact_len and (byte_diffs == 0)

        # Exact verdicts already have a fixed score. Keep disassembly for diagnostics.
        if not exact or want_disasm:
            o_ins = disasm_list(orig_bytes, va_int, set())
            c_ins = disasm_list(cbytes, 0, reloc_starts)
        if exact:
            fuzzy_pct = 100.0
        else:
            o_norm = [re.sub(r"0x[0-9a-f]{5,8}", "<REL>", x["norm"]) for x in o_ins]
            c_norm = [re.sub(r"0x[0-9a-f]{5,8}", "<REL>", x["norm"]) for x in c_ins]
            ratio = difflib.SequenceMatcher(None, o_norm, c_norm).ratio()
            fuzzy_pct = round(ratio * 100.0, 2)

        entry = {
            "va": f"0x{va_int:08X}",
            "anno_line": anno_line,
            "symbol": best_sym,
            "orig_size": len(orig_bytes),
            "compiled_size": len(cbytes),
            "reloc_count": len(crels),
            "byte_diffs": byte_diffs,
            "exact": exact,
            "fuzzy_pct": fuzzy_pct,
            "status": "EXACT MATCH" if exact else "MISMATCH",
        }
        if want_disasm:
            entry["orig_ins"] = o_ins
            entry["comp_ins"] = c_ins
            entry["relocs"] = [{"off": rv, "sym": rsym, "type": rtype} for rv, rsym, rtype in crels]
            entry["cod_block"] = sym_cod_blocks.get(best_sym, "")
        results.append(entry)

    out_obj = {
        "compile_ok": True,
        "stdout": proc.stdout,
        "stderr": proc.stderr,
        "results": results,
    }
    if want_cod:
        out_obj["cod"] = cod_text
    return out_obj


def evaluate_unit(index):
    # Give every compiler the same relative paths as a single-file run.
    td = os.path.join(root, str(index))
    for name in ("decomp", "types"):
        shared = os.path.join(root, name)
        if os.path.isdir(shared):
            os.symlink(shared, os.path.join(td, name), target_is_directory=True)
    return evaluate(request["units"][index], td)


request = json.load(sys.stdin)
with tempfile.TemporaryDirectory(prefix="dsf_match_") as root:
    with tarfile.open(fileobj=io.BytesIO(base64.b64decode(request["tar_b64"])), mode="r:gz") as tf:
        tf.extractall(root)
    if "units" not in request:
        result = evaluate(request, root)
    else:
        indices = range(len(request["units"]))
        jobs = min(request["jobs"], len(indices))
        if jobs <= 1:
            result = list(map(evaluate_unit, indices))
        else:
            # The remote interpreter runs this script via -c on Linux. Fork shares
            # imports and the immutable request, and map preserves input order.
            import multiprocessing
            with multiprocessing.get_context("fork").Pool(jobs) as pool:
                result = pool.map(evaluate_unit, indices, chunksize=1)
    print(json.dumps(result))
'''


def load_size_map() -> dict[int, int]:
    smap: dict[int, int] = {}
    if AOT_INDEX.exists():
        data = json.loads(AOT_INDEX.read_text(encoding="utf-8"))
        for va_s, info in data.get("functions", {}).items():
            smap[int(va_s, 16)] = int(info["size"])
    if EXPORTS_FUNCS.exists():
        for line in EXPORTS_FUNCS.read_text(encoding="utf-8").splitlines():
            if not line.strip():
                continue
            r = json.loads(line)
            va_s = r.get("va") or r.get("entry")
            sz = r.get("size")
            if va_s and sz:
                v = int(va_s, 16)
                if v not in smap:
                    smap[v] = int(sz)
    return smap


def parse_annotations(src_path: Path, size_map: dict[int, int]) -> list[dict]:
    return _annotations(src_path, size_map, src_path.read_text(encoding="utf-8", errors="replace"))


def _annotations(src_path: Path, size_map: dict[int, int], text: str) -> list[dict]:
    annos = []
    for lineno, line in enumerate(text.splitlines(), 1):
        m = FUNC_ANNO_RE.search(line)
        if not m:
            continue
        va_int = int(m.group(1), 16)
        if m.group(2):
            sz = int(m.group(2), 0)
        elif va_int in size_map:
            sz = size_map[va_int]
        else:
            raise SystemExit(f"ERROR: No size known for {m.group(1)} at {src_path}:{lineno} (add SIZE 0xNN)")
        annos.append({"va": f"0x{va_int:08X}", "size": sz, "line": lineno})
    return annos


def _pack_sources(
    sources: list[Path], extra_inc_dirs: list[Path], *, batch: bool
) -> tuple[bytes, list[tuple[str, bytes]], list[str]]:
    buf = io.BytesIO()
    inc_rels: list[str] = []
    packed: list[tuple[str, bytes]] = []
    with tarfile.open(fileobj=buf, mode="w:gz", compresslevel=3) as tf:
        # Keep the caller's /I search order ahead of repository defaults.
        for idx, directory in enumerate(extra_inc_dirs):
            if not directory.is_dir():
                raise NotADirectoryError(f"Invalid include directory: {directory}")
            name = f"extra_inc_{idx}"
            inc_rels.append(name)
            for header in sorted(directory.rglob("*")):
                if header.is_file():
                    tf.add(header, arcname=f"{name}/{header.relative_to(directory).as_posix()}")
        # Include decomp/include and types/include if present
        for name, d in [("decomp/include", REPO / "decomp" / "include"), ("types/include", REPO / "types" / "include")]:
            if d.exists():
                inc_rels.append(name)
                for f in sorted(d.rglob("*")):
                    if f.is_file():
                        tf.add(f, arcname=f"{name}/{f.relative_to(d).as_posix()}")
        # Include sibling headers in the same directory as src_path (e.g., build/spike/<ADDR>/*.h)
        local_inc = "src_dir"
        inc_rels.append(local_inc)
        for index, source in enumerate(sources):
            src_abs = source.resolve()
            src_dir = src_abs.parent
            prefix = f"{index}/" if batch else ""
            for f in sorted(src_dir.glob("*.h")) + sorted(src_dir.glob("*.hpp")):
                tf.add(f, arcname=f"{prefix}{local_inc}/{f.name}")
            # Parse exactly the bytes that will be compiled, even if an editor saves mid-build.
            path = f"{local_inc}/{src_abs.name}"
            data = src_abs.read_bytes()
            member = tarfile.TarInfo(prefix + path)
            member.size = len(data)
            tf.addfile(member, io.BytesIO(data))
            packed.append((path, data))
    return buf.getvalue(), packed, inc_rels


def build_upload_tar(src_path: Path, extra_inc_dirs: list[Path]) -> tuple[bytes, str, list[str]]:
    data, sources, includes = _pack_sources([src_path], extra_inc_dirs, batch=False)
    return data, sources[0][0], includes


def valid_measurement(row: dict, *, live: bool = False) -> bool:
    """Check a measured match or mismatch. Only saved ledger rows omit status."""
    if not isinstance(row, dict):
        return False
    size, compiled = row.get("orig_size"), row.get("compiled_size")
    diffs, fuzzy = row.get("byte_diffs"), row.get("fuzzy_pct")
    if (not isinstance(row.get("symbol"), str) or not row["symbol"].strip()
            or type(size) is not int or size <= 0 or type(compiled) is not int or compiled < 0
            or type(diffs) is not int or not abs(size - compiled) <= diffs <= max(size, compiled)
            or type(fuzzy) not in (int, float) or not 0 <= fuzzy <= 100):
        return False
    # Normalizing registers can give different byte sequences the same fuzzy score.
    exact = compiled == size and diffs == 0
    status = "EXACT MATCH" if exact else "MISMATCH"
    return (row.get("exact") is exact and (not exact or fuzzy == 100)
            and row.get("status", None if live else status) == status)


def is_exact_match(row: dict, *, live: bool = False) -> bool:
    return valid_measurement(row, live=live) and row["exact"]


def _validate_result(source: Path, annos: list[dict], result: dict) -> None:
    """Check the response against the uploaded snapshot before reporting or scoring it."""
    if not isinstance(result, dict) or type(result.get("compile_ok")) is not bool:
        raise ValueError(f"Invalid compiler response for {source}")
    if not result["compile_ok"]:
        return
    rows = result.get("results")
    if not isinstance(rows, list) or len(rows) != len(annos):
        raise ValueError(f"Incomplete remote results for {source}")
    for anno, row in zip(annos, rows):
        va = anno["va"]
        if not isinstance(row, dict) or row.get("va") != va:
            raise ValueError(f"Remote results do not match the requested annotations for {source}")
        size = row.get("orig_size")
        if type(size) is not int or size <= 0 or size != anno["size"]:
            raise ValueError(f"{source} {va}: expected {anno['size']} original bytes, got {size}")
        if row.get("status") == "NOT_FOUND":
            if (row.get("exact") is not False or row.get("fuzzy_pct") != 0
                    or row.get("byte_diffs") is not None or row.get("symbol")):
                raise ValueError(f"{source} {va}: inconsistent NOT_FOUND result")
            continue
        if not valid_measurement(row, live=True):
            raise ValueError(f"{source} {va}: inconsistent match verdict")


def run_batch(sources: list[Path], jobs: int) -> list[dict]:
    """Compile one snapshot over one SSH connection without caching verdicts."""
    if not sources:
        return []
    cfg = json.loads(FLAGS_MANIFEST.read_text(encoding="utf-8"))
    sizes = load_size_map()
    data, packed, includes = _pack_sources(sources, [], batch=True)
    units = []
    for source, (path, content) in zip(sources, packed):
        annos = _annotations(source, sizes, content.decode("utf-8", errors="replace"))
        if not annos:
            raise ValueError(f"No matching FUNCTION annotations in {source}")
        units.append(dict(src_rel=path, flags=cfg["flags"], annos=annos, include_dirs=includes))
    payload = dict(units=units, jobs=max(1, jobs), tar_b64=base64.b64encode(data).decode("ascii"))
    for attempt in range(4):
        results = _submit(cfg, payload)
        if isinstance(results, list):
            break
        error = results.get("error", "Invalid remote batch response")
        if attempt == 3 or not error.startswith("SSH/remote failed (255)"):
            raise RuntimeError(error)
        time.sleep(0.75 * (attempt + 1))
    if len(results) != len(sources):
        raise ValueError("Incomplete remote batch response")
    for source, unit, result in zip(sources, units, results):
        _validate_result(source, unit["annos"], result)
    return results


def run_match(
    src_path: Path,
    va_filter: str | None = None,
    extra_flags: list[str] | None = None,
    want_cod: bool = False,
    want_disasm: bool = False,
    extra_inc: list[Path] | None = None,
) -> dict:
    cfg = json.loads(FLAGS_MANIFEST.read_text(encoding="utf-8"))
    size_map = load_size_map()
    try:
        tar_bytes, packed, inc_rels = _pack_sources([src_path], extra_inc or [], batch=False)
    except NotADirectoryError as exc:
        return {"compile_ok": False, "error": str(exc)}
    src_rel, content = packed[0]
    annos = _annotations(src_path, size_map, content.decode("utf-8", errors="replace"))
    if va_filter:
        vf = int(va_filter, 16)
        annos = [a for a in annos if int(a["va"], 16) == vf]
    if not annos:
        return {"compile_ok": False, "error": f"No matching `// FUNCTION: DRIVER 0x...` annotations in {src_path}"}

    flags = list(cfg["flags"])
    if extra_flags:
        flags.extend(extra_flags)
    payload = {
        "tar_b64": base64.b64encode(tar_bytes).decode("ascii"),
        "src_rel": src_rel,
        "flags": flags,
        "annos": annos,
        "want_cod": want_cod,
        "want_disasm": want_disasm,
        "include_dirs": inc_rels,
    }
    result = _submit(cfg, payload)
    try:
        _validate_result(src_path, annos, result)
    except ValueError as exc:
        return {"compile_ok": False, "error": str(exc)}
    return result


def _submit(cfg: dict, payload: dict) -> dict | list[dict]:
    remote_host = os.environ.get("DSF_BUILD_HOST", "dsf-build")
    remote_py = cfg["compiler"]["remote_python"]
    # Pass REMOTE_EVAL_PY as base64 argument so stdin stays clean for payload JSON!
    script_b64 = base64.b64encode(REMOTE_EVAL_PY.encode("utf-8")).decode("ascii")
    ssh_cmd = [
        "ssh", "-o", "BatchMode=yes", "-o", "ServerAliveInterval=15",
        remote_host,
        f"{remote_py} -c \"import base64; exec(base64.b64decode('{script_b64}').decode())\"",
    ]
    proc = subprocess.run(
        ssh_cmd,
        input=json.dumps(payload),
        capture_output=True,
        text=True,
    )
    if proc.returncode != 0:
        return {"compile_ok": False, "error": f"SSH/remote failed ({proc.returncode}): {proc.stderr.strip()}"}
    return json.loads(proc.stdout)


def add_include_argument(parser: argparse.ArgumentParser) -> None:
    parser.add_argument("-I", "--include", action="append", type=Path, default=[],
                        help="Search this directory before project includes. Repeat in search order.")


def main() -> int:
    ap = argparse.ArgumentParser(description="Verify MSVC 2008 SP1 byte-exact match on dsf-build.")
    ap.add_argument("source", type=Path, help="Path to C++ source file with // FUNCTION: DRIVER 0x... annotations")
    ap.add_argument("--va", help="Filter to single VA (e.g. 0x007BAA80)")
    ap.add_argument("--json", action="store_true", help="Emit JSON result")
    ap.add_argument("--cod", type=Path, help="Save /FAsc .cod listing to local file")
    ap.add_argument("--disasm", action="store_true", help="Include Capstone disassembly in JSON output")
    ap.add_argument("--flags", help="Extra MSVC compiler flags (space-separated)")
    add_include_argument(ap)
    args = ap.parse_args()

    res = run_match(
        args.source,
        va_filter=args.va,
        extra_flags=args.flags.split() if args.flags else None,
        want_cod=bool(args.cod),
        want_disasm=args.disasm,
        extra_inc=args.include,
    )
    if args.cod and res.get("cod"):
        args.cod.parent.mkdir(parents=True, exist_ok=True)
        args.cod.write_text(res["cod"], encoding="utf-8", newline="\n")
        if args.json:
            res = {k: v for k, v in res.items() if k != "cod"}

    if args.json:
        print(json.dumps(res, indent=2))
        return 0 if res.get("compile_ok") and all(r.get("exact") for r in res.get("results", [])) else 1

    if not res.get("compile_ok"):
        print("COMPILE FAILED:", res.get("error") or "")
        if res.get("stdout"):
            print(res["stdout"].rstrip())
        if res.get("stderr"):
            print(res["stderr"].rstrip())
        return 1

    exact_cnt = 0
    tot = len(res["results"])
    print(f"=== match.py: {args.source} ({tot} functions) ===")
    for r in res["results"]:
        if r.get("exact"):
            exact_cnt += 1
        tag = "EXACT MATCH" if r.get("exact") else r.get("status", "MISMATCH")
        print(
            f"  [{tag:11s}] {r['va']}  fz={r['fuzzy_pct']:6.2f}%  "
            f"len={r.get('compiled_size',0):4d}/{r['orig_size']:4d}  "
            f"diffs={r.get('byte_diffs','-')}  sym={r.get('symbol')}"
        )
    print(f"Summary: {exact_cnt}/{tot} EXACT MATCH")
    return 0 if exact_cnt == tot else 1


if __name__ == "__main__":
    raise SystemExit(main())
