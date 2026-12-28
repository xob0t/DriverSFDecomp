#!/usr/bin/env python3
"""Inspect remaining Reflections engine TU bands and prepare Campaign E context packs over the AOT cache."""
from __future__ import annotations
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
AOT_DIR = ROOT / "work" / "aot"


def main():
    rows = [json.loads(l) for l in (ROOT / "builds" / "tu-atlas.jsonl").read_text(encoding="utf-8").splitlines() if l.strip()]
    manifest = json.loads((AOT_DIR / "manifest.json").read_text(encoding="utf-8"))
    print(f"AOT manifest keys: {list(manifest.keys())[:10]}")
    if isinstance(manifest, dict) and "bands" in manifest:
        band_map = {b["band_id"]: b for b in manifest["bands"]}
    elif isinstance(manifest, dict) and "shards" in manifest:
        band_map = {}
        for s in manifest["shards"]:
            band_map.setdefault(s["band_id"], []).append(s)
    else:
        band_map = manifest

    rem_tot = 0
    for r in rows:
        if r["category"] != "reflections-engine":
            continue
        rem = r["function_count"] - r["named_count"]
        if rem > 5:
            rem_tot += rem
            bid = r["band_id"]
            binfo = band_map.get(bid, [])
            nsh = len(binfo.get("shards", [])) if isinstance(binfo, dict) else len(binfo)
            print(f"{bid:6s} {r['start_va']}..{r['end_va']} tot={r['function_count']:4d} named={r['named_count']:4d} rem={rem:4d} ({r['named_pct']:5.1f}pct) shards={nsh:2d} | {r['subsystem']}")
    print(f"TOTAL REMAINING UNNAMED REFLECTIONS FUNCS: {rem_tot}")


if __name__ == "__main__":
    main()
