#ifndef DSF_RE_FELONY_AND_SIM_H
#define DSF_RE_FELONY_AND_SIM_H

/*
 * Typed layouts for the 64-bit QPC discrete-event FrameScheduler (dsf_ScheduledTask),
 * SimClock120Hz, AI pathfinder/driving params, FelonyTimer, and FelonyChase/FelonyGetaway
 * chasers in Driver: San Francisco (PC 1.04).
 *
 * Verified statically via Phase 3 + Wave 2b P2/P3 decompilations + Campaign A Audit A3.
 */

#include "dsf_types.h"

#define DSF_SIM_FIXED_DT       0.008333334f /* 1/120 Hz (0x3C088889) */
#define DSF_VA_SIM_TICK_120HZ  0x00538270u
#define DSF_VA_SIM_GET_SPEED   0x0079DAA0u
#define DSF_VA_SIM_SET_SPEED   0x0079DAE0u
#define DSF_VA_FRAME_SCHEDULER 0x0085D820u

/* 64-bit QPC discrete-event task node (FrameScheduler_DispatchTasks 0x0085D820) */
typedef struct dsf_ScheduledTask {
    ptr32_t  vftable;         /* +0x00 vt+0x04 Fire(), vt+0x08 Advance(int64) */
    ptr32_t  list_next;       /* +0x04 Audit A3-001: next pointer (verified in 0x0085D820/0x0085D4B0) */
    ptr32_t  list_prev;       /* +0x08 Audit A3-001: prev pointer */
    uint32_t _pad_0c;         /* +0x0C alignment for int64 */
    int64_t  remaining_ticks; /* +0x10 */
    int64_t  period_ticks;    /* +0x18 */
    bool8_t  is_paused;       /* +0x20 */
    uint8_t  _pad_21[0x07];
} dsf_ScheduledTask;

/* Engine+0x7C (Audit A3-008 + Wave 7 sync: +0x00 is uint32_t frame_tick_accumulator_reset, zeroed in 0x00598870) */
typedef struct dsf_SimClock120Hz {
    uint32_t frame_tick_accumulator_reset; /* +0x00 zeroed in 0x00598870; matches SimClock120Hz.h & fields.jsonl */
    float    interp_alpha;                 /* +0x04 1.0f - (remaining_sec / period_sec) written by 0x0053A940 */
    int32_t  tick_count_120hz;             /* +0x08 incremented in Simulation_Tick120Hz (0x00538270) */
} dsf_SimClock120Hz;

typedef enum dsf_AIPathfinderState {
    DSF_AIPATH_FAILED                   = 0,
    DSF_AIPATH_INITIALISED              = 1,
    DSF_AIPATH_BUILDING_OBSTACLES       = 2,
    DSF_AIPATH_BUILDING_POTENTIAL_FIELD = 3,
    DSF_AIPATH_SEARCHING                = 4,
    DSF_AIPATH_COMPLETED                = 5
} dsf_AIPathfinderState;

/* Band 6B-2: ActiveLife Behaviour Tree tick status (vtable 0x00DD8078, vt+0x18 Tick) */
typedef enum dsf_AIBTStatus {
    DSF_AIBT_RUNNING = 0,
    DSF_AIBT_SUCCESS = 1,
    DSF_AIBT_FAILURE = 2
} dsf_AIBTStatus;

/* Band 6B-2: Packed 16-bit AI road handle (0x0047B120..0x0047FAC0) */
#define DSF_AI_ROAD_INDEX_MASK  0x3FFFu /* bits 0..13: index into g_RoadSegmentTable (0x016DA800, stride 0x34) */
#define DSF_AI_ROAD_NULL_INDEX  0x3FFFu /* null sentinel */
#define DSF_AI_ROAD_CARR_SHIFT  14u     /* bits 14..15: carriageway 0/1/2 */

typedef uint16_t dsf_AIRoadHandle;

/* Exact 0xD4-byte AI driving parameters struct (0x00416AD0 / 0x00417280 / 0x00410A80) */
typedef struct dsf_AIDrivingParams {
    uint32_t wander_type;            /* +0x00 */
    float    drive_on_pavements;     /* +0x04 */
    float    drive_on_oncoming;      /* +0x08 */
    float    cornering_accuracy;     /* +0x0C */
    uint8_t  _pad_10[0x08];
    float    desired_speed;          /* +0x18 */
    uint8_t  _pad_1c[0x09];
    bool8_t  ignore_civilian;        /* +0x25 "IgnoreCivilian" */
    bool8_t  ignore_other_ais;       /* +0x26 */
    bool8_t  ignore_player;          /* +0x27 "IgnorePlayer" */
    bool8_t  ignore_hidden_vehicles; /* +0x28 */
    bool8_t  avoided_by_traffic;     /* +0x29 "AvoidedByTraffic" */
    uint8_t  _pad_2a[5];
    bool8_t  force_high_lod_ai;      /* +0x2F "forceHighLodAI" */
    uint8_t  _pad_30[8];
    bool8_t  small_teleport;         /* +0x38 "SmallTeleport" */
    uint8_t  _pad_39[0x17];
    float    spawn_speed;            /* +0x50 initial linear velocity on spawn */
    uint8_t  _pad_54[0x7C];
    float    auto_detach_tow_time;   /* +0xD0 default -1.0f */
} dsf_AIDrivingParams;

