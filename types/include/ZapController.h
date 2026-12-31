#ifndef DSF_RE_ZAP_CONTROLLER_H
#define DSF_RE_ZAP_CONTROLLER_H

/*
 * Complete typed layouts for the Shift / Zap native subsystem in Driver: San Francisco (PC 1.04).
 * Anchored at Engine+0x678 (pointer to per-player dsf_PlayerZapController array, stride 0xEE4),
 * Engine+0x698 (pointer to dsf_ZapShieldZoneMgr), Engine+0x688 (PlayerController /
 * dsf_PlayerControlMgr & AbilityController), Engine+0x68C (pointer to dsf_CityLockManager).
 *
 * Exhaustively closed in Campaign C Band 3 (159/159 functions = 100%):
 *   - All embedded Zap components inherit a 0x14-byte dsf_ZapComponentBase
 *   - Exact zero-gap embedded placements inside dsf_PlayerZapController (0xEE4 bytes):
 *       +0x338 dsf_ZapTargetSelector (0x2C)
 *       +0x364 dsf_PlayerZapTransitionMgr (0x38)
 *       +0x39C dsf_PlayerZapState (0x30)
 *       +0x3CC dsf_ZapCameraTargetController (0x88; +0x430/+0x434 confirmed float)
 *       +0x5FC dsf_ZapVehicleListMgr (0x4E4; +0x5FC+0x4E0=+0xADC, +0x5FC+0x4E4=+0xAE0)
 *       +0xAE0 dsf_ZapTimeController (0x2C)
 *       +0xB0C dsf_ZapSpawnValidator (0x2C)
 *       +0xB58 dsf_ZapLevelSettings levels[9] (+0xB58..+0xE4B, stride 0x54)
 *       +0xE4C dsf_ZapTargetSelectionParams (+0xE4C..+0xE67)
 *   - All 6 IZapTransitionTask ClassFactory IDs (0xBD..0xC2) and exact curve equations
 *   - Audit A1-14 and Audit A1-15 fully resolved!
 */

#include "dsf_types.h"

#define DSF_VA_ZAP_LUA_ZAP_IN_PRESSED       0x0065B370u
#define DSF_VA_ZAP_NATIVE_ZAP_IN_PRESSED    0x0065B020u
#define DSF_VA_ZAP_LUA_GET_TARGET_GV        0x0065EDD0u
#define DSF_VA_ZAP_TARGET_READ              0x007C28E0u
#define DSF_VA_ZAP_IS_VEHICLE_ZAPPABLE      0x007C3390u
#define DSF_VA_ZAP_IS_LOCKED_VEHICLE        0x007BBC30u
#define DSF_VA_ZAP_IS_UNLOCKED_VEHICLE      0x007BBC60u
#define DSF_VA_ZAP_SET_ALL_LOCKED_DEFAULT   0x007CBF90u
#define DSF_VA_ZAP_GET_CURRENT_LEVEL        0x007BAA80u
#define DSF_VA_ZAP_GET_REQUESTED_LEVEL      0x007BAA90u
#define DSF_VA_ZAP_LUA_FROM_INTO_VEHICLE    0x0065F470u
#define DSF_VA_ZAP_NATIVE_FROM_INTO_VEHICLE 0x007C2280u
#define DSF_VA_ZAP_ENTER_LEVEL              0x007CCA40u
#define DSF_VA_ZAP_TRANSITION_UPDATE        0x007C24C0u
#define DSF_VA_ZAP_TRANSITION_DISPATCH      0x007C2140u
#define DSF_VA_ZAP_ON_LEVEL_CHANGED         0x007C4480u
#define DSF_VA_ZAP_ON_ARRIVE_LEVEL0         0x007C4B70u
#define DSF_VA_ZAP_EMIT_CALLBACK_TO_VEHICLE 0x007C1790u
#define DSF_VA_ZAP_CAMERA_HANDOFF           0x007C19D0u
#define DSF_VA_ZAP_EXIT_CB                  0x007AD360u
#define DSF_VA_ZAP_SHIELD_ZONE_TEST         0x007B1090u
#define DSF_VA_ZAP_SHIELD_ZONE_CREATE       0x007B1570u
#define DSF_VA_ZAP_SHIELD_ZONE_UPDATE_RAD   0x007B16B0u
#define DSF_VA_ZAP_TIME_APPLY               0x007BD970u
#define DSF_VA_ZAP_TIME_UPDATE              0x007BDA60u
#define DSF_VA_ZAP_SPOOL_RAYMARCH           0x007C84E0u
#define DSF_VA_CITY_LOCK_INSIDE_AREA        0x007D2180u

