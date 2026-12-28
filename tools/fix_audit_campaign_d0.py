#!/usr/bin/env python3
"""
Campaign D Stage D0 Audit Fix Script.
Applies all verified DB/symbol/field/global/vtable/crossmatch repairs from
fresh-context adversarial audits D0-1 through D0-6 cleanly and reproducibly.
"""
from __future__ import annotations
import json
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
IMAGE_BASE = 0x00400000


def load_jsonl(p: Path) -> list[dict]:
    return [json.loads(l) for l in p.read_text(encoding="utf-8").splitlines() if l.strip()]


def write_jsonl(p: Path, rows: list[dict]) -> None:
    with p.open("w", encoding="utf-8", newline="\n") as f:
        for r in rows:
            f.write(json.dumps(r, ensure_ascii=True) + "\n")


def main() -> int:
    fn_path = REPO / "symbols" / "functions.jsonl"
    fl_path = REPO / "symbols" / "fields.jsonl"
    gl_path = REPO / "symbols" / "globals.jsonl"
    vt_path = REPO / "symbols" / "vtables.jsonl"
    xm_path = REPO / "crossmatch" / "pc104-to-x360.jsonl"

    fns = load_jsonl(fn_path)
    flds = load_jsonl(fl_path)
    gls = load_jsonl(gl_path)
    vts = load_jsonl(vt_path)
    xms = load_jsonl(xm_path)

    # 1. FUNCTIONS REPAIRS
    # Remove interior callsites / mid-function patch sites mistakenly stored as kind=="function" (C3-06, C6-22)
    drop_fn_vas = {
        "0x007C24E8",  # C3-06 interior callsite inside 0x007C24C0
        "0x00503D36", "0x00503E2C", "0x00504053", "0x005040D0",
        "0x00504CA0", "0x00505A77", "0x00505DBC", "0x00505E81", "0x005089E4",  # C6-22 mid-fn patch sites
    }
    # Downgrade 11 un-decompiled Band 2A tail functions & 30 Band 1B/1C truncated functions (C1-20, C1-21, C2-15)
    downgrade_fn_vas = {
        "0x008D6BB0", "0x008D6E90", "0x008D7020", "0x008D70E0", "0x008D7330",
        "0x008D7500", "0x008D7530", "0x008D75C0", "0x008D7720", "0x008D7EC0", "0x008D85C0",
    }
    new_fns = []
    for r in fns:
        va = r.get("va", "")
        if va in drop_fn_vas:
            continue
        va_int = int(va, 16) if va.startswith("0x") else 0
        # C1-06: inverted polarity on 0x005AC730
        if va == "0x005AC730":
            r["signature"] = "void __thiscall CameraController_RegisterOrReplaceCamera(dsf_CameraController *this, uint32_t id, dsf_Camera *cam, bool8_t skip_transform_and_fov)"
            r["notes"] = "Audit C1-06: param_3==0 copies transform/FOV via 0x005AB890; param_3==1 skips copy."
        # C1-08: signed int64_t ticks on FrameScheduler_DispatchTasks
        elif va == "0x0085D820":
            r["signature"] = "int64_t * __thiscall FrameScheduler_DispatchTasks(dsf_FrameScheduler *this, int64_t *out_next_wait, int64_t budget_ticks)"
        # C1-09: GameApp_Run is __thiscall
        elif va == "0x0085D2E0":
            r["signature"] = "void __thiscall GameApp_Run(dsf_Win32Application *this)"
        # C1-10: Window_MessagePump signature
        elif va == "0x0085DAD0":
            r["signature"] = "bool8_t __cdecl Window_MessagePump(bool8_t *out_quit, bool8_t *out_unfocused)"
        # C2-03 / C4-15: disambiguate duplicate GameVehicle_ForceOpenPanels
        elif va == "0x008D2740":
            r["name"] = "GameVehicle_SetAnimatedPanelState"
            r["signature"] = "void __thiscall GameVehicle_SetAnimatedPanelState(dsf_GameVehicle *this, bool8_t open, float anim_param)"
            r["notes"] = "Audit C2-03/C4-15: Replay opcode 0x15 (vt+0x4C); toggles +0x5E9 and forwards to PhysicsVehicle_SetAnimatedPanelState (0x00877260). Not Lua forceOpenPanels (which is 0x008D5580)."
        # C2-05: fix inverted occupant notes on 0x008D1380
        elif va == "0x008D1380":
            r["notes"] = "Audit C2-05/C2-08: Initializes GameVehicle (+0x5CC active occupant_models[4], +0x5C4 saved_occupant_models[4], +0x5D4 bits 4..7 saved backup, +0x5DA random colour using VehicleSpec+0x30E random_colour_count)."
        # C3-11: fix 0x007C1E70 & 0x007C2020 parameter types
        elif va == "0x007C1E70":
            r["signature"] = "void __thiscall ZapTransitionMgr_StartDirectVehicleZap(dsf_PlayerZapTransitionMgr *this, dsf_GameVehicle *target, bool8_t is_long_distance, float duration_override)"
        elif va == "0x007C2020":
            r["signature"] = "void __thiscall ZapTransitionMgr_CreateEnterLevel0Task(dsf_PlayerZapTransitionMgr *this, dsf_GameVehicle *target, int32_t cam_mode, bool8_t flag3, bool8_t is_long_distance, bool8_t is_two_phase_long, bool8_t use_spline_path)"
        # C3-15: fix ZapVehicleListMgr this pointer on 0x007BBC30 / 0x007BBC60
        elif va == "0x007BBC30":
            r["name"] = "ZapVehicleListMgr_IsLockedVehicle"
            r["signature"] = "bool8_t __thiscall ZapVehicleListMgr_IsLockedVehicle(dsf_ZapVehicleListMgr *this, dsf_GameVehicle *gv)"
        elif va == "0x007BBC60":
            r["name"] = "ZapVehicleListMgr_IsUnlockedVehicle"
            r["signature"] = "bool8_t __thiscall ZapVehicleListMgr_IsUnlockedVehicle(dsf_ZapVehicleListMgr *this, dsf_GameVehicle *gv)"
        # C5-02: Cap25 in 0x007F30F0 / 0x007F3900
        elif va in ("0x007F30F0", "0x007F3900"):
            r["notes"] = str(r.get("notes", "")).replace("24-slot", "25-slot").replace("Cap24", "Cap25")
        # C5-04: impact speed offset +0x08
        elif va == "0x0080A760":
            r["notes"] = str(r.get("notes", "")).replace("+0x04", "+0x08")
        # C5-05: 23 buckets + list_head
        elif va == "0x0080AD20":
            r["notes"] = str(r.get("notes", "")).replace("24-bucket", "23-bucket + checkpoints_list_head")
        # C5-07: Garages_AddGarage param_7 = unlocked
        elif va == "0x007F66F0":
            r["notes"] = str(r.get("notes", "")).replace("owned", "unlocked (0/1; owned==2)")
        # C5-08: spawn_speed at settings+0x25C
        elif va == "0x008020D0":
            r["notes"] = str(r.get("notes", "")).replace("clearance", "spawn_speed (settings+0x25C == FelonyChase+0x27C)")

        # Downgrades for un-decompiled tail functions (C1-20, C1-21, C2-15)
        if va in downgrade_fn_vas or (0x005AB580 <= va_int <= 0x005AB700) or (0x005ACC10 <= va_int <= 0x005ADF30 and va != "0x005ADFE0"):
            if r.get("status") == "confirmed-static" and "campaign-c-band" in r.get("provenance", ""):
                r["status"] = "hypothesis"
                r["provenance"] = r["provenance"].replace("ghidra-decompile:", "capstone-disasm:")
        new_fns.append(r)

    # 2. FIELDS REPAIRS
    # Remove known stale / overlapping / fabricated Band 6B-1 entries
    # First identify Band 6B-1 structs with fabricated offsets from C6-03..C6-12
    bad_6b1_structs = {
        "dsf_ActiveLifeBTNode", "dsf_RouteSearchEndpoint", "dsf_HighLevelAIRoute",
        "dsf_AStarRouteSearch", "dsf_AIVehiclePredictionData", "dsf_AIVehicleKinematics",
        "dsf_AIDrivingCommand", "dsf_AIRouteNode", "dsf_AIRoute", "dsf_RoadSegment",
        "dsf_TrafficSplineTarget", "dsf_ActiveLifeFollowRouteBehaviour",
    }
    new_flds = []
    seen_fld_keys = set()
    for r in flds:
        sn = r.get("struct_name", "")
        off = r.get("offset", "")
        off_int = int(off, 16) if isinstance(off, str) and off.startswith("0x") else -1
        prov = r.get("provenance", "")

        # C3-03: drop obsolete +0x2D on dsf_ZapLevelSettings (overlaps pan_speed +0x2C)
        if sn == "dsf_ZapLevelSettings" and off_int == 0x2D:
            continue
        # C3-05: drop stale phase3 dsf_PlayerZapController +0xB74
        if sn == "dsf_PlayerZapController" and off_int == 0xB74:
            continue
        # C3-04: drop colliding 0xBD fields from base dsf_IZapTransitionTask (keep +0x00/+0x04)
        if sn == "dsf_IZapTransitionTask" and off_int >= 0x08:
            continue
        # C3-16: drop legacy wave2 overlapping inner pool arrays on dsf_ZapVehicleListMgr
        if sn == "dsf_ZapVehicleListMgr" and off_int in (0x024, 0x34C, 0x414):
            continue
        # C4-04: split colliding dsf_ReplayPropMap entries
        if sn == "dsf_ReplayPropMap":
            if off_int in (0x46C, 0x588):
                r["struct_name"] = "dsf_ReplayPropHandleToIdMap"
            elif off_int in (0x584, 0x6A0):
                r["struct_name"] = "dsf_ReplayPropIdToHandleMap"
            sn = r["struct_name"]
        # C4-14: drop duplicate Replay::System & overlapping alias fields
        if sn == "Replay::System":
            continue
        # C6-13 / C6-19: drop stale ProfileManager+0xB0 and duplicate Profile struct
        if sn == "dsf_ProfileManager" and off_int == 0xB0:
            continue
        if sn == "Profile":
            continue
        # C1-14: drop overlapping flattened camera_map child fields on dsf_CameraController
        if sn == "dsf_CameraController" and off_int in (0x0C, 0x10, 0x14, 0xB4):
            continue
        # C6-03..C6-12: drop fabricated Band 6B-1 entries (will replace with verified decompile-proven ones below)
        if sn in bad_6b1_structs and "band6b1" in prov:
            continue

        # Field-level surgical fixes
        if sn == "dsf_ZapLevelSettings" and off_int == 0x1C:  # C3-07
            r["name"] = "fov_rad"
            r["type"] = "float"
            r["notes"] = "Audit C3-07: FOV in radians (1.5708..1.1345) passed directly to Camera_SetFov (0x007BC3B0)."
        elif sn == "dsf_ZapLevelSettings" and off_int == 0x44:  # C3-03
            r["name"] = "pan_damping"
        elif sn == "dsf_PlayerZapController" and off_int == 0xEB8:  # C3-09
            r["name"] = "leave_level0_dur_eb8"
            r["type"] = "float"
        elif sn == "dsf_ReplayStream" and off_int == 0x855C:  # C4-03
            r["name"] = "ring_buf_size"
            r["type"] = "uint32_t"
            r["notes"] = "Audit C4-03: ring buffer byte size (0x007464D0)."
        elif sn == "dsf_ReplaySystem" and off_int == 0x4E9D4:  # C4-12
            r["name"] = "trim_delta_sec"
            r["type"] = "float"
        elif sn == "dsf_ReplaySystem" and off_int == 0x4EA10:  # C4-02
            r["name"] = "film_director_cur_state"
        elif sn == "dsf_ReplaySystem" and off_int == 0x4EA14:  # C4-02
            r["name"] = "film_director_next_state"
        elif sn == "dsf_ReplayFileStream" and off_int == 0x89A4:  # C4-11
            r["name"] = "file_size_or_capacity"
        elif sn == "dsf_ReplayMemStream" and off_int == 0x95A4:  # C4-11
            r["name"] = "current_offset"
        elif sn == "dsf_ReplayMemStream" and off_int == 0x95A8:  # C4-11
            r["name"] = "max_written_offset"
        elif sn == "dsf_VehicleSpec" and off_int == 0x030E:  # C2-04
            r["name"] = "random_colour_count"
            r["type"] = "uint8_t"
            r["rva"] = "0x4D1380"
            r["va"] = "0x008D1380"
        elif sn == "dsf_VehicleSpec" and off_int == 0x48DC:  # C2-10
            r["name"] = "width"
            r["type"] = "float"
        elif sn == "dsf_PhysicsVehicle" and off_int == 0x11D0:  # C2-10
            r["name"] = "dirt_value"
            r["type"] = "float"
        elif sn == "dsf_GameVehicle" and off_int == 0x5F0:  # C2-10
            r["name"] = "siren_active"
            r["type"] = "bool8_t"
        elif sn == "dsf_GameVehicle" and off_int == 0x5E8:  # C2-10
            r["name"] = "is_ghost"
            r["type"] = "bool8_t"
        elif sn == "dsf_GameVehicle" and off_int == 0x5DF:  # C2-10
            r["name"] = "initial_transform_pending_5df"
        elif sn == "dsf_GameVehicle" and off_int == 0x5ED:  # C2-16
            r["name"] = "has_valid_towed_render_matrix"
            r["status"] = "hypothesis"
        elif sn == "dsf_GameVehicle" and off_int == 0x0EC:  # C2-07
            r["notes"] = "Audit C2-07: bit 0 = softness_override (+0xB0) active, bit 2 = max_allowed_damage (+0xC0) active."
        elif sn == "dsf_VehicleManager" and off_int == 0x6DC0:  # C2-09
            r["size"] = 8
        elif sn == "dsf_VehicleManager" and off_int == 0x6DC8:  # C2-09
            r["notes"] = "Audit C2-09: live active_vehicle_count (compared against peak_vehicle_count at +0x19ED0 in 0x008C96F0)."
        elif sn == "dsf_DamageFakerVehicleList" and off_int in (0x04, 0x144, 0x284, 0x3C4):  # C5-02
            r["type"] = "dsf_FixedPoolList12_Cap25"
            r["notes"] = str(r.get("notes", "")).replace("24-slot", "25-slot").replace("Cap24", "Cap25")
        elif sn == "dsf_FelonyGetaway" and off_int in (0x45C, 0x460, 0x464):  # C5-10
            r["name"] = r["name"].replace("destroy_", "maneuver_")
        elif sn == "dsf_ProfileBlob" and off_int == 0x14:  # C6-19
            r["type"] = "int8_t[4]"
        elif "bit 4" in str(r.get("notes", "")) and ("0x04" in str(r.get("notes", "")) or "active_flag" in r.get("name", "")):  # C2-06
            r["notes"] = str(r["notes"]).replace("bit 4", "bit 2 (mask 0x04)")

        k = (r["struct_name"], int(r["offset"], 16))
        if k not in seen_fld_keys:
            seen_fld_keys.add(k)
            new_flds.append(r)

    # Add decompile-verified replacements for Band 6B-1 structs (C6-04..C6-12)
    verified_6b1 = [
        ("dsf_ActiveLifeFollowRouteBehaviour", 0x14, 4, "hinted_selector_wrapper", "ptr32_t", 0x00464890, "Audit C6-04: pointer to hinted selector wrapper"),
        ("dsf_ActiveLifeFollowRouteBehaviour", 0x18, 4, "cooldown", "float", 0x00464890, "Audit C6-04: cooldown timer"),
        ("dsf_ActiveLifeFollowRouteBehaviour", 0x1C, 1, "hints_dirty_or_active", "bool8_t", 0x00464890, "Audit C6-04"),
        ("dsf_RouteSearchEndpoint", 0x00, 4, "x", "float", 0x004560E0, "Audit C6-05: 0x18B endpoint"),
        ("dsf_RouteSearchEndpoint", 0x04, 4, "z", "float", 0x004560E0, "Audit C6-05"),
        ("dsf_RouteSearchEndpoint", 0x08, 4, "packed_road_dir_side", "uint32_t", 0x004560E0, "Audit C6-05"),
        ("dsf_RouteSearchEndpoint", 0x0C, 4, "road_dist", "float", 0x004560E0, "Audit C6-05"),
        ("dsf_RouteSearchEndpoint", 0x10, 4, "extra_cost", "float", 0x004560E0, "Audit C6-05"),
        ("dsf_HighLevelAIRoute", 0x38, 0xF0, "start_endpoints", "dsf_RouteSearchEndpoint[10]", 0x00453CD0, "Audit C6-06"),
        ("dsf_HighLevelAIRoute", 0x128, 4, "start_endpoint_count", "uint32_t", 0x00453CD0, "Audit C6-06"),
        ("dsf_HighLevelAIRoute", 0x130, 0xF0, "goal_endpoints", "dsf_RouteSearchEndpoint[10]", 0x00453CD0, "Audit C6-06"),
        ("dsf_HighLevelAIRoute", 0x220, 4, "goal_endpoint_count", "uint32_t", 0x00453CD0, "Audit C6-06"),
        ("dsf_HighLevelAIRoute", 0x240, 1, "is_active", "bool8_t", 0x004542E0, "Audit C6-06"),
        ("dsf_HighLevelAIRoute", 0x248, 8, "search_start_qpc", "int64_t", 0x004544A0, "Audit C6-06"),
        ("dsf_HighLevelAIRoute", 0x250, 4, "request_id", "uint32_t", 0x004542E0, "Audit C6-06"),
        ("dsf_HighLevelAIRoute", 0x25C, 4, "splice_or_result_route", "ptr32_t", 0x00454750, "Audit C6-06"),
        ("dsf_HighLevelAIRoute", 0x260, 4, "workspace_ptr", "ptr32_t", 0x00454750, "Audit C6-06"),
        ("dsf_AStarRouteSearch", 0x0000, 0x04B0, "open_heap", "ptr32_t[300]", 0x0045BCE0, "Audit C6-07: inline 300-entry open heap"),
        ("dsf_AStarRouteSearch", 0x04B0, 4, "open_count", "uint32_t", 0x0045BCE0, "Audit C6-07"),
        ("dsf_AStarRouteSearch", 0x04B4, 0x0C80, "closed_list", "ptr32_t[800]", 0x0045BCE0, "Audit C6-07: inline 800-entry closed list"),
        ("dsf_AStarRouteSearch", 0x1134, 4, "closed_count", "uint32_t", 0x0045BCE0, "Audit C6-07"),
        ("dsf_AIVehiclePredictionData", 0x09E0, 4, "predicted_road_count", "uint32_t", 0x0044C8E0, "Audit C6-08"),
        ("dsf_AIVehiclePredictionData", 0x0BC8, 4, "vehicle", "ptr32_t", 0x0044C490, "Audit C6-08"),
        ("dsf_AIVehicleKinematics", 0x10, 16, "velocity", "dsf_vec4f", 0x00449300, "Audit C6-09"),
        ("dsf_AIVehicleKinematics", 0x74, 4, "yaw_rate", "float", 0x00449300, "Audit C6-09"),
        ("dsf_AIDrivingCommand", 0x00, 4, "steer", "float", 0x00447310, "Audit C6-10"),
        ("dsf_AIDrivingCommand", 0x04, 4, "throttle", "float", 0x00447310, "Audit C6-10"),
        ("dsf_AIDrivingCommand", 0x08, 4, "brake", "float", 0x00447310, "Audit C6-10"),
        ("dsf_AIDrivingCommand", 0x0C, 1, "handbrake", "bool8_t", 0x00447310, "Audit C6-10"),
        ("dsf_AIRouteNode", 0x1A, 2, "flags", "uint16_t", 0x004531C0, "Audit C6-11: 0x1CB struct; bit 14 = 0x4000"),
        ("dsf_AIRoute", 0x220, 4, "anchor_local_dist", "float", 0x0044EF30, "Audit C6-11"),
        ("dsf_RoadSegment", 0x22, 1, "fwd_lane_count", "uint8_t", 0x0047EA00, "Audit C6-12"),
        ("dsf_RoadSegment", 0x23, 1, "rev_lane_count", "uint8_t", 0x0047EA00, "Audit C6-12"),
        ("dsf_RoadSegment", 0x2A, 2, "flags", "uint16_t", 0x0047B3D0, "Audit C6-12"),
        ("dsf_TrafficSplineTarget", 0x38, 64, "transform_matrix", "dsf_mat44f", 0x00462BB0, "Audit C6-12"),
        ("dsf_TrafficSplineTarget", 0x94, 4, "dist", "float", 0x00462CA0, "Audit C6-12"),
    ]
    for sn, off, sz, name, ty, va, note in verified_6b1:
        k = (sn, off)
        if k not in seen_fld_keys:
            seen_fld_keys.add(k)
            new_flds.append({
                "build": "pc-1.04",
                "rva": f"0x{va - IMAGE_BASE:06X}",
                "va": f"0x{va:08X}",
                "kind": "field",
                "struct_name": sn,
                "offset": f"0x{off:X}",
                "size": sz,
                "name": name,
                "type": ty,
                "notes": note,
                "evidence": {"static": [f"audit-d0: {note}"], "runtime": []},
                "provenance": "ghidra-decompile:audit-d0-fix",
                "status": "confirmed-static",
            })

    # 3. GLOBALS & VTABLES REPAIRS (C1-16, C6-20)
    vt_rvas = {v["rva"] for v in vts}
    new_gls = []
    moved_vt = 0
    for g in gls:
        va = g.get("va", "")
        name = g.get("name", "")
        # C1-16: disambiguate duplicate g_ImaAdpcm*Table global names
        if name == "g_ImaAdpcmIndexTable" and va != "0x00F2D460":
            g["name"] = f"g_ImaAdpcmIndexTable_{va[2:]}"
        elif name == "g_ImaAdpcmStepTable" and va != "0x00F2D4A0":
            g["name"] = f"g_ImaAdpcmStepTable_{va[2:]}"
        # C6-20: move Band 6 vtables out of globals.jsonl into vtables.jsonl
        if "campaign-c-band6" in g.get("provenance", "") and (
            name.startswith("vtbl_") or "vftable" in name.lower() or "vtable" in name.lower()
        ):
            rva = g["rva"]
            if rva not in vt_rvas:
                vt_rvas.add(rva)
                vts.append({
                    "build": "pc-1.04",
                    "rva": rva,
                    "va": va,
                    "kind": "vtable",
                    "name": name,
                    "type": g.get("type") or "void*[]",
                    "class_name": name.replace("vtbl_", "").replace("_vftable", ""),
                    "notes": g.get("notes", "Moved from globals.jsonl by Audit D0 C6-20"),
                    "evidence": g.get("evidence", {"static": ["audit-d0: C6-20"], "runtime": []}),
                    "provenance": g.get("provenance", "ghidra-decompile:campaign-c-band6"),
                    "status": g.get("status", "confirmed-static"),
                })
            moved_vt += 1
            continue
        new_gls.append(g)

    # 4. CROSSMATCH REPAIRS (C6-14, C6-15, C6-21)
    fn_by_va = {r["va"]: r["name"] for r in new_fns}
    for x in xms:
        va = x.get("pc_va", "")
        # C6-14 / C6-15: 3 wrong-function VA fixes
        if va == "0x007C6640" and "EnterLevel5" in x.get("pc_name", ""):
            x["pc_va"] = "0x007C67D0"
            x["pc_rva"] = "0x3C67D0"
            x["pc_name"] = fn_by_va.get("0x007C67D0", "ZapTransitionTask_EnterLevel5_Tick")
        elif va == "0x007F7040" and "RoadSpawnFinder" in x.get("pc_name", ""):
            x["pc_va"] = "0x007F7810"
            x["pc_rva"] = "0x3F7810"
            x["pc_name"] = fn_by_va.get("0x007F7810", "RoadSpawnFinder_Construct")
        elif va == "0x0045A390" and "AStarRouteSearch" in x.get("pc_name", ""):
            x["pc_va"] = "0x0045B730"
            x["pc_rva"] = "0x05B730"
            x["pc_name"] = fn_by_va.get("0x0045B730", "AStarRouteSearch_Run")
        # Sync canonical pc_name with symbols/functions.jsonl where present (C6-21)
        cur_va = x.get("pc_va", "")
        if cur_va in fn_by_va:
            x["pc_name"] = fn_by_va[cur_va]

    new_fns.sort(key=lambda r: int(r["rva"], 16))
    new_flds.sort(key=lambda r: (r["struct_name"], int(r["offset"], 16)))
    new_gls.sort(key=lambda r: int(r["rva"], 16))
    vts.sort(key=lambda r: int(r["rva"], 16))

    write_jsonl(fn_path, new_fns)
    write_jsonl(fl_path, new_flds)
    write_jsonl(gl_path, new_gls)
    write_jsonl(vt_path, vts)
    write_jsonl(xm_path, xms)

    print(f"Audit D0 DB fixes applied: fns={len(fns)}->{len(new_fns)}, flds={len(flds)}->{len(new_flds)}, gls={len(gls)}->{len(new_gls)}, vts={len(vts)} (moved {moved_vt}), xms={len(xms)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