/* Exact 0x10-byte Felony countdown timer (0x007FD7F0 / 0x007FFB10) */
typedef struct dsf_FelonyTimer {
    float   duration;    /* +0x00 */
    float   remaining;   /* +0x04 */
    float   step_rate;   /* +0x08 */
    bool8_t is_paused;   /* +0x0C */
    bool8_t has_expired; /* +0x0D */
    uint8_t _pad_0e[2];
} dsf_FelonyTimer;

/* Exact 0x14-byte scaled Felony timer (Audit A3-011 RESOLVED in Band 5B: 0x007FD7B0/0x007FE2D0/0x00803090) */
typedef struct dsf_FelonyScaledTimer {
    float   duration;        /* +0x00 */
    float   remaining;       /* +0x04 */
    float   step_rate;       /* +0x08 */
    float   rate_multiplier; /* +0x0C */
    bool8_t is_paused;       /* +0x10 */
    bool8_t has_expired;     /* +0x11 */
    uint8_t _pad_12[2];
} dsf_FelonyScaledTimer;

/* Exact 0x20-byte randomized scaled timer enclosing dsf_FelonyScaledTimer + rng_ptr (Band 5B Audit A3-011!) */
typedef struct dsf_FelonyRandomScaledTimer {
    float                 min_duration; /* +0x00 */
    float                 max_duration; /* +0x04 */
    dsf_FelonyScaledTimer timer;        /* +0x08..+0x1B (0x14 B) */
    ptr32_t               rng_ptr;      /* +0x1C (points to FelonyChase+0x42C or FelonyGetaway+0x4D0) */
} dsf_FelonyRandomScaledTimer;

typedef enum dsf_FelonyGetawayManeuver {
    DSF_GETAWAY_MANEUVER_NONE           = 0,
    DSF_GETAWAY_MANEUVER_RAM_BOOST      = 1,
    DSF_GETAWAY_MANEUVER_HANG_BACK      = 2,
    DSF_GETAWAY_MANEUVER_SPECIAL_ACTION = 3
} dsf_FelonyGetawayManeuver;

typedef enum dsf_FelonyChaseResult {
    DSF_CHASE_CONTINUE            = 0,
    DSF_CHASE_END_TARGET_WRECKED  = 1,
    DSF_CHASE_END_CHASERS_WRECKED = 2,
    DSF_CHASE_END_TARGET_ESCAPED  = 3,
    DSF_CHASE_END_LEFT_CHASE_AREA = 4
} dsf_FelonyChaseResult;

enum dsf_FelonyChaseEvents {
    DSF_CHASE_EVT_PA_WINDOW_STARTED    = 1u << 0,
    DSF_CHASE_EVT_PA_WINDOW_ENDED      = 1u << 1,
    DSF_CHASE_EVT_HELPER_ENDED         = 1u << 2,
    DSF_CHASE_EVT_SPAWN_CHASER         = 1u << 3,
    DSF_CHASE_EVT_ESCAPING_STARTED     = 1u << 4,
    DSF_CHASE_EVT_ESCAPING_STOPPED     = 1u << 5,
    DSF_CHASE_EVT_LEAVING_AREA_WARNING = 1u << 6,
    DSF_CHASE_EVT_LEAVING_AREA_STARTED = 1u << 7,
    DSF_CHASE_EVT_LEAVING_AREA_STOPPED = 1u << 8
};