#define DSF_ZAP_LONG_DISTANCE_SQ_THRESHOLD  90000.0f /* 300.0m squared */
#define DSF_ZAP_ENTER_L5_DURATION_SEC       2.0f     /* 0x007C67D0 Tick (C3-08) */
#define DSF_ZAP_LEAVE_L5_DURATION_SEC       2.5f     /* 0x007C5A80 Tick (C3-08) */
#define DSF_ZAP_LONG_DIRECT_DURATION_SEC    3.3f     /* 0x007C8870 */

/* Confirmed ClassFactory IDs for all 6 IZapTransitionTask concrete classes (Band 3B/3C + Audit C3-17) */
typedef enum dsf_ZapTransitionTaskClassId {
    DSF_ZAP_TASK_ENTER_LEVEL0_BASE = 0xBD, /* 0x007C1DD0 (0x98 bytes base) */
    DSF_ZAP_TASK_STANDARD          = 0xBE, /* 0x007C1F00 */
    DSF_ZAP_TASK_LEAVE_LEVEL0      = 0xBF, /* 0x007C1F40 */
    DSF_ZAP_TASK_ENTER_LEVEL5      = 0xC0, /* 0x007C1FE0 */
    DSF_ZAP_TASK_LEAVE_LEVEL5      = 0xC1, /* 0x007C1FA0 */
    DSF_ZAP_TASK_ENTER_LEVEL0      = 0xC2  /* 0x007C2020 (0xDC bytes derived) */
} dsf_ZapTransitionTaskClassId;

typedef enum dsf_ZapCameraMode {
    DSF_ZAP_CAM_NORMAL     = 1,
    DSF_ZAP_CAM_BUMPER     = 3,
    DSF_ZAP_CAM_DRIVER_EYE = 4,
    DSF_ZAP_CAM_BONNET     = 9,
    DSF_ZAP_CAM_DEFAULT    = 10
} dsf_ZapCameraMode;

typedef enum dsf_ZapTransitionState {
    DSF_ZAP_TRANS_IDLE   = 0,
    DSF_ZAP_TRANS_ACTIVE = 1
} dsf_ZapTransitionState;

typedef enum dsf_ZapSpoolRangeClass {
    DSF_ZAP_SPOOL_LOCAL        = 0, /* dist_sq <= S^2 */
    DSF_ZAP_SPOOL_RAYMARCH     = 1, /* S^2 < dist_sq < 5*S^2 */
    DSF_ZAP_SPOOL_NON_RESIDENT = 2  /* dist_sq >= 5*S^2 */
} dsf_ZapSpoolRangeClass;

/* Shared 0x14-byte base of all embedded PlayerZapController components (vtable 0x00E2DDD0) */
typedef struct dsf_ZapComponentBase {
    ptr32_t  vftable;        /* +0x00 vt+0x08 SetEnabled(bool) */
    ptr32_t  owner;          /* +0x04 dsf_PlayerZapController* */
    bool8_t  enabled;        /* +0x08 */
    uint8_t  _pad_09[3];
    uint32_t tick_countdown; /* +0x0C */
    uint32_t tick_interval;  /* +0x10 */
} dsf_ZapComponentBase;

typedef struct dsf_AsymmetricFloatFilter {
    float current;   /* +0x00 */
    float target;    /* +0x04 */
    float lerp_up;   /* +0x08 */
    float lerp_down; /* +0x0C */
} dsf_AsymmetricFloatFilter;

typedef struct dsf_ZapAttackSlot {
    ptr32_t  target;  /* +0x00 */
    uint32_t field04; /* +0x04 */
    uint32_t state;   /* +0x08 */
} dsf_ZapAttackSlot;

typedef struct dsf_CityLockBarrierVisualSlot {
    uint32_t lower_marker_id; /* +0x00 */
    uint32_t upper_marker_id; /* +0x04 */
    bool8_t  is_free;         /* +0x08 */
    uint8_t  _pad_09[3];
} dsf_CityLockBarrierVisualSlot;

