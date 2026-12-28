#!/usr/bin/env python3
"""
Prepare Campaign E shard VA lists and context packs pointing directly at the
pre-decompiled AOT cache (work/aot/c/TU-XX_pNN.c).
"""
from __future__ import annotations
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
AOT_DIR = ROOT / "work" / "aot"
OUT_DIR = ROOT / "work" / "campaign_e"
OUT_DIR.mkdir(parents=True, exist_ok=True)

WAVES = {
    "e1": ["TU-02", "TU-05", "TU-06", "TU-17", "TU-21", "TU-23", "TU-27"],
    "e2": ["TU-03", "TU-08", "TU-10", "TU-14", "TU-28"],
    "e3a": ["TU-13", "TU-15", "TU-35"],
    "e3b": ["TU-04"],
}


def load_jsonl(p: Path):
    if not p.exists():
        return []
    return [json.loads(l) for l in p.read_text(encoding="utf-8").splitlines() if l.strip()]


def to_int(v):
    if isinstance(v, int):
        return v
    if isinstance(v, str):
        return int(v, 16) if v.lower().startswith("0x") else int(v)
    return 0


def main():
    manifest = json.loads((AOT_DIR / "manifest.json").read_text(encoding="utf-8"))
    exp_funcs = load_jsonl(ROOT / "work" / "exports" / "functions.jsonl")
    all_vas = sorted(to_int(f.get("va") or (0x00400000 + to_int(f.get("rva", 0)))) for f in exp_funcs)

    sym_funcs = {
        to_int(s.get("va") or (0x00400000 + to_int(s.get("rva", 0)))): s
        for s in load_jsonl(ROOT / "symbols" / "functions.jsonl")
    }
    lua_by_va = {}
    for b in load_jsonl(ROOT / "bindings" / "lua.jsonl"):
        for k in ("wrapper_va", "native_va", "va"):
            if b.get(k):
                lua_by_va.setdefault(to_int(b[k]), []).append(f"{b.get('module','?')}.{b.get('lua_name','?')}({k})")

    vt_slots = {}
    for vt in load_jsonl(ROOT / "symbols" / "vtables.jsonl"):
        cls = vt.get("class") or vt.get("name", "?")
        for idx, slot in enumerate(vt.get("slots", [])):
            sva = to_int(slot if not isinstance(slot, dict) else slot.get("va", 0))
            if sva:
                vt_slots.setdefault(sva, []).append(f"{cls}::vslot[{idx}]")

    by_band = {}
    for sh in manifest["shards"]:
        by_band.setdefault(sh["band_id"], []).append(sh)

    meta = {}
    for wave, bands in WAVES.items():
        wave_shards = []
        for bid in bands:
            for sh in by_band.get(bid, []):
                lo = to_int(sh["start_va"])
                hi = to_int(sh["end_va"])
                vas = [v for v in all_vas if lo <= v <= hi]
                unnamed = [v for v in vas if v not in sym_funcs]
                # Skip shards that are already 100% named (e.g. Band 4/5/6 slices already closed in Campaign C)
                if len(unnamed) == 0:
                    continue
                shard_id = sh["shard"]
                c_file = AOT_DIR / "c" / f"{shard_id}.c"
                va_file = OUT_DIR / f"{shard_id}_vas.txt"
                ctx_file = OUT_DIR / f"{shard_id}_context.json"

                va_file.write_text("\n".join(f"0x{v:08X}" for v in vas) + "\n", encoding="utf-8")
                known = [
                    {"va": f"0x{v:08X}", "name": sym_funcs[v]["name"], "status": sym_funcs[v].get("status", "")}
                    for v in vas if v in sym_funcs
                ]
                lua_hits = [{"va": f"0x{v:08X}", "bindings": lua_by_va[v]} for v in vas if v in lua_by_va]
                vt_hits = [{"va": f"0x{v:08X}", "slots": vt_slots[v][:6]} for v in vas if v in vt_slots]

                ctx = {
                    "wave": wave,
                    "band_id": bid,
                    "subsystem": sh.get("subsystem", ""),
                    "shard_id": shard_id,
                    "start_va": f"0x{vas[0]:08X}",
                    "end_va": f"0x{vas[-1]:08X}",
                    "func_count": len(vas),
                    "unnamed_count": len(unnamed),
                    "c_file": str(c_file),
                    "va_file": str(va_file),
                    "known_symbols": known,
                    "lua_bindings": lua_hits,
                    "vtable_methods": vt_hits,
                }
                ctx_file.write_text(json.dumps(ctx, indent=2), encoding="utf-8")
                wave_shards.append({
                    "shard_id": shard_id,
                    "band_id": bid,
                    "func_count": len(vas),
                    "unnamed_count": len(unnamed),
                    "known": len(known),
                    "lua": len(lua_hits),
                    "c_file": str(c_file),
                })
        meta[wave] = wave_shards
        tot_f = sum(s["func_count"] for s in wave_shards)
        tot_u = sum(s["unnamed_count"] for s in wave_shards)
        print(f"Wave {wave.upper():3s}: {len(wave_shards):2d} active shards | total_funcs={tot_f:4d} | unnamed={tot_u:4d}")
        for s in wave_shards:
            print(f"  {s['shard_id']:10s} ({s['band_id']}) tot={s['func_count']:3d} unnamed={s['unnamed_count']:3d} known={s['known']:3d} lua={s['lua']:2d}")

    (OUT_DIR / "shards_meta.json").write_text(json.dumps(meta, indent=2), encoding="utf-8")


if __name__ == "__main__":
    main()
