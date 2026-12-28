#!/usr/bin/env python3
"""
Phase 3 Integrator for dsf-re.
Merges all statically verified Phase 3 P0-P4 functions and struct fields into
symbols/{functions,fields}.jsonl (preserving strict status precedence and evidence
separation) and upgrades Engine+0x778 (VehicleSpecManager) to confirmed-static
backed by GameVehicle_SwapModel (0x008D88E0).
"""
from __future__ import annotations

import json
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


def merge(existing: dict, incoming: dict) -> dict:
    r_ex = STATUS_RANK.get(existing.get("status", ""), 0)
    r_in = STATUS_RANK.get(incoming.get("status", ""), 0)
    # Prefer Phase 3 semantic name when equal status and existing is generic/FUN_
    if r_in > r_ex or (r_in == r_ex and (existing.get("name", "").startswith(("FUN_", "sub_", "engine_slot_")) or existing.get("provenance", "").startswith("ghidra-export"))):
        winner, loser = incoming, existing
    else:
        winner, loser = existing, incoming
    out = dict(winner)
    ev_w = {"static": list(winner.get("evidence", {}).get("static", [])), "runtime": list(winner.get("evidence", {}).get("runtime", []))}
    ev_l = {"static": list(loser.get("evidence", {}).get("static", [])), "runtime": list(loser.get("evidence", {}).get("runtime", []))}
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


