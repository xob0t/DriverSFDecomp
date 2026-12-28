#ifndef DSF_RE_RECONSTRUCTIONS_H
#define DSF_RE_RECONSTRUCTIONS_H

/*
 * Standalone C11 reference reconstructions of deterministic Driver: San Francisco
 * (PC 1.04) native routines verified by static decompilation in Waves 1-2.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "dsf_types.h"
#include "LuaReflection.h"
#include "GameVehicle.h"
#include "ZapController.h"
#include "ReplayAndProfile.h"
#include "CameraAndScheduler.h"

#ifdef __cplusplus
extern "C" {
#endif

/* =========================================================================
 * P1: Shift / Zap & CityLock Reconstructions (src/dsf_zap.c)
 * ========================================================================= */

/* Mirrors cameraMode string switch in LuaWrap_zapcontroller_zapFromIntoVehicle (0x0065F470) */
dsf_ZapCameraMode dsf_zap_camera_mode_from_str(const char *s);

/* Mirrors ZapTargetSelector_GetTarget (0x007C28E0) */
ptr32_t dsf_zap_get_target(const dsf_ZapTargetSelector *sel);

/* Mirrors long-distance threshold check (> 90000.0f) in ZapTransitionMgr_ZapFromIntoVehicle (0x007C2280) */
bool dsf_zap_is_long_distance(const dsf_vec3f *a, const dsf_vec3f *b);

/* Mirrors ZapShieldZoneMgr_IsPointZappable (0x007B1090): 3D Euclidean sphere exclusion */
bool dsf_zap_shield_is_point_zappable(const dsf_ZapShieldZoneMgr *zone, float x, float y, float z);

/* Mirrors marker scale vector in ZapShieldZoneMgr_Create/UpdateRadius (0x007B1570 / 0x007B16B0) */
dsf_vec4f dsf_zap_shield_visual_scale(const dsf_ZapShieldZoneMgr *zone);

/* Mirrors ZapTimeController::Update (0x007BDA60) + ApplySpeed (0x007BD970) */
float dsf_zap_time_update_desired_speed(dsf_ZapTimeController *tc, int32_t current_level, int32_t requested_level);

/* Mirrors CityLockManager_InsideLockedArea (0x007D2180) */
bool dsf_city_lock_is_point_permitted(const dsf_CityLockManager *clm);

/* Mirrors transition task selection in PlayerZapTransition_Dispatch (0x007C2140) */
dsf_ZapTransitionTaskClassId dsf_zap_select_transition_task_class(int32_t from_level, int32_t to_level);

/* Band 3C + Audit C3-08: Transition curve equations (0x007C5410 / 0x007C5A80 / 0x007C67D0) & spool range check (0x007C84E0) */
float dsf_zap_curve_enter_level5(float elapsed_sec); /* 1 - (1 - t/2.0)^2 */
float dsf_zap_curve_leave_level5(float elapsed_sec); /* (t/2.5)^2 */
float dsf_zap_curve_leave_level0(float norm_t);      /* t^8 */
dsf_ZapSpoolRangeClass dsf_zap_classify_spool_distance(float dist_sq, float cell_size);

/* =========================================================================
 * P4: Replay Stream v0x25 Codec & Event Framing (src/dsf_replay.c)
 * ========================================================================= */

typedef enum dsf_ReplayStatus {
    DSF_REPLAY_OK                 = 0,
    DSF_REPLAY_ERR_NULL           = -1,
    DSF_REPLAY_ERR_TRUNCATED      = -2,
    DSF_REPLAY_ERR_BAD_VERSION    = -3,
    DSF_REPLAY_ERR_NO_SEEK_POINTS = -4,
    DSF_REPLAY_ERR_TOO_MANY_SEEKS = -5,
    DSF_REPLAY_ERR_BAD_END_OFFSET = -6,
    DSF_REPLAY_ERR_BAD_BLOCK      = -7
} dsf_ReplayStatus;

/* Initializes a fresh little-endian v0x25 0x8000-byte header page (0x00747000) */
void dsf_replay_header_init(dsf_ReplayHeaderPage *hdr);

/* Parses & validates a raw 0x8000-byte header page (supports LE PC & BE console byte-swap) */
dsf_ReplayStatus dsf_replay_header_parse(
    const uint8_t *raw_page,
    size_t raw_len,
    bool for_playback,
    dsf_ReplayHeaderPage *out_hdr,
    bool *out_was_big_endian
);

