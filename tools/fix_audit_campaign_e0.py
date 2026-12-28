#!/usr/bin/env python3
"""
Campaign E Stage E0 Adversarial Audit Fix Script.
Applies all verified repairs from fresh-context audits E0-1 through E0-4
cleanly to symbols/{functions,globals,vtables,fields}.jsonl and types/include/Engine.h.
"""
from __future__ import annotations
import json
from pathlib import Path

from integrate_campaign_d import (
    REPO,
    IMAGE_BASE,
    load_jsonl,
    write_jsonl,
    is_vtable_global,
    clean_vtable_class_name,
    regenerate_engine_h,
)


def main() -> int:
    fn_path = REPO / "symbols" / "functions.jsonl"
    gl_path = REPO / "symbols" / "globals.jsonl"
    vt_path = REPO / "symbols" / "vtables.jsonl"
    fl_path = REPO / "symbols" / "fields.jsonl"

    fns = load_jsonl(fn_path)
    gls = load_jsonl(gl_path)
    vts = load_jsonl(vt_path)
    flds = load_jsonl(fl_path)

    fmap = {r["rva"]: r for r in fns}
    gmap = {r["rva"]: r for r in gls}
    vmap = {r["rva"]: r for r in vts}

    # 1. D4-08: Move 3 executable .text functions out of globals.jsonl into functions.jsonl
    for va_hex in ("0x005A2830", "0x005A2860", "0x005A2950"):
        rva = f"0x{int(va_hex, 16) - IMAGE_BASE:06X}"
        if rva in gmap:
            g = gmap.pop(rva)
            if rva not in fmap:
                fmap[rva] = {
                    "build": "pc-1.04",
                    "rva": rva,
                    "va": va_hex,
                    "kind": "function",
                    "name": g["name"],
                    "signature": f"void {g['name']}(void)",
                    "subsystem": "TU-09:ShiftTerrainManager",
                    "notes": g.get("notes", "Moved from globals.jsonl (Audit E0 D4-08)"),
                    "evidence": g.get("evidence", {"static": ["audit-e0: D4-08"], "runtime": []}),
                    "provenance": g.get("provenance", "ghidra-decompile:audit-e0-fix"),
                    "status": "confirmed-static",
                }

    # 2. D4-18: Ensure LuaWrap_zapcontroller_zapFromIntoVehicle (0x0065F470) exists in functions.jsonl
    if "0x25F470" not in fmap:
        fmap["0x25F470"] = {
            "build": "pc-1.04",
            "rva": "0x25F470",
            "va": "0x0065F470",
            "kind": "function",
            "name": "LuaWrap_zapcontroller_zapFromIntoVehicle",
            "signature": "int __cdecl LuaWrap_zapcontroller_zapFromIntoVehicle(lua_State *L)",
            "subsystem": "TU-13:LuaZap",
            "notes": "Audit E0 D4-18: Reflected Lua wrapper for zapcontroller.zapFromIntoVehicle (parses DriverEye/Normal/Bumper/Bonnet -> 0x007C2280).",
            "evidence": {"static": ["audit-e0: D4-18 synced with bindings/lua.jsonl & crossmatch"], "runtime": []},
            "provenance": "ghidra-decompile:audit-e0-fix",
            "status": "confirmed-static",
        }

    # 3. D2-11, D3-08, D4-07: Remove confirmed mid-function splits & fix proven function misnomers
    for drop_va in ("0x0085903B", "0x00845AE7", "0x0073003C"):
        rva = f"0x{int(drop_va, 16) - IMAGE_BASE:06X}"
        fmap.pop(rva, None)

    fn_renames = {
        "0x147350": ("VehicleAudio_StopOneShot", "Audit E0 D4-06: disambiguated from OneShotSound_Stop (0x0072DC00)"),
        "0x32E000": ("OneShotSound_PlayMotionByEventId", "Audit E0 D2-11: sets WwiseMotion mask 1 << (player_idx + 2) via 0x0084C230"),
        "0x4589F0": ("SceneModelType2_BeginLoad", "Audit E0 D2-11: 4-arg BeginLoad overload on SceneModelType2"),
    }
    for rva, (new_name, note) in fn_renames.items():
        if rva in fmap:
            old = fmap[rva]["name"]
            fmap[rva]["name"] = new_name
            fmap[rva]["notes"] = note
            al = list(fmap[rva].get("aliases", []))
            if old != new_name and old not in al:
                al.append(old)
                fmap[rva]["aliases"] = al

    # 4. D1-01: Move 4 mutable .data fragment render-proxy globals out of vtables.jsonl into globals.jsonl
    for va_hex in ("0x00F08418", "0x00F08420", "0x00F08428", "0x00F08430"):
        rva = f"0x{int(va_hex, 16) - IMAGE_BASE:06X}"
        if rva in vmap:
            v = vmap.pop(rva)
            if rva not in gmap:
                gmap[rva] = {
                    "build": "pc-1.04",
                    "rva": rva,
                    "va": va_hex,
                    "kind": "global",
                    "name": v["name"],
                    "type": "dsf_FragmentRenderProxy",
                    "subsystem": "TU-09:PropFragmentManager",
                    "notes": "Audit E0 D1-01: mutable .data render-proxy struct with runtime frame counter at +0x04 (0x005914D0).",
                    "evidence": v.get("evidence", {"static": ["audit-e0: D1-01"], "runtime": []}),
                    "provenance": v.get("provenance", "ghidra-decompile:audit-e0-fix"),
                    "status": "confirmed-static",
                }

    # 5. D1-02, D4-09, D1-10, D1-11, D4-10: Move .rdata vtables out of globals.jsonl -> vtables.jsonl & fix misnamed globals
    moved_vt = 0
    for rva in list(gmap.keys()):
        g = gmap[rva]
        va_int = IMAGE_BASE + int(rva, 16)
        name = g.get("name", "")
        gtype = g.get("type", "")
        notes = g.get("notes", "")
        # D1-10 / D1-11 / D4-10 global renames
        if rva == "0xB0507C":
            g["name"] = "g_EngineRenderCallbackListHead"
            g["notes"] = "Audit E0 D1-10: engine-wide intrusive render callback sentinel across TU-07 & TU-09."
        elif rva == "0xB3FFB4":
            g["name"] = "g_SharedQuadRenderPassShader"
            g["notes"] = "Audit E0 D1-11: shared quad shader handle used by OverlayRenderLayer, MovieDraw, PIPManager, PIPMirror."
        elif rva == "0xA3755C" and name == "g_SurfaceGripTable":
            g["name"] = "g_SurfaceGripTableHeader"
            g["notes"] = "Audit E0 D4-10: 4B prefix immediately before g_SurfaceGripTable (0x00E37560)."

        # Move genuine .rdata vtables (never move mutable .data globals >= 0x00F01000)
        is_rdata = 0x00DC9000 <= va_int < 0x00F01000
        if is_rdata and (is_vtable_global(name, gtype, notes) or "vtable" in name.lower() or "vtbl" in name.lower()) and "VtableSlot" not in name:
            gmap.pop(rva)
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
                    "evidence": g.get("evidence", {"static": ["audit-e0: D1-02/D4-09"], "runtime": []}),
                    "provenance": g.get("provenance", "ghidra-decompile:audit-e0-fix"),
                    "status": g.get("status", "confirmed-static"),
                }
            moved_vt += 1

    # D2-15 & D4-19: Clean class_name affixes & sync vtable slot names with functions.jsonl
    fn_by_va = {r["va"]: r["name"] for r in fmap.values()}
    vt_slots_synced = 0
    for v in vmap.values():
        if v.get("class_name"):
            v["class_name"] = clean_vtable_class_name(v["class_name"])
        for sl in v.get("slots", []):
            if isinstance(sl, dict) and sl.get("va") in fn_by_va:
                canon = fn_by_va[sl["va"]]
                if sl.get("name") != canon:
                    sl["name"] = canon
                    vt_slots_synced += 1

    # 6. FIELDS REPAIRS (D1-03..06, D1-12..16, D2-02..08, D3-01..07, D4-11..17)
    flmap: dict[tuple[str, int], dict] = {}
    for r in flds:
        sn = r["struct_name"]
        off = int(r["offset"], 16)

        # D1-03 / D4-14: Remove Engine+0x3D0 fields accidentally merged onto dsf_CivilianTrafficManager
        if sn == "dsf_CivilianTrafficManager" and off in (0x7BC, 0x7C4):
            continue
        # D1-04 / D4-13: Remove stale overlapping zone_emitters (+0x20) on dsf_WorldAudioZoneService
        if sn == "dsf_WorldAudioZoneService" and off == 0x20:
            continue
        # D1-06: Remove overlapping standalone +0x9A8 on dsf_TrafficSpooler
        if sn == "dsf_TrafficSpooler" and off == 0x9A8:
            continue
        # D3-02 / D4-11: Move Engine+0x78C ShiftPrimaryFrameOuter fields off dsf_VehicleManager (Engine+0x56C)
        if sn == "dsf_VehicleManager" and "campaign-d-tu26" in r.get("provenance", ""):
            sn = "dsf_ShiftPrimaryFrameOuter"
            r = dict(r)
            r["struct_name"] = sn
            if off == 0x410:
                r["size"] = 0x21CE4  # exact dsf_ShiftFrameBatch size (D3-02)
        # D3-03 / D4-12: Move Engine+0x6B8 telemetry dispatcher fields off dsf_GameplayTracking (Engine+0x6B4)
        if sn == "dsf_GameplayTracking" and "campaign-d-tu22_part2" in r.get("provenance", "") and off < 0x3D0:
            sn = "dsf_GameplayTelemetryDispatcher"
            r = dict(r)
            r["struct_name"] = sn
        # D3-04: Fix dsf_VehicleSpec +0x04 -> +0x08 (776B submesh/colour table)
        if sn == "dsf_VehicleSpec" and off == 0x04:
            off = 0x08
            r = dict(r)
            r["offset"] = "0x8"
            r["notes"] = "Audit E0 D3-04: 0x308-byte colour/submesh table starting at +0x008 (aligning +0x020 paint_color_table & +0x30C total_colour_count)."

        # In-place fixes
        if sn == "dsf_PropFragmentManager" and off == 0x1D30:
            r["size"] = 9624  # 0x2598 (D1-05)
        elif sn == "dsf_PropFragmentManager" and off == 0x42C8:
            r["size"] = 1944  # 0x798 (D1-05)
        elif sn == "dsf_TrafficSpooler" and off == 0xDAC:
            r["name"] = "player_swap_state"
            r["notes"] = "Audit E0 D1-06: player vehicle swap FSM state 0..5 (init 5 in 0x005A6D20)."
        elif sn == "dsf_VehicleCollisionConfigMgr" and off == 0x82A4:
            r["size"] = 52  # float[13] (D3-06)
        elif sn == "dsf_PhysicsVehicle" and off == 0x11C8:
            r["name"] = "normalized_damage"
            r["notes"] = "Audit E0 D3-05: 0..1 normalized damage (0x0087EDE0/0x00881A00)."
        elif sn == "dsf_PhysicsVehicle" and off == 0x11CC:
            r["name"] = "last_deform_damage"
            r["notes"] = "Audit E0 D3-05: -1.0f init, 1% damage-delta gate (0x00886370)."
        elif sn == "dsf_PhysicsVehicle" and off == 0x1390:
            r["name"] = "landing_dust_timer"
            r["type"] = "float"
            r["status"] = "confirmed-static"
        elif sn == "dsf_PhysicsVehicle" and off == 0x1394:
            r["name"] = "landing_dust_active"
            r["status"] = "confirmed-static"
        elif sn == "dsf_InputMgr" and off == 0x008:
            r["name"] = "hwnd"
            r["type"] = "HWND"
        elif sn == "dsf_AudioManager" and off == 0x0034:
            r["name"] = "active_listener_mask"
        elif sn == "dsf_BinkPlayer" and off == 0x4C0:
            r["name"] = "localized_speech_track_id"
            r["type"] = "uint32_t"
        elif sn == "dsf_BinkPlayer" and off == 0x4E8:
            r["name"] = "open_frame_counter64"
            r["type"] = "uint64_t"
        elif sn == "dsf_BinkPlayer" and off == 0x4F0:
            r["name"] = "current_frame_1based"
            r["type"] = "int32_t"
        elif sn == "dsf_CommentaryManager" and off == 0x1C52C:
            r["name"] = "pending_collision_event_type"
        elif sn == "dsf_PlayerAbilityController" and off == 0x26A:
            r["name"] = "update_tick_counter"
            r["type"] = "uint8_t"
        elif sn == "dsf_DriftScoring" and off == 0xA5 and r.get("name") == "is_drifting":
            r["name"] = "is_drift_scoring_active"  # D4-15 duplicate name

        flmap[(sn, off)] = r

    # Confirmed Engine slot renames that missed landing via first-writer-wins (D1-12..16, D2-02, D3-01, D3-07, D4-16, D4-17)
    engine_updates = {
        0x060: ("bink_manager", "dsf_BinkManager*"),
        0x138: ("ai_manager", "dsf_AIManager*"),
        0x200: ("shift_terrain_manager", "dsf_ShiftTerrainManager*"),
        0x240: ("world_sector_pool", "dsf_WorldSectorPool*"),
        0x25C: ("game_sound_manager", "dsf_GameSoundManager*"),
        0x260: ("game_music_manager", "dsf_GameMusicManager*"),
        0x290: ("vehicle_passby_audio_service", "dsf_VehiclePassByAudioService*"),
        0x2B8: ("outdoor_atrd_spawner", "dsf_OutdoorAtrdSpawner*"),
        0x2F0: ("projected_quad_pool", "dsf_ProjectedQuadPool*"),
        0x384: ("online_vehicle_small_img_spooler", "dsf_OnlineVehicleSmallImageSpooler*"),
        0x388: ("online_vehicle_large_img_spooler", "dsf_OnlineVehicleLargeImageSpooler*"),
        0x38C: ("competitive_img_spooler", "dsf_CompetitiveImageSpooler*"),
        0x390: ("online_icon_spooler", "dsf_OnlineIconSpooler*"),
        0x708: ("patrolling_vehicle_spawner", "dsf_PatrollingVehicleSpawner*"),
        0x70C: ("patrolling_vehicle_tracker", "dsf_PatrollingVehicleTracker*"),
        0x744: ("localPlayerCount", "uint32_t"),
        0x748: ("movie_player", "dsf_MoviePlayer*"),
    }
    for off, (nm, ty) in engine_updates.items():
        k = ("Engine", off)
        if k in flmap:
            flmap[k]["name"] = nm
            flmap[k]["type"] = ty
            flmap[k]["status"] = "confirmed-static" if flmap[k].get("status") != "confirmed-runtime" else "confirmed-runtime"

    fn_list = sorted(fmap.values(), key=lambda r: int(r["rva"], 16))
    gl_list = sorted(gmap.values(), key=lambda r: int(r["rva"], 16))
    vt_list = sorted(vmap.values(), key=lambda r: int(r["rva"], 16))
    fl_list = sorted(flmap.values(), key=lambda r: (r["struct_name"], int(r["offset"], 16)))

    write_jsonl(fn_path, fn_list)
    write_jsonl(gl_path, gl_list)
    write_jsonl(vt_path, vt_list)
    write_jsonl(fl_path, fl_list)
    eng_cnt = regenerate_engine_h(flmap)

    print(
        f"Audit E0 fixes applied: funcs={len(fns)}->{len(fn_list)}, globals={len(gls)}->{len(gl_list)}, "
        f"vtables={len(vts)}->{len(vt_list)} (moved {moved_vt}, synced {vt_slots_synced} slots), "
        f"fields={len(flds)}->{len(fl_list)}, Engine.h slots={eng_cnt}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
