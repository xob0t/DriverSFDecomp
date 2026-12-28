/*
 * Comprehensive offline unit test suite for Wave 2 standalone C11 reconstructions
 * (Shift/Zap, CityLock, Replay v0x25 codec/framing, 0x4CF8 Profile blob, Lua reflection).
 */

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "dsf_reconstructions.h"

static void test_zap_reconstructions(void) {
    /* 1. Camera mode string parser (0x0065F470) */
    assert(dsf_zap_camera_mode_from_str("DriverEye") == DSF_ZAP_CAM_DRIVER_EYE);
    assert(dsf_zap_camera_mode_from_str("Normal") == DSF_ZAP_CAM_NORMAL);
    assert(dsf_zap_camera_mode_from_str("Bumper") == DSF_ZAP_CAM_BUMPER);
    assert(dsf_zap_camera_mode_from_str("Bonnet") == DSF_ZAP_CAM_BONNET);
    assert(dsf_zap_camera_mode_from_str("InvalidMode") == DSF_ZAP_CAM_DEFAULT);
    assert(dsf_zap_camera_mode_from_str(NULL) == DSF_ZAP_CAM_DEFAULT);

    /* 2. ZapTargetSelector_GetTarget (0x007C28E0) */
    dsf_ZapTargetSelector sel;
    memset(&sel, 0, sizeof(sel));
    assert(dsf_zap_get_target(NULL) == 0u);
    sel.ray_target_vehicle = 0x10002000u;
    assert(dsf_zap_get_target(&sel) == 0x10002000u);
    sel.override_vehicle = 0x30004000u;
    assert(dsf_zap_get_target(&sel) == 0x30004000u);

    /* 3. Long-distance threshold (0x007C2280): > 300.0m squared */
    dsf_vec3f origin = { 0.0f, 0.0f, 0.0f };
    dsf_vec3f exact_300 = { 300.0f, 0.0f, 0.0f };
    dsf_vec3f far_301 = { 300.1f, 0.0f, 0.0f };
    assert(!dsf_zap_is_long_distance(&origin, &exact_300));
    assert(dsf_zap_is_long_distance(&origin, &far_301));

    /* 4. ZapShieldZone 3D Euclidean sphere test (0x007B1090) & cylindrical visual scale */
    dsf_ZapShieldZoneMgr zone;
    memset(&zone, 0, sizeof(zone));
    zone.center.x = 10.0f;
    zone.center.y = 20.0f;
    zone.center.z = 30.0f;
    zone.radius = 50.0f;
    zone.block_zap_enabled = 0u;
    /* Disabled -> even center is zappable */
    assert(dsf_zap_shield_is_point_zappable(&zone, 10.0f, 20.0f, 30.0f));

    zone.block_zap_enabled = 1u;
    /* Strictly inside sphere -> blocked */
    assert(!dsf_zap_shield_is_point_zappable(&zone, 10.0f, 20.0f, 30.0f));
    assert(!dsf_zap_shield_is_point_zappable(&zone, 10.0f, 20.0f + 49.9f, 30.0f));
    /* Exactly on sphere boundary -> zappable (radius <= dist) */
    assert(dsf_zap_shield_is_point_zappable(&zone, 10.0f + 50.0f, 20.0f, 30.0f));
    /* Directly above center at Y+55 (inside XZ cylinder, outside 3D sphere!) -> zappable */
    assert(dsf_zap_shield_is_point_zappable(&zone, 10.0f, 20.0f + 55.0f, 30.0f));
    /* Visual marker scale must be cylindrical (R, 1.0, R, 1.0) */
    dsf_vec4f vs = dsf_zap_shield_visual_scale(&zone);
    assert(vs.x == 50.0f && vs.y == 1.0f && vs.z == 50.0f && vs.w == 1.0f);

    /* 5. ZapTimeController::Update state machine (0x007BDA60) — incl. Audit A1-01/02/03 + Audit D0 C3-01/C3-02 regressions */
    dsf_ZapTimeController tc;
    memset(&tc, 0, sizeof(tc));
    tc.slow_motion_multiplier = 0.2f;
    tc.applied_sim_speed = 1.0f;
    tc.desired_sim_speed = 1.0f;
    tc.force_apply_speed = 0u; /* A1-02 regression: normal update MUST apply even when force_apply_speed == 0! */
    /* C3-01 regression: settled at (0, 0) without forced slow-mo auto-disables time_control_disabled = 1! */
    assert(fabsf(dsf_zap_time_update_desired_speed(&tc, 0, 0) - 1.0f) < 1e-6f);
    assert(tc.time_control_disabled == 1u);
    tc.time_control_disabled = 0u; /* re-enable for active shift */
    assert(fabsf(dsf_zap_time_update_desired_speed(&tc, 0, 1) - 0.2f) < 1e-6f);
    assert(fabsf(tc.applied_sim_speed - 0.2f) < 1e-6f);
    assert(fabsf(dsf_zap_time_update_desired_speed(&tc, 2, 3) - 0.2f) < 1e-6f);
    /* Returning to level 0 resets to 1.0f immediately! */
    assert(fabsf(dsf_zap_time_update_desired_speed(&tc, 2, 0) - 1.0f) < 1e-6f);
    assert(fabsf(tc.applied_sim_speed - 1.0f) < 1e-6f);
    /* A1-03 + C3-02 regression: force_apply_speed cleared at (0,0) before apply even when force_slow_mo_at_level0==1 */
    tc.force_apply_speed = 1u;
    tc.force_slow_mo_at_level0 = 1u;
    assert(fabsf(dsf_zap_time_update_desired_speed(&tc, 0, 0) - 0.2f) < 1e-6f);
    assert(tc.force_apply_speed == 0u);
    assert(tc.time_control_disabled == 0u); /* stays enabled while force_slow_mo_at_level0 == 1 */
    /* A1-01 regression: time_control_disabled returns early WITHOUT mutating desired_sim_speed! */
    tc.desired_sim_speed = 0.35f;
    tc.time_control_disabled = 1u;
    assert(fabsf(dsf_zap_time_update_desired_speed(&tc, 1, 2) - 0.35f) < 1e-6f);
    assert(fabsf(tc.desired_sim_speed - 0.35f) < 1e-6f);

    /* 6. CityLockManager_InsideLockedArea (0x007D2180) */
    dsf_CityLockManager clm;
    memset(&clm, 0, sizeof(clm));
    clm.boundary_distance = -5.0f;
    assert(dsf_city_lock_is_point_permitted(&clm)); /* disabled -> allowed */
    clm.city_lock_enabled = 1u;
    clm.boundary_active = 1u;
    assert(!dsf_city_lock_is_point_permitted(&clm)); /* negative distance -> locked */
    clm.boundary_distance = 0.0f;
    assert(!dsf_city_lock_is_point_permitted(&clm)); /* > 0.0f strict */
    clm.boundary_distance = 12.5f;
    assert(dsf_city_lock_is_point_permitted(&clm));

    /* 7. Transition task ClassFactory selector (0xBE..0xC2) — incl. Audit A1-04 (0,0) & (5,5) regressions */
    assert(dsf_zap_select_transition_task_class(0, 1) == DSF_ZAP_TASK_LEAVE_LEVEL0);
    assert(dsf_zap_select_transition_task_class(2, 0) == DSF_ZAP_TASK_ENTER_LEVEL0);
    assert(dsf_zap_select_transition_task_class(3, 5) == DSF_ZAP_TASK_ENTER_LEVEL5);
    assert(dsf_zap_select_transition_task_class(5, 2) == DSF_ZAP_TASK_LEAVE_LEVEL5);
    assert(dsf_zap_select_transition_task_class(1, 3) == DSF_ZAP_TASK_STANDARD);
    assert(dsf_zap_select_transition_task_class(0, 0) == DSF_ZAP_TASK_ENTER_LEVEL0);
    assert(dsf_zap_select_transition_task_class(5, 5) == DSF_ZAP_TASK_ENTER_LEVEL5);

    /* 8. Band 3C transition curves & spool cell distance classifier */
    assert(fabsf(dsf_zap_curve_enter_level5(1.0f) - 0.75f) < 1e-6f);
    assert(fabsf(dsf_zap_curve_enter_level5(2.0f) - 1.0f) < 1e-6f);
    assert(fabsf(dsf_zap_curve_leave_level5(1.25f) - 0.25f) < 1e-6f);
    assert(fabsf(dsf_zap_curve_leave_level5(2.5f) - 1.0f) < 1e-6f);
    assert(fabsf(dsf_zap_curve_leave_level0(0.5f) - (1.0f / 256.0f)) < 1e-6f);
    assert(dsf_zap_classify_spool_distance(100.0f, 10.0f) == DSF_ZAP_SPOOL_LOCAL);
    assert(dsf_zap_classify_spool_distance(250.0f, 10.0f) == DSF_ZAP_SPOOL_RAYMARCH);
    assert(dsf_zap_classify_spool_distance(500.0f, 10.0f) == DSF_ZAP_SPOOL_NON_RESIDENT);
}