/* Finds the index of the latest seek point with time_key <= target_time, or -1 if none */
int32_t dsf_replay_find_seek_point(const dsf_ReplayHeaderPage *hdr, float target_time);

/* Reads an 8-byte ZLib compressed block header (PC 1.04 0x0073F2D0 / 0x0073F600 always read LE) */
dsf_ReplayStatus dsf_replay_block_header_read(
    const uint8_t *buf,
    size_t remaining,
    bool is_big_endian,
    dsf_ReplayBlockHeader *out_blk
);

/* Writes a 16-byte event envelope + payload into dst (0x007467D0); returns bytes written or 0 on overflow */
size_t dsf_replay_event_write(
    uint8_t *dst,
    size_t dst_cap,
    uint16_t client_id,
    bool is_keyframe,
    float timestamp,
    const uint8_t *payload,
    uint32_t payload_size
);

/* Reads a 16-byte event envelope + validates payload bounds; returns total consumed bytes or 0 on error */
size_t dsf_replay_event_read(
    const uint8_t *src,
    size_t src_len,
    dsf_ReplayEventEnvelope *out_env,
    const uint8_t **out_payload
);

/* Vehicle event opcode table from ReplayVehicleEventClient_ApplyEvent (0x00755140) */
bool dsf_replay_vehicle_opcode_is_valid(uint32_t opcode);
const char *dsf_replay_vehicle_opcode_name(uint32_t opcode);
uint32_t dsf_replay_vehicle_opcode_min_payload(uint32_t opcode);
bool dsf_replay_vehicle_opcode_is_gated(uint32_t opcode);

/* Band 4: Event client IDs (0..10), Director speed presets (0..5), and 44B vehicle sample helper */
const char *dsf_replay_client_name(uint16_t client_id);
float dsf_replay_speed_preset_multiplier(uint8_t preset);
bool dsf_replay_vehicle_sample_is_teleport_cut(const dsf_ReplayVehicleSample *sample);

/* =========================================================================
 * P4: Profile Blob (0x4CF8 Bytes) Validator & Accessors (src/dsf_profile.c)
 * ========================================================================= */

typedef enum dsf_ProfileTableKind {
    DSF_PROF_VEHICLES     = 0, /* 304 entries @ +0x00E0 (0x00507D30) */
    DSF_PROF_GARAGES      = 1, /*  10 entries @ +0x0A60 (0x00507E40) */
    DSF_PROF_ABILITIES    = 2, /*  30 entries @ +0x0AB0 (0x00507FE0) */
    DSF_PROF_MISSIONS     = 3, /* 180 entries @ +0x0BA0 (0x00508100) */
    DSF_PROF_DARES        = 4, /*  80 entries @ +0x1140 (0x00508250) */
    DSF_PROF_CHALLENGES   = 5, /* 100 entries @ +0x13C0 (0x005083B0) */
    DSF_PROF_COLLECTABLES = 6  /* 130 entries @ +0x16E0 (0x00508510) */
} dsf_ProfileTableKind;

/* Initializes a default 0x4CF8-byte profile blob (0x00507500 / 0x00508760 / 0x0050A790) */
void dsf_profile_init_defaults(dsf_ProfileBlob *blob);

/* Mirrors ProfileBlob_ValidateSentinels (0x00503B50): checks all 10 0x278A106F sentinels */
bool dsf_profile_validate_sentinels(const dsf_ProfileBlob *blob, int32_t *out_failed_index);

/* Mirrors full load validation (0x00503B50 + 0x00505A10 version==1 check) */
bool dsf_profile_validate_blob(const uint8_t *raw_bytes, size_t len, int32_t *out_failed_sentinel);

/* Ability composite key used by 0x00507FE0: ability_id * 3 + ability_level */
int32_t dsf_profile_ability_key(int32_t ability_id, int32_t ability_level);

/* Mirrors Profile_Test*Flag (0x00507D30..0x00508510) & mutating counterpart */
bool dsf_profile_test_flag(const dsf_ProfileBlob *blob, dsf_ProfileTableKind table, int32_t id, uint32_t bit);
bool dsf_profile_set_flag(dsf_ProfileBlob *blob, dsf_ProfileTableKind table, int32_t id, uint32_t bit, bool value);

/* Mirrors Profile_GetTotalMissionsCompleted (0x00509D60) */
uint32_t dsf_profile_get_total_missions_completed(const dsf_ProfileBlob *blob);

