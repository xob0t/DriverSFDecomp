#!/usr/bin/env python3
"""
dsf-re Structured Mismatch Classifier (modeled on ra2-decomp / CMR2Decomp).

Runs `tools/match.py --disasm` against a `.cpp` file and classifies mismatches for
each non-exact function into actionable categories:
  - registers, reload, offset, stack-slot, branch, call, sse/x87, frame, prolog/epilog, size
Mapped back to exact C++ source lines via MSVC `/FAsc` `.cod` listings!

Usage:
  python tools/diagnose.py <file.cpp> [--va 0xXXXXXXXX] [--max-diffs 25] [-I dir]
"""
from __future__ import annotations

import argparse
import difflib
import re
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match as match_mod


def parse_cod_line_map(cod_block: str) -> dict[int, int]:
    """Map instruction byte offset inside PROC -> C++ source line number."""
    out: dict[int, int] = {}
    cur_line = None
    for line in cod_block.splitlines():
        ml = re.match(r"^;\s*(?:Line\s+(\d+)|(\d+)\s*:)", line)
        if ml:
            cur_line = int(ml.group(1) or ml.group(2))
            continue
        mo = re.match(r"^\s+([0-9a-fA-F]{5})\s+[0-9a-fA-F]{2}\b", line)
        if mo and cur_line is not None:
            out[int(mo.group(1), 16)] = cur_line
    return out


def classify_pair(o_text: str, c_text: str, o_norm: str, c_norm: str) -> str:
    om = o_text.split()[0] if o_text else ""
    cm = c_text.split()[0] if c_text else ""
    if om in ("push", "pop") and ("ebp" in o_text or "esi" in o_text or "edi" in o_text or "ebx" in o_text):
        return "prolog/epilog"
    if cm in ("push", "pop") and ("ebp" in c_text or "esi" in c_text or "edi" in c_text or "ebx" in c_text):
        return "prolog/epilog"
    if ("sub esp" in o_text or "add esp" in o_text or "sub esp" in c_text or "add esp" in c_text):
        return "frame"
    if (om.startswith("f") and cm.endswith(("ss", "ps"))) or (cm.startswith("f") and om.endswith(("ss", "ps"))):
        return "sse/x87"
    if (om.endswith(("ss", "ps")) or om.startswith("f")) and om != cm:
        return "sse/x87"
    if om == "call" or cm == "call":
        return "call"
    if om.startswith("j") or cm.startswith("j"):
        return "branch"
    if o_norm == c_norm and o_text != c_text:
        return "registers"
    if "esp +" in o_text or "esp +" in c_text or "ebp -" in o_text or "ebp -" in c_text:
        return "stack-slot"
    if "[" in o_text and "[" in c_text and om == cm:
        return "offset"
    if om == "mov" or cm == "mov":
        return "reload"
    return "instruction"


def diagnose_func(r: dict, max_diffs: int) -> None:
    print(f"\n==================== {r['va']} ({r.get('symbol')}) ====================")
    if r["status"] == "NOT_FOUND":
        print("Status: NOT_FOUND |", r.get("error", "No matching COFF function"))
        return
    if not match_mod.valid_measurement(r, live=True):
        raise ValueError(f"{r['va']}: inconsistent match verdict")
    print(f"Status: {r['status']}  |  Fuzzy: {r['fuzzy_pct']:.2f}%  |  Size: compiled {r['compiled_size']}B vs orig {r['orig_size']}B  |  Byte diffs: {r['byte_diffs']}")
    if r["exact"]:
        print("  100% BYTE-EXACT MATCH — no mismatches!")
        return

    o_ins = r.get("orig_ins", [])
    c_ins = r.get("comp_ins", [])
    line_map = parse_cod_line_map(r.get("cod_block", ""))

    o_norm = [x["norm"] for x in o_ins]
    c_norm = [x["norm"] for x in c_ins]
    sm = difflib.SequenceMatcher(None, o_norm, c_norm)

    cats = Counter()
    if r["compiled_size"] != r["orig_size"]:
        cats["size"] += 1

    diff_rows = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            for oi, ci in zip(o_ins[i1:i2], c_ins[j1:j2]):
                if oi["text"] != ci["text"] and not ci["has_reloc"] and not (oi["text"].startswith(("j", "call")) and ci["text"].startswith(("j", "call"))):
                    cat = classify_pair(oi["text"], ci["text"], oi["norm"], ci["norm"])
                    cats[cat] += 1
                    diff_rows.append((cat, oi, ci, line_map.get(ci["off"])))
            continue
        span = max(i2 - i1, j2 - j1)
        for k in range(span):
            oi = o_ins[i1 + k] if (i1 + k) < i2 else None
            ci = c_ins[j1 + k] if (j1 + k) < j2 else None
            ot = oi["text"] if oi else "<missing>"
            ct = ci["text"] if ci else "<missing>"
            on = oi["norm"] if oi else ""
            cn = ci["norm"] if ci else ""
            cat = classify_pair(ot, ct, on, cn)
            cats[cat] += 1
            diff_rows.append((cat, oi, ci, line_map.get(ci["off"]) if ci else None))

    print("Mismatch taxonomy:", dict(cats))
    print(f"{'CAT':13s} | {'LINE':>4s} | {'ORIG':38s} | {'COMPILED':38s}")
    print("-" * 102)
    for cat, oi, ci, lno in diff_rows[:max_diffs]:
        os_ = f"+{oi['off']:03X} {oi['text']}" if oi else "<none>"
        cs_ = f"+{ci['off']:03X} {ci['text']}" if ci else "<none>"
        ls_ = str(lno) if lno is not None else "-"
        print(f"{cat:13s} | {ls_:>4s} | {os_[:38]:38s} | {cs_[:38]:38s}")
    if len(diff_rows) > max_diffs:
        print(f"  ... ({len(diff_rows) - max_diffs} more diffs omitted; pass --max-diffs N to expand)")


def main() -> int:
    ap = argparse.ArgumentParser(description="Diagnose MSVC 2008 SP1 instruction mismatches vs Driver.exe")
    ap.add_argument("source", type=Path)
    ap.add_argument("--va", help="Single target VA (e.g. 0x007B1090)")
    ap.add_argument("--max-diffs", type=int, default=25)
    ap.add_argument("--flags", help="Extra MSVC compiler flags")
    match_mod.add_include_argument(ap)
    args = ap.parse_args()

    res = match_mod.run_match(
        args.source,
        va_filter=args.va,
        extra_flags=args.flags.split() if args.flags else None,
        want_disasm=True,
        extra_inc=args.include,
    )
    if not res.get("compile_ok"):
        print("COMPILE FAILED:", res.get("error") or res.get("stdout") or res.get("stderr"))
        return 1
    for r in res["results"]:
        diagnose_func(r, args.max_diffs)
    return 1 if any(r["status"] == "NOT_FOUND" for r in res["results"]) else 0


if __name__ == "__main__":
    raise SystemExit(main())