static void put_u32_be(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)((v >> 24) & 0xFFu);
    p[1] = (uint8_t)((v >> 16) & 0xFFu);
    p[2] = (uint8_t)((v >> 8) & 0xFFu);
    p[3] = (uint8_t)(v & 0xFFu);
}

static void test_replay_reconstructions(void) {
    static uint8_t page_buf[DSF_REPLAY_HEADER_PAGE_SIZE];
    dsf_ReplayHeaderPage hdr;
    dsf_replay_header_init(&hdr);
    hdr.valid_stream_end_offset = 0x12000u;
    hdr.seek_point_count = 3u;
    hdr.seek_points[0].time_key = 0.0f;  hdr.seek_points[0].stream_offset = 0x8000u;
    hdr.seek_points[1].time_key = 5.0f;  hdr.seek_points[1].stream_offset = 0xA400u;
    hdr.seek_points[2].time_key = 10.0f; hdr.seek_points[2].stream_offset = 0xE800u;

    /* LE parse round-trip */
    memcpy(page_buf, &hdr, sizeof(hdr));
    dsf_ReplayHeaderPage parsed;
    bool was_be = true;
    assert(dsf_replay_header_parse(page_buf, sizeof(page_buf), true, &parsed, &was_be) == DSF_REPLAY_OK);
    assert(!was_be);
    assert(parsed.format_version == DSF_REPLAY_STREAM_VERSION);
    assert(parsed.valid_stream_end_offset == 0x12000u);
    assert(parsed.seek_point_count == 3u);
    assert(parsed.meta_floats[0] == -1.0f);

    /* Seek point lookup */
    assert(dsf_replay_find_seek_point(&parsed, -1.0f) == -1);
    assert(dsf_replay_find_seek_point(&parsed, 0.0f) == 0);
    assert(dsf_replay_find_seek_point(&parsed, 7.25f) == 1);
    assert(dsf_replay_find_seek_point(&parsed, 99.0f) == 2);

    /* Playback rejects seek_point_count == 0 */
    hdr.seek_point_count = 0u;
    memcpy(page_buf, &hdr, sizeof(hdr));
    assert(dsf_replay_header_parse(page_buf, sizeof(page_buf), true, &parsed, &was_be) == DSF_REPLAY_ERR_NO_SEEK_POINTS);
    assert(dsf_replay_header_parse(page_buf, sizeof(page_buf), false, &parsed, &was_be) == DSF_REPLAY_OK);

    /* Bad version rejected */
    hdr.format_version = 0x24u;
    memcpy(page_buf, &hdr, sizeof(hdr));
    assert(dsf_replay_header_parse(page_buf, sizeof(page_buf), false, &parsed, &was_be) == DSF_REPLAY_ERR_BAD_VERSION);

    /* Big-endian (Xbox 360 / PS3) header byte-swap */
    memset(page_buf, 0, sizeof(page_buf));
    put_u32_be(page_buf + 0x0000, 1u);                        /* endian_flag != 0 */
    put_u32_be(page_buf + 0x0004, 0x10000u);                  /* valid_stream_end_offset */
    put_u32_be(page_buf + 0x0008, DSF_REPLAY_STREAM_VERSION); /* 0x25 */
    put_u32_be(page_buf + 0x000C, 1u);                        /* seek_point_count */
    put_u32_be(page_buf + 0x0020, 0x40200000u);               /* 2.5f */
    put_u32_be(page_buf + 0x0024, 0x8000u);
    assert(dsf_replay_header_parse(page_buf, sizeof(page_buf), true, &parsed, &was_be) == DSF_REPLAY_OK);
    assert(was_be);
    assert(parsed.valid_stream_end_offset == 0x10000u);
    assert(fabsf(parsed.seek_points[0].time_key - 2.5f) < 1e-6f);

    /* ZLib block header reader (Audit A2-012: PC 1.04 0x0073F2D0/0x0073F600 always read LE) */
    uint8_t blk_le[16];
    memset(blk_le, 0, sizeof(blk_le));
    blk_le[0] = 16u;
    blk_le[4] = 0x00u; blk_le[5] = 0x80u; /* 0x8000 LE */
    dsf_ReplayBlockHeader blk;
    assert(dsf_replay_block_header_read(blk_le, sizeof(blk_le), true, &blk) == DSF_REPLAY_OK);
    assert(blk.block_size == 16u && blk.uncompressed_size == 0x8000u);
    assert(dsf_replay_block_header_read(blk_le, 10u, false, &blk) == DSF_REPLAY_ERR_BAD_BLOCK);

    /* Event record 16-byte envelope write & read */
    uint8_t ev_buf[64];
    const uint8_t payload[12] = { 0x08, 0, 0, 0, 0x2A, 0, 0, 0, 1, 2, 3, 4 };
    size_t written = dsf_replay_event_write(ev_buf, sizeof(ev_buf), 0x000Bu, true, 12.5f, payload, sizeof(payload));
    assert(written == 16u + 12u);
    dsf_ReplayEventEnvelope env;
    const uint8_t *out_pay = NULL;
    size_t consumed = dsf_replay_event_read(ev_buf, written, &env, &out_pay);
    assert(consumed == written);
    assert(env.client_id == 0x000Bu && env.flags == 1u && fabsf(env.timestamp - 12.5f) < 1e-6f);
    assert(env.payload_size == sizeof(payload) && env.reserved == 0u);
    assert(memcmp(out_pay, payload, sizeof(payload)) == 0);
    assert(dsf_replay_event_read(ev_buf, written - 1u, &env, &out_pay) == 0u); /* truncated */

    /* Vehicle opcodes 0x00..0x1C (0x06 explicitly absent; Audit A2-004/005: 0x05 & 0x1C are 0x1Cu!) */
    assert(dsf_replay_vehicle_opcode_is_valid(0x00u));
    assert(dsf_replay_vehicle_opcode_min_payload(0x00u) == 0x3Eu);
    assert(dsf_replay_vehicle_opcode_is_gated(0x02u));
    assert(dsf_replay_vehicle_opcode_is_gated(0x05u));
    assert(dsf_replay_vehicle_opcode_min_payload(0x05u) == 0x1Cu);
    assert(!dsf_replay_vehicle_opcode_is_valid(0x06u));
    assert(dsf_replay_vehicle_opcode_name(0x06u) == NULL);
    assert(dsf_replay_vehicle_opcode_is_valid(0x11u));
    assert(dsf_replay_vehicle_opcode_min_payload(0x11u) == 0x33Du);
    assert(dsf_replay_vehicle_opcode_min_payload(0x12u) == 0xA8u);
    assert(dsf_replay_vehicle_opcode_is_valid(0x1Cu));
    assert(dsf_replay_vehicle_opcode_min_payload(0x1Cu) == 0x1Cu);
    assert(!dsf_replay_vehicle_opcode_is_valid(0x1Du));

    /* Band 4 + Audit C4-05/C4-10 closures: 11 client IDs + SyncMarker 0x0B, speed presets, 44B sample, opcode 0x0B = 0x20B */
    assert(strcmp(dsf_replay_vehicle_opcode_name(0x02u), "VehicleSetTrail") == 0);
    assert(strcmp(dsf_replay_vehicle_opcode_name(0x05u), "VehicleSetTrailColour") == 0);
    assert(dsf_replay_vehicle_opcode_min_payload(0x0Bu) == 0x20u); /* C4-05 regression: "ttvssss" = 0x20B */
    assert(strcmp(dsf_replay_vehicle_opcode_name(0x19u), "VehicleDowngradeOccupants") == 0);
    assert(strcmp(dsf_replay_client_name(DSF_RCLIENT_VEHICLE), "VehicleEventClient") == 0);
    assert(strcmp(dsf_replay_client_name(DSF_RCLIENT_MULTIPLAYER), "MultiplayerClient") == 0);
    assert(strcmp(dsf_replay_client_name(DSF_RCLIENT_SYNC_MARKER), "SyncMarker") == 0);
    assert(dsf_replay_client_name(12u) == NULL);
    assert(fabsf(dsf_replay_speed_preset_multiplier(1u) - 4.0f) < 1e-6f);
    assert(fabsf(dsf_replay_speed_preset_multiplier(5u) - 0.1f) < 1e-6f);
    dsf_ReplayVehicleSample smp;
    memset(&smp, 0, sizeof(smp));
    assert(!dsf_replay_vehicle_sample_is_teleport_cut(&smp));
    smp.gear_and_flags = 0x23u;
    assert(dsf_replay_vehicle_sample_is_teleport_cut(&smp));
}