/* ZapShieldZoneMgr pointed to by Engine+0x698 (slot 0x1A6), verified in 0x007B1090/0x007B1570/0x007B16B0 */
typedef struct dsf_ZapShieldZoneMgr {
    dsf_vec4f center;              /* +0x00 3D sphere center */
    dsf_vec4f colour;              /* +0x10 RGBA */
    float     radius;              /* +0x20 sphere radius (gameplay) / XZ cylinder radius (visual) */
    bool8_t   block_zap_enabled;   /* +0x24 non-zero enforces 3D sphere exclusion */
    bool8_t   is_created;          /* +0x25 */
    uint8_t   _pad_26[0x02];
    uint32_t  world_marker_handle; /* +0x28 handle in world_marker_manager */
} dsf_ZapShieldZoneMgr;

/* Fixed-pool intrusive list node (12 bytes) */
typedef struct dsf_ZapVehicleListNode {
    ptr32_t prev;         /* +0x00 */
    ptr32_t next;         /* +0x04 */
    ptr32_t game_vehicle; /* +0x08 dsf_GameVehicle* */
} dsf_ZapVehicleListNode;

typedef struct dsf_ZapFixedList32 {
    uint8_t data[0x194];
} dsf_ZapFixedList32;

typedef struct dsf_ZapFixedList15 {
    uint8_t data[0xC8];
} dsf_ZapFixedList15;

typedef struct dsf_ZapFixedList16 {
    uint8_t data[0xD4];
} dsf_ZapFixedList16;

/* Embedded at PlayerZapController+0x5FC (exact 0x4E4 bytes, Audit A1-14 RESOLVED by Band 3A+3B!) */
typedef struct dsf_ZapVehicleListMgr {
    dsf_ZapComponentBase base;                         /* +0x000..+0x013 */
    ptr32_t              destruction_listener_vtbl;    /* +0x014 IVehicleListener */
    dsf_ZapFixedList32   challenge_pool_a;             /* +0x018 FixedList<GV*, 32> */
    dsf_ZapFixedList32   challenge_pool_b;             /* +0x1AC FixedList<GV*, 32> */
    dsf_ZapFixedList15   locked_pool;                  /* +0x340 FixedList<GV*, 15> */
    dsf_ZapFixedList16   unlocked_pool;                /* +0x408 FixedList<GV*, 16> */
    float                mission_audio_preview_range_sq; /* +0x4DC default 10000.0f (0x007BBD80) */
    bool8_t              all_vehicles_locked_by_default; /* +0x4E0 -> PlayerZapController+0xADC exact! */
    uint8_t              _pad_4E1[3];
} dsf_ZapVehicleListMgr;

/* Exact 0x54-byte level config entry starting at PlayerZapController+0xB58 (Audit D0 C3-03/C3-07) */
typedef struct dsf_ZapLevelSettings {
    float   cam_altitude_param_00;    /* +0x00 */
    float   cam_param_04;             /* +0x04 */
    float   cam_param_08;             /* +0x08 */
    float   transition_time_0c;       /* +0x0C */
    float   transition_time_10;       /* +0x10 */
    float   transition_time_14;       /* +0x14 */
    float   transition_time_18;       /* +0x18 */
    float   fov_rad;                  /* +0x1C (levels[0] @ +0xB74; radians passed to Camera_SetFov, C3-07) */
    bool8_t is_locked_or_skipped;     /* +0x20 */
    bool8_t camera_collision_enabled; /* +0x21 */
    bool8_t flag_22;                  /* +0x22 */
    bool8_t flag_23;                  /* +0x23 */
    float   min_height;               /* +0x24 (levels[0] @ +0xB7C) */
    float   target_height;            /* +0x28 (levels[0] @ +0xB80; ZapCamera+0x4BC horizontal orbit radius, C3-18) */
    float   pan_speed;                /* +0x2C (levels[0] @ +0xB84, C3-03/C3-13) */
    float   spool_radius;             /* +0x30 (levels[0] @ +0xB88) */
    float   zoom_rate_34;             /* +0x34 */
    float   zoom_rate_38;             /* +0x38 */
    float   range_3c;                 /* +0x3C */
    float   reticle_scale;            /* +0x40 */
    float   pan_damping;              /* +0x44 (levels[0] @ +0xB9C, C3-03) */
    bool8_t can_select_vehicles;      /* +0x48 (levels[0] @ +0xBA0) */
    bool8_t can_highlight_vehicles;   /* +0x49 (levels[0] @ +0xBA1, 0x007C3670) */
    bool8_t can_zoom_out;             /* +0x4A */
    bool8_t can_zoom_in;              /* +0x4B */
    bool8_t flag_4c;                  /* +0x4C */
    bool8_t flag_4d;                  /* +0x4D */
    bool8_t can_adjust_zoom_4e;       /* +0x4E */
    bool8_t is_topdown_or_special_4f; /* +0x4F */
    bool8_t flag_50;                  /* +0x50 */
    uint8_t _pad_51[0x03];
} dsf_ZapLevelSettings;

