#!/usr/bin/env python3
"""Prepare VA-list shards, Ghidra manifests, and per-shard context packs for Campaign D (D1, D2, D3)."""
from __future__ import annotations
import json
import math
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT_DIR = ROOT / "work" / "campaign_d"
OUT_DIR.mkdir(parents=True, exist_ok=True)

WAVES = {
    "d1": [
        ("tu07", "TU-07", 0x00534000, 0x00560000, 4),
        ("tu09", "TU-09", 0x00580000, 0x005AA000, 4),
        ("tu18", "TU-18", 0x0075A000, 0x00780000, 2),
    ],
    "d2": [
        ("tu19", "TU-19", 0x00780000, 0x007A0000, 3),
        ("tu20", "TU-20", 0x007A0000, 0x007B0000, 2),
        ("tu25", "TU-25", 0x00848000, 0x00860000, 3),
        ("tu11", "TU-11", 0x005E4000, 0x005E91C0, 1),
        ("tu16", "TU-16", 0x00728000, 0x00738000, 2),
    ],
    "d3": [
        ("tu01", "TU-01", 0x00401000, 0x00410000, 2),
        ("tu22", "TU-22", 0x007D0000, 0x007F0000, 3),
        ("tu24", "TU-24", 0x00820000, 0x00848000, 4),
        ("tu26", "TU-26", 0x00860000, 0x008C0000, 5),
    ],
}


def load_jsonl(p: Path):
    rows = []
    if not p.exists():
        return rows
    for line in p.read_text(encoding="utf-8").splitlines():
        line = line.strip()
        if line:
            rows.append(json.loads(line))
    return rows


def to_int(v):
    if isinstance(v, int):
        return v
    if isinstance(v, str):
        return int(v, 16) if v.lower().startswith("0x") else int(v)
    return 0


def main():
    exp_funcs = load_jsonl(ROOT / "work" / "exports" / "functions.jsonl")
    all_funcs = []
    for f in exp_funcs:
        va = to_int(f.get("va") or (0x00400000 + to_int(f.get("rva", 0))))
        all_funcs.append((va, f))
    all_funcs.sort(key=lambda x: x[0])

    # Load known symbols, lua bindings, vtables for context hints
    sym_funcs = {}
    for s in load_jsonl(ROOT / "symbols" / "functions.jsonl"):
        va = to_int(s.get("va") or (0x00400000 + to_int(s.get("rva", 0))))
        sym_funcs[va] = s

    lua_by_va = {}
    for b in load_jsonl(ROOT / "bindings" / "lua.jsonl"):
        for k in ("wrapper_va", "native_va", "va"):
            if b.get(k):
                va = to_int(b[k])
                lua_by_va.setdefault(va, []).append(
                    f"{b.get('module','?')}.{b.get('lua_name','?')}({k})"
                )

    vtables = load_jsonl(ROOT / "symbols" / "vtables.jsonl")
    vtable_slots = {}
    for vt in vtables:
        cls = vt.get("class") or vt.get("name", "?")
        for idx, slot in enumerate(vt.get("slots", [])):
            sva = to_int(slot if not isinstance(slot, dict) else slot.get("va", 0))
            if sva:
                vtable_slots.setdefault(sva, []).append(f"{cls}::vslot[{idx}]")

    meta = {}
    for wave, specs in WAVES.items():
        manifest_lines = [f"# Campaign D {wave.upper()} Ghidra DecompileShards manifest"]
        wave_shards = []
        for slug, band_id, lo, hi, n_shards in specs:
            band_funcs = [f for va, f in all_funcs if lo <= va < hi]
            total = len(band_funcs)
            chunk = math.ceil(total / n_shards) if n_shards > 0 else total
            for i in range(n_shards):
                part = band_funcs[i * chunk : (i + 1) * chunk]
                if not part:
                    continue
                shard_id = f"{slug}_part{i+1}"
                va_file = OUT_DIR / f"{shard_id}_vas.txt"
                c_file = OUT_DIR / f"{shard_id}.c"
                ctx_file = OUT_DIR / f"{shard_id}_context.json"

                vas = [to_int(x.get("va") or (0x00400000 + to_int(x.get("rva", 0)))) for x in part]
                va_file.write_text("\n".join(f"0x{va:08X}" for va in vas) + "\n", encoding="utf-8")
                manifest_lines.append(f"{c_file}\t{va_file}")

                known = []
                lua_hits = []
                vt_hits = []
                for va in vas:
                    if va in sym_funcs:
                        known.append({
                            "va": f"0x{va:08X}",
                            "name": sym_funcs[va]["name"],
                            "status": sym_funcs[va].get("status", ""),
                        })
                    if va in lua_by_va:
                        lua_hits.append({"va": f"0x{va:08X}", "bindings": lua_by_va[va]})
                    if va in vtable_slots:
                        vt_hits.append({"va": f"0x{va:08X}", "slots": vtable_slots[va][:6]})

                ctx = {
                    "wave": wave,
                    "band_id": band_id,
                    "shard_id": shard_id,
                    "start_va": f"0x{vas[0]:08X}",
                    "end_va": f"0x{vas[-1]:08X}",
                    "func_count": len(vas),
                    "c_file": str(c_file),
                    "va_file": str(va_file),
                    "known_symbols": known,
                    "lua_bindings": lua_hits,
                    "vtable_methods": vt_hits,
                }
                ctx_file.write_text(json.dumps(ctx, indent=2), encoding="utf-8")
                wave_shards.append({
                    "shard_id": shard_id,
                    "band_id": band_id,
                    "func_count": len(vas),
                    "start_va": f"0x{vas[0]:08X}",
                    "end_va": f"0x{vas[-1]:08X}",
                    "known": len(known),
                    "lua": len(lua_hits),
                    "vtables": len(vt_hits),
                })
        manifest_path = OUT_DIR / f"{wave}_manifest.tsv"
        manifest_path.write_text("\n".join(manifest_lines) + "\n", encoding="utf-8")
        meta[wave] = wave_shards
        print(f"Wave {wave.upper()}: {len(wave_shards)} shards, {sum(s['func_count'] for s in wave_shards)} funcs -> {manifest_path}")
        for s in wave_shards:
            print(f"  {s['shard_id']:12s} ({s['band_id']}) {s['start_va']}..{s['end_va']} funcs={s['func_count']:3d} known={s['known']:3d} lua={s['lua']:2d} vt={s['vtables']:2d}")

    (OUT_DIR / "shards_meta.json").write_text(json.dumps(meta, indent=2), encoding="utf-8")


if __name__ == "__main__":
    main()