static void test_profile_reconstructions(void) {
    static dsf_ProfileBlob blob;
    dsf_profile_init_defaults(&blob);

    int32_t failed_idx = -99;
    assert(dsf_profile_validate_sentinels(&blob, &failed_idx));
    assert(failed_idx == -1);
    assert(dsf_profile_validate_blob((const uint8_t *)&blob, sizeof(blob), &failed_idx));
    assert(failed_idx == -1);

    /* Corrupt sentinel 5 (+0x1B00) -> detected cleanly */
    blob.sentinel_5 ^= 1u;
    assert(!dsf_profile_validate_sentinels(&blob, &failed_idx));
    assert(failed_idx == 5);
    assert(!dsf_profile_validate_blob((const uint8_t *)&blob, sizeof(blob), &failed_idx));
    assert(failed_idx == 5);
    blob.sentinel_5 = DSF_PROFILE_SENTINEL_MAGIC;

    /* Wrong version -> rejected even when all 10 sentinels match */
    blob.profile_version = 2u;
    assert(dsf_profile_validate_sentinels(&blob, &failed_idx));
    assert(!dsf_profile_validate_blob((const uint8_t *)&blob, sizeof(blob), &failed_idx));
    blob.profile_version = DSF_PROFILE_VERSION;

    /* Wrong size -> rejected */
    assert(!dsf_profile_validate_blob((const uint8_t *)&blob, sizeof(blob) - 4u, &failed_idx));

    /* Audit A2-010 regression: default audio volumes = 0x46 (70%) and Section 7 +0x128..+0x12B = 1 */
    assert(blob.s1_audio_volumes[0] == 0x46 && blob.s1_audio_volumes[3] == 0x46);
    assert(blob.s2_misc[0] == 0x46u);
    assert(blob.s7_data[0x128] == 1u && blob.s7_data[0x12B] == 1u);

    /* Progression flag lookup/mutation across tables + Audit A2-006/A2-007 hole-scanning regressions */
    assert(!dsf_profile_test_flag(&blob, DSF_PROF_VEHICLES, 244, 0));
    assert(dsf_profile_set_flag(&blob, DSF_PROF_VEHICLES, 244, 0, true));
    assert(dsf_profile_set_flag(&blob, DSF_PROF_VEHICLES, 244, 1, true));
    assert(dsf_profile_test_flag(&blob, DSF_PROF_VEHICLES, 244, 0));
    assert(dsf_profile_test_flag(&blob, DSF_PROF_VEHICLES, 244, 1));
    assert(dsf_profile_set_flag(&blob, DSF_PROF_VEHICLES, 244, 0, false));
    assert(!dsf_profile_test_flag(&blob, DSF_PROF_VEHICLES, 244, 0));
    /* Place an entry PAST a -1 hole (index 5) and verify both test and set find it without duplicating! */
    blob.vehicles[0].id = -1;
    blob.vehicles[5].id = 999;
    blob.vehicles[5].flags = 1u << 2;
    assert(dsf_profile_test_flag(&blob, DSF_PROF_VEHICLES, 999, 2));
    assert(dsf_profile_set_flag(&blob, DSF_PROF_VEHICLES, 999, 3, true));
    assert(blob.vehicles[0].id == -1); /* must NOT duplicate into hole at index 0 */
    assert(dsf_profile_test_flag(&blob, DSF_PROF_VEHICLES, 999, 3));

    int32_t ab_key = dsf_profile_ability_key(4, 2);
    assert(ab_key == 14);
    assert(dsf_profile_set_flag(&blob, DSF_PROF_ABILITIES, ab_key, 2, true));
    assert(dsf_profile_test_flag(&blob, DSF_PROF_ABILITIES, ab_key, 2));

    /* Completed missions counter (0x00509D60) */
    assert(dsf_profile_get_total_missions_completed(&blob) == 0u);
    blob.completed_mission_ids[0] = 101;
    blob.completed_mission_ids[1] = 102;
    blob.completed_mission_ids[2] = 103;
    assert(dsf_profile_get_total_missions_completed(&blob) == 3u);

    /* Challenge split/total times (0x005096C0) — Audit A2-008/A2-009: returns 0.0f if absent + scans past -1 holes */
    assert(dsf_profile_get_challenge_time(&blob, 77) == 0.0f);
    assert(dsf_profile_set_challenge_time(&blob, 77, 42.75f));
    assert(fabsf(dsf_profile_get_challenge_time(&blob, 77) - 42.75f) < 1e-6f);
    blob.challenge_times[0].stat_id = -1;
    blob.challenge_times[10].stat_id = 88;
    blob.challenge_times[10].seconds = 19.25f;
    assert(fabsf(dsf_profile_get_challenge_time(&blob, 88) - 19.25f) < 1e-6f);
    assert(dsf_profile_set_challenge_time(&blob, 88, 17.5f));
    assert(blob.challenge_times[0].stat_id == -1); /* no duplicate across -1 hole */
    assert(fabsf(dsf_profile_get_challenge_time(&blob, 88) - 17.5f) < 1e-6f);
}

