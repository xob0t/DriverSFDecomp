#!/usr/bin/env python3
"""
Wave 3 Integrator for dsf-re (P5 Physics, P6 Input/FFB, P7 UI/MmDk, P8 Audio/Cutscenes, P9 Network).
Merges verified functions, globals, and struct fields from work/wave3/p{5..9}_findings.json
into canonical symbols/{functions,globals,fields}.jsonl, regenerates Engine.h,
and promotes the 5 Wave 3 reports into research/.
"""
from __future__ import annotations

import json
import re
import shutil
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
IMAGE_BASE = 0x00400000
STATUS_RANK = {
    "confirmed-runtime": 4,
    "confirmed-static": 3,
    "hypothesis": 2,
    "imported-unverified": 1,
}

# Explicit Wave 1 auto-derived misnomers corrected by Wave 3 full decompilation
FORCE_WAVE3_RENAME_RVAS = {
    "0x4DB490",  # 0x008DB490: DynamicVehicleActor_GetWheelSurfaceTypes (was GameVehicleResource_isOffRoad)
    "0x22C950",  # 0x0062C950: CollisionCallbackNode_GetLuaFunctionPointer (was collision_system_UnRegisterCollisionCallback)
    "0x3A3320",  # 0x007A3320: SNOMgr_FindById (was SNO_canBeDeleted)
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


def merge_rec(existing: dict, incoming: dict, force_in: bool = False) -> dict:
    r_ex = STATUS_RANK.get(existing.get("status", ""), 0)
    r_in = STATUS_RANK.get(incoming.get("status", ""), 0)
    ex_name = existing.get("name", "")
    ex_prov = existing.get("provenance", "")
    should_take_in = (
        force_in
        or r_in > r_ex
        or (
            r_in == r_ex
            and (
                ex_name.startswith(("FUN_", "sub_", "engine_slot_", "LuaWrap_"))
                or ex_prov.startswith(("wave1:lua-unwrap", "ghidra-export"))
            )
        )
    )
    winner, loser = (incoming, existing) if should_take_in else (existing, incoming)
    out = dict(winner)
    # Never downgrade confirmed-runtime to confirmed-static even when forcing rename
    if force_in and STATUS_RANK.get(existing.get("status", ""), 0) > STATUS_RANK.get(out.get("status", ""), 0):
        out["status"] = existing["status"]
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


def sanitize_c_ident(name: str) -> str:
    s = re.sub(r"[^A-Za-z0-9_]", "_", name)
    if not s or s[0].isdigit():
        s = "f_" + s
    return s


def regenerate_engine_h(fields: list[dict]) -> None:
    eng_fields = [
        f for f in fields
        if f.get("struct_name") == "Engine"
        and f.get("status") in ("confirmed-static", "confirmed-runtime")
    ]
    eng_fields.sort(key=lambda r: int(r["offset"], 16))
    lines = [
        "#ifndef DSF_RE_ENGINE_H",
        "#define DSF_RE_ENGINE_H",
        "",
        "/*",
        " * Driver: San Francisco (PC 1.04) Engine service directory layout.",
        " * Singleton pointer global: 0x00FE7228 (RVA 0xBE7228) -> Engine instance at 0x00FE7234.",
        " * Getter function: Engine_GetSingleton @ 0x0040A690 (RVA 0x00A690).",
        " * Slot accessor:   Engine_GetSlot @ 0x004D1910 (returns Engine[slot_id]).",
        " * Auto-regenerated from canonical symbols/fields.jsonl (Wave 3).",
        " */",
        "",
        "#include \"dsf_types.h\"",
        "",
        "#define DSF_VA_G_ENGINE             0x00FE7228u",
        "#define DSF_VA_ENGINE_INSTANCE      0x00FE7234u",
        "#define DSF_VA_ENGINE_GET_SINGLETON 0x0040A690u",
        "#define DSF_VA_ENGINE_GET_SLOT      0x004D1910u",
        "#define DSF_VA_CLASS_FACTORY_CREATE 0x0086A4C0u",
        "#define DSF_ENGINE_SIZE             0x7ECu",
        "",
        "typedef struct dsf_Engine {",
    ]
    cur = 0
    used_names: set[str] = set()
    for f in eng_fields:
        off = int(f["offset"], 16)
        if off < cur or off >= 0x7EC or (off % 4 != 0):
            continue
        if off > cur:
            lines.append(f"    uint8_t _pad_{cur:03x}[0x{off - cur:X}];")
        cname = sanitize_c_ident(f["name"])
        if cname in used_names:
            cname = f"{cname}_{off:03x}"
        used_names.add(cname)
        st = f.get("status", "")
        ctype = f.get("type", "void *")
        lines.append(f"    ptr32_t {cname}; /* +0x{off:03X} [{st}] {ctype} */")
        cur = off + 4
    if cur < 0x7EC:
        lines.append(f"    uint8_t _pad_{cur:03x}[0x{0x7EC - cur:X}];")
    lines.extend([
        "} dsf_Engine;",
        "",
        "DSF_STATIC_ASSERT(sizeof(dsf_Engine) == DSF_ENGINE_SIZE, \"dsf_Engine size must be 0x7EC\");",
        "DSF_STATIC_ASSERT(offsetof(dsf_Engine, vehicleSpecManager) == 0x778, \"positive control Engine+0x778\");",
        "",
        "#endif /* DSF_RE_ENGINE_H */",
        "",
    ])
    (REPO / "types" / "include" / "Engine.h").write_text("\n".join(lines), encoding="utf-8")


def main() -> int:
    fn_path = REPO / "symbols" / "functions.jsonl"
    gl_path = REPO / "symbols" / "globals.jsonl"
    fld_path = REPO / "symbols" / "fields.jsonl"

    fmap = {r["rva"]: r for r in load_jsonl(fn_path)}
    gmap = {r["rva"]: r for r in load_jsonl(gl_path)}
    flmap = {(r["struct_name"], int(r["offset"], 16)): r for r in load_jsonl(fld_path)}

    subsys_map = {
        "p5": "physics",
        "p6": "input",
        "p7": "ui_mmdk",
        "p8": "audio_cutscene",
        "p9": "network",
    }

    fn_added = fn_updated = 0
    gl_added = gl_updated = 0
    fld_added = fld_updated = 0

    for tag in ("p5", "p6", "p7", "p8", "p9"):
        jp = REPO / "work" / "wave3" / f"{tag}_findings.json"
        if not jp.exists():
            print(f"WARN: missing {jp}")
            continue
        data = json.loads(jp.read_text(encoding="utf-8"))
        subsys = subsys_map[tag]

        # 1. Functions
        for fn in data.get("functions", []):
            rva = norm_rva(fn.get("rva"), fn.get("va"))
            if not rva:
                continue
            va_int = IMAGE_BASE + int(rva, 16)
            name = fn.get("canonical_name") or fn.get("name")
            if not name:
                continue
            sig = fn.get("signature") or f"void {name}(void)"
            notes = fn.get("summary") or fn.get("notes") or f"Wave 3 {tag} decompile"
            st = fn.get("status", "confirmed-static")
            if st not in STATUS_RANK:
                st = "confirmed-static"
            ev = norm_ev(fn.get("evidence"), f"wave3-{tag}: {notes[:160]}")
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
                "provenance": f"ghidra-decompile:wave3-{tag}",
                "status": st,
            }
            if fn.get("aliases"):
                rec["aliases"] = list(fn["aliases"])
            if rva in fmap:
                fmap[rva] = merge_rec(fmap[rva], rec, force_in=(rva in FORCE_WAVE3_RENAME_RVAS))
                fn_updated += 1
            else:
                fmap[rva] = rec
                fn_added += 1

        # 2. Globals
        for gl in data.get("globals", []):
            rva = norm_rva(gl.get("rva"), gl.get("va"))
            if not rva:
                continue
            va_int = IMAGE_BASE + int(rva, 16)
            name = gl.get("name")
            if not name:
                continue
            notes = gl.get("notes") or f"Wave 3 {tag} decompile"
            st = gl.get("status", "confirmed-static")
            if st not in STATUS_RANK:
                st = "confirmed-static"
            ev = norm_ev(gl.get("evidence"), f"wave3-{tag}: {notes[:160]}")
            if st == "confirmed-runtime" and not ev["runtime"]:
                st = "confirmed-static"
            rec = {
                "build": "pc-1.04",
                "rva": rva,
                "va": f"0x{va_int:08X}",
                "kind": "global",
                "name": name,
                "type": gl.get("type", "void *"),
                "subsystem": gl.get("subsystem", subsys),
                "notes": notes,
                "evidence": ev,
                "provenance": f"ghidra-decompile:wave3-{tag}",
                "status": st,
            }
            if rva in gmap:
                gmap[rva] = merge_rec(gmap[rva], rec)
                gl_updated += 1
            else:
                gmap[rva] = rec
                gl_added += 1

        # 3. Fields
        for fld in data.get("fields", []):
            sname = fld.get("struct_name") or fld.get("struct")
            off_int = parse_hex_int(fld.get("offset"))
            fname = fld.get("name") or fld.get("field_name")
            if not sname or off_int is None or off_int < 0 or not fname:
                continue
            if sname == "dsf_Engine":
                sname = "Engine"
            anchor_rva = norm_rva(fld.get("rva") or fld.get("anchor_rva"), fld.get("anchor_va") or fld.get("va"))
            ctype = fld.get("type") or fld.get("c_type") or "uint32_t"
            sz = parse_hex_int(fld.get("size")) or 4
            notes = fld.get("notes") or fld.get("quote") or f"Wave 3 {tag} decompile"
            st = fld.get("status", "confirmed-static")
            if st not in STATUS_RANK:
                st = "confirmed-static"
            ev = norm_ev(fld.get("evidence"), f"wave3-{tag}: {notes[:160]}")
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
                "provenance": f"ghidra-decompile:wave3-{tag}",
                "status": st,
            }
            key = (sname, off_int)
            # For Engine+0x278 (corrected from ambient/siren to vehicleSirenAudioService) and Engine+0x060 (binkPlayer),
            # let Wave 3 upgrade generic slot names
            force_fld = (sname == "Engine" and off_int in (0x050, 0x054, 0x060, 0x268, 0x278, 0x754))
            if key in flmap:
                flmap[key] = merge_rec(flmap[key], rec, force_in=force_fld)
                fld_updated += 1
            else:
                flmap[key] = rec
                fld_added += 1

    # Add key Wave 3 verified globals from P8 & P9 reports
    extra_globals = [
        ("0x103D0FC", "g_AudioManager", "dsf_AudioManager *", "audio_cutscene",
         "Global AudioManager singleton pointer written by AudioManager_InitWwise (0x0084A3B0) and mirrored at Engine+0x050.", "wave3-p8"),
        ("0xB035A4", "g_NetworkEventListenerListHead", "dsf_NetworkEventListenerNode", "network",
         "Circular intrusive list sentinel broadcast by NetworkEventListeners_Broadcast (0x004A3690).", "wave3-p9"),
        ("0x12E16C4", "g_HermesMatchMakingClient2", "void *", "network",
         "Global secondary Hermes MatchMakingClient pointer set in Hermes::RDVInterface::initClients (0x009BD2C0).", "wave3-p9"),
        ("0xB04C68", "g_ForceFeedbackIniKeyNames", "const char *[26]", "input",
         "26 ForceFeedback.ini key name strings loaded by ProfileManager_LoadForceFeedbackIni (0x00505660).", "wave3-p6"),
    ]
    for rva, name, ctype, subsys, notes, tag in extra_globals:
        va_int = IMAGE_BASE + int(rva, 16)
        rec = {
            "build": "pc-1.04",
            "rva": rva,
            "va": f"0x{va_int:08X}",
            "kind": "global",
            "name": name,
            "type": ctype,
            "subsystem": subsys,
            "notes": notes,
            "evidence": {"static": [f"{tag}: {notes}"], "runtime": []},
            "provenance": f"ghidra-decompile:{tag}",
            "status": "confirmed-static",
        }
        if rva in gmap:
            gmap[rva] = merge_rec(gmap[rva], rec)
            gl_updated += 1
        else:
            gmap[rva] = rec
            gl_added += 1

    all_funcs = sorted(fmap.values(), key=lambda r: (int(r["rva"], 16), r["name"]))
    all_globals = sorted(gmap.values(), key=lambda r: (int(r["rva"], 16), r["name"]))
    all_fields = sorted(flmap.values(), key=lambda r: (r["struct_name"], int(r["offset"], 16), r["name"]))

    write_jsonl(fn_path, all_funcs)
    write_jsonl(gl_path, all_globals)
    write_jsonl(fld_path, all_fields)
    regenerate_engine_h(all_fields)

    print(
        f"Wave 3 integrated: "
        f"funcs +{fn_added} new / {fn_updated} updated (total {len(all_funcs)}); "
        f"globals +{gl_added} new / {gl_updated} updated (total {len(all_globals)}); "
        f"fields +{fld_added} new / {fld_updated} updated (total {len(all_fields)})"
    )

    # Promote all 5 Wave 3 reports into canonical research/
    report_map = {
        "p5": "research/p5-vehicle-physics-and-collision.md",
        "p6": "research/p6-input-and-force-feedback.md",
        "p7": "research/p7-frontend-ui-mmdk-and-hud.md",
        "p8": "research/p8-audio-wwise-and-cutscenes.md",
        "p9": "research/p9-gamenetwork-quazal-netz.md",
    }
    for tag, rel_dst in report_map.items():
        src = REPO / "work" / "wave3" / f"{tag}_report.md"
        dst = REPO / rel_dst
        if src.exists():
            shutil.copyfile(src, dst)
            print(f"Promoted {src.name} -> {rel_dst}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
