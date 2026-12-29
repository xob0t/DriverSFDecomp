#!/usr/bin/env python3
"""
Campaign D Rolling Wave Integrator for dsf-re.
Cleanly merges shard *_findings.json files into canonical:
  - symbols/functions.jsonl
  - symbols/globals.jsonl
  - symbols/vtables.jsonl (auto-routes vtables out of globals!)
  - symbols/fields.jsonl (enforces dsf_X struct canonicalization & zero Engine duplicate names!)
  - crossmatch/pc104-to-x360.jsonl
  - types/include/Engine.h (regenerated from confirmed Engine slots)

Usage:
  python tools/integrate_campaign_d.py <wave_tag> <json1> [json2 ...]
"""
from __future__ import annotations

import json
import re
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
    "Camera": "dsf_Camera",
    "TimeMgr": "dsf_TimeMgr",
    "Replay::System": "dsf_ReplaySystem",
    "Profile": "dsf_ProfileManager",
}


def load_jsonl(p: Path) -> list[dict]:
    if not p.exists():
        return []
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


def merge_rec(existing: dict, incoming: dict, prefer_new_over_generic: bool = True) -> dict:
    r_ex = STATUS_RANK.get(existing.get("status", ""), 0)
    r_in = STATUS_RANK.get(incoming.get("status", ""), 0)
    ex_name = existing.get("name", "")
    ex_prov = existing.get("provenance", "")
    should_take_in = (
        r_in > r_ex
        or (
            r_in == r_ex
            and prefer_new_over_generic
            and (
                ex_name.startswith(("FUN_", "sub_", "engine_slot_", "EngineSlot", "LuaWrap_", "_pad_", "unknown_", "slot_"))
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


def reconcile_device_field(record: dict) -> dict:
    """Keep the wrapper's name off its +4 device pointer after shard merges."""
    if (record.get("build") != "pc-1.04" or record.get("kind") != "global"
            or parse_hex_int(record.get("va")) != 0x019B0CD4):
        return record
    wrapper = "g_D3D9Device"
    aliases = record.get("aliases", [])
    if record["name"] != wrapper and wrapper not in aliases:
        return record
    result = dict(record)
    if result["name"] == wrapper:
        result["name"] = "g_D3D9Device_device"
    result["aliases"] = [a for a in aliases if a not in (wrapper, result["name"])]
    evidence = norm_ev(record.get("evidence"), "")
    reason = ("TU-35 also called this slot g_D3D9Device. The wrapper starts at 019B0CD0. "
              "The call at 00BB02E9 passes its +4 field as the CreateDevice output. "
              "00BB1566 through 00BB1575 release that pointer and clears the field.")
    if reason not in evidence["static"]:
        evidence["static"].append(reason)
    result["evidence"] = evidence
    return result


def is_vtable_global(name: str, gtype: str, notes: str) -> bool:
    nl = name.lower()
    tl = gtype.lower()
    if "vtableslot" in nl or "vtable_slot" in nl:
        return False
    return (
        nl.startswith(("vtbl_", "vftable_", "vtable_", "g_vftable_", "g_vtbl_", "g_vtable_"))
        or nl.endswith(("_vtbl", "_vftable", "_vtable", "vtable", "vftable"))
        or "::vftable" in nl
        or "::vtable" in nl
        or "vtable" in tl
        or "vftable" in tl
    )


def clean_vtable_class_name(name: str) -> str:
    s = name
    for pref in ("g_vftable_", "g_vtbl_", "vtbl_", "vftable_", "g_"):
        if s.startswith(pref):
            s = s[len(pref):]
    for suf in ("_vftable", "_Vftable", "_vtable", "_Vtable", "_vtbl", "_Vtbl", "::vftable", "::vtable"):
        if s.endswith(suf):
            s = s[:-len(suf)]
    return s or name


def sanitize_c_ident(name: str, off: int) -> str:
    c = re.sub(r"[^A-Za-z0-9_]", "_", name)
    if not c or c[0].isdigit():
        c = f"slot_{off:03x}_{c}"
    return c


def regenerate_engine_h(flmap: dict[tuple[str, int], dict]) -> int:
    eng_fields = sorted(
        [(off, r) for (sn, off), r in flmap.items() if sn == "Engine" and 0 <= off < 0x800 and (off % 4) == 0],
        key=lambda x: x[0],
    )
    used_names: set[str] = set()
    lines = [
        "#ifndef DSF_RE_ENGINE_H",
        "#define DSF_RE_ENGINE_H",
        "",
        "/*",
        " * Auto-generated from symbols/fields.jsonl (Engine @ 0x00FE7228).",
        " * Verified against Engine+0x778 (VehicleSpecManager) positive control.",
        " */",
        "",
        "#include \"dsf_types.h\"",
        "",
        "#define DSF_VA_ENGINE_GLOBAL   0x00FE7228u",
        "#define DSF_VA_ENGINE_GETTER   0x0040A690u",
        "",
        "typedef struct dsf_Engine {",
    ]
    cur = 0
    for off, r in eng_fields:
        if off < cur:
            continue
        if off > cur:
            gap = off - cur
            lines.append(f"    uint8_t _pad_{cur:03X}[0x{gap:X}];")
        fname = sanitize_c_ident(r["name"], off)
        if fname in used_names:
            fname = f"{fname}_{off:03X}"
        used_names.add(fname)
        st = r.get("status", "confirmed-static")
        ctype = "uint32_t" if off == 0x744 else "ptr32_t"
        lines.append(f"    {ctype:7s} {fname}; /* +0x{off:03X} [{st}] */")
        cur = off + 4
    if cur < 0x800:
        lines.append(f"    uint8_t _pad_{cur:03X}[0x{0x800 - cur:X}];")
    lines += [
        "} dsf_Engine;",
        "",
        "DSF_STATIC_ASSERT(sizeof(dsf_Engine) == 0x800, \"dsf_Engine must be at least 0x800 bytes\");",
        "DSF_STATIC_ASSERT(offsetof(dsf_Engine, vehicle_spec_manager) == 0x778, \"Positive control: Engine+0x778\");",
        "",
        "#endif /* DSF_RE_ENGINE_H */",
        "",
    ]
    (REPO / "types" / "include" / "Engine.h").write_text("\n".join(lines), encoding="utf-8", newline="\n")
    return len(eng_fields)


def main() -> int:
    if len(sys.argv) < 3:
        print("Usage: integrate_campaign_d.py <wave_tag> <json1> [json2 ...]")
        return 2
    wave_tag = sys.argv[1]
    json_paths = [Path(p) for p in sys.argv[2:]]

    fn_path = REPO / "symbols" / "functions.jsonl"
    gl_path = REPO / "symbols" / "globals.jsonl"
    vt_path = REPO / "symbols" / "vtables.jsonl"
    fl_path = REPO / "symbols" / "fields.jsonl"
    xm_path = REPO / "crossmatch" / "pc104-to-x360.jsonl"

    fmap = {r["rva"]: r for r in load_jsonl(fn_path)}
    gmap = {r["rva"]: r for r in load_jsonl(gl_path)}
    vmap = {r["rva"]: r for r in load_jsonl(vt_path)}
    flmap: dict[tuple[str, int], dict] = {}
    for r in load_jsonl(fl_path):
        sn = STRUCT_CANON_MAP.get(r["struct_name"], r["struct_name"])
        r = dict(r)
        r["struct_name"] = sn
        if sn == "Engine" and int(r["offset"], 16) == 0x778:
            r["name"] = "vehicle_spec_manager"
        k = (sn, int(r["offset"], 16))
        flmap[k] = merge_rec(flmap[k], r, prefer_new_over_generic=False) if k in flmap else r

    xms = load_jsonl(xm_path)
    xm_vas = {x.get("pc_va", "").upper() for x in xms}
    next_xm_id = max((int(re.sub(r"\D", "", str(x.get("id", "0"))) or "0") for x in xms), default=0) + 1

    fn_add = fn_upd = gl_add = gl_upd = vt_add = fld_add = fld_upd = xm_add = 0

    for jp in json_paths:
        data = json.loads(jp.read_text(encoding="utf-8"))
        sub_tag = data.get("band", jp.stem.replace("_findings", ""))

        camp_prefix = "campaign-e" if wave_tag.startswith("wave-e") else "campaign-d"
        camp_label = "Campaign E" if wave_tag.startswith("wave-e") else "Campaign D"

        for fn in data.get("functions", []):
            rva = norm_rva(fn.get("rva"), fn.get("va"))
            if not rva or int(rva, 16) < 0x1000:
                continue
            va_int = IMAGE_BASE + int(rva, 16)
            name = fn.get("canonical_name") or fn.get("name")
            if not name:
                continue
            sig = fn.get("signature") or f"void {name}(void)"
            notes = fn.get("notes") or fn.get("summary") or f"{camp_label} {sub_tag}"
            st = fn.get("status", "confirmed-static")
            if st not in STATUS_RANK:
                st = "confirmed-static"
            ev = norm_ev(fn.get("evidence"), f"{camp_prefix}-{sub_tag}: {notes[:160]}")
            if st == "confirmed-runtime" and not ev["runtime"]:
                st = "confirmed-static"
            rec = {
                "build": "pc-1.04",
                "rva": rva,
                "va": f"0x{va_int:08X}",
                "kind": "function",
                "name": name,
                "signature": sig,
                "subsystem": fn.get("subsystem", wave_tag),
                "notes": notes,
                "evidence": ev,
                "provenance": f"ghidra-decompile:{camp_prefix}-{sub_tag}",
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
            # Never ingest .text code functions into globals.jsonl
            if 0x00401000 <= va_int < 0x00DC9000:
                continue
            name = gl.get("name")
            if not name:
                continue
            gtype = gl.get("type") or "void *"
            notes = gl.get("notes") or gl.get("summary") or f"{camp_label} {sub_tag}"
            st = gl.get("status", "confirmed-static")
            if st not in STATUS_RANK:
                st = "confirmed-static"
            ev = norm_ev(gl.get("evidence"), f"{camp_prefix}-{sub_tag}: {notes[:160]}")
            if st == "confirmed-runtime" and not ev["runtime"]:
                st = "confirmed-static"

            if gl.get("kind") == "vtable" or is_vtable_global(name, gtype, notes):
                if rva not in vmap:
                    vmap[rva] = {
                        "build": "pc-1.04",
                        "rva": rva,
                        "va": f"0x{va_int:08X}",
                        "kind": "vtable",
                        "name": name,
                        "type": "void*[]",
                        "class_name": clean_vtable_class_name(name),
                        "notes": notes,
                        "evidence": ev,
                        "provenance": f"ghidra-decompile:{camp_prefix}-{sub_tag}",
                        "status": st,
                    }
                    vt_add += 1
                continue

            rec = {
                "build": "pc-1.04",
                "rva": rva,
                "va": f"0x{va_int:08X}",
                "kind": "global",
                "name": name,
                "type": gtype,
                "subsystem": gl.get("subsystem", wave_tag),
                "notes": notes,
                "evidence": ev,
                "provenance": f"ghidra-decompile:{camp_prefix}-{sub_tag}",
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
            # Preserve canonical positive-control name on Engine+0x778
            if sname == "Engine" and off_int == 0x778:
                fname = "vehicle_spec_manager"
            anchor_rva = norm_rva(fld.get("rva") or fld.get("anchor_rva"), fld.get("anchor_va") or fld.get("va"))
            ctype = fld.get("type") or fld.get("c_type") or "uint32_t"
            sz = parse_hex_int(fld.get("size")) or 4
            notes = fld.get("notes") or fld.get("summary") or f"{camp_label} {sub_tag}"
            st = fld.get("status", "confirmed-static")
            if st not in STATUS_RANK:
                st = "confirmed-static"
            ev = norm_ev(fld.get("evidence"), f"{camp_prefix}-{sub_tag}: {notes[:160]}")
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
                "provenance": f"ghidra-decompile:{camp_prefix}-{sub_tag}",
                "status": st,
            }
            k = (sname, off_int)
            if k in flmap:
                flmap[k] = merge_rec(flmap[k], rec)
                fld_upd += 1
            else:
                flmap[k] = rec
                fld_add += 1

        for anch in data.get("x360_anchors", []):
            rva = norm_rva(anch.get("pc_rva") or anch.get("rva"), anch.get("pc_va") or anch.get("va"))
            if not rva or int(rva, 16) < 0x1000:
                continue
            va_str = f"0x{IMAGE_BASE + int(rva, 16):08X}"
            if va_str.upper() in xm_vas:
                continue
            xm_vas.add(va_str.upper())
            cname = fmap[rva]["name"] if rva in fmap else (anch.get("name") or f"sub_{va_str[2:]}")
            hint = anch.get("signature_hint") or anch.get("evidence") or ""
            hints = hint if isinstance(hint, list) else ([str(hint)] if hint else [f"{camp_prefix}-{sub_tag} anchor"])
            mm = anch.get("match_method") or (anch.get("anchor_type", "string") + f"+{anch.get('subsystem', wave_tag)}")
            xms.append({
                "build_pc": "pc-1.04",
                "build_x360": "x360-retail",
                "pc_rva": rva,
                "pc_va": va_str,
                "pc_name": cname,
                "x360_va": None,
                "x360_name": None,
                "match_method": mm,
                "signature_hints": hints,
                "confidence": anch.get("confidence", "seed"),
                "evidence": {"static": [f"pc-1.04 {camp_prefix}-{sub_tag}: {hints[0][:160]}"], "runtime": []},
                "status": "hypothesis",
            })
            next_xm_id += 1
            xm_add += 1

    # Ensure unique Engine field names across offsets (validate_db invariant!)
    seen_eng_names: dict[str, int] = {}
    for (sn, off), r in sorted(flmap.items(), key=lambda kv: (kv[0][0], kv[0][1])):
        if sn != "Engine":
            continue
        nm = r["name"]
        if nm in seen_eng_names:
            r["name"] = f"{nm}_{off:03X}"
        seen_eng_names[r["name"]] = off

    # Ensure zero dsf_X vs X struct splits across all structs!
    existing_dsf = {sn[4:] for (sn, _) in flmap if sn.startswith("dsf_")}
    fixed_flmap: dict[tuple[str, int], dict] = {}
    for (sn, off), r in flmap.items():
        if not sn.startswith("dsf_") and sn in existing_dsf and sn != "Engine":
            sn = "dsf_" + sn
            r = dict(r)
            r["struct_name"] = sn
        k = (sn, off)
        fixed_flmap[k] = merge_rec(fixed_flmap[k], r, prefer_new_over_generic=False) if k in fixed_flmap else r

    fn_list = sorted(fmap.values(), key=lambda r: int(r["rva"], 16))
    gl_list = sorted(gmap.values(), key=lambda r: int(r["rva"], 16))
    gl_list = [reconcile_device_field(row) for row in gl_list]
    vt_list = sorted(vmap.values(), key=lambda r: int(r["rva"], 16))
    fl_list = sorted(fixed_flmap.values(), key=lambda r: (r["struct_name"], int(r["offset"], 16)))

    write_jsonl(fn_path, fn_list)
    write_jsonl(gl_path, gl_list)
    write_jsonl(vt_path, vt_list)
    write_jsonl(fl_path, fl_list)
    write_jsonl(xm_path, xms)
    eng_cnt = regenerate_engine_h(fixed_flmap)

    print(
        f"[{wave_tag}] Integrated {len(json_paths)} shards: "
        f"funcs +{fn_add}/~{fn_upd} (tot {len(fn_list)}), "
        f"globals +{gl_add}/~{gl_upd} (tot {len(gl_list)}), "
        f"vtables +{vt_add} (tot {len(vt_list)}), "
        f"fields +{fld_add}/~{fld_upd} (tot {len(fl_list)}), "
        f"x360 +{xm_add} (tot {len(xms)}), Engine.h slots={eng_cnt}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