static void test_lua_reflection_reconstructions(void) {
    /* Audit A2-001/002/003: func == 0 terminates; upvalue_keys != 0 is closure with upvalues */
    const dsf_ReflectedLuaEntry table[5] = {
        { 0x00E00001u, 0x0065EDD0u, 0x00000000u, 0x00E01000u }, /* plain method */
        { 0x00E00002u, DSF_VA_PROPERTY_NEVER_CALLED, 0x00000000u, 0u }, /* compiled-out stub */
        { 0x00E00003u, 0x00651000u, 0x00DFD670u, 0x00E01020u }, /* closure with .rdata upvalue_keys */
        { 0x00E00004u, 0x00000000u, 0x00000000u, 0u },          /* terminator: non-null name, func == 0! */
        { 0x00E00005u, 0x00652000u, 0x00000000u, 0u }           /* past terminator */
    };

    assert(dsf_lua_classify_reflected_entry(&table[0]) == DSF_LUA_ENTRY_PLAIN_METHOD);
    assert(dsf_lua_classify_reflected_entry(&table[1]) == DSF_LUA_ENTRY_STUB);
    assert(dsf_lua_classify_reflected_entry(&table[2]) == DSF_LUA_ENTRY_CLOSURE_WITH_UPVALUES);
    assert(dsf_lua_classify_reflected_entry(&table[3]) == DSF_LUA_ENTRY_TERMINATOR);
    assert(dsf_lua_count_reflected_table(table, 16) == 3u);

    const dsf_luaL_Reg regs[3] = {
        { 0x00E00100u, 0x00650000u },
        { 0x00E00110u, 0x00650040u },
        { 0u, 0u }
    };
    assert(dsf_lua_count_reg_table(regs, 16) == 2u);
}