/* Embedded at PlayerZapController+0x39C (exact 0x30 bytes, vtable 0x00E2E038) */
typedef struct dsf_PlayerZapState {
    dsf_ZapComponentBase base;                /* +0x00..+0x13 */
    int32_t              current_level;       /* +0x14 -> +0x3B0 */
    int32_t              requested_level;     /* +0x18 -> +0x3B4 */
    int32_t              active_level;        /* +0x1C -> +0x3B8 */
    float                camera_level_float;  /* +0x20 -> +0x3BC */
    int32_t              committed_level;     /* +0x24 -> +0x3C0 */
    float                transition_progress; /* +0x28 -> +0x3C4 */
    uint32_t             _pad_2C;             /* +0x2C -> +0x3C8 */
} dsf_PlayerZapState;

/* Embedded at PlayerZapController+0x338 (exact 0x2C bytes, vtable 0x00E2E3D0) */
typedef struct dsf_ZapTargetSelector {
    ptr32_t vftable;                   /* +0x00 IEnableable */
    ptr32_t owner_player_zap;          /* +0x04 dsf_PlayerZapController* */
    uint8_t _pad_08[0x0C];
    ptr32_t destruction_listener;      /* +0x14 IVehicleListener */
    ptr32_t ray_target_vehicle;        /* +0x18 dsf_GameVehicle* */
    ptr32_t override_vehicle;          /* +0x1C dsf_GameVehicle* (preferred when non-null) */
    ptr32_t candidate_vehicle;         /* +0x20 */
    float   candidate_dwell_time;      /* +0x24 */
    bool8_t selection_suppressed;      /* +0x28 -> +0x360 */
    bool8_t prev_selection_suppressed; /* +0x29 -> +0x361 */
    bool8_t target_dirty;              /* +0x2A -> +0x362 */
    uint8_t _pad_2B;
} dsf_ZapTargetSelector;

/* Embedded at PlayerZapController+0x364 (exact 0x38 bytes) */
typedef struct dsf_PlayerZapTransitionMgr {
    dsf_ZapComponentBase base;             /* +0x00..+0x13 */
    int32_t              state;            /* +0x14 0=idle, 1=active */
    ptr32_t              active_task;      /* +0x18 IZapTransitionTask* */
    ptr32_t              attached_vehicle; /* +0x1C -> PlayerZapController+0x380 */
    dsf_ZapCameraMode    saved_camera_type;     /* +0x20 -> +0x384 */
    dsf_ZapCameraMode    requested_camera_mode; /* +0x24 -> PlayerZapController+0x388 */
    float                current_fov;      /* +0x28 -> +0x38C */
    float                target_fov;       /* +0x2C -> +0x390 */
    float                fov_lerp_up;      /* +0x30 -> +0x394 */
    float                fov_lerp_down;    /* +0x34 -> +0x398 */
} dsf_PlayerZapTransitionMgr;