/* Mirrors Profile_GetChallengeTimeStat (0x005096C0: full 500-slot scan, returns 0.0f if absent) & setter (0x0050ACE0) */
float dsf_profile_get_challenge_time(const dsf_ProfileBlob *blob, int32_t stat_id);
bool dsf_profile_set_challenge_time(dsf_ProfileBlob *blob, int32_t stat_id, float seconds);

/* Band 6A: New Game+ preserved bonus/Uplay challenge IDs (0x00508AE0) & Section 7 Unix epoch init (0x005073A0) */
bool dsf_profile_is_bonus_challenge_id(int32_t challenge_id);
void dsf_profile_datetime_init_epoch(dsf_ProfileDateTime *dt);

/* =========================================================================
 * Wave 1: Reflections Lua Reflection Entry Parser (src/dsf_lua_reflection.c)
 * ========================================================================= */

#define DSF_VA_PROPERTY_NEVER_CALLED 0x006754A0u

/* Audit A2-001 / A2-002 / A2-003: verified directly against 0x0063EB80 */
typedef enum dsf_ReflectedEntryKind {
    DSF_LUA_ENTRY_TERMINATOR           = 0, /* func == 0 (+0x04) terminates table */
    DSF_LUA_ENTRY_STUB                 = 1, /* func == 0x006754A0 (PropertyNeverCalled) */
    DSF_LUA_ENTRY_PLAIN_METHOD         = 2, /* upvalue_keys == 0 (+0x08) */
    DSF_LUA_ENTRY_CLOSURE_WITH_UPVALUES= 3  /* upvalue_keys != 0 (+0x08 const char* const* in .rdata) */
} dsf_ReflectedEntryKind;

dsf_ReflectedEntryKind dsf_lua_classify_reflected_entry(const dsf_ReflectedLuaEntry *entry);
size_t dsf_lua_count_reg_table(const dsf_luaL_Reg *table, size_t max_entries);
size_t dsf_lua_count_reflected_table(const dsf_ReflectedLuaEntry *table, size_t max_entries);

/* =========================================================================
 * Campaign C Band 1: 64-bit QPC FrameScheduler, SimTime & Camera (src/dsf_scheduler.c)
 * ========================================================================= */

typedef struct dsf_c11_ScheduledTask dsf_c11_ScheduledTask;
typedef void (*dsf_task_on_tick_fn)(dsf_c11_ScheduledTask *task, void *user);
typedef void (*dsf_task_on_advance_fn)(dsf_c11_ScheduledTask *task, int64_t step_ticks, void *user);
typedef void (*dsf_pause_event_fn)(uint32_t event_id, void *user);

struct dsf_c11_ScheduledTask {
    dsf_c11_ScheduledTask *next;
    dsf_c11_ScheduledTask *prev;
    int64_t                remaining_ticks;
    int64_t                period_ticks;
    bool                   is_paused;
    float                  base_rate_hz;
    float                  speed_scale;
    dsf_task_on_tick_fn    on_tick;
    dsf_task_on_advance_fn on_advance;
    void                  *user;
};

typedef struct dsf_c11_FrameScheduler {
    dsf_c11_ScheduledTask sentinel;
    float                 qpc_freq_float;
} dsf_c11_FrameScheduler;

typedef struct dsf_c11_SimTimeController {
    float                   sim_speed;
    float                   base_rate_scale;
    uint32_t                pause_refcount;
    dsf_c11_FrameScheduler *scheduler;
    dsf_c11_ScheduledTask  *sim_task;
    dsf_pause_event_fn      on_pause_event;
    void                   *user;
} dsf_c11_SimTimeController;

void dsf_sched_init(dsf_c11_FrameScheduler *sched, double qpc_freq_hz);
void dsf_sched_register_task(dsf_c11_FrameScheduler *sched, dsf_c11_ScheduledTask *task, float rate_hz);
void dsf_sched_unregister_task(dsf_c11_ScheduledTask *task);
void dsf_sched_pause_task(dsf_c11_ScheduledTask *task, bool paused);
void dsf_sched_set_task_frequency(const dsf_c11_FrameScheduler *sched, dsf_c11_ScheduledTask *task, float hz);
float dsf_sched_task_interp_alpha(const dsf_c11_FrameScheduler *sched, const dsf_c11_ScheduledTask *task);
int64_t dsf_sched_dispatch_tasks(dsf_c11_FrameScheduler *sched, int64_t budget_ticks);