PHASE3_FUNCTIONS = [
    # P0 Entity & Object Model
    ("0x24FA80", "Lua_IsGameVehicleUserdata", "bool __cdecl Lua_IsGameVehicleUserdata(lua_State *L, int idx)", "entity", "p0_entity.c: checks metatable 'gameVehicleResourcesMetatable'"),
    ("0x24FB00", "Lua_UnwrapGameVehicle", "void __cdecl Lua_UnwrapGameVehicle(dsf_GameVehicle **out, lua_State *L, int idx)", "entity", "p0_entity.c: luaL_checkudata -> *out = *udata"),
    ("0x2504E0", "Lua_PushGameVehicle", "void __cdecl Lua_PushGameVehicle(lua_State *L, dsf_GameVehicle *gv)", "entity", "p0_entity.c: registry[DAT_00F0DC40][gv->lua_registry_id (+0x5B0)]"),
    ("0x4D5100", "GameVehicle_GetWorldMatrix", "const dsf_mat44f * __thiscall GameVehicle_GetWorldMatrix(dsf_GameVehicle *this)", "entity", "p0_entity.c: 120Hz cached matrix at +0x44 (timestamp +0x57C)"),
    ("0x4D4470", "GameVehicle_GetVelocity", "const dsf_vec4f * __thiscall GameVehicle_GetVelocity(dsf_GameVehicle *this)", "entity", "p0_entity.c: 120Hz cached velocity at +0x84 (timestamp +0x580)"),
    ("0x4D4B50", "GameVehicle_Deactivate", "void __thiscall GameVehicle_Deactivate(dsf_GameVehicle *this)", "entity", "p0_entity.c: tears down actors/visuals/occupants and releases model_id via TrafficSpooler"),
    ("0x4D7640", "GameVehicle_SetWorldMatrix", "void __thiscall GameVehicle_SetWorldMatrix(dsf_GameVehicle *this, const dsf_mat44f *m)", "entity", "p0_entity.c: updates transform and coupled trailer link (+0x574)"),
    ("0x4D7F70", "GameVehicle_SetSimulationMode", "bool __thiscall GameVehicle_SetSimulationMode(dsf_GameVehicle *this, int32_t mode)", "entity", "p0_entity.c: transitions carrier (2) <-> full dynamic (3) actors"),
    ("0x4D88E0", "GameVehicle_SwapModel", "void __thiscall GameVehicle_SwapModel(dsf_GameVehicle *this, uint32_t model_id, int32_t param2)", "entity", "p0_entity.c: queries Engine+0x778 (VehicleSpecManager) vt+0x14, updates VehicleSpec* (+0x5B4)"),
    ("0x3A5560", "SNVMgr_FindByGameVehicle", "void __thiscall SNVMgr_FindByGameVehicle(void *this, void **out, dsf_GameVehicle *gv)", "entity", "p0_entity.c: walks intrusive list at SNVMgr+0x5030"),
    ("0x3A7650", "PlayerVehicleMgr_GetPlayerVehicle", "void __thiscall PlayerVehicleMgr_GetPlayerVehicle(dsf_PlayerVehicleMgr *this, dsf_GameVehicle **out, int32_t local_id)", "entity", "p1_zap_inner.c: reads this+0x678[local_id] when this+0x688[local_id]==0"),
    ("0x3A7BF0", "PlayerVehicleMgr_AttachVehicle", "void __thiscall PlayerVehicleMgr_AttachVehicle(dsf_PlayerVehicleMgr *this, dsf_GameVehicle *gv, int32_t local_id, bool enable_tanner)", "entity", "p1_zap_inner.c: attaches GameVehicle* to player local_id"),
    ("0x3A87F0", "PlayerControlMgr_RegisterController", "void __thiscall PlayerControlMgr_RegisterController(dsf_PlayerControlMgr *this, int32_t local_id)", "entity", "p1_zap.c: creates ClassFactory(0x0B) driving controller and binds to player vehicle"),
    ("0x3A8200", "PlayerControlMgr_RemoveController", "void __thiscall PlayerControlMgr_RemoveController(dsf_PlayerControlMgr *this, int32_t local_id)", "entity", "p1_zap.c: destroys driving controller and zeros vehicle controls"),
    # P1 Shift / Zap
    ("0x25B020", "ZapController_IsZapInPressed", "bool __thiscall ZapController_IsZapInPressed(dsf_PlayerZapController *this)", "zap", "p1_zap.c: checks input, ray target, and levels[req].can_select_vehicles (+0xBA0)"),
    ("0x3ADA80", "ZapController_GetTargetedGameVehicle", "dsf_GameVehicle ** __thiscall ZapController_GetTargetedGameVehicle(void *this, dsf_GameVehicle **out, int32_t local_id)", "zap", "p1_zap.c: delegates to 0x007CBD00 -> 0x007C28E0"),
    ("0x3C28E0", "ZapTargetSelector_GetTarget", "void __thiscall ZapTargetSelector_GetTarget(dsf_ZapTargetSelector *this, dsf_GameVehicle **out)", "zap", "p1_zap_leaves.c: returns override_vehicle (+0x1C) or ray_target_vehicle (+0x18)"),
    ("0x3ADBD0", "ZapController_IsVehicleZappable", "bool __thiscall ZapController_IsVehicleZappable(void *this, int32_t local_id, dsf_GameVehicle **gv)", "zap", "p1_zap.c: delegates to 0x007CBE00 -> 0x007C3390"),
    ("0x3C3390", "ZapTargetSelector_IsVehicleZappable", "bool __thiscall ZapTargetSelector_IsVehicleZappable(dsf_ZapTargetSelector *this, dsf_GameVehicle *gv)", "zap", "p1_zap_leaves.c: 10-predicate native zappability check"),
    ("0x3BBC30", "ZapController_IsLockedVehicle", "bool __thiscall ZapController_IsLockedVehicle(dsf_PlayerZapController *this, dsf_GameVehicle *gv)", "zap", "p1_zap_leaves.c: scans locked intrusive list at +0x400"),
    ("0x3BBC60", "ZapController_IsUnlockedVehicle", "bool __thiscall ZapController_IsUnlockedVehicle(dsf_PlayerZapController *this, dsf_GameVehicle *gv)", "zap", "p1_zap_leaves.c: scans unlocked whitelist at +0x4D4"),
    ("0x3CBF90", "ZapController_SetAllLockedByDefault", "void __thiscall ZapController_SetAllLockedByDefault(dsf_PlayerZapController *this, bool locked)", "zap", "p1_zap_inner.c: writes +0xADC"),
    ("0x3C2280", "ZapTransitionMgr_ZapFromIntoVehicle", "void __thiscall ZapTransitionMgr_ZapFromIntoVehicle(dsf_PlayerZapTransitionMgr *this, ...)", "zap", "p1_zap_inner.c: 90000.0 dist^2 check, creates transition task"),
    ("0x3CCA40", "ZapController_EnterZapLevel", "void __thiscall ZapController_EnterZapLevel(dsf_PlayerZapController *this, int32_t level)", "zap", "p1_zap_leaves.c: enters Zap level and invokes camera handoff 0x007C19D0"),
    ("0x3C4480", "ZapTransition_OnLevelChanged", "void __thiscall ZapTransition_OnLevelChanged(void *this)", "zap", "p1_zap.c: updates spool radius (+0xB88) and invokes Lua onChangeZapLevel"),
    ("0x3C4B70", "ZapTransition_OnArriveLevel0", "void __thiscall ZapTransition_OnArriveLevel0(void *this)", "zap", "p1_zap.c: LOD spool, SNV sync, emits CallbackOnZapToVehicle, Shift-in boost"),
    ("0x3C1790", "Zap_EmitCallbackOnZapToVehicle", "void __thiscall Zap_EmitCallbackOnZapToVehicle(void *this, dsf_GameVehicle *gv, bool show_preview)", "zap", "p1_zap.c: invokes Lua _G.CallbackOnZapToVehicle({GameVehicle, ShowPreview, localID})"),
    ("0x3C19D0", "Zap_CameraHandoff", "void __thiscall Zap_CameraHandoff(void *this)", "zap", "p1_zap.c: transfers gameplay camera into ZapCamera"),
    ("0x384750", "SNV_TransferOwnershipOnZap", "void __thiscall SNV_TransferOwnershipOnZap(void *this, dsf_GameVehicle *gv, int32_t a, int32_t is_bus, int32_t local_id)", "zap", "p1_zap_inner.c: creates/claims SNV on Shift-in or emits PlayerZappedOut"),
    ("0x3AD360", "ZapController_OnExitZapCB", "void __thiscall ZapController_OnExitZapCB(void *this, dsf_GameVehicle *gv, bool ok)", "zap", "p1_zap_leaves.c: finalizes native Zap exit"),
    # P2 Main Loop & Simulation
    ("0x464CE0", "WinMain", "int __stdcall WinMain(void *hInst, void *hPrev, char *cmdLine, int showCmd)", "mainloop", "p2_mainloop.c: HamsterMainWnd registration, Engine+0x1C/+0x40/+0x28 init"),
    ("0x45D2E0", "GameApp_Run", "void __cdecl GameApp_Run(void)", "mainloop", "p2_mainloop.c: creates Engine+0x124 (ClassFactory 0x49) and calls MainLoop_Run"),
    ("0x45CF60", "MainLoop_Run", "void __thiscall MainLoop_Run(void *this)", "mainloop", "p2_mainloop.c: QPC frame pacing loop and focus pause/resume"),
    ("0x39DAA0", "Sim_GetSpeed", "float __cdecl Sim_GetSpeed(void)", "mainloop", "p2_mainloop.c: returns _g_SimSpeed"),
    ("0x39DAE0", "Sim_SetSpeed", "void __cdecl Sim_SetSpeed(float speed)", "mainloop", "p2_mainloop.c: sets _g_SimSpeed and scales 0x007975E0"),
    ("0x4261A0", "EngineCutsceneController_Update", "void __thiscall EngineCutsceneController_Update(void *this)", "mainloop", "p2_mainloop.c: 4-state cutscene state machine calling 0x00825320/0x00825A70"),
    ("0x425320", "EngineCutsceneController_SuspendWorld", "void __thiscall EngineCutsceneController_SuspendWorld(void *this)", "mainloop", "p2_mainloop.c: pauses replay, saves 120Hz clock/simSpeed/camera/traffic"),
    ("0x425A70", "EngineCutsceneController_RestoreWorld", "void __thiscall EngineCutsceneController_RestoreWorld(void *this)", "mainloop", "p2_mainloop.c: restores simSpeed, 120Hz clock, camera, traffic, replay"),
    ("0x1AC8B0", "CameraController_Tick", "void __thiscall CameraController_Tick(void *this, int32_t pass)", "mainloop", "p2_mainloop.c: updates cameras and invokes Lua cameraControllerUpdateSimulationTime"),
    # P3 Native AI & Mission
    ("0x016E20", "AIPathfinder_GetStateName", "const char * __thiscall AIPathfinder_GetStateName(void *this)", "ai", "p3_ai_mission.c: 6-state pathfinder enum names"),
    ("0x016AD0", "AIDrivingParams_Init", "void __thiscall AIDrivingParams_Init(dsf_AIDrivingParams *this, ...)", "ai", "p3_ai_mission.c: 66-arg Chase/Getaway/Mission driving config init"),
    ("0x017280", "AIDrivingParams_FormatDebug", "void __thiscall AIDrivingParams_FormatDebug(dsf_AIDrivingParams *this, void *buf)", "ai", "p3_ai_mission.c: formats SmallTeleport/IgnoreCivilian/IgnorePlayer/AvoidedByTraffic"),
    ("0x069000", "ActiveLifeBehaviour_OnComplete", "void __thiscall ActiveLifeBehaviour_OnComplete(void *this)", "ai", "p3_ai_mission.c: invokes Lua vehicleManager.activeLifeBehaviourCompleteCallback"),
    ("0x08A5A0", "LevelChunkLoader_MountCoreArchives", "void __thiscall LevelChunkLoader_MountCoreArchives(void *this)", "ai", "p3_ai_mission.c: mounts GUI/PARTICLES/CHARACTERS/VISUALS/ACTIVELIFEAI/AUDIO fchunks"),
    ("0x3F1240", "TrafficFelony_TriggerFromEvent", "void __thiscall TrafficFelony_TriggerFromEvent(void *this, dsf_GameVehicle *gv)", "ai", "p3_ai_mission.c: emits StartGetawayFromTrafficEvent / StartChaseFromTrafficEvent"),
    ("0x3FDED0", "FelonyChase_AddChaser", "void __thiscall FelonyChase_AddChaser(void *this, dsf_GameVehicle *chaser, uint8_t flag)", "ai", "p3_ai_mission.c: appends 0x24-byte chaser, enables sirens, fires felony_chase.chaserAdded"),
    ("0x3FF070", "FelonyChase_Update", "int32_t __thiscall FelonyChase_Update(void *this)", "ai", "p3_ai_mission.c: chase tick (wrecked, waves, escape timer, Profile stats)"),
    ("0x3FF590", "FelonyChase_UpdateArea", "int32_t __thiscall FelonyChase_UpdateArea(void *this)", "ai", "p3_ai_mission.c: chase area distance + Zap level boundary monitor"),
    ("0x4026F0", "FelonyVehicleSpawnMgr_AddModelType", "void * __thiscall FelonyVehicleSpawnMgr_AddModelType(void *this, uint32_t model_id, float weight)", "ai", "p3_ai_mission.c: appends 0x528-byte weighted spawn pool entry"),
    ("0x403D40", "FelonyGetaway_UpdateArea", "int32_t __thiscall FelonyGetaway_UpdateArea(void *this)", "ai", "p3_ai_mission.c: getaway area distance + Zap level boundary monitor"),
    ("0x404530", "FelonyGetaway_Update", "int32_t __thiscall FelonyGetaway_Update(void *this)", "ai", "p3_ai_mission.c: getaway tick (busted/escape meters, chaser AI dispatch)"),
    # P4 Persistence & Replay
    ("0x3393E0", "ReplaySystem_OpenStream", "bool __thiscall ReplaySystem_OpenStream(dsf_ReplaySystem *this, int32_t storage, bool use_half_buf)", "replay", "p4_replay_persist.c: validates stream version 0x25 (37) and seek points"),
    ("0x3399E0", "ReplaySystem_StartLiveRecording", "void __thiscall ReplaySystem_StartLiveRecording(dsf_ReplaySystem *this)", "replay", "p4_replay_persist.c: opens HDD:<profile>/replays/dng.replay (v0x25)"),
    ("0x33A720", "ReplaySystem_SetRecordingPaused", "void __thiscall ReplaySystem_SetRecordingPaused(dsf_ReplaySystem *this, bool paused)", "replay", "p4_replay_persist.c: refcounted pause at +0x4E9E0"),
    ("0x33AA90", "ReplaySystem_SetMode", "void __thiscall ReplaySystem_SetMode(dsf_ReplaySystem *this, int32_t mode)", "replay", "p4_replay_persist.c: ReplayMode state machine (0=Idle,1=Rec,2=Play,3=Save)"),
    ("0x33AE00", "ReplaySystem_SaveClip", "bool __thiscall ReplaySystem_SaveClip(dsf_ReplaySystem *this, int32_t dest_storage)", "replay", "p4_replay_persist.c: enters Mode_Saving(3) and writes 0x280000 buffer or saved.replay"),
    ("0x355140", "ReplayVehicleEventClient_ApplyEvent", "int32_t __thiscall ReplayVehicleEventClient_ApplyEvent(void *this, void *evt)", "replay", "p4_replay_persist.c: dispatches ~29 replay vehicle event opcodes (0x00..0x1C)"),
    ("0x104C60", "ProfileManager_InitDefaultProfile", "void __thiscall ProfileManager_InitDefaultProfile(dsf_ProfileManager *this)", "persistence", "p4_replay_persist.c: copies 0x4CF8 default blob and calls initialiseProfileData"),
    ("0x105020", "ProfileManager_ResolveSaveDir", "void __thiscall ProfileManager_ResolveSaveDir(dsf_ProfileManager *this)", "persistence", "p4_replay_persist.c: resolves <Documents>/Ubisoft/Driver San Francisco"),
    ("0x105A10", "ProfileManager_LoadProfile", "bool __thiscall ProfileManager_LoadProfile(dsf_ProfileManager *this)", "persistence", "p4_replay_persist.c: validates version==1 at +0x9A8C, copies 0x4CF8 blob, fires profileLoadedCallback"),
    ("0x108760", "ProfileSettings_ClearProgression", "void __thiscall ProfileSettings_ClearProgression(void *this)", "persistence", "p4_replay_persist.c: resets fixed progression lookup tables"),
    ("0x10A790", "ProfileSettings_ClearStatistics", "void __thiscall ProfileSettings_ClearStatistics(void *this)", "persistence", "p4_replay_persist.c: resets 500-entry statistics maps"),
]