/* Embedded at PlayerZapController+0x3CC (exact 0x88 bytes, Audit A1-15 RESOLVED!) */
typedef struct dsf_ZapCameraTargetController {
    dsf_ZapComponentBase base;                      /* +0x00..+0x13 */
    uint8_t              _pad_14[0x04];
    dsf_vec4f            lerp_target_pos;           /* +0x18..+0x27 */
    dsf_vec4f            lerp_start_pos;            /* +0x28..+0x37 */
    float                lerp_duration;             /* +0x38 */
    float                lerp_elapsed;              /* +0x3C */
    dsf_vec4f            target_pos;                /* +0x40 -> +0x40C */
    float                ground_height_offset;      /* +0x50 -> +0x41C */
    dsf_vec4f            approach_velocity;         /* +0x54 -> +0x420 */
    float                ground_height_curr;        /* +0x64 -> +0x430 (confirmed float via fld/fstp 0x007C0010) */
    float                ground_height_target;      /* +0x68 -> +0x434 (confirmed float via movss 0x007C0010) */
    uint8_t              _pad_6C[0x08];
    int32_t              mode;                      /* +0x74 -> +0x440 (saved/forced to 2 during L5 transitions) */
    int32_t              saved_mode_444;            /* +0x78 -> +0x444 */
    ptr32_t              tracked_vehicle;           /* +0x7C */
    ptr32_t              secondary_tracked_vehicle; /* +0x80 */
    bool8_t              flag_84;                   /* +0x84 */
    bool8_t              selection_enabled;         /* +0x85 -> +0x451 */
    bool8_t              allow_wall_slide;          /* +0x86 */
    bool8_t              break_track_on_input;      /* +0x87 */
} dsf_ZapCameraTargetController;

/* Embedded at PlayerZapController+0xAE0 (exact 0x2C bytes, vtable 0x00E2E194) */
typedef struct dsf_ZapTimeController {
    dsf_ZapComponentBase base;                   /* +0x00..+0x13 */
    float                slow_motion_multiplier; /* +0x14 */
    float                desired_sim_speed;      /* +0x18 */
    float                applied_sim_speed;      /* +0x1C */
    float                param_20;               /* +0x20 */
    uint8_t              _pad_24[0x04];
    bool8_t              time_control_disabled;  /* +0x28 */
    bool8_t              force_apply_speed;      /* +0x29 */
    bool8_t              force_slow_mo_at_level0;/* +0x2A */
    uint8_t              _pad_2B;
} dsf_ZapTimeController;

/* Embedded at PlayerZapController+0xB0C (exact 0x2C bytes, vtable 0x00E2E204) */
typedef struct dsf_ZapSpawnValidator {
    dsf_ZapComponentBase base;                  /* +0x00..+0x13 */
    bool8_t              spawn_active_flag;     /* +0x14 */
    bool8_t              spawn_in_progress;     /* +0x15 */
    uint8_t              _pad_16[0x02];
    float                clear_delay_sec;       /* +0x18 */
    float                last_blocked_time;     /* +0x1C */
    uint32_t             valid_marker_handle;   /* +0x20 */
    uint32_t             invalid_marker_handle; /* +0x24 */
    uint32_t             marker_state;          /* +0x28 */
} dsf_ZapSpawnValidator;

/* Verified via 0x007D2180 (Engine+0x68C) */
typedef struct dsf_CityLockManager {
    uint8_t                       _pad_000[0x14];
    bool8_t                       minimap_mask_enabled;        /* +0x014 */
    uint8_t                       _pad_015[0x03];
    dsf_vec4f                     mask_uv_transform;           /* +0x018..+0x027 */
    dsf_vec4f                     last_pushback_pos;           /* +0x028..+0x037 */
    int32_t                       last_pushback_local_id;      /* +0x038 */
    dsf_CityLockBarrierVisualSlot barrier_visual_slots[12];    /* +0x03C..+0x0CB */
    uint8_t                       _pad_0CC[0x928];
    int32_t                       max_barrier_visible_zap_level; /* +0x9F4 */
    uint8_t                       _pad_9F8[0x40];
    dsf_vec4f                     shader_focus_pos;            /* +0xA38..+0xA47 */
    int32_t                       world_overlay_mode;          /* +0xA48 */
    bool8_t                       track_focus_from_camera;     /* +0xA4C */
    uint8_t                       _pad_A4D;
    bool8_t                       barrier_query_enabled;       /* +0xA4E */
    bool8_t                       suppress_world_mask;         /* +0xA4F */
    float                         barrier_fade_inner_radius;   /* +0xA50 */
    float                         barrier_activate_dist_param; /* +0xA54 */
    float                         barrier_cull_dist_param;     /* +0xA58 */
    float                         upper_barrier_height_offset; /* +0xA5C */
    bool8_t                       spawn_physics_walls;         /* +0xA60 */
    bool8_t                       pushback_enabled;            /* +0xA61 */
    uint8_t                       _pad_A62;
    bool8_t                       city_lock_enabled;           /* +0xA63 */
    int32_t                       spool_state;                 /* +0xA64 */
    uint8_t                       _pad_A68[0x02];
    uint16_t                      pending_package_id;          /* +0xA6A */
    float                         pushback_threshold_distance; /* +0xA6C */
    float                         boundary_param_a70;          /* +0xA70 */
    float                         world_grid_extents[4];       /* +0xA74..+0xA83 */
    bool8_t                       boundary_active;             /* +0xA84 */
    uint8_t                       _pad_A85[0x03];
    uint64_t                      active_mask_texture_id;      /* +0xA88 */
    uint16_t                      loaded_package_id;           /* +0xA90 */
    uint8_t                       _pad_A92[0x02];
    int32_t                       lua_load_callback_ref;       /* +0xA94 */
    dsf_vec4f                     closest_boundary_point;      /* +0xA98 */
    float                         boundary_distance_metric;    /* +0xAA8 >0.0f returns inside */
    dsf_vec4f                     cached_edge_tangent;         /* +0xAAC */
    uint8_t                       _pad_ABC[0x04];
} dsf_CityLockManager;