static void test_band1_scheduler_and_camera(void) {
    dsf_c11_FrameScheduler sched;
    dsf_sched_init(&sched, 12000000.0); /* 12 MHz QPC -> 120 Hz period = 100,000 ticks */

    uint32_t sim_ticks = 0u;
    uint32_t msg_ticks = 0u;

    /* C11 local callbacks via helper functions defined below? Use static counter structs! */
    dsf_c11_ScheduledTask sim_task;
    dsf_c11_ScheduledTask msg_task;
    memset(&sim_task, 0, sizeof(sim_task));
    memset(&msg_task, 0, sizeof(msg_task));
    sim_task.user = &sim_ticks;
    msg_task.user = &msg_ticks;
    dsf_sched_register_task(&sched, &sim_task, 120.0f);
    dsf_sched_register_task(&sched, &msg_task, 60.0f);
    assert(sim_task.period_ticks == 100000);
    assert(msg_task.period_ticks == 200000);

    /* Advance half a 120 Hz tick -> interp_alpha == 0.5f, next_wait == 50,000 */
    int64_t wait = dsf_sched_dispatch_tasks(&sched, 50000);
    assert(wait == 50000);
    assert(fabsf(dsf_sched_task_interp_alpha(&sched, &sim_task) - 0.5f) < 1e-5f);

    /* SimTimeController dual-factor rate & pause refcount stack */
    dsf_c11_SimTimeController ctrl;
    dsf_sim_time_init(&ctrl, &sched, &sim_task, 120.0f);
    assert(fabsf(dsf_sim_time_get_speed(&ctrl) - 1.0f) < 1e-6f);
    dsf_sim_time_set_speed(&ctrl, 0.5f);
    assert(fabsf(dsf_sim_time_effective_rate(&ctrl) - 0.5f) < 1e-6f);
    assert(sim_task.period_ticks == 200000);
    dsf_sim_time_set_base_scale(&ctrl, 0.5f);
    assert(fabsf(dsf_sim_time_effective_rate(&ctrl) - 0.25f) < 1e-6f);
    assert(sim_task.period_ticks == 400000);

    /* Push nested pauses -> freezes task without clobbering sim_speed */
    dsf_sim_time_push_pause(&ctrl);
    assert(sim_task.is_paused);
    dsf_sim_time_push_pause(&ctrl);
    dsf_sim_time_pop_pause(&ctrl);
    assert(sim_task.is_paused); /* still paused at refcount 1 */
    dsf_sim_time_pop_pause(&ctrl);
    assert(!sim_task.is_paused);
    assert(fabsf(dsf_sim_time_get_speed(&ctrl) - 0.5f) < 1e-6f);

    /* Unregister cleanly */
    dsf_sched_unregister_task(&msg_task);
    dsf_sched_unregister_task(&sim_task);
    assert(sched.sentinel.next == &sched.sentinel);

    /* Camera FOV-scaled near_z (0x005AB730 / 0x005AB930; Audit C1-02: radians, NOT degrees!) & behaviour defaults */
    dsf_Camera cam;
    memset(&cam, 0, sizeof(cam));
    cam.near_z = 0.02f;
    cam.fov_scale_near_z = 0u;
    assert(fabsf(dsf_camera_effective_near_z(&cam, 1.308f) - 0.02f) < 1e-6f);
    cam.fov_scale_near_z = 1u;
    assert(fabsf(dsf_camera_effective_near_z(&cam, 1.4f) - ((56.0f / 1.4f) * 0.02f)) < 1e-5f);
    assert(fabsf(dsf_camera_behaviour_default_near_z(DSF_CAM_BEHAV_VEHICLE_BUMPER) - 0.014f) < 1e-6f);
    assert(fabsf(dsf_camera_behaviour_default_near_z(DSF_CAM_BEHAV_DRIVER_EYE) - 0.0035f) < 1e-6f);
    assert(fabsf(dsf_camera_behaviour_default_near_z(DSF_CAM_BEHAV_BONNET) - 0.0026f) < 1e-6f);

    /* Audit C1-04 regression: register preserves pre-configured speed_scale */
    dsf_c11_ScheduledTask preserved_task;
    memset(&preserved_task, 0, sizeof(preserved_task));
    preserved_task.speed_scale = 0.5f;
    dsf_sched_register_task(&sched, &preserved_task, 60.0f);
    assert(fabsf(preserved_task.speed_scale - 0.5f) < 1e-6f);
    dsf_sched_unregister_task(&preserved_task);
}

static void test_band2_vehicle_helpers(void) {
    dsf_GameVehicle gv;
    memset(&gv, 0, sizeof(gv));
    gv.max_allowed_damage = 0.75f;
    /* Audit C2-01 regression: bit 2 clear still clamps to default 1.0f! */
    assert(fabsf(dsf_gv_clamp_damage(&gv, 1.0f) - 1.0f) < 1e-6f);
    assert(fabsf(dsf_gv_clamp_damage(&gv, 1.5f) - 1.0f) < 1e-6f);
    gv.dirty_flags = 4u; /* bit 2 enables max_allowed_damage cap */
    assert(fabsf(dsf_gv_clamp_damage(&gv, 1.0f) - 0.75f) < 1e-6f);
    assert(fabsf(dsf_gv_clamp_damage(&gv, 0.4f) - 0.4f) < 1e-6f);

    assert(fabsf(dsf_gv_clamp_performance(0.1f) - 0.5f) < 1e-6f);
    assert(fabsf(dsf_gv_clamp_performance(1.3f) - 1.3f) < 1e-6f);
    assert(fabsf(dsf_gv_clamp_performance(5.0f) - 2.0f) < 1e-6f);

    /* 4-seat occupant bitfield (+0x5D4, init 0x0F00) */
    gv.occupant_seat_flags = 0x0F00u | (1u << 4);
    assert(dsf_gv_occupant_is_visible(&gv, 0) && dsf_gv_occupant_is_visible(&gv, 3));
    assert(!dsf_gv_occupant_is_visible(&gv, 4));
    assert(dsf_gv_occupant_has_saved_backup(&gv, 0));
    assert(!dsf_gv_occupant_has_saved_backup(&gv, 1));

    /* 5-bit hide_reason_mask (+0x5D8; Audit C2-02 regression: does NOT touch +0x5ED!) */
    gv.has_valid_towed_render_matrix = 0x77u;
    dsf_gv_set_hide_reason(&gv, 0, true);
    dsf_gv_set_hide_reason(&gv, 2, true);
    assert(gv.hide_reason_mask == 0x05u && gv.has_valid_towed_render_matrix == 0x77u);
    dsf_gv_set_hide_reason(&gv, 0, false);
    assert(gv.hide_reason_mask == 0x04u);
    dsf_gv_set_hide_reason(&gv, 2, false);
    assert(gv.hide_reason_mask == 0x00u && gv.has_valid_towed_render_matrix == 0x77u);

    /* Trailer detach guard (0x008D4290) & Band 2C Replay opcode 0x1C correction */
    dsf_TowingLink link;
    memset(&link, 0, sizeof(link));
    link.is_coupled = 1u;
    assert(!dsf_gv_can_detach_trailer(&link));
    link.is_coupled = 0u;
    assert(dsf_gv_can_detach_trailer(&link));
    assert(strcmp(dsf_replay_vehicle_opcode_name(0x1Cu), "VehicleSetGunTarget") == 0);
}

