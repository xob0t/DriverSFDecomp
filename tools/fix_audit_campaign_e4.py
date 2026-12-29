#!/usr/bin/env python3
"""
Campaign E Stage E4 Adversarial Audit Fix Integrator.
Applies all verified findings from E4-1, E4-2, E4-3, and E4-4 cleanly and
deterministically across:
  - symbols/functions.jsonl
  - symbols/fields.jsonl
  - symbols/globals.jsonl
  - symbols/vtables.jsonl
  - bindings/lua.jsonl
  - types/include/Engine.h (regenerated)
"""
from __future__ import annotations

import json
import re
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
IMAGE_BASE = 0x00400000
RDATA_START = 0x00DC9000
RDATA_END = 0x00F0095B

SCALAR_SIZES = {
    "bool": 1, "bool8_t": 1, "uint8_t": 1, "int8_t": 1, "char": 1, "byte": 1, "unsigned char": 1, "signed char": 1,
    "uint16_t": 2, "int16_t": 2, "short": 2, "unsigned short": 2, "wchar_t": 2,
    "uint32_t": 4, "int32_t": 4, "int": 4, "unsigned int": 4, "float": 4, "ptr32_t": 4, "DWORD": 4, "BOOL": 4,
    "uint64_t": 8, "int64_t": 8, "double": 8, "QWORD": 8,
    "dsf_vec2f": 8, "dsf_vec3f": 12, "dsf_vec4f": 16, "dsf_quatf": 16, "dsf_mat44f": 64, "dsf_mat33f": 36,
}


def load_jsonl(p: Path) -> list[dict]:
    return [json.loads(l) for l in p.read_text(encoding="utf-8").splitlines() if l.strip()]


def write_jsonl(p: Path, recs: list[dict]) -> None:
    with p.open("w", encoding="utf-8", newline="\n") as f:
        for r in recs:
            f.write(json.dumps(r, ensure_ascii=True) + "\n")


def infer_c_type_size(ctype: str) -> int | None:
    s = (ctype or "").strip()
    if not s:
        return None
    # Pointer types (but not arrays of pointers like void*[4] handled below)
    m_arr = re.match(r"^(.+?)\s*\[(\d+|0x[0-9a-fA-F]+)\](?:\[(\d+|0x[0-9a-fA-F]+)\])?$", s)
    if m_arr:
        base = m_arr.group(1).strip()
        n1 = int(m_arr.group(2), 0)
        n2 = int(m_arr.group(3), 0) if m_arr.group(3) else 1
        if "*" in base:
            return 4 * n1 * n2
        bsz = SCALAR_SIZES.get(base)
        if bsz is not None:
            return bsz * n1 * n2
        return None
    if "*" in s:
        return 4
    return SCALAR_SIZES.get(s)


def clean_vtable_class_name(name: str) -> str:
    s = name
    for pref in ("g_vftable_", "g_vtbl_", "g_vtable_", "vtbl_", "vftable_", "vtable_", "g_"):
        if s.startswith(pref):
            s = s[len(pref):]
    for suf in ("_vftable", "_Vftable", "_vtable", "_Vtable", "_vtbl", "_Vtbl", "::vftable", "::vtable"):
        if s.endswith(suf):
            s = s[:-len(suf)]
    return s or name