typedef struct dsf_ZapInputController {
    dsf_ZapComponentBase base;                         /* +0x00..+0x13 */
    uint8_t              _pad_14[0x04];
    bool8_t              zap_in_triggered;             /* +0x18 */
    bool8_t              zoom_out_triggered;           /* +0x19 */
    bool8_t              zoom_in_triggered;            /* +0x1A */
    bool8_t              zap_spawn_tap_triggered;      /* +0x1B */
    bool8_t              zap_spawn_hold_triggered;     /* +0x1C */
    bool8_t              zap_attack_triggered;         /* +0x1D */
    bool8_t              override_active;              /* +0x1E */
    bool8_t              suppress_zap_in_until_release;/* +0x1F */
    bool8_t              zap_in_hold_preview_active;   /* +0x20 */
    uint8_t              _pad_21;
    bool8_t              zap_attack_hold_armed;        /* +0x22 */
    bool8_t              any_axis_moved;               /* +0x23 */
    float                prev_zoom_axis;               /* +0x24 */
    uint8_t              _pad_28[0x1C];
} dsf_ZapInputController;

typedef struct dsf_ZapAttackController {
    dsf_ZapComponentBase      base;                        /* +0x00..+0x13 */
    uint8_t                   _pad_14[0x10];
    dsf_ZapAttackSlot         attacker_slots[8];           /* +0x24..+0x83 */
    int32_t                   state;                       /* +0x84 -> PlayerZapController+0x18C */
    dsf_AsymmetricFloatFilter fov_smoother;                /* +0x88..+0x97 */
    uint8_t                   _pad_98[0x08];
    uint32_t                  charge_ticks;                /* +0xA0 */
    int32_t                   post_attack_cooldown_ticks;  /* +0xA4 */
    uint8_t                   _pad_A8[0x0C];
    float                     reticle_charge_scale;        /* +0xB4 */
    uint8_t                   _pad_B8[0x1C];
    bool8_t                   has_reticle_target;          /* +0xD4 */
    bool8_t                   overcharge_shake_mode;       /* +0xD5 */
    bool8_t                   was_local_player_attacked;   /* +0xD6 */
    uint8_t                   _pad_D7;
    float                     last_being_attacked_mood_t;  /* +0xD8 */
    float                     charge_pan_damping;          /* +0xDC */
    float                     charge_zoom_rate;            /* +0xE0 */
    uint8_t                   _pad_E4[0x78];
    bool8_t                   being_attacked_sound_active; /* +0x15C */
    uint8_t                   _pad_15D[0x17];
    float                     saved_level1_cam_params[2];  /* +0x174..+0x17B */
    ptr32_t                   target_vehicle;              /* +0x17C */
    uint8_t                   _pad_180[0x10];
    int32_t                   lua_callback_refs[4];        /* +0x190..+0x19F */
    uint32_t                  sound_handles[4];            /* +0x1A0..+0x1AF */
    uint8_t                   _pad_1B0[0x78];
    float                     hud_cursor_timer;            /* +0x228 */
    int32_t                   hud_cursor_state;            /* +0x22C */
} dsf_ZapAttackController;

