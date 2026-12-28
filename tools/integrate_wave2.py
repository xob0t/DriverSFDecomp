#!/usr/bin/env python3
"""
Wave 2 Integrator for dsf-re (P0-P4 deepening).
Merges verified functions and struct fields from work/wave2/p{0..4}_findings.json
into canonical symbols/functions.jsonl and symbols/fields.jsonl with strict
provenance, evidence separation, and status precedence, and updates research docs.
"""
from __future__ import annotations

import json
import re
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
IMAGE_BASE = 0x00400000
STATUS_RANK = {
    "confirmed-runtime": 4,
    "confirmed-static": 3,
    "hypothesis": 2,
    "imported-unverified": 1,
}


def load_jsonl(p: Path) -> list[dict]:
    return [json.loads(l) for l in p.read_text(encoding="utf-8").splitlines() if l.strip()]


def write_jsonl(p: Path, recs: list[dict]) -> None:
    with p.open("w", encoding="utf-8", newline="\n") as f:
        for r in recs:
            f.write(json.dumps(r, ensure_ascii=True) + "\n")


def parse_hex_int(v) -> int | None:
    if v is None:
        return None
    if isinstance(v, int):
        return v
    s = str(v).strip()
    if not s:
        return None
    try:
        return int(s, 16) if s.lower().startswith("0x") else int(s, 10)
    except ValueError:
        return None


def norm_rva(rva_val=None, va_val=None) -> str | None:
    if rva_val is not None and str(rva_val).strip():
        v = parse_hex_int(rva_val)
        if v is None or v <= 0:
            return None
        return f"0x{v:06X}"
    if va_val is not None and str(va_val).strip():
        v = parse_hex_int(va_val)
        if v is None:
            return None
        if v >= IMAGE_BASE:
            v -= IMAGE_BASE
        if v <= 0:
            return None
        return f"0x{v:06X}"
    return None


def norm_ev(ev, fallback: str) -> dict:
    if isinstance(ev, dict):
        s = list(ev.get("static", []))
        r = list(ev.get("runtime", []))
        if not s and fallback:
            s.append(fallback)
        return {"static": s, "runtime": r}
    if isinstance(ev, list):
        return {"static": [str(x) for x in ev] or ([fallback] if fallback else []), "runtime": []}
    if isinstance(ev, str) and ev.strip():
        return {"static": [ev.strip()], "runtime": []}
    return {"static": [fallback] if fallback else [], "runtime": []}


def merge_rec(existing: dict, incoming: dict, prefer_wave2_name: bool = True) -> dict:
    r_ex = STATUS_RANK.get(existing.get("status", ""), 0)
    r_in = STATUS_RANK.get(incoming.get("status", ""), 0)
    ex_name = existing.get("name", "")
    ex_prov = existing.get("provenance", "")
    should_take_in = (
        r_in > r_ex
        or (
            r_in == r_ex
            and prefer_wave2_name
            and (
                ex_name.startswith(("FUN_", "sub_", "engine_slot_", "LuaWrap_"))
                or ex_prov.startswith(("wave1:lua-unwrap", "ghidra-export"))
            )
        )
    )
    winner, loser = (incoming, existing) if should_take_in else (existing, incoming)
    out = dict(winner)
    ev_w = norm_ev(winner.get("evidence"), "")
    ev_l = norm_ev(loser.get("evidence"), "")
    for ch in ("static", "runtime"):
        for item in ev_l[ch]:
            if item not in ev_w[ch]:
                ev_w[ch].append(item)
    out["evidence"] = ev_w
    aliases = list(out.get("aliases", []))
    for n in [loser.get("name")] + list(loser.get("aliases", [])):
        if n and n != out.get("name") and n not in aliases:
            aliases.append(n)
    if aliases:
        out["aliases"] = aliases
    return out