static void test_band5_felony_state_machine(void) {
    dsf_FelonyChaseState st;
    memset(&st, 0, sizeof(st));
    st.pa_catchup_duration_ticks = 2;
    st.leaving_area_warning_dist_sq = 10000.0f;
    st.chase_area_radius_sq = 22500.0f;
    st.spawn_multiplier = 1.0f;
    st.getaway_helper_ticks = 3;
    st.pending_chaser_deficit = 2;

    st.spawn_timer.min_duration = 2.0f;
    st.spawn_timer.max_duration = 6.0f;
    st.spawn_timer.timer.step_rate = 1.0f;
    dsf_felony_random_scaled_timer_reset(&st.spawn_timer, 0.0f, true); /* duration = 2.0f */
    assert(fabsf(st.spawn_timer.timer.duration - 2.0f) < 1e-6f && st.spawn_timer.timer.is_paused == 0u);

    st.cant_escape_timer.duration = 1.0f;
    st.cant_escape_timer.remaining = 1.0f;
    st.cant_escape_timer.step_rate = 1.0f;
    st.cant_escape_timer.is_paused = 0u;

    st.escape_timer.duration = 2.0f;
    st.escape_timer.step_rate = 1.0f;
    dsf_felony_timer_reset_paused(&st.escape_timer);

    st.leaving_area_timer.duration = 2.0f;
    st.leaving_area_timer.step_rate = 1.0f;
    dsf_felony_timer_reset_paused(&st.leaving_area_timer);

    /* Step 1: PA==1.0 triggers PA catchup window, spawn timer expires (2*1.0=2.0), cant_escape expires -> can_escape=1, escape starts */
    uint32_t ev = 0u;
    assert(dsf_felony_chase_step(&st, 0.2f, false, 0, 1.0f, 0.5f, &ev) == DSF_CHASE_CONTINUE);
    assert((ev & DSF_CHASE_EVT_PA_WINDOW_STARTED) != 0u);
    assert((ev & DSF_CHASE_EVT_SPAWN_CHASER) != 0u);
    assert((ev & DSF_CHASE_EVT_ESCAPING_STARTED) != 0u);
    assert(st.pending_chaser_deficit == 1);
    assert(fabsf(st.spawn_timer.timer.duration - 4.0f) < 1e-6f); /* 0.5 * (6-2) + 2 */
    assert(fabsf(st.escape_timer.remaining - 1.0f) < 1e-6f);

    /* Area step: leaving chase area pauses escape_timer and starts leaving_area_timer */
    assert(dsf_felony_chase_area_step(&st, 30000.0f, 0, 4, false, &ev) == DSF_CHASE_CONTINUE);
    assert((ev & DSF_CHASE_EVT_LEAVING_AREA_WARNING) != 0u);
    assert((ev & DSF_CHASE_EVT_LEAVING_AREA_STARTED) != 0u);
    assert((ev & DSF_CHASE_EVT_ESCAPING_STOPPED) != 0u);
    assert(st.escape_timer.is_paused == 1u);

    /* Return inside area -> resumes escape_timer */
    assert(dsf_felony_chase_area_step(&st, 5000.0f, 0, 4, false, &ev) == DSF_CHASE_CONTINUE);
    assert((ev & DSF_CHASE_EVT_LEAVING_AREA_STOPPED) != 0u);
    assert((ev & DSF_CHASE_EVT_ESCAPING_STARTED) != 0u);
    assert(st.escape_timer.is_paused == 0u);

    /* Next chase step expires escape_timer -> DSF_CHASE_END_TARGET_ESCAPED */
    assert(dsf_felony_chase_step(&st, 0.2f, false, 0, 0.0f, 0.0f, &ev) == DSF_CHASE_END_TARGET_ESCAPED);

    /* Target wrecked short-circuits immediately */
    assert(dsf_felony_chase_step(&st, 1.0f, false, 1, 0.0f, 0.0f, &ev) == DSF_CHASE_END_TARGET_WRECKED);

    /* Audit C5-01 regression: zero-duration timer is NOT full (0.0f/0.0f = NaN -> false) */
    dsf_FelonyTimer zero_t;
    memset(&zero_t, 0, sizeof(zero_t));
    assert(!dsf_felony_timer_is_full(&zero_t));
}