void dsf_sim_time_init(dsf_c11_SimTimeController *ctrl, dsf_c11_FrameScheduler *sched, dsf_c11_ScheduledTask *sim_task, float base_hz);
float dsf_sim_time_get_speed(const dsf_c11_SimTimeController *ctrl);
float dsf_sim_time_effective_rate(const dsf_c11_SimTimeController *ctrl);
void dsf_sim_time_set_speed(dsf_c11_SimTimeController *ctrl, float speed);
void dsf_sim_time_set_base_scale(dsf_c11_SimTimeController *ctrl, float scale);
void dsf_sim_time_push_pause(dsf_c11_SimTimeController *ctrl);
void dsf_sim_time_pop_pause(dsf_c11_SimTimeController *ctrl);

/* Mirrors Camera_GetEffectiveNearZ (0x005AB730) & Camera_UpdateMatrices (0x005AB930): (56.0f / fov_radians) * near_z (C1-02) */
float dsf_camera_effective_near_z(const dsf_Camera *cam, float fov_radians);
float dsf_camera_behaviour_default_near_z(dsf_CameraBehaviourType behaviour);

/* =========================================================================
 * Campaign C Band 2: GameVehicle Core Deterministic Helpers (src/dsf_vehicle.c)
 * ========================================================================= */

float dsf_gv_clamp_damage(const dsf_GameVehicle *gv, float requested_damage);
float dsf_gv_clamp_performance(float perf_sum);
bool dsf_gv_occupant_is_visible(const dsf_GameVehicle *gv, uint32_t seat_idx);
bool dsf_gv_occupant_has_saved_backup(const dsf_GameVehicle *gv, uint32_t seat_idx);
void dsf_gv_set_hide_reason(dsf_GameVehicle *gv, uint8_t reason_bit, bool hidden);
bool dsf_gv_can_detach_trailer(const dsf_TowingLink *link);

/* =========================================================================
 * Campaign C Band 5: Felony Timers & FelonyChase State Machine (src/dsf_felony.c)
 * ========================================================================= */

typedef struct dsf_FelonyChaseState {
    float                       escape_time;
    int32_t                     pa_catchup_duration_ticks;
    float                       leaving_area_warning_dist_sq;
    float                       chase_area_radius_sq;
    int32_t                     is_mission_or_custom;
    float                       spawn_multiplier;
    dsf_FelonyRandomScaledTimer spawn_timer;
    dsf_FelonyTimer             leaving_area_timer;
    dsf_FelonyTimer             escape_timer;
    dsf_FelonyTimer             cant_escape_timer;
    float                       prev_player_dist_sq;
    int32_t                     pending_chaser_deficit;
    int32_t                     active_chasers_in_sight;
    int32_t                     catchup_window_ticks;
    int32_t                     getaway_helper_ticks;
    bool8_t                     can_escape;
} dsf_FelonyChaseState;

bool dsf_felony_timer_is_full(const dsf_FelonyTimer *t);
void dsf_felony_timer_reset_paused(dsf_FelonyTimer *t);
void dsf_felony_timer_tick(dsf_FelonyTimer *t);
void dsf_felony_scaled_timer_tick(dsf_FelonyScaledTimer *t, float multiplier);
void dsf_felony_random_scaled_timer_reset(dsf_FelonyRandomScaledTimer *rt, float unit_rand_0_1, bool auto_resume);
dsf_FelonyChaseResult dsf_felony_chase_step(
    dsf_FelonyChaseState *s,
    float target_damage,
    bool all_chasers_wrecked,
    int32_t chasers_in_sight,
    float player_analysis_ch2,
    float spawn_rand_0_1,
    uint32_t *out_events
);
dsf_FelonyChaseResult dsf_felony_chase_area_step(
    dsf_FelonyChaseState *s,
    float player_dist_sq,
    int32_t requested_zap_level,
    int32_t zap_level_four,
    bool player_in_any_chaser,
    uint32_t *out_events
);

/* =========================================================================
 * Campaign C Band 6B: ActiveLife Behaviour Tree & AIRoadHandle (src/dsf_ai_bt.c)
 * ========================================================================= */

dsf_AIRoadHandle dsf_ai_road_handle_pack(uint16_t road_index, uint8_t carriageway);
uint16_t dsf_ai_road_handle_index(dsf_AIRoadHandle h);
uint8_t dsf_ai_road_handle_carriageway(dsf_AIRoadHandle h);
bool dsf_ai_road_handle_is_null(dsf_AIRoadHandle h);