def main() -> int:
    fn_path = REPO / "symbols" / "functions.jsonl"
    fld_path = REPO / "symbols" / "fields.jsonl"
    fmap = {r["rva"]: r for r in load_jsonl(fn_path)}
    flmap = {(r["struct_name"], int(r["offset"], 16)): r for r in load_jsonl(fld_path)}

    subsys_map = {"p0": "entity", "p1": "zap", "p2": "mainloop", "p3": "ai", "p4": "replay_profile"}
    fn_added = 0
    fn_updated = 0
    fld_added = 0
    fld_updated = 0

    for tag in ("p0", "p1", "p2", "p3", "p4"):
        jp = REPO / "work" / "wave2" / f"{tag}_findings.json"
        if not jp.exists():
            print(f"WARN: missing {jp}")
            continue
        data = json.loads(jp.read_text(encoding="utf-8"))
        subsys = subsys_map[tag]

        for fn in data.get("functions", []):
            rva = norm_rva(fn.get("rva"), fn.get("va"))
            if not rva:
                continue
            va_int = IMAGE_BASE + int(rva, 16)
            name = fn.get("name") or fn.get("canonical_name")
            if not name:
                continue
            sig = fn.get("signature") or f"void {name}(void)"
            notes = fn.get("summary") or fn.get("notes") or fn.get("role") or f"Wave 2 {tag} decompile"
            st = fn.get("status", "confirmed-static")
            if st not in STATUS_RANK:
                st = "confirmed-static"
            ev = norm_ev(fn.get("evidence"), f"wave2-{tag}: {notes[:160]}")
            if st == "confirmed-runtime" and not ev["runtime"]:
                st = "confirmed-static"
            rec = {
                "build": "pc-1.04",
                "rva": rva,
                "va": f"0x{va_int:08X}",
                "kind": "function",
                "name": name,
                "signature": sig,
                "subsystem": fn.get("subsystem", subsys),
                "notes": notes,
                "evidence": ev,
                "provenance": f"ghidra-decompile:wave2-{tag}",
                "status": st,
            }
            if rva in fmap:
                fmap[rva] = merge_rec(fmap[rva], rec, prefer_wave2_name=True)
                fn_updated += 1
            else:
                fmap[rva] = rec
                fn_added += 1

        for fld in data.get("fields", []):
            sname = fld.get("struct_name") or fld.get("struct")
            off_int = parse_hex_int(fld.get("offset"))
            fname = fld.get("name") or fld.get("field_name")
            if not sname or off_int is None or off_int < 0 or not fname:
                continue
            # Normalize dsf_Engine -> Engine so canonical Engine table stays unified
            if sname == "dsf_Engine":
                sname = "Engine"
            anchor_rva = norm_rva(fld.get("rva") or fld.get("anchor_rva"), fld.get("anchor_va") or fld.get("va"))
            ctype = fld.get("type") or fld.get("c_type") or "uint32_t"
            sz = parse_hex_int(fld.get("size")) or 4
            notes = fld.get("notes") or fld.get("summary") or fld.get("proof") or f"Wave 2 {tag} decompile"
            st = fld.get("status", "confirmed-static")
            if st not in STATUS_RANK:
                st = "confirmed-static"
            ev = norm_ev(fld.get("evidence"), f"wave2-{tag}: {notes[:160]}")
            if st == "confirmed-runtime" and not ev["runtime"]:
                st = "confirmed-static"
            rec = {
                "build": "pc-1.04",
                "rva": anchor_rva,
                "va": f"0x{IMAGE_BASE + int(anchor_rva, 16):08X}" if anchor_rva else None,
                "kind": "field",
                "struct_name": sname,
                "offset": f"0x{off_int:X}",
                "size": sz,
                "name": fname,
                "type": ctype,
                "notes": notes,
                "evidence": ev,
                "provenance": f"ghidra-decompile:wave2-{tag}",
                "status": st,
            }
            key = (sname, off_int)
            if key in flmap:
                flmap[key] = merge_rec(flmap[key], rec, prefer_wave2_name=True)
                fld_updated += 1
            else:
                flmap[key] = rec
                fld_added += 1

    # Explicit structural correction from Wave 2a P1:
    # Remove old tentative locked_list_sentinel (+0x400) and unlocked_list_sentinel (+0x4D4) from dsf_PlayerZapController
    # since Wave 2a P1 proved they live inside embedded sub-object dsf_ZapVehicleListMgr!
    for bad_off in (0x400, 0x4D4):
        flmap.pop(("dsf_PlayerZapController", bad_off), None)

    all_funcs = sorted(fmap.values(), key=lambda r: (int(r["rva"], 16), r["name"]))
    all_fields = sorted(flmap.values(), key=lambda r: (r["struct_name"], int(r["offset"], 16), r["name"]))
    write_jsonl(fn_path, all_funcs)
    write_jsonl(fld_path, all_fields)

    print(f"Wave 2 integrated: funcs +{fn_added} new / {fn_updated} updated (total {len(all_funcs)}); fields +{fld_added} new / {fld_updated} updated (total {len(all_fields)})")

    # Append Wave 2 addenda into canonical research/p0..p4 docs (idempotent)
    doc_map = {
        "p0": "research/p0-entity-and-object-model.md",
        "p1": "research/p1-shift-zap-deep-dive.md",
        "p2": "research/p2-main-loop-and-simulation.md",
        "p3": "research/p3-native-ai-and-mission.md",
        "p4": "research/p4-persistence-replay-resources.md",
    }
    marker = "\n---\n\n<!-- WAVE2_ADDENDUM -->\n"
    for tag, rel_doc in doc_map.items():
        add_path = REPO / "work" / "wave2" / f"{tag}_addendum.md"
        doc_path = REPO / rel_doc
        if add_path.exists() and doc_path.exists():
            base = doc_path.read_text(encoding="utf-8").split(marker)[0].rstrip()
            add = add_path.read_text(encoding="utf-8").strip()
            doc_path.write_text(base + marker + add + "\n", encoding="utf-8")
            print(f"Updated {rel_doc} with Wave 2 {tag} addendum")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