PHASE3_FIELDS = [
    # Promote Engine+0x778 & Engine+0x678 & Engine+0x36C & Engine+0x22C & Engine+0x7C to confirmed-static!
    ("Engine", "0x778", 4, "vehicle_spec_manager", "VehicleSpecManager *", "0x4D88E0", "p0_entity.c: GameVehicle_SwapModel (0x008D88E0) calls (*(Engine+0x778))->vt+0x14(&spec, model_id) and reads paint/bounds into GameVehicle+0x5B4"),
    ("Engine", "0x678", 4, "zap_controller_array", "dsf_PlayerZapController *", "0x25F470", "p1_zap.c + p3_ai_mission.c: per-player ZapController array of stride 0xEE4 (+0x380/+0x1264, +0x388)"),
    ("Engine", "0x07C", 4, "sim_clock_120hz", "SimClock120Hz *", "0x138270", "p0_entity.c + p2_mainloop.c: *(Engine+0x7C)+8 incremented every 120Hz tick and multiplied by 1/120.0f"),
    ("Engine", "0x22C", 4, "replay_system", "dsf_ReplaySystem *", "0x138270", "p2_mainloop.c + p4_replay_persist.c: mode at +0x4E588 checked in Simulation_Tick120Hz and cutscene suspend"),
    ("Engine", "0x36C", 4, "profile_manager", "dsf_ProfileManager *", "0x3FF070", "p3_ai_mission.c + p4_replay_persist.c: active 0x4CF8 profile blob and freedrive stats (+0x2630/+0x2634/+0x2640)"),
    # GameVehicle verified fields
    ("dsf_GameVehicle", "0x044", 64, "cached_world_matrix", "dsf_mat44f", "0x4D5100", "p0_entity.c: 120Hz-cached 4x4 transform returned by 0x008D5100"),
    ("dsf_GameVehicle", "0x084", 16, "cached_velocity", "dsf_vec4f", "0x4D4470", "p0_entity.c: 120Hz-cached linear velocity returned by 0x008D4470"),
    ("dsf_GameVehicle", "0x4B0", 12, "paint_color_rgb", "float[3]", "0x4D88E0", "p0_entity.c: copied from VehicleSpec+0x20 + colour_index*0x30"),
    ("dsf_GameVehicle", "0x530", 4, "light_flags", "uint32_t", "0x4D88E0", "p0_entity.c: vehicle light bitmask (bit 2 = headlights)"),
    ("dsf_GameVehicle", "0x544", 4, "sim_mode", "dsf_VehicleSimMode", "0x4D7F70", "p0_entity.c: 0=inactive,1=detached,2=carrier,3=full_dynamic"),
    ("dsf_GameVehicle", "0x554", 4, "body_type", "dsf_VehicleBodyType", "0x4D4470", "p0_entity.c: 0=none,1=full_rigid_body,2=carrier_kinematic"),
    ("dsf_GameVehicle", "0x574", 4, "towing_link", "dsf_TowingLink *", "0x4D7640", "p0_entity.c: coupled tractor/trailer descriptor"),
    ("dsf_GameVehicle", "0x57C", 4, "last_matrix_time", "float", "0x4D5100", "p0_entity.c: 120Hz cache timestamp for cached_world_matrix"),
    ("dsf_GameVehicle", "0x580", 4, "last_velocity_time", "float", "0x4D4470", "p0_entity.c: 120Hz cache timestamp for cached_velocity"),
    ("dsf_GameVehicle", "0x5AC", 4, "model_id", "uint32_t", "0x4D88E0", "p0_entity.c: vehicle model UID for TrafficSpooler and VehicleSpecManager"),
    ("dsf_GameVehicle", "0x5B0", 4, "lua_registry_id", "uint32_t", "0x2504E0", "p0_entity.c: index into global Lua registry table DAT_00F0DC40"),
    ("dsf_GameVehicle", "0x5B4", 4, "vehicle_spec", "VehicleSpec *", "0x4D88E0", "p0_entity.c: cached VehicleSpec* from Engine+0x778 vt+0x14"),
    ("dsf_GameVehicle", "0x5E7", 1, "is_active", "bool8_t", "0x4D7640", "p0_entity.c: active validity guard"),
    # PlayerZapController verified fields
    ("dsf_PlayerZapController", "0x18C", 4, "zap_mode_state", "int32_t", "0x3C3390", "p1_zap_leaves.c: must be 0 or 6 for IsVehicleZappable"),
    ("dsf_PlayerZapController", "0x380", 4, "attached_vehicle_380", "dsf_GameVehicle *", "0x403D40", "p3_ai_mission.c: checked at +0x380/+0x1264 confirming 0xEE4 stride"),
    ("dsf_PlayerZapController", "0x388", 4, "camera_mode_enum", "dsf_ZapCameraMode", "0x25F470", "p1_zap.c: Normal=1,Bumper=3,DriverEye=4,Bonnet=9,Default=10"),
    ("dsf_PlayerZapController", "0x400", 8, "locked_list_sentinel", "dsf_ZapVehicleListNode", "0x3BBC30", "p1_zap_leaves.c: locked vehicles intrusive list"),
    ("dsf_PlayerZapController", "0x4D4", 8, "unlocked_list_sentinel", "dsf_ZapVehicleListNode", "0x3BBC60", "p1_zap_leaves.c: unlocked whitelist intrusive list"),
    ("dsf_PlayerZapController", "0xADC", 1, "all_vehicles_locked_by_default", "bool8_t", "0x3CBF90", "p1_zap_inner.c: set by SetAllVehiclesLockedByDefault"),
    ("dsf_PlayerZapController", "0xB74", 840, "levels", "dsf_ZapLevelSettings[10]", "0x3C24C0", "p1_zap.c: stride 0x54 per level (+0xBA0 can_select_vehicles)"),
    ("dsf_PlayerZapController", "0xED8", 4, "local_id", "int32_t", "0x3C4B70", "p1_zap.c: player localID (0 or 1)"),
    ("dsf_PlayerZapController", "0xEDC", 4, "zap_camera", "ZapCamera *", "0x3C24C0", "p1_zap.c: active ZapCamera*"),
    # ReplaySystem & ProfileManager
    ("dsf_ReplaySystem", "0x4E588", 4, "mode", "dsf_ReplayMode", "0x33AA90", "p4_replay_persist.c: 0=Idle,1=Recording,2=Playback,3=Saving"),
    ("dsf_ReplaySystem", "0x4E58C", 4, "active_stream", "ReplayStream *", "0x3393E0", "p4_replay_persist.c: version 0x25 at +0x10"),
    ("dsf_ReplaySystem", "0x4E9B8", 4, "save_buffer_ref", "void *", "0x33AE00", "p4_replay_persist.c: refcounted 0x280000-byte RAM save buffer"),
    ("dsf_ReplaySystem", "0x4E9E0", 4, "pause_refcount", "int32_t", "0x33A720", "p4_replay_persist.c: nested PauseRecording/UnPauseRecording counter"),
    ("dsf_ProfileManager", "0x00A4", 0x4CF8, "active_blob", "uint8_t[0x4CF8]", "0x105A10", "p4_replay_persist.c: active 19,704-byte profile data"),
    ("dsf_ProfileManager", "0x4D9C", 0x4CF8, "staging_blob", "uint8_t[0x4CF8]", "0x105A10", "p4_replay_persist.c: staging buffer copied into active_blob"),
    ("dsf_ProfileManager", "0x9A8C", 4, "profile_version", "int32_t", "0x105A10", "p4_replay_persist.c: checked == 1"),
]