/* Pure combinator helpers + Audit C6-16 stateful 1-child-per-tick AIBTSelector_Tick (0x00467F40) */
typedef struct dsf_c11_AIBTSelectorState {
    uint32_t active_child;
    uint32_t child_count;
} dsf_c11_AIBTSelectorState;

dsf_AIBTStatus dsf_aibt_selector_step(dsf_c11_AIBTSelectorState *st, dsf_AIBTStatus active_child_result);
dsf_AIBTStatus dsf_aibt_eval_sequence(const dsf_AIBTStatus *child_results, size_t count);
dsf_AIBTStatus dsf_aibt_eval_selector(const dsf_AIBTStatus *child_results, size_t count);
dsf_AIBTStatus dsf_aibt_eval_negate(dsf_AIBTStatus child);
dsf_AIBTStatus dsf_aibt_eval_ignore_failure(dsf_AIBTStatus child);

/* =========================================================================
 * Campaign D Wave D2/D3: Endian Format Swap, Collision Curve & LFG17 PRNG (src/dsf_engine_core.c)
 * ========================================================================= */

typedef struct dsf_c11_Lfg17State {
    int32_t  index;
    uint32_t state[17];
} dsf_c11_Lfg17State;

/* Mirrors ByteSwap_StructByFormat (0x00859640, TU-25) */
size_t dsf_byteswap_struct_by_format(uint8_t *buf, size_t buf_len, const char *fmt, uint32_t count);

/* Mirrors VehicleCollisionConfigMgr::EvaluateDamageCurve / InvertDamageCurve (0x0089E9B0 / 0x0089EA40, TU-26) */
float dsf_collision_damage_curve(float speed_mps, float min_speed_mps, float knee_scaled, float damage_scale);
float dsf_collision_damage_inverse(float damage, float knee_scaled, float damage_scale);

/* Mirrors framework_random LFG(17, 5, +) PRNG (0x00866260, TU-26) */
uint32_t dsf_lfg17_next_u32(dsf_c11_Lfg17State *rng);

/* =========================================================================
 * Campaign E: Reflections CRC32, MmDk Nibble RTTI, NetBitStream & IMA-ADPCM (src/dsf_codecs.c)
 * ========================================================================= */

typedef struct dsf_c11_NetBitStream {
    uint32_t *words;
    size_t    word_capacity;
    uint32_t  write_bit_in_word;
    uint32_t  read_bit_in_word;
    size_t    write_word_index;
    size_t    read_word_index;
    uint32_t  total_bits_written;
} dsf_c11_NetBitStream;

typedef struct dsf_c11_ImaAdpcmState {
    int16_t  predictor;
    uint8_t  step_index;
    uint8_t  _pad;
    int32_t  sample_count;
} dsf_c11_ImaAdpcmState;

/* Mirrors Hash_ComputeCrc32 / Hash_ComputeCrc32Folded16 (0x00BA6DE0 / 0x00BA6E10, table 0x00E97C20) */
uint32_t dsf_crc32_reflections(const uint8_t *data, size_t len, uint32_t seed);
uint32_t dsf_crc32_folded16(const uint8_t *data, size_t len, uint32_t seed);

/* Mirrors MmDk_TypeId_IsDerivedFrom (0x006D3FE0, TU-15_p02) */
bool dsf_mmdk_typeid_is_derived_from(uint32_t derived_id, uint32_t base_id);

/* Mirrors NetBitStream_WriteBits / NetBitStream_ReadBits (0x004EDF70 / 0x004EDFD0, TU-04_p09) */
void dsf_netbitstream_init(dsf_c11_NetBitStream *bs, uint32_t *words, size_t word_capacity);
bool dsf_netbitstream_write_bits(dsf_c11_NetBitStream *bs, uint32_t value, uint32_t bit_count);
bool dsf_netbitstream_read_bits(dsf_c11_NetBitStream *bs, uint32_t bit_count, uint32_t *out_value);

/* Mirrors ImaAdpcm_DecodeBuffer (0x004A1530 / 0x00708980, tables 0x00F033D8 & 0x00F03418) */
size_t dsf_ima_adpcm_decode_block(
    const uint8_t *in_bytes,
    size_t in_size,
    dsf_c11_ImaAdpcmState *state,
    int16_t *out_pcm,
    size_t out_capacity
);

#ifdef __cplusplus
}
#endif

#endif /* DSF_RE_RECONSTRUCTIONS_H */
