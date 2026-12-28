#!/usr/bin/env python3
"""
dsf-re Coordinator Landing Gate & Progress Tracker.

Verifies every `// FUNCTION: DRIVER 0x...` annotated function across `decomp/src/**/*.cpp`
using `tools/match.py`, rejects regressions on previously-matched functions recorded in
`progress/matches.json`, and updates size-weighted Perfect Match % and Fuzzy Match %
over Reflections' native `.text` engine (18,242 functions, 4,117,174 code bytes).

Usage:
  python tools/landing_gate.py [--update] [--allow-partial] [optional_file1.cpp ...]
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
DECOMP_SRC = REPO / "decomp" / "src"
PROGRESS_FILE = REPO / "progress" / "matches.json"
TU_ATLAS = REPO / "builds" / "tu-atlas.jsonl"

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match as match_mod


def load_native_totals() -> tuple[int, int]:
    funcs = 0
    code_bytes = 0
    for line in TU_ATLAS.read_text(encoding="utf-8").splitlines():
        if not line.strip():
            continue
        b = json.loads(line)
        if b.get("category") == "reflections-engine":
            funcs += int(b["function_count"])
            code_bytes += int(b["code_bytes"])
    return funcs, code_bytes


def main() -> int:
    ap = argparse.ArgumentParser(description="Verify decomp/src matching status and guard against regressions.")
    ap.add_argument("files", nargs="*", type=Path, help="Specific .cpp files to verify (defaults to all decomp/src/**/*.cpp)")
    ap.add_argument("--update", action="store_true", help="Write updated progress/matches.json")
    ap.add_argument("--allow-partial", action="store_true", help="Allow non-exact fuzzy functions if no prior EXACT MATCH regressed")
    ap.add_argument("--jobs", type=int, default=12, help="Max concurrent remote compiles (default: 12)")
    args = ap.parse_args()

    cpp_files = args.files if args.files else sorted(DECOMP_SRC.rglob("*.cpp"))
    if not cpp_files:
        print("landing_gate: No .cpp files found under decomp/src/")
        return 1

    prior = {}
    if PROGRESS_FILE.exists():
        prior_data = json.loads(PROGRESS_FILE.read_text(encoding="utf-8"))
        prior = prior_data.get("functions", {})

    all_funcs: dict[str, dict] = {}
    regressions: list[str] = []
    non_exact: list[str] = []
    compile_failures: list[str] = []

    try:
        results_by_cpp = match_mod.run_batch(cpp_files, args.jobs)
    except (OSError, ValueError, RuntimeError) as exc:
        print(f"landing_gate: {exc}", file=sys.stderr)
        return 1

    for cpp, res in zip(cpp_files, results_by_cpp):
        rel = cpp.resolve().relative_to(REPO).as_posix()
        if not res.get("compile_ok"):
            compile_failures.append(f"{rel}: {res.get('error') or res.get('stdout') or res.get('stderr')}")
            continue
        for r in res["results"]:
            va = r["va"]
            if r["status"] == "NOT_FOUND":
                compile_failures.append(f"{rel}: {va} has no matching COFF function")
                continue
            if va in all_funcs:
                compile_failures.append(f"Duplicate VA {va} in {rel} and {all_funcs[va]['file']}")
                continue
            entry = {
                "va": va,
                "file": rel,
                "symbol": r["symbol"],
                "orig_size": r["orig_size"],
                "compiled_size": r["compiled_size"],
                "exact": r["exact"],
                "fuzzy_pct": float(r["fuzzy_pct"]),
                "byte_diffs": r["byte_diffs"],
            }
            all_funcs[va] = entry
            if not entry["exact"]:
                detail = f"fz={entry['fuzzy_pct']:.2f}%, diffs={entry['byte_diffs']}"
                non_exact.append(f"{va} ({rel}, {detail})")
                if va in prior and prior[va].get("exact"):
                    regressions.append(f"REGRESSION: {va} was EXACT MATCH, now {detail} in {rel}")

    # Check if any previously matched VA disappeared completely (when scanning full decomp/src)
    if not args.files:
        for va, pinfo in prior.items():
            if pinfo.get("exact") and va not in all_funcs:
                regressions.append(f"REGRESSION: previously matched {va} ({pinfo.get('file')}) removed!")

    tot_native_funcs, tot_native_bytes = load_native_totals()
    exact_funcs = sum(1 for v in all_funcs.values() if v["exact"])
    exact_bytes = sum(v["orig_size"] for v in all_funcs.values() if v["exact"])
    fuzzy_weighted_bytes = sum(v["orig_size"] * (v["fuzzy_pct"] / 100.0) for v in all_funcs.values())

    summary = {
        "target": "Driver.exe (pc-1.04)",
        "native_engine_total_funcs": tot_native_funcs,
        "native_engine_total_bytes": tot_native_bytes,
        "tracked_funcs": len(all_funcs),
        "exact_match_funcs": exact_funcs,
        "exact_match_bytes": exact_bytes,
        "perfect_match_pct_funcs": round(100.0 * exact_funcs / tot_native_funcs, 4) if tot_native_funcs else 0.0,
        "perfect_match_pct_bytes": round(100.0 * exact_bytes / tot_native_bytes, 4) if tot_native_bytes else 0.0,
        "fuzzy_match_pct_bytes": round(100.0 * fuzzy_weighted_bytes / tot_native_bytes, 4) if tot_native_bytes else 0.0,
        "functions": dict(sorted(all_funcs.items(), key=lambda kv: int(kv[0], 16))),
    }

    print(
        f"landing_gate: {exact_funcs}/{len(all_funcs)} tracked EXACT MATCH "
        f"({exact_bytes:,} / {tot_native_bytes:,} native bytes = {summary['perfect_match_pct_bytes']:.4f}% perfect, "
        f"{summary['fuzzy_match_pct_bytes']:.4f}% fuzzy)"
    )

    if compile_failures:
        print("COMPILE / DUPLICATE FAILURES:")
        for cf in compile_failures:
            print(" ", cf)
        return 1
    if regressions:
        print("MATCH REGRESSIONS DETECTED:")
        for rg in regressions:
            print(" ", rg)
        return 1
    if non_exact and not args.allow_partial:
        print("NON-EXACT FUNCTIONS (pass --allow-partial to accept fuzzy WIP):")
        for ne in non_exact:
            print(" ", ne)
        return 1

    if args.update:
        PROGRESS_FILE.parent.mkdir(parents=True, exist_ok=True)
        PROGRESS_FILE.write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8", newline="\n")
        print(f"Updated {PROGRESS_FILE}")

    print("landing_gate: PASSED!")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