def main() -> int:
    # 1. Functions
    fn_path = REPO / "symbols" / "functions.jsonl"
    fmap = {r["rva"]: r for r in load_jsonl(fn_path)}
    for rva, name, sig, subsys, note in PHASE3_FUNCTIONS:
        va = IMAGE_BASE + int(rva, 16)
        rec = {
            "build": "pc-1.04",
            "rva": rva,
            "va": f"0x{va:08X}",
            "kind": "function",
            "name": name,
            "signature": sig,
            "subsystem": subsys,
            "notes": note,
            "evidence": {"static": [note], "runtime": []},
            "provenance": "ghidra-decompile:phase3",
            "status": "confirmed-static",
        }
        fmap[rva] = merge(fmap[rva], rec) if rva in fmap else rec
    all_funcs = sorted(fmap.values(), key=lambda r: (int(r["rva"], 16), r["name"]))
    write_jsonl(fn_path, all_funcs)

    # 2. Fields
    fld_path = REPO / "symbols" / "fields.jsonl"
    flmap = {(r["struct_name"], int(r["offset"], 16)): r for r in load_jsonl(fld_path)}
    for sname, off_hex, size, name, ctype, anchor_rva, note in PHASE3_FIELDS:
        off_int = int(off_hex, 16)
        rec = {
            "build": "pc-1.04",
            "rva": anchor_rva,
            "va": f"0x{IMAGE_BASE + int(anchor_rva, 16):08X}",
            "kind": "field",
            "struct_name": sname,
            "offset": f"0x{off_int:X}",
            "size": size,
            "name": name,
            "type": ctype,
            "notes": note,
            "evidence": {"static": [note], "runtime": []},
            "provenance": "ghidra-decompile:phase3",
            "status": "confirmed-static",
        }
        key = (sname, off_int)
        flmap[key] = merge(flmap[key], rec) if key in flmap else rec
    all_fields = sorted(flmap.values(), key=lambda r: (r["struct_name"], int(r["offset"], 16), r["name"]))
    write_jsonl(fld_path, all_fields)

    print(f"Phase 3 integrated: functions={len(all_funcs)} (+{len(PHASE3_FUNCTIONS)} touched), fields={len(all_fields)} (+{len(PHASE3_FIELDS)} touched)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