typedef struct dsf_ZapCameraYawController {
    dsf_ZapComponentBase base;                /* +0x00..+0x13 */
    int32_t              mode;                /* +0x14 */
    float                transition_state[6]; /* +0x18..+0x2F */
} dsf_ZapCameraYawController;

typedef struct dsf_ZapCameraRollController {
    dsf_ZapComponentBase      base;         /* +0x00..+0x13 */
    dsf_AsymmetricFloatFilter roll_smoother;/* +0x14..+0x23 */
} dsf_ZapCameraRollController;

typedef struct dsf_ZapSettings {
    dsf_ZapLevelSettings levels[9];               /* +0x000..+0x2F3 (9 * 0x54, Band 3A/3C!) */
    uint8_t              _pad_2F4[0x04];
    float                param_2f8;               /* +0x2F8 */
    uint8_t              _pad_2FC[0x08];
    float                param_304;               /* +0x304 */
    float                param_308;               /* +0x308 */
    float                param_30c;               /* +0x30C */
    float                param_310;               /* +0x310 */
    float                param_314;               /* +0x314 */
    float                param_318;               /* +0x318 */
    bool8_t              flag_31c;                /* +0x31C */
    uint8_t              _pad_31D[0x43];
    float                leave_level0_param;      /* +0x360 -> +0xEB8 Audit C3-09: float 0.15f */
    float                enter_l0_phase2_dur_ebc; /* +0x364 -> +0xEBC */
    float                angle_rate_clamp;        /* +0x368 -> +0xEC0 */
    ptr32_t              owner_player_zap;        /* +0x36C -> +0xEC4 */
    float                boost_vel_scale;         /* +0x370 -> +0xEC8 */
    float                boost_vel_factor;        /* +0x374 -> +0xECC */
    float                boost_dot_min;           /* +0x378 -> +0xED0 */
    float                boost_dot_gain;          /* +0x37C -> +0xED4 */
} dsf_ZapSettings;

/* Per-player ZapController stored at Engine+0x678 (exact stride 0xEE4!) */
typedef struct dsf_PlayerZapController {
    ptr32_t                       vftable;             /* +0x000 */
    uint8_t                       _pad_004[0x0C0];     /* +0x004..+0x0C3 road_tracker */
    dsf_ZapInputController        input_controller;    /* +0x0C4..+0x107 (0x44) */
    dsf_ZapAttackController       attack_controller;   /* +0x108..+0x337 (0x230) */
    dsf_ZapTargetSelector         target_selector;     /* +0x338..+0x363 (0x2C) */
    dsf_PlayerZapTransitionMgr    transition_mgr;      /* +0x364..+0x39B (0x38) */
    dsf_PlayerZapState            zap_state;           /* +0x39C..+0x3CB (0x30) */
    dsf_ZapCameraTargetController camera_target_ctrl;  /* +0x3CC..+0x453 (0x88) */
    uint8_t                       _pad_454[0x154];     /* +0x454..+0x5A7 visual/callback/height ctrls */
    dsf_ZapCameraYawController    yaw_controller;      /* +0x5A8..+0x5D7 (0x30) */
    dsf_ZapCameraRollController   roll_controller;     /* +0x5D8..+0x5FB (0x24) */
    dsf_ZapVehicleListMgr         vehicle_lists;       /* +0x5FC..+0xADF (0x4E4, exact zero-gap!) */
    dsf_ZapTimeController         time_controller;     /* +0xAE0..+0xB0B (0x2C) */
    dsf_ZapSpawnValidator         spawn_controller;    /* +0xB0C..+0xB37 (0x2C) */
    uint8_t                       _pad_B38[0x020];     /* +0xB38..+0xB57 road_boundary_ctrl */
    dsf_ZapSettings               settings;            /* +0xB58..+0xED7 (0x380) */
    int32_t                       local_id;            /* +0xED8 */
    ptr32_t                       zap_camera;          /* +0xEDC */
    bool8_t                       enter_level0_active; /* +0xEE0 Audit C3-21 */
    uint8_t                       _pad_EE1[0x003];
} dsf_PlayerZapController;