static void test_band6_profile_and_aibt(void) {
    /* Band 6A + Audit C6-01/C6-02 regressions: IDLE == 3, Section 3 runtime_flag & Section 7 Unix-epoch DateTimes */
    assert(DSF_PROF_IO_UNINITIALIZED == 0 && DSF_PROF_IO_IDLE == 3);
    static dsf_ProfileBlob pblob;
    dsf_profile_init_defaults(&pblob);
    assert(pblob.s3_controllers[0x3C] == 1u && pblob.s3_controllers[0x7C] == 1u);
    dsf_ProfileDateTime s7_dt;
    memcpy(&s7_dt, pblob.s7_data + 0x100u, sizeof(s7_dt));
    assert(s7_dt.year == 1970u && s7_dt.month == 1u && s7_dt.day == 1u && s7_dt.day_of_week == 4u);

    assert(dsf_profile_is_bonus_challenge_id(76));
    assert(dsf_profile_is_bonus_challenge_id(172));
    assert(!dsf_profile_is_bonus_challenge_id(77));
    dsf_ProfileDateTime dt;
    dsf_profile_datetime_init_epoch(&dt);
    assert(dt.year == 1970u && dt.month == 1u && dt.day == 1u && dt.day_of_week == 4u && dt.millisecond == 0u);

    /* Band 6B + Audit C6-16 regression: stateful 1-child-per-tick AIBTSelector_Tick (0x00467F40) */
    dsf_c11_AIBTSelectorState sel_st = { 0u, 3u };
    assert(dsf_aibt_selector_step(&sel_st, DSF_AIBT_FAILURE) == DSF_AIBT_RUNNING && sel_st.active_child == 1u);
    assert(dsf_aibt_selector_step(&sel_st, DSF_AIBT_FAILURE) == DSF_AIBT_RUNNING && sel_st.active_child == 2u);
    assert(dsf_aibt_selector_step(&sel_st, DSF_AIBT_FAILURE) == DSF_AIBT_FAILURE && sel_st.active_child == 3u);
    sel_st.active_child = 0u;
    assert(dsf_aibt_selector_step(&sel_st, DSF_AIBT_SUCCESS) == DSF_AIBT_SUCCESS);

    /* Band 6B: Packed 16-bit AIRoadHandle & ActiveLife BT combinators */
    dsf_AIRoadHandle null_h = dsf_ai_road_handle_pack(DSF_AI_ROAD_NULL_INDEX, 0u);
    assert(dsf_ai_road_handle_is_null(null_h));
    dsf_AIRoadHandle h = dsf_ai_road_handle_pack(1234u, 2u);
    assert(!dsf_ai_road_handle_is_null(h));
    assert(dsf_ai_road_handle_index(h) == 1234u && dsf_ai_road_handle_carriageway(h) == 2u);

    const dsf_AIBTStatus seq_ok[3]  = { DSF_AIBT_SUCCESS, DSF_AIBT_SUCCESS, DSF_AIBT_SUCCESS };
    const dsf_AIBTStatus seq_run[3] = { DSF_AIBT_SUCCESS, DSF_AIBT_RUNNING, DSF_AIBT_FAILURE };
    const dsf_AIBTStatus sel_ok[3]  = { DSF_AIBT_FAILURE, DSF_AIBT_SUCCESS, DSF_AIBT_FAILURE };
    assert(dsf_aibt_eval_sequence(seq_ok, 3) == DSF_AIBT_SUCCESS);
    assert(dsf_aibt_eval_sequence(seq_run, 3) == DSF_AIBT_RUNNING);
    assert(dsf_aibt_eval_selector(sel_ok, 3) == DSF_AIBT_SUCCESS);
    assert(dsf_aibt_eval_negate(DSF_AIBT_SUCCESS) == DSF_AIBT_FAILURE);
    assert(dsf_aibt_eval_negate(DSF_AIBT_RUNNING) == DSF_AIBT_RUNNING);
    assert(dsf_aibt_eval_ignore_failure(DSF_AIBT_FAILURE) == DSF_AIBT_SUCCESS);
}

static void test_campaign_d_engine_core(void) {
    /* 1. ByteSwap_StructByFormat (0x00859640, TU-25): exact 44-byte ReplayVehicleSample "tttttttttssbbbb" */
    uint8_t rec[44];
    for (size_t i = 0; i < sizeof(rec); ++i) {
        rec[i] = (uint8_t)i;
    }
    assert(dsf_byteswap_struct_by_format(rec, sizeof(rec), "tttttttttssbbbb", 1u) == 44u);
    assert(rec[0] == 3u && rec[1] == 2u && rec[2] == 1u && rec[3] == 0u);
    assert(rec[36] == 37u && rec[37] == 36u && rec[38] == 39u && rec[39] == 38u);
    assert(rec[40] == 40u && rec[43] == 43u); /* 'b' untouched */
    /* Round-trip restores exact bytes */
    assert(dsf_byteswap_struct_by_format(rec, sizeof(rec), "tttttttttssbbbb", 1u) == 44u);
    for (size_t i = 0; i < sizeof(rec); ++i) {
        assert(rec[i] == (uint8_t)i);
    }
    /* 'v' (16B) + 's'*4 (8B) + 't'*2 (8B) == 0x20B (VehicleZapFlash "ttvssss") */
    uint8_t zap_ev[32];
    for (size_t i = 0; i < sizeof(zap_ev); ++i) zap_ev[i] = (uint8_t)(0xA0u + i);
    assert(dsf_byteswap_struct_by_format(zap_ev, 30u, "ttvssss", 1u) == 0u);
    /* Audit E0 D4-01 regression: truncated call MUST NOT mutate zap_ev[0..3]! */
    assert(zap_ev[0] == 0xA0u && zap_ev[3] == 0xA3u);
    assert(dsf_byteswap_struct_by_format(zap_ev, sizeof(zap_ev), "ttvssss", 1u) == 32u);

    /* 2. CollisionDamageCurve & Inverse (0x0089E9B0 / 0x0089EA40, TU-26) + Audit D4-02 knee==0 consistency */
    assert(dsf_collision_damage_curve(2.0f, 3.0f, 1.0f, 0.5f) == 0.0f);
    float d_lin = dsf_collision_damage_curve(10.0f, 2.0f, 1.0f, 0.5f);
    assert(fabsf(dsf_collision_damage_inverse(d_lin, 1.0f, 0.5f) - 10.0f) < 1e-3f);
    float d_quad = dsf_collision_damage_curve(25.0f, 2.0f, 1.0f, 0.5f);
    assert(fabsf(dsf_collision_damage_inverse(d_quad, 1.0f, 0.5f) - 25.0f) < 1e-3f);
    float d_k0 = dsf_collision_damage_curve(10.0f, 2.0f, 0.0f, 0.5f);
    assert(fabsf(dsf_collision_damage_inverse(d_k0, 0.0f, 0.5f) - 10.0f) < 1e-3f);

    /* 3. framework_random LFG(17, 5, +) (0x00866260, TU-26) + Audit D4-04 bounds guard */
    dsf_c11_Lfg17State rng;
    rng.index = -1;
    assert(dsf_lfg17_next_u32(&rng) == 0u);
    rng.index = 17;
    assert(dsf_lfg17_next_u32(&rng) == 0u);
    rng.index = 0;
    for (uint32_t i = 0; i < 17u; ++i) {
        rng.state[i] = i + 1u;
    }
    /* Step 1: index wraps 0 -> 16; tap = (16+5)%17 = 4 -> state[16] = 17 + 5 = 22 */
    assert(dsf_lfg17_next_u32(&rng) == 22u && rng.index == 16);
    /* Step 2: index 16 -> 15; tap = (15+5)%17 = 3 -> state[15] = 16 + 4 = 20 */
    assert(dsf_lfg17_next_u32(&rng) == 20u && rng.index == 15);
}

