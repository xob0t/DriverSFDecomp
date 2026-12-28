#!/usr/bin/env python3
"""
Reusable Campaign C Band Integrator for dsf-re.
Merges one or more verified band *_findings.json files into canonical
symbols/{functions,globals,fields}.jsonl with strict VA/RVA verification,
status precedence, dsf_X struct normalization, and Engine.h regeneration.

Usage:
  python tools/integrate_band.py <band_tag> <json1> [json2 ...]
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
IMAGE_BASE = 0x00400000
STATUS_RANK = {
    "confirmed-runtime": 4,
    "confirmed-static": 3,
    "hypothesis": 2,
    "imported-unverified": 1,
}

STRUCT_CANON_MAP = {
    "dsf_Engine": "Engine",
    "DynamicVehicleActor": "dsf_DynamicVehicleActor",
    "GameVehicle": "dsf_GameVehicle",
    "InputMgr": "dsf_InputMgr",
    "PhysicsVehicle": "dsf_PhysicsVehicle",
    "PlayerVehicleMgr": "dsf_PlayerVehicleMgr",
    "VehicleSpec": "dsf_VehicleSpec",
    "TowingLink": "dsf_TowingLink",
    "LightsComponent": "dsf_LightsComponent",
    "VehicleManager": "dsf_VehicleManager",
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
    rv = parse_hex_int(rva_val) if (rva_val is not None and str(rva_val).strip()) else None
    vv = parse_hex_int(va_val) if (va_val is not None and str(va_val).strip()) else None
    if rv is not None:
        if vv is not None and vv >= IMAGE_BASE and (vv - IMAGE_BASE) != rv:
            # Trust va - IMAGE_BASE if rva looks accidentally shifted
            rv = vv - IMAGE_BASE
        return f"0x{rv:06X}" if rv > 0 else None
    if vv is not None:
        if vv >= IMAGE_BASE:
            vv -= IMAGE_BASE
        return f"0x{vv:06X}" if vv > 0 else None
    return None


def norm_ev(ev, fallback: str) -> dict:
    if isinstance(ev, dict):
        s = [str(x) for x in ev.get("static", [])]
        r = [str(x) for x in ev.get("runtime", [])]
        if not s and fallback:
            s.append(fallback)
        return {"static": s, "runtime": r}
    if isinstance(ev, list):
        return {"static": [str(x) for x in ev] or ([fallback] if fallback else []), "runtime": []}
    if isinstance(ev, str) and ev.strip():
        return {"static": [ev.strip()], "runtime": []}
    return {"static": [fallback] if fallback else [], "runtime": []}


def merge_rec(existing: dict, incoming: dict, prefer_band_over_generic: bool = True) -> dict:
    r_ex = STATUS_RANK.get(existing.get("status", ""), 0)
    r_in = STATUS_RANK.get(incoming.get("status", ""), 0)
    ex_name = existing.get("name", "")
    ex_prov = existing.get("provenance", "")
    should_take_in = (
        r_in > r_ex
        or (
            r_in == r_ex
            and prefer_band_over_generic
            and (
                ex_name.startswith(("FUN_", "sub_", "engine_slot_", "LuaWrap_", "_pad_", "unknown_"))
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
    if len(sys.argv) < 3:
        print("Usage: integrate_band.py <band_tag> <json1> [json2 ...]")
        return 2
    band_tag = sys.argv[1]
    json_paths = [Path(p) for p in sys.argv[2:]]

    fn_path = REPO / "symbols" / "functions.jsonl"
    gl_path = REPO / "symbols" / "globals.jsonl"
    fld_path = REPO / "symbols" / "fields.jsonl"

    fmap = {r["rva"]: r for r in load_jsonl(fn_path)}
    gmap = {r["rva"]: r for r in load_jsonl(gl_path)}
    flmap: dict[tuple[str, int], dict] = {}
    for r in load_jsonl(fld_path):
        s = STRUCT_CANON_MAP.get(r["struct_name"], r["struct_name"])
        if s in ("Camera", "TimeMgr"):
            s = "dsf_" + s
        r = dict(r)
        r["struct_name"] = s
        k = (s, int(r["offset"], 16))
        flmap[k] = merge_rec(flmap[k], r, prefer_band_over_generic=False) if k in flmap else r

    fn_add = fn_upd = gl_add = gl_upd = fld_add = fld_upd = 0

    for jp in json_paths:
        data = json.loads(jp.read_text(encoding="utf-8"))
        sub_tag = data.get("band", band_tag)

        for fn in data.get("functions", []):
            rva = norm_rva(fn.get("rva"), fn.get("va"))
            if not rva or int(rva, 16) < 0x1000:
                continue
            va_int = IMAGE_BASE + int(rva, 16)
            name = fn.get("canonical_name") or fn.get("name")
            if not name:
                continue
            sig = fn.get("signature") or f"void {name}(void)"
            notes = fn.get("notes") or fn.get("summary") or f"Campaign C {sub_tag}"
            st = fn.get("status", "confirmed-static")
            if st not in STATUS_RANK:
                st = "confirmed-static"
            ev = norm_ev(fn.get("evidence"), f"campaign-c-{sub_tag}: {notes[:160]}")
            if st == "confirmed-runtime" and not ev["runtime"]:
                st = "confirmed-static"
            rec = {
                "build": "pc-1.04",
                "rva": rva,
                "va": f"0x{va_int:08X}",
                "kind": "function",
                "name": name,
                "signature": sig,
                "subsystem": fn.get("subsystem", band_tag),
                "notes": notes,
                "evidence": ev,
                "provenance": f"ghidra-decompile:campaign-c-{sub_tag}",
                "status": st,
            }
            if rva in fmap:
                fmap[rva] = merge_rec(fmap[rva], rec)
                fn_upd += 1
            else:
                fmap[rva] = rec
                fn_add += 1

        for gl in data.get("globals", []):
            rva = norm_rva(gl.get("rva"), gl.get("va"))
            if not rva:
                continue
            va_int = IMAGE_BASE + int(rva, 16)
            name = gl.get("name")
            if not name:
                continue
            notes = gl.get("notes") or gl.get("summary") or f"Campaign C {sub_tag}"
            st = gl.get("status", "confirmed-static")
            if st not in STATUS_RANK:
                st = "confirmed-static"
            ev = norm_ev(gl.get("evidence"), f"campaign-c-{sub_tag}: {notes[:160]}")
            if st == "confirmed-runtime" and not ev["runtime"]:
                st = "confirmed-static"
            rec = {
                "build": "pc-1.04",
                "rva": rva,
                "va": f"0x{va_int:08X}",
                "kind": "global",
                "name": name,
                "type": gl.get("type", "void *"),
                "subsystem": gl.get("subsystem", band_tag),
                "notes": notes,
                "evidence": ev,
                "provenance": f"ghidra-decompile:campaign-c-{sub_tag}",
                "status": st,
            }
            if rva in gmap:
                gmap[rva] = merge_rec(gmap[rva], rec)
                gl_upd += 1
            else:
                gmap[rva] = rec
                gl_add += 1

        for fld in data.get("fields", []):
            raw_s = fld.get("struct_name") or fld.get("struct")
            if not raw_s:
                continue
            sname = STRUCT_CANON_MAP.get(raw_s, raw_s)
            if not sname.startswith("dsf_") and sname not in ("Engine", "MmDk_Menu", "MmDk_ScriptCallCtx", "MmDk_AssetCache") and "::" not in sname:
                sname = "dsf_" + sname
            off_int = parse_hex_int(fld.get("offset"))
            fname = fld.get("name") or fld.get("field_name")
            if off_int is None or off_int < 0 or not fname:
                continue
            anchor_rva = norm_rva(fld.get("rva") or fld.get("anchor_rva"), fld.get("anchor_va") or fld.get("va"))
            ctype = fld.get("type") or fld.get("c_type") or "uint32_t"
            sz = parse_hex_int(fld.get("size")) or 4
            notes = fld.get("notes") or fld.get("summary") or fld.get("quote") or f"Campaign C {sub_tag}"
            st = fld.get("status", "confirmed-static")
            if st not in STATUS_RANK:
                st = "confirmed-static"
            ev = norm_ev(fld.get("evidence"), f"campaign-c-{sub_tag}: {notes[:160]}")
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
                "provenance": f"ghidra-decompile:campaign-c-{sub_tag}",
                "status": st,
            }
            key = (sname, off_int)
            if key in flmap:
                flmap[key] = merge_rec(flmap[key], rec)
                fld_upd += 1
            else:
                flmap[key] = rec
                fld_add += 1

    # Unify any remaining X vs dsf_X splits across all structs (except Engine)
    present_structs = {s for (s, _) in flmap}
    for s in list(present_structs):
        if s.startswith("dsf_") and s[4:] in present_structs and s[4:] != "Engine":
            plain = s[4:]
            for (st_n, off_i) in [k for k in list(flmap.keys()) if k[0] == plain]:
                old_rec = flmap.pop((st_n, off_i))
                old_rec["struct_name"] = s
                nk = (s, off_i)
                flmap[nk] = merge_rec(flmap[nk], old_rec, prefer_band_over_generic=False) if nk in flmap else old_rec

    # Ensure Engine slot names remain strictly unique
    seen_eng: dict[str, int] = {}
    for off in sorted(o for (s, o) in flmap if s == "Engine"):
        rec = flmap[("Engine", off)]
        nm = rec["name"]
        if nm in seen_eng:
            rec["name"] = f"{nm}_0x{off:03X}"
        seen_eng[rec["name"]] = off

    all_funcs = sorted(fmap.values(), key=lambda r: (int(r["rva"], 16), r["name"]))
    all_globals = sorted(gmap.values(), key=lambda r: (int(r["rva"], 16), r["name"]))
    all_fields = sorted(flmap.values(), key=lambda r: (r["struct_name"], int(r["offset"], 16), r["name"]))

    write_jsonl(fn_path, all_funcs)
    write_jsonl(gl_path, all_globals)
    write_jsonl(fld_path, all_fields)

    sys.path.insert(0, str(REPO / "tools"))
    import integrate_wave3  # type: ignore
    integrate_wave3.regenerate_engine_h(all_fields)

    print(
        f"[{band_tag}] integrated: "
        f"funcs +{fn_add}/{fn_upd} (total {len(all_funcs)}); "
        f"globals +{gl_add}/{gl_upd} (total {len(all_globals)}); "
        f"fields +{fld_add}/{fld_upd} (total {len(all_fields)})"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