/* Stride 0x24 chaser entry in FelonyChase+0x294 (max 10; Audit C5-09 updated from Band 5B) */
typedef struct dsf_FelonyChaseChaser {
    ptr32_t  game_vehicle;               /* +0x00 */
    ptr32_t  ai_agent;                   /* +0x04 */
    bool8_t  in_sight;                   /* +0x08 */
    bool8_t  is_ai_chaser;               /* +0x09 */
    bool8_t  is_wrecked;                 /* +0x0A */
    bool8_t  use_global_driving_params;  /* +0x0B */
    bool8_t  ai_active;                  /* +0x0C */
    uint8_t  _pad_0d[0x03];
    int32_t  minimap_insight_icon_id;    /* +0x10 sentinel -1 */
    int32_t  minimap_outofsight_icon_id; /* +0x14 sentinel -1 */
    int32_t  world_damage_bar_id;        /* +0x18 sentinel -1 */
    int32_t  world_return_arrow_id;      /* +0x1C sentinel -1 */
    uint8_t  hud_fade_step;              /* +0x20 0..10 */
    uint8_t  _pad_21[0x03];
} dsf_FelonyChaseChaser;

/* Stride 0x38 chaser entry in FelonyGetaway+0x1DC (max 10; Audit C5-09 updated from Band 5B) */
typedef struct dsf_FelonyGetawayChaser {
    ptr32_t  game_vehicle;              /* +0x00 */
    ptr32_t  ai_controller;             /* +0x04 */
    uint32_t maneuver_state;            /* +0x08 dsf_FelonyGetawayManeuver */
    float    saved_driving_param_74;    /* +0x0C */
    float    prev_dist_sq;              /* +0x10 */
    int32_t  maneuver_ticks_remaining;  /* +0x14 */
    int32_t  revert_to_patrolling_ticks;/* +0x18 */
    bool8_t  is_in_chase_radius;        /* +0x1C */
    bool8_t  pending_ai_activation;     /* +0x1D */
    uint8_t  _pad_1e[0x02];
    int32_t  minimap_inradius_icon_id;  /* +0x20 sentinel -1 */
    int32_t  minimap_outradius_icon_id; /* +0x24 sentinel -1 */
    int32_t  minimap_radius_ring_id;    /* +0x28 sentinel -1 */
    int32_t  world_damage_bar_id;       /* +0x2C sentinel -1 */
    int32_t  world_arrow_id;            /* +0x30 sentinel -1 */
    uint8_t  hud_fade_step;             /* +0x34 0..10 */
    uint8_t  _pad_35[0x03];
} dsf_FelonyGetawayChaser;

DSF_STATIC_ASSERT(offsetof(dsf_ScheduledTask, remaining_ticks) == 0x10, "ScheduledTask::remaining_ticks");
DSF_STATIC_ASSERT(offsetof(dsf_ScheduledTask, period_ticks) == 0x18, "ScheduledTask::period_ticks");
DSF_STATIC_ASSERT(offsetof(dsf_ScheduledTask, is_paused) == 0x20, "ScheduledTask::is_paused");
DSF_STATIC_ASSERT(sizeof(dsf_SimClock120Hz) == 0x0C, "dsf_SimClock120Hz size");
DSF_STATIC_ASSERT(sizeof(dsf_AIDrivingParams) == 0xD4, "dsf_AIDrivingParams must be 0xD4 bytes");
DSF_STATIC_ASSERT(offsetof(dsf_AIDrivingParams, ignore_civilian) == 0x25, "ignore_civilian");
DSF_STATIC_ASSERT(offsetof(dsf_AIDrivingParams, force_high_lod_ai) == 0x2F, "force_high_lod_ai");
DSF_STATIC_ASSERT(offsetof(dsf_AIDrivingParams, small_teleport) == 0x38, "small_teleport");
DSF_STATIC_ASSERT(offsetof(dsf_AIDrivingParams, spawn_speed) == 0x50, "spawn_speed");
DSF_STATIC_ASSERT(offsetof(dsf_AIDrivingParams, auto_detach_tow_time) == 0xD0, "auto_detach_tow_time");
DSF_STATIC_ASSERT(sizeof(dsf_FelonyTimer) == 0x10, "dsf_FelonyTimer size");
DSF_STATIC_ASSERT(sizeof(dsf_FelonyScaledTimer) == 0x14, "dsf_FelonyScaledTimer size");
DSF_STATIC_ASSERT(sizeof(dsf_FelonyRandomScaledTimer) == 0x20, "dsf_FelonyRandomScaledTimer size must be 0x20");
DSF_STATIC_ASSERT(offsetof(dsf_FelonyRandomScaledTimer, rng_ptr) == 0x1C, "FelonyRandomScaledTimer::rng_ptr");
DSF_STATIC_ASSERT(sizeof(dsf_FelonyChaseChaser) == 0x24, "dsf_FelonyChaseChaser size");
DSF_STATIC_ASSERT(sizeof(dsf_FelonyGetawayChaser) == 0x38, "dsf_FelonyGetawayChaser size");

#endif /* DSF_RE_FELONY_AND_SIM_H */