static void test_campaign_e_codecs(void) {
    /* 1. Reflections pre-inverted IEEE 802.3 CRC-32 (0x00BA6DE0 / 0x00BA6E10, table 0x00E97C20) */
    const uint8_t check_vec[] = "123456789";
    uint32_t c = dsf_crc32_reflections(check_vec, 9u, 0u);
    assert(c == 0xCBF43926u);
    assert(dsf_crc32_folded16(check_vec, 9u, 0u) == ((0xCBF43926u >> 16) ^ 0xCBF43926u));
    const uint8_t dsf_vec[] = "DriverSF";
    assert(dsf_crc32_reflections(dsf_vec, 8u, 0u) == 0xBFCFC8BCu);

    /* 2. MmDk 28-bit nibble hierarchical RTTI (MmDk_TypeId_IsDerivedFrom @ 0x006D3FE0)
     * Depth in top 4 bits is 0-based: depth 0 matches low 1 nibble (mask 0xF),
     * depth 1 matches low 2 nibbles (mask 0xFF), depth 2 matches low 3 nibbles (mask 0xFFF). */
    uint32_t base_d0   = (0u << 28) | 0x00000003u; /* depth 0, path [3] */
    uint32_t child_d1  = (1u << 28) | 0x000000A3u; /* depth 1, path [3, A] */
    uint32_t child_d2  = (2u << 28) | 0x000005A3u; /* depth 2, path [3, A, 5] */
    uint32_t sibling   = (1u << 28) | 0x000000B3u; /* depth 1, path [3, B] */
    assert(dsf_mmdk_typeid_is_derived_from(child_d1, base_d0));
    assert(dsf_mmdk_typeid_is_derived_from(child_d2, base_d0));
    assert(dsf_mmdk_typeid_is_derived_from(child_d2, child_d1));
    assert(!dsf_mmdk_typeid_is_derived_from(sibling, child_d1));
    assert(dsf_mmdk_typeid_is_derived_from(sibling, base_d0));

    /* 3. NetBitStream 64-bit sliding window (0x004EDF70 / 0x004EDFD0) across word boundaries */
    uint32_t words[8];
    dsf_c11_NetBitStream bs;
    dsf_netbitstream_init(&bs, words, 8u);
    assert(dsf_netbitstream_write_bits(&bs, 0x15u, 5u));
    assert(dsf_netbitstream_write_bits(&bs, 0xBEEFu, 16u));
    assert(dsf_netbitstream_write_bits(&bs, 0x123456u, 21u)); /* crosses 32-bit word boundary */
    assert(dsf_netbitstream_write_bits(&bs, 0xDEADBEEFu, 32u));
    assert(bs.total_bits_written == 74u);

    uint32_t v1 = 0u, v2 = 0u, v3 = 0u, v4 = 0u;
    assert(dsf_netbitstream_read_bits(&bs, 5u, &v1) && v1 == 0x15u);
    assert(dsf_netbitstream_read_bits(&bs, 16u, &v2) && v2 == 0xBEEFu);
    assert(dsf_netbitstream_read_bits(&bs, 21u, &v3) && v3 == 0x123456u);
    assert(dsf_netbitstream_read_bits(&bs, 32u, &v4) && v4 == 0xDEADBEEFu);
    /* Bounds guard rejects 0-bit, >32-bit, or overflow writes */
    assert(!dsf_netbitstream_write_bits(&bs, 1u, 0u));
    assert(!dsf_netbitstream_write_bits(&bs, 1u, 33u));

    /* 4. IMA-ADPCM 4-bit block decoder (0x004A1530, tables 0x00F033D8 / 0x00F03418) */
    const uint8_t adpcm_in[8] = { 0x70u, 0x70u, 0xF8u, 0x00u, 0x42u, 0x31u, 0x89u, 0x10u };
    int16_t pcm[16];
    dsf_c11_ImaAdpcmState ast = { 0, 0u, 0u, 16 };
    size_t decoded = dsf_ima_adpcm_decode_block(adpcm_in, sizeof(adpcm_in), &ast, pcm, 16u);
    assert(decoded == 16u);
    /* Sample 0: code=7 -> step_idx 1+8=9 (step 17), diff=(7*8>>2)+(8>>3)=14+1=15 */
    assert(pcm[0] == 15);
    assert(ast.step_index <= 88u);
}

int main(void) {
    test_zap_reconstructions();
    test_replay_reconstructions();
    test_profile_reconstructions();
    test_lua_reflection_reconstructions();
    test_band1_scheduler_and_camera();
    test_band2_vehicle_helpers();
    test_band5_felony_state_machine();
    test_band6_profile_and_aibt();
    test_campaign_d_engine_core();
    test_campaign_e_codecs();
    printf("test_reconstructions: ALL Wave 2, Campaign C, D & E C11 unit tests PASSED!\n");
    return 0;
}