DSF_STATIC_ASSERT(sizeof(dsf_ZapComponentBase) == 0x14, "dsf_ZapComponentBase size");
DSF_STATIC_ASSERT(sizeof(dsf_AsymmetricFloatFilter) == 0x10, "dsf_AsymmetricFloatFilter size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapAttackSlot) == 0x0C, "dsf_ZapAttackSlot size");
DSF_STATIC_ASSERT(sizeof(dsf_CityLockBarrierVisualSlot) == 0x0C, "dsf_CityLockBarrierVisualSlot size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapShieldZoneMgr) == 0x2C, "dsf_ZapShieldZoneMgr size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapVehicleListNode) == 0x0C, "dsf_ZapVehicleListNode size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapFixedList32) == 0x194, "dsf_ZapFixedList32 size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapFixedList15) == 0xC8, "dsf_ZapFixedList15 size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapFixedList16) == 0xD4, "dsf_ZapFixedList16 size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapVehicleListMgr) == 0x4E4, "dsf_ZapVehicleListMgr size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapLevelSettings) == 0x54, "dsf_ZapLevelSettings stride must be 0x54");
DSF_STATIC_ASSERT(sizeof(dsf_PlayerZapState) == 0x30, "dsf_PlayerZapState size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapTargetSelector) == 0x2C, "dsf_ZapTargetSelector size");
DSF_STATIC_ASSERT(sizeof(dsf_PlayerZapTransitionMgr) == 0x38, "dsf_PlayerZapTransitionMgr size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapCameraTargetController) == 0x88, "dsf_ZapCameraTargetController size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapTimeController) == 0x2C, "dsf_ZapTimeController size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapSpawnValidator) == 0x2C, "dsf_ZapSpawnValidator size");
DSF_STATIC_ASSERT(sizeof(dsf_CityLockManager) == 0xAC0, "dsf_CityLockManager size");
DSF_STATIC_ASSERT(offsetof(dsf_CityLockManager, max_barrier_visible_zap_level) == 0x9F4, "max_barrier_visible_zap_level");
DSF_STATIC_ASSERT(sizeof(dsf_ZapInputController) == 0x44, "dsf_ZapInputController size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapAttackController) == 0x230, "dsf_ZapAttackController size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapCameraYawController) == 0x30, "dsf_ZapCameraYawController size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapCameraRollController) == 0x24, "dsf_ZapCameraRollController size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapSettings) == 0x380, "dsf_ZapSettings size");
DSF_STATIC_ASSERT(sizeof(dsf_PlayerZapController) == 0xEE4, "dsf_PlayerZapController stride must be 0xEE4");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, input_controller) == 0x0C4, "input_controller");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, attack_controller) == 0x108, "attack_controller");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, target_selector) == 0x338, "target_selector");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, transition_mgr) == 0x364, "transition_mgr");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, transition_mgr) + offsetof(dsf_PlayerZapTransitionMgr, attached_vehicle) == 0x380, "attached_vehicle @ +0x380");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, transition_mgr) + offsetof(dsf_PlayerZapTransitionMgr, requested_camera_mode) == 0x388, "requested_camera_mode @ +0x388");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, zap_state) == 0x39C, "zap_state");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, camera_target_ctrl) == 0x3CC, "camera_target_ctrl");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, camera_target_ctrl) + offsetof(dsf_ZapCameraTargetController, ground_height_curr) == 0x430, "ground_height_curr @ +0x430");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, yaw_controller) == 0x5A8, "yaw_controller");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, roll_controller) == 0x5D8, "roll_controller");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, vehicle_lists) == 0x5FC, "vehicle_lists @ +0x5FC");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, vehicle_lists) + offsetof(dsf_ZapVehicleListMgr, all_vehicles_locked_by_default) == 0xADC, "all_vehicles_locked_by_default @ +0xADC");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, time_controller) == 0xAE0, "time_controller @ +0xAE0");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, spawn_controller) == 0xB0C, "spawn_controller @ +0xB0C");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, settings) == 0xB58, "settings @ +0xB58");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, settings) + offsetof(dsf_ZapSettings, leave_level0_param) == 0xEB8, "leave_level0_param");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, local_id) == 0xED8, "local_id");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, zap_camera) == 0xEDC, "zap_camera");

#endif /* DSF_RE_ZAP_CONTROLLER_H */