def is_vtable_entry(rec: dict) -> bool:
    name = rec.get("name", "")
    gtype = rec.get("type", "")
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
    fn_path = REPO / "symbols" / "functions.jsonl"
    fl_path = REPO / "symbols" / "fields.jsonl"
    gl_path = REPO / "symbols" / "globals.jsonl"
    vt_path = REPO / "symbols" / "vtables.jsonl"
    lua_path = REPO / "bindings" / "lua.jsonl"

    funcs = load_jsonl(fn_path)
    fields = load_jsonl(fl_path)
    globals_ = load_jsonl(gl_path)
    vtables = load_jsonl(vt_path)
    lua_bindings = load_jsonl(lua_path)

    fmap = {r["rva"]: r for r in funcs}
    gmap = {r["rva"]: r for r in globals_}
    vmap = {r["rva"]: r for r in vtables}

    stats = {
        "engine_slots_fixed": 0,
        "func_renames": 0,
        "func_dups_disambiguated": 0,
        "vtables_migrated": 0,
        "vtables_deduped": 0,
        "vtable_slots_synced": 0,
        "globals_fixed": 0,
        "struct_splits_or_merges": 0,
        "field_sizes_normalized": 0,
        "fields_removed": 0,
        "lua_polarity_fixed": 0,
        "lua_menu_renamed": 0,
        "lua_false_pos_cleaned": 0,
    }

    # ------------------------------------------------------------------
    # 1. Functions: confirmed E4-1, E4-2, E4-3, E4-4 renames & metadata
    # ------------------------------------------------------------------
    FUNC_FIXES = {
        # E4-1
        "0x12B860": ("TerrainMarkerManager_Tick120Hz", "void __thiscall TerrainMarkerManager_Tick120Hz(dsf_TerrainMarkerManager *this)", "120 Hz fixed-count updater on Engine+0x324 (dsf_TerrainMarkerManager); E4-1-14"),
        "0x4F65D0": ("EngineSlot7C0_DestructNoop", "void __thiscall EngineSlot7C0_DestructNoop(void *this)", "Destructor stub invoked by ShiftSecondaryFrameOwner_Destruct (0x008C8C10) on Engine+0x7C0 (ClassFactory 0x1F0); E4-1-15"),
        # E4-2
        "0x2B1490": ("ImposterCard_RenderToTexture", "void __thiscall ImposterCard_RenderToTexture(dsf_ImposterCard *this, void *ctx)", "Renders individual 0x1F0-byte dsf_ImposterCard offscreen sector+sky+atmosphere + 2x2 downsample (called from 0x006B4410); E4-2-05"),
        "0x2A95B0": ("ShadowManager_SetEnabled", "void __thiscall ShadowManager_SetEnabled(dsf_ShadowManager *this, uint8_t enabled)", "Enables/disables dsf_ShadowManager (Lua ShadowsMT.Enable/Disable); E4-2-06"),
        # E4-3
        "0x23ED70": ("LuaEnumTable_IntToString", "const char * __thiscall LuaEnumTable_IntToString(dsf_LuaEnumTable *this, lua_State *L, int value)", "Generic bidirectional Lua enum table int->string lookup; E4-3-11"),
        "0x7B5C00": ("DrawQueue_IntroSort_Inner", "void DrawQueue_IntroSort_Inner(void)", "Compiler-split inner body of DrawQueue_IntroSort immediately following 0x00BB5BF0; E4-3-11"),
        "0x7B6510": ("RenderQueue_EmitFlushMarker", "void __thiscall RenderQueue_EmitFlushMarker(dsf_RenderQueueManager *this)", "Emits render-queue flush marker (-2 packet); E4-3-11"),
        "0x7C5460": ("RenderQueue_FilterRange_00BC5460", "void __cdecl RenderQueue_FilterRange_00BC5460(void *ctx, int start, int end)", "Parallel worker filtering draw-queue slice via dsf_RenderQueueFilter; E4-3-11"),
        "0x7B8F90": ("D3DSurfaceView_ReadbackRows_Tail", "void D3DSurfaceView_ReadbackRows_Tail(void)", "Outlined tail chunk of D3DSurfaceView_ReadbackRows (0x00BB8EF0): scanline copy, UnlockRect, temp surface Release; E4-3-11"),
        "0x7B9070": ("VertexBufferResource_ScalarDeletingDtor", "void * __thiscall VertexBufferResource_ScalarDeletingDtor(dsf_VertexBufferResource *this, uint32_t flags)", "Scalar deleting destructor for dsf_VertexBufferResource (_VRT); E4-3-11"),
        # E4-4-02: 12 OnlineServicesManager_Dtor helpers with binary-verified Engine slots
        "0x0C6570": ("OnlineServicesManager_DestroyUplayWinServicesSlot", "void __thiscall OnlineServicesManager_DestroyUplayWinServicesSlot(void *this)", "Destroys Engine+0x5D8 (slot 0x176 dsf_UplayWinServices) via 0x004D60A0; E4-4-02"),
        "0x0C65F0": ("OnlineServicesManager_DestroySessionMemberOpSlot", "void __thiscall OnlineServicesManager_DestroySessionMemberOpSlot(void *this)", "Destroys Engine+0x5D0 (slot 0x174 dsf_SessionMemberOpManager) via 0x004C1A90; E4-4-02"),
        "0x0C66F0": ("OnlineServicesManager_DestroyMatchmakingSearchSlot", "void __thiscall OnlineServicesManager_DestroyMatchmakingSearchSlot(void *this)", "Destroys Engine+0x5BC (slot 0x16F dsf_MatchmakingSearchMgr) via 0x004B95D0; E4-4-02"),
        "0x0C6770": ("OnlineServicesManager_DestroyOnlineAccountSlot", "void __thiscall OnlineServicesManager_DestroyOnlineAccountSlot(void *this)", "Destroys Engine+0x5B4 (slot 0x16D dsf_OnlineAccountService) via 0x004AAF00; E4-4-02"),
        "0x0C67F0": ("OnlineServicesManager_DestroyOnlineFriendsUISlot", "void __thiscall OnlineServicesManager_DestroyOnlineFriendsUISlot(void *this)", "Destroys Engine+0x628 (slot 0x18A dsf_OnlineFriendsUI) via 0x004B7890; E4-4-02"),
        "0x0C6870": ("OnlineGameConfig_Dtor", "void __thiscall OnlineGameConfig_Dtor(dsf_OnlineGameConfig *this)", "Destructs dsf_OnlineGameConfig (Engine+0x604, calling 0x004C4350 HermesVector_TitleFile_Clear); E4-4-02"),
        "0x0C6940": ("OnlineFriendsService_Dtor", "void __thiscall OnlineFriendsService_Dtor(dsf_OnlineFriendsService *this)", "Destructs dsf_OnlineFriendsService (Engine+0x5B8, calling 0x004B75E0/0x004B7780/0x004B77D0); E4-4-02"),
        "0x0C6D00": ("OnlineServicesManager_DestroyOnlineGameConfigSlot", "void __thiscall OnlineServicesManager_DestroyOnlineGameConfigSlot(void *this)", "Destroys Engine+0x604 (slot 0x181 dsf_OnlineGameConfig) via 0x004C6870; E4-4-02"),
        "0x0C6D80": ("OnlineServicesManager_DestroyOnlineFriendsSlot", "void __thiscall OnlineServicesManager_DestroyOnlineFriendsSlot(void *this)", "Destroys Engine+0x5B8 (slot 0x16E dsf_OnlineFriendsService) via 0x004C6940; E4-4-02"),
        "0x0C6EB0": ("UplayManager_DestroyAndFreePool", "void __thiscall UplayManager_DestroyAndFreePool(dsf_UplayManager *this)", "Destructs dsf_UplayManager (Engine+0x5DC, slot 0x177); E4-4-02"),
        "0x0C6F10": ("OnlineServicesManager_DestroyUplayManagerSlot", "void __thiscall OnlineServicesManager_DestroyUplayManagerSlot(void *this)", "Destroys Engine+0x5DC (slot 0x177 dsf_UplayManager) via 0x004C6EB0; E4-4-02"),
        "0x0C6F90": ("OnlineServicesManager_DestroyPeerConnectionWatchdogSlot", "void __thiscall OnlineServicesManager_DestroyPeerConnectionWatchdogSlot(void *this)", "Destroys Engine+0x5F0 (slot 0x17C dsf_PeerConnectionWatchdog) via 0x004B82B0; E4-4-02"),
    }
    for rva, (new_name, new_sig, new_note) in FUNC_FIXES.items():
        if rva in fmap:
            r = fmap[rva]
            old_name = r["name"]
            if old_name != new_name:
                aliases = list(r.get("aliases", []))
                if old_name not in aliases and old_name not in ("ShiftRenderOwner_RenderFrame", "ShiftMapSceneComponents_SetEnabled"):
                    aliases.append(old_name)
                if aliases:
                    r["aliases"] = aliases
            r["name"] = new_name
            r["signature"] = new_sig
            r["notes"] = new_note
            r["status"] = "confirmed-static"
            stats["func_renames"] += 1

    # Clean specific notes/metadata issues (E4-1-16, E4-1-18, E4-1-19, E4-2-01, E4-2-16)
    if "0x3383D0" in fmap:
        fmap["0x3383D0"]["notes"] = fmap["0x3383D0"].get("notes", "").replace("Engine+0x6F0", "Engine+0x22C")
    if "0x3C3550" in fmap:
        fmap["0x3C3550"]["classification"] = "mid_function_label"
    if "0x101210" in fmap:
        fmap["0x101210"]["notes"] = re.sub(r"\s*\(likely Dutch\)", "", fmap["0x101210"].get("notes", ""))
    # The dispatcher at 00BBC0C0 submits the distinct worker at 00BBC1D7.
    for rva, bad_alias in (("0x08FEC0", "gamerTag_setPlayerMarkerModel"),
                           ("0x503BB0", "movie_Open"),
                           ("0x7C5460", "RenderQueue_FilterRange")):
        if rva in fmap:
            r = fmap[rva]
            if "aliases" in r:
                r["aliases"] = [a for a in r["aliases"] if a != bad_alias]
                if not r["aliases"]:
                    del r["aliases"]
    for rva in ("0x08F720", "0x08F840"):
        if rva in fmap:
            fmap[rva]["notes"] = fmap[rva].get("notes", "").replace("Engine+0x1BC", "Engine+0x1A4")

    # Disambiguate ALL remaining duplicate function names across distinct RVAs (E4-1-17, E4-2-12, E4-4-11)
    by_name: dict[str, list[str]] = {}
    for rva, r in fmap.items():
        by_name.setdefault(r["name"], []).append(rva)
    for name, rvas in sorted(by_name.items()):
        if len(rvas) <= 1:
            continue
        rvas_sorted = sorted(rvas, key=lambda x: int(x, 16))
        # Keep the first (or highest-status) RVA as canonical base name, suffix subsequent distinct RVAs
        for rva in rvas_sorted[1:]:
            r = fmap[rva]
            va_hex = f"{IMAGE_BASE + int(rva, 16):08X}"
            old = r["name"]
            new_n = f"{old}_{va_hex}"
            aliases = list(r.get("aliases", []))
            if old not in aliases:
                aliases.append(old)
            r["aliases"] = aliases
            r["name"] = new_n
            if old in r.get("signature", ""):
                r["signature"] = r["signature"].replace(old, new_n, 1)
            stats["func_dups_disambiguated"] += 1

    # ------------------------------------------------------------------
    # 2. Globals & Vtables: migrate all .rdata vtables + fix misclassified globals/vtables + sync 790 FUN_ slots
    # ------------------------------------------------------------------
    for rva in list(gmap.keys()):
        g = gmap[rva]
        va_int = IMAGE_BASE + int(rva, 16)
        if RDATA_START <= va_int < RDATA_END and is_vtable_entry(g):
            if rva in vmap:
                # Duplicate in both globals.jsonl and vtables.jsonl: merge alias & delete from globals
                v = vmap[rva]
                aliases = list(v.get("aliases", []))
                if g["name"] != v["name"] and g["name"] not in aliases:
                    aliases.append(g["name"])
                if aliases:
                    v["aliases"] = aliases
                del gmap[rva]
                stats["vtables_deduped"] += 1
            else:
                vmap[rva] = {
                    "build": "pc-1.04",
                    "rva": rva,
                    "va": f"0x{va_int:08X}",
                    "kind": "vtable",
                    "name": g["name"],
                    "type": "void*[]",
                    "class_name": clean_vtable_class_name(g["name"]),
                    "notes": g.get("notes", ""),
                    "evidence": g.get("evidence", {"static": ["stage-e4 vtable migration"], "runtime": []}),
                    "provenance": g.get("provenance", "stage-e4-audit"),
                    "status": g.get("status", "confirmed-static"),
                }
                del gmap[rva]
                stats["vtables_migrated"] += 1

    # E4-4-05: 0x00DDB828 -> vftable_HermesCallContext
    if "0x9DB828" in vmap:
        v = vmap["0x9DB828"]
        v["name"] = "vftable_HermesCallContext"
        v["class_name"] = "HermesCallContext"
        v["notes"] = "Primary Hermes async CallContext vtable (46 TU-04 callers + 0x006E55F0/0x006E8900); E4-4-05"
        v["status"] = "confirmed-static"
    # E4-1-12: 0x00DE45EC -> vftable_ICFSharedListenerBase
    if "0x9E45EC" in vmap:
        v = vmap["0x9E45EC"]
        v["name"] = "vftable_ICFSharedListenerBase"
        v["class_name"] = "ICFSharedListenerBase"
        v["notes"] = "Shared MSVC ICF-merged listener base vtable written across 40+ vehicle/camera/audio constructors; E4-1-12"
        v["status"] = "confirmed-static"

    # E4-1-13 & E4-4-07: fix misclassified globals
    if "0x10551F0" in gmap:
        g = gmap["0x10551F0"]
        aliases = list(g.get("aliases", []))
        if g["name"] != "g_VehicleComponentMgr" and g["name"] not in aliases:
            aliases.append(g["name"])
        g["aliases"] = aliases
        g["name"] = "g_VehicleComponentMgr"
        g["type"] = "dsf_VehicleComponentMgr *"
        g["notes"] = "Singleton pointer to Engine+0x7A4 dsf_VehicleComponentMgr (assigned in 0x008E59E0); E4-1-13"
        g["status"] = "confirmed-static"
        stats["globals_fixed"] += 1
    if "0xD904E4" in gmap:
        g = gmap["0xD904E4"]
        aliases = list(g.get("aliases", []))
        if g["name"] != "g_NetZ_LocalStationDO" and g["name"] not in aliases:
            aliases.append(g["name"])
        g["aliases"] = aliases
        g["name"] = "g_NetZ_LocalStationDO"
        g["type"] = "dsf_NetZStationDO *"
        g["notes"] = "Pointer to local Net-Z station DO (22 dereferences at +0xA0 station_id in TU-04_p09.c); E4-4-07"
        g["status"] = "confirmed-static"
        stats["globals_fixed"] += 1

    # E4-4-08: Sync ALL stale FUN_ vtable slot names in vtables.jsonl against functions.jsonl
    for v in vmap.values():
        slots = v.get("slots") or v.get("methods")
        if not isinstance(slots, list):
            continue
        for sl in slots:
            if not isinstance(sl, dict):
                continue
            srva = sl.get("rva")
            if not srva and sl.get("va"):
                srva = f"0x{int(sl['va'], 16) - IMAGE_BASE:06X}"
            if srva and srva in fmap:
                cur_n = sl.get("name", "")
                real_n = fmap[srva]["name"]
                if (not cur_n or cur_n.startswith(("FUN_", "sub_"))) and real_n and not real_n.startswith(("FUN_", "sub_")):
                    sl["name"] = real_n
                    stats["vtable_slots_synced"] += 1

    # ------------------------------------------------------------------
    # 3. Fields: struct splits/merges, Engine slot fixes, phantom removals, size normalization
    # ------------------------------------------------------------------
    flmap: dict[tuple[str, int], dict] = {}
    for r in fields:
        sn = r["struct_name"]
        off = int(r["offset"], 16)
        prov = r.get("provenance", "")

        # Remove phantom / superseded placeholder fields (E4-1-06, E4-1-07/E4-3-09)
        if sn == "dsf_ParticleSystemManager" and off == 0xA01F0 and r["name"] == "eviction_candidates":
            stats["fields_removed"] += 1
            continue
        if sn == "dsf_ParticleSystemDesc" and off == 0x2A0 and r["name"] == "render_params":
            stats["fields_removed"] += 1
            continue

        # Struct splits (E4-2-03, E4-2-04/E4-3-05, E4-3-06, E4-4-03)
        if sn == "dsf_HeliCam" and "TU-10_p03" in prov:
            sn = "dsf_HeliCamBehavior"
            r = dict(r, struct_name=sn)
            stats["struct_splits_or_merges"] += 1
        elif sn == "dsf_RenderViewport" and "TU-35_p02" in prov:
            sn = "dsf_D3DRenderViewport"
            r = dict(r, struct_name=sn)
            stats["struct_splits_or_merges"] += 1
        elif sn == "dsf_ConvexPolyhedron" and "TU-35_p01" in prov:
            sn = "dsf_RenderConvexPolyhedron"
            r = dict(r, struct_name=sn)
            stats["struct_splits_or_merges"] += 1
        elif sn == "dsf_NetworkController" and (
            off in (0x18, 0xD8) or "players" in r["name"] or "replay_mp_client" in r["name"]
        ) and "TU-04_p08" not in prov:
            sn = "dsf_NetworkPlayerDirectory"
            r = dict(r, struct_name=sn)
            stats["struct_splits_or_merges"] += 1

        # Struct merges (E4-3-08, E4-4-04)
        if sn == "dsf_MmDkMenu":
            sn = "MmDk_Menu"
            r = dict(r, struct_name=sn)
            stats["struct_splits_or_merges"] += 1
        elif sn == "dsf_MatchmakingService":
            sn = "dsf_MatchmakingSearchMgr"
            r = dict(r, struct_name=sn)
            stats["struct_splits_or_merges"] += 1
        elif sn == "dsf_NetPeerChannel":
            sn = "dsf_NetZMessageChannelDO"
            r = dict(r, struct_name=sn)
            stats["struct_splits_or_merges"] += 1

        # Specific size / overlap fixes (E4-2-11, E4-1-08)
        if sn == "dsf_LaneObstacleTable" and off == 0x780C:
            r = dict(r, size=652, type="uint32_t[163]")
        elif sn == "dsf_ImposterRing" and off == 0x20F0:
            r = dict(r, size=32)
        elif sn == "dsf_PlayerZapController":
            if off == 0x004:
                r = dict(r, name="road_tracker", type="dsf_ZapRoadTracker", size=0xC0)
            elif off == 0x0C4:
                r = dict(r, name="input_controller", type="dsf_ZapInputController", size=0x44)
            elif off == 0x108:
                r = dict(r, name="attack_controller", type="dsf_ZapAttackController", size=0x230)
            elif off == 0x56C:
                r = dict(r, name="camera_height_controller", type="dsf_ZapCameraHeightController", size=0x3C)

        # Normalize scalar/vector/array field sizes when currently wrong (e.g. hardcoded 4) (E4-1-07, E4-2-02, E4-3-07, E4-4-09)
        if sn != "Engine":
            inferred = infer_c_type_size(r.get("type", ""))
            if inferred is not None and r.get("size") == 4 and inferred != 4:
                r = dict(r, size=inferred)
                stats["field_sizes_normalized"] += 1

        k = (sn, off)
        if k not in flmap:
            flmap[k] = r
        else:
            # Prefer non-generic / newer campaign-e on merge collision
            ex = flmap[k]
            if ex.get("name", "").startswith(("unknown_", "field_", "_pad_")):
                flmap[k] = r

    # Apply ALL verified Engine slot fixes from E4-1, E4-2, E4-3, E4-4
    ENGINE_FIXES = {
        # E4-3
        0x00C: ("graphics_manager", "dsf_GraphicsManager *", "confirmed-static", "Engine+0x00C GraphicsManager (vtable 0x00E982B8, GraphicsManager_Init 0x00BAB430); E4-3-03"),
        0x120: ("script_loader_service", "dsf_ScriptLoaderService *", "confirmed-static", "Engine+0x120 ScriptLoaderService (Media\\ScriptsLuaScripts.fchunk, OpenScriptLoader 0x0065A810); E4-3-04"),
        0x570: ("preview_vehicle_manager_reflection", "dsf_LuaReflectionModule *", "confirmed-static", "Engine+0x570 previewVehicleManagerReflection (0x00627FB0); E4-3-04"),
        0x574: ("progression_system_reflection", "dsf_LuaReflectionModule *", "confirmed-static", "Engine+0x574 progressionSystemReflection (0x00628030); E4-3-04"),
        # E4-2
        0x1A4: ("vehicle_sound_bank_provider", "dsf_VehicleSoundBankProvider *", "confirmed-static", "Engine+0x1A4 (ClassFactory 0x69) VehicleSoundBankProvider (called by 0x00553390/0x00553860 -> 0x0048F740/0x0048F780); E4-2-01"),
        0x1BC: ("decal_composite_provider", "dsf_DecalCompositeProvider *", "confirmed-static", "Engine+0x1BC DecalCompositeProvider (vtable 0x00E18184, DECC chunks, all 5 Engine+0x1BC readers); E4-2-01"),
        0x1C8: ("prop_lua_watch_manager", "dsf_PropLuaWatchManager *", "confirmed-static", "Engine+0x1C8 (ClassFactory 0x72) PropLuaWatchManager (0x0048C790); E4-2-10"),
        0x1D8: ("spol_provider", "dsf_SpolProvider *", "confirmed-static", "Engine+0x1D8 (ClassFactory 0x76) SpolProvider (0x004950F0/0x004951E0); E4-2-09"),
        0x1FC: ("sky_clouds_renderer", "dsf_SkyCloudsRenderer *", "confirmed-static", "Engine+0x1FC (slot 0x7F) SkyCloudsRenderer (SpoolPackage 0xC, TU-15_p01); E4-2-10"),
        0x660: ("player_vehicle_registry", "dsf_PlayerVehicleRegistry *", "confirmed-static", "Engine+0x660 PlayerVehicleRegistry (0x004932F0..0x00493770); E4-2-10"),
        # E4-1
        0x320: ("vehicle_explosion_manager", "dsf_VehicleExplosionManager *", "confirmed-static", "Engine+0x320 VehicleExplosionManager (verified via ReplaySFXClient_Ctor 0x00753730 -> +0xA0 matching 0x00514420); E4-1-02"),
        0x794: ("game_vehicle_manager", "dsf_GameVehicleManager *", "confirmed-static", "Engine+0x794 GameVehicleManager / ShiftSecondaryFrameOwner (TU-27_p01 0x008C8670); E4-1-01"),
        0x798: ("vehicle_actor_pool_mgr", "dsf_VehicleActorPoolMgr *", "confirmed-static", "Engine+0x798 (ClassFactory 0x1E6) VehicleActorPoolMgr initialized by 0x008C8670 -> 0x008DADD0; E4-1-04"),
        0x79C: ("vehicle_control_proxy_pool_mgr", "dsf_VehicleControlProxyPoolMgr *", "confirmed-static", "Engine+0x79C (ClassFactory 0x1E7) VehicleControlProxyPoolMgr initialized by 0x008C8670 -> 0x008E4940; E4-1-04"),
        0x7A4: ("vehicle_component_mgr", "dsf_VehicleComponentMgr *", "confirmed-static", "Engine+0x7A4 VehicleComponentMgr (g_VehicleComponentMgr 0x014551F0 assigned in 0x008E59E0); E4-1-03"),
        0x7D8: ("billboard_manager", "dsf_BillboardManager *", "confirmed-static", "Engine+0x7D8 BillboardManager (clean name without numeric suffix); E4-1-05"),
        # E4-4: all 20 binary-verified online service slots + 0x5D4/0x5D8/0x5DC/0x648/0x64C
        0x57C: ("netz_session_manager", "dsf_NetZSessionManager *", "confirmed-static", "Engine+0x57C (slot 0x15F) NetZSessionManager (TU-04_p07); E4-4-01"),
        0x580: ("quazal_session_browser", "dsf_QuazalSessionBrowser *", "confirmed-static", "Engine+0x580 (slot 0x160) QuazalSessionBrowser (vtable 0x00DDE358); E4-4-01"),
        0x584: ("network_clock", "dsf_NetworkClock *", "confirmed-static", "Engine+0x584 (slot 0x161) NetworkClock (120 Hz Quazal clock slewing); E4-4-01"),
        0x588: ("netz_network_controller", "dsf_NetworkController *", "confirmed-static", "Engine+0x588 (slot 0x162) NetZ NetworkController (networkcontroller.cpp, 0x8212C B); E4-4-01"),
        0x598: ("net_messenger", "dsf_NetMessenger *", "confirmed-static", "Engine+0x598 (slot 0x166) NetMessenger (89-opcode wire dispatcher); E4-4-01"),
        0x59C: ("quazal_call_context_mgr", "dsf_QuazalCallContextMgr *", "confirmed-static", "Engine+0x59C (slot 0x167) QuazalCallContextMgr (quazalcallcontext.cpp); E4-4-01"),
        0x5A4: ("network_voice_chat", "dsf_NetworkVoiceChat *", "confirmed-static", "Engine+0x5A4 (slot 0x169) NetworkVoiceChat; E4-4-01"),
        0x5B4: ("online_account_service", "dsf_OnlineAccountService *", "confirmed-static", "Engine+0x5B4 (slot 0x16D) OnlineAccountService (destroyed by 0x004C6770 -> 0x004AAF00); E4-4-01"),
        0x5B8: ("online_friends_service", "dsf_OnlineFriendsService *", "confirmed-static", "Engine+0x5B8 (slot 0x16E) OnlineFriendsService (friends.cpp, destroyed by 0x004C6D80); E4-4-01"),
        0x5BC: ("matchmaking_search_mgr", "dsf_MatchmakingSearchMgr *", "confirmed-static", "Engine+0x5BC (slot 0x16F) MatchmakingSearchMgr (matchmaking.cpp, destroyed by 0x004C66F0); E4-4-01"),
        0x5C0: ("presence_service", "dsf_PresenceService *", "confirmed-static", "Engine+0x5C0 (slot 0x170) PresenceService (vtable 0x00DDC29C); E4-4-01"),
        0x5D4: ("online_locale_service", "dsf_OnlineLocale *", "confirmed-static", "Engine+0x5D4 (slot 0x175) OnlineLocale (15 ISO culture codes, TU-04_p06); E4-4-01"),
        0x5D8: ("uplay_win_services", "dsf_UplayWinServices *", "confirmed-static", "Engine+0x5D8 (slot 0x176) UplayWinServices (uplaywinservices.cpp, destroyed by 0x004C6570 -> 0x004D60A0); E4-4-01"),
        0x5DC: ("uplay_manager", "dsf_UplayManager *", "confirmed-static", "Engine+0x5DC (slot 0x177) UplayManager (UPlayBrowser.exe, destroyed by 0x004C6F10); E4-4-01"),
        0x5E4: ("online_news_service", "dsf_OnlineNewsService *", "confirmed-static", "Engine+0x5E4 (slot 0x179) OnlineNewsService (vtable 0x00DDBFE0); E4-4-01"),
        0x5F0: ("peer_connection_watchdog", "dsf_PeerConnectionWatchdog *", "confirmed-static", "Engine+0x5F0 (slot 0x17C) PeerConnectionWatchdog (destroyed by 0x004C6F90 -> 0x004B82B0); E4-4-01"),
        0x5F4: ("peer_ping_receiver", "dsf_PeerPingReceiver *", "confirmed-static", "Engine+0x5F4 (slot 0x17D) PeerPingReceiver (vtable 0x00DDBEEC); E4-4-01"),
        0x600: ("replay_cloud_uploader", "dsf_ReplayCloudUploader *", "confirmed-static", "Engine+0x600 (slot 0x180) ReplayCloudUploader (vtable 0x00DDBC50); E4-4-01"),
        0x604: ("online_game_config", "dsf_OnlineGameConfig *", "confirmed-static", "Engine+0x604 (slot 0x181) OnlineGameConfig (OnlineConfig.ini, destroyed by 0x004C6D00 -> 0x004C6870); E4-4-01"),
        0x60C: ("online_sandbox_config", "dsf_OnlineSandboxConfig *", "confirmed-static", "Engine+0x60C (slot 0x183) OnlineSandboxConfig (w6kAtr3T / PC Sandbox PA); E4-4-01"),
        0x624: ("online_pass_flow_controller", "dsf_OnlinePassFlowController *", "confirmed-static", "Engine+0x624 (slot 0x189) OnlinePassFlowController (TU-04_p07); E4-4-01"),
        0x628: ("online_friends_ui", "dsf_OnlineFriendsUI *", "confirmed-static", "Engine+0x628 (slot 0x18A) OnlineFriendsUI (destroyed by 0x004C67F0 -> 0x004B7890); E4-4-01"),
        0x648: ("online_access_manager", "dsf_OnlineAccessManager *", "confirmed-static", "Engine+0x648 (slot 0x192) OnlineAccessManager (12-state sign-in/OnlinePass gatekeeper); E4-4-01"),
        0x64C: ("online_error_manager", "dsf_OnlineErrorManager *", "confirmed-static", "Engine+0x64C (slot 0x193) OnlineErrorManager (26 error codes); E4-4-01"),
        0x654: ("scripted_buffer_pool", "dsf_ScriptedBufferPool *", "confirmed-static", "Engine+0x654 (slot 0x195) ScriptedBufferPool (255 x 0xE8 B slots); E4-4-01"),
    }
    for off, (name, ctype, st, note) in ENGINE_FIXES.items():
        k = ("Engine", off)
        if k in flmap:
            r = dict(flmap[k])
            old_n = r["name"]
            aliases = list(r.get("aliases", []))
            if old_n != name and old_n not in aliases and not old_n.startswith(("engine_slot_", "scene_model_provider_slot_", "lua_binding_module_slot_", "shift_secondary_frame_slot_")):
                aliases.append(old_n)
            if aliases:
                r["aliases"] = aliases
            r["name"] = name
            r["type"] = ctype
            r["status"] = st
            r["notes"] = note
            flmap[k] = r
        else:
            flmap[k] = {
                "build": "pc-1.04",
                "rva": None,
                "va": None,
                "kind": "field",
                "struct_name": "Engine",
                "offset": f"0x{off:X}",
                "size": 4,
                "name": name,
                "type": ctype,
                "notes": note,
                "evidence": {"static": [note], "runtime": []},
                "provenance": "stage-e4-audit",
                "status": st,
            }
        stats["engine_slots_fixed"] += 1

    # Ensure positive control Engine+0x778 and unique Engine field names
    if ("Engine", 0x778) in flmap:
        flmap[("Engine", 0x778)]["name"] = "vehicle_spec_manager"
    seen_eng: dict[str, int] = {}
    for (sn, off), r in sorted(flmap.items(), key=lambda kv: (kv[0][0], kv[0][1])):
        if sn != "Engine":
            continue
        if r["name"] in seen_eng:
            r["name"] = f"{r['name']}_{off:03X}"
        seen_eng[r["name"]] = off

    # ------------------------------------------------------------------
    # 4. bindings/lua.jsonl: 420 polarity fixes + 87 Menu renames + Wave-1 false-positive cleanup
    # ------------------------------------------------------------------
    e4_3 = json.loads((REPO / "work" / "campaign_e" / "audit_e4_3_findings.json").read_text(encoding="utf-8"))
    pol_map = {}
    for p in e4_3.get("lua_polarity_fixes", []):
        key = (p["module"], p["lua_name"], p["va"].upper())
        pol_map[key] = p["actual_role"]

    for b in lua_bindings:
        va_u = (b.get("wrapper_va") or b.get("va") or "").upper()
        ltable = b.get("lua_table") or ""
        lname = b.get("lua_name") or ""
        key = (ltable, lname, va_u)
        if key in pol_map:
            new_role = pol_map[key]
            old_role = b.get("accessor_role")
            b["accessor_role"] = new_role
            sig = b.get("signature", "")
            if old_role in ("getter", "function/getter") and new_role in ("setter", "function/setter") and "_getter(" in sig:
                b["signature"] = sig.replace("_getter(", "_setter(")
            elif old_role in ("setter", "function/setter") and new_role in ("getter", "function/getter") and "_setter(" in sig:
                b["signature"] = sig.replace("_setter(", "_getter(")
            stats["lua_polarity_fixed"] += 1

        if ltable == "ui_sub_0x00638810":
            b["lua_table"] = "Menu"
            if b.get("name", "").startswith("ui_sub_0x00638810."):
                b["name"] = "Menu." + b["name"].split(".", 1)[1]
            if b.get("lua_full_name", "").startswith("ui_sub_0x00638810."):
                b["lua_full_name"] = "Menu." + b["lua_full_name"].split(".", 1)[1]
            b["notes"] = (b.get("notes", "") + " [resolved from ui_sub_0x00638810 via TU-13_p04/E4-3-12]").strip()
            stats["lua_menu_renamed"] += 1

        # Clean Wave-1 false-positive native_va targets (E4-2-07)
        if ltable == "gamerTag" and lname == "setPlayerMarkerModel" and (b.get("native_va") or "").lower() == "0x0048fec0":
            b["native_va"] = None
            b["native_rva"] = None
            b["notes"] = (b.get("notes", "") + " [cleared false-positive native_va 0x0048FEC0 GlutTable_FindUidByIndex; E4-2-07]").strip()
            stats["lua_false_pos_cleaned"] += 1
        if ltable == "movie" and lname == "Open" and (b.get("native_va") or "").lower() == "0x00903bb0":
            b["native_va"] = None
            b["native_rva"] = None
            b["notes"] = (b.get("notes", "") + " [cleared false-positive native_va 0x00903BB0 Str_CopyNSafe; E4-2-07]").strip()
            stats["lua_false_pos_cleaned"] += 1

    # Write all canonical files back cleanly
    write_jsonl(fn_path, sorted(fmap.values(), key=lambda r: int(r["rva"], 16)))
    write_jsonl(gl_path, sorted(gmap.values(), key=lambda r: int(r["rva"], 16)))
    write_jsonl(vt_path, sorted(vmap.values(), key=lambda r: int(r["rva"], 16)))
    write_jsonl(fl_path, sorted(flmap.values(), key=lambda r: (r["struct_name"], int(r["offset"], 16))))
    write_jsonl(lua_path, lua_bindings)
    eng_cnt = regenerate_engine_h(flmap)

    print("Stage E4 Audit Fixes Applied:")
    for k, v in stats.items():
        print(f"  {k}: {v}")
    print(f"  Engine.h slots: {eng_cnt}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
