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
    ptr32_t  vftable;          /* +0x00 vt+0x08 SetEnabled(bool) */
    ptr32_t  owner_player_zap; /* +0x04 dsf_PlayerZapController* */
    bool8_t  enabled;          /* +0x08 */
    uint8_t  _pad_09[3];
    uint32_t tick_countdown;   /* +0x0C */
    uint32_t tick_interval;    /* +0x10 */
} dsf_ZapComponentBase;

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

/* Embedded at PlayerZapController+0x5FC (exact 0x4E4 bytes, Audit A1-14 RESOLVED by Band 3A+3B!) */
typedef struct dsf_ZapVehicleListMgr {
    dsf_ZapComponentBase base;                   /* +0x000..+0x013 */
    ptr32_t              vehicle_listener_vt;    /* +0x014 IVehicleListener */
    uint8_t              challenge_pool_a[0x194];/* +0x018 FixedList<GV*, 32> */
    uint8_t              challenge_pool_b[0x194];/* +0x1AC FixedList<GV*, 32> */
    uint8_t              locked_pool[0xC8];      /* +0x340 FixedList<GV*, 15> */
    uint8_t              unlocked_pool[0xD4];    /* +0x408 FixedList<GV*, 16> */
    float                mission_audio_range_sq; /* +0x4DC default 10000.0f (0x007BBD80) */
    bool8_t              all_locked_by_default;  /* +0x4E0 -> PlayerZapController+0xADC exact! */
    uint8_t              _pad_4E1[3];
} dsf_ZapVehicleListMgr;

/* Exact 0x54-byte level config entry starting at PlayerZapController+0xB58 (Audit D0 C3-03/C3-07) */
typedef struct dsf_ZapLevelSettings {
    uint8_t _pad_00[0x1C];
    float   fov_rad;                /* +0x1C (levels[0] @ +0xB74; radians passed to Camera_SetFov, C3-07) */
    uint8_t _pad_20[0x04];
    float   min_height;             /* +0x24 (levels[0] @ +0xB7C) */
    float   target_camera_orbit_r;  /* +0x28 (levels[0] @ +0xB80; ZapCamera+0x4BC horizontal orbit radius, C3-18) */
    float   pan_speed;              /* +0x2C (levels[0] @ +0xB84, C3-03/C3-13) */
    float   spool_radius;           /* +0x30 (levels[0] @ +0xB88) */
    uint8_t _pad_34[0x10];
    float   pan_damping;            /* +0x44 (levels[0] @ +0xB9C, C3-03) */
    bool8_t can_select_vehicles;    /* +0x48 (levels[0] @ +0xBA0) */
    bool8_t can_highlight_vehicles; /* +0x49 (levels[0] @ +0xBA1, 0x007C3670) */
    uint8_t _pad_4A[0x0A];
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
    ptr32_t vftable;             /* +0x00 IEnableable */
    ptr32_t owner_player_zap;    /* +0x04 dsf_PlayerZapController* */
    uint8_t _pad_08[0x0C];
    ptr32_t destruction_listener;/* +0x14 IVehicleListener */
    ptr32_t ray_target_vehicle;  /* +0x18 dsf_GameVehicle* */
    ptr32_t override_vehicle;    /* +0x1C dsf_GameVehicle* (preferred when non-null) */
    uint8_t _pad_20[0x08];
    bool8_t suppress_flag_28;    /* +0x28 -> +0x360 */
    bool8_t suppress_flag_29;    /* +0x29 -> +0x361 */
    bool8_t target_dirty;        /* +0x2A -> +0x362 */
    uint8_t _pad_2B;
} dsf_ZapTargetSelector;

/* Embedded at PlayerZapController+0x364 (exact 0x38 bytes) */
typedef struct dsf_PlayerZapTransitionMgr {
    dsf_ZapComponentBase base;             /* +0x00..+0x13 */
    int32_t              state;            /* +0x14 0=idle, 1=active */
    ptr32_t              active_task;      /* +0x18 IZapTransitionTask* */
    ptr32_t              attached_vehicle; /* +0x1C -> PlayerZapController+0x380 */
    int32_t              saved_camera_type;/* +0x20 -> +0x384 */
    int32_t              camera_mode_enum; /* +0x24 -> PlayerZapController+0x388 */
    float                current_fov;      /* +0x28 -> +0x38C */
    float                target_fov;       /* +0x2C -> +0x390 */
    float                fov_lerp_up;      /* +0x30 -> +0x394 */
    float                fov_lerp_down;    /* +0x34 -> +0x398 */
} dsf_PlayerZapTransitionMgr;

/* Embedded at PlayerZapController+0x3CC (exact 0x88 bytes, Audit A1-15 RESOLVED!) */
typedef struct dsf_ZapCameraTargetController {
    dsf_ZapComponentBase base;                /* +0x00..+0x13 */
    uint8_t              _pad_14[0x2C];
    dsf_vec4f            target_pos;          /* +0x40 -> +0x40C */
    float                ground_height_offset;/* +0x50 -> +0x41C */
    dsf_vec4f            approach_velocity;   /* +0x54 -> +0x420 */
    float                ground_height_curr;  /* +0x64 -> +0x430 (confirmed float via fld/fstp 0x007C0010) */
    float                ground_height_target;/* +0x68 -> +0x434 (confirmed float via movss 0x007C0010) */
    uint8_t              _pad_6C[0x08];
    int32_t              mode_440;            /* +0x74 -> +0x440 (saved/forced to 2 during L5 transitions) */
    int32_t              saved_mode_444;      /* +0x78 -> +0x444 */
    uint8_t              _pad_7C[0x09];
    bool8_t              selection_enabled;   /* +0x85 -> +0x451 */
    uint8_t              _pad_86[0x02];
} dsf_ZapCameraTargetController;

/* Embedded at PlayerZapController+0xAE0 (exact 0x2C bytes, vtable 0x00E2E194) */
typedef struct dsf_ZapTimeController {
    dsf_ZapComponentBase base;                   /* +0x00..+0x13 */
    float                slow_motion_multiplier; /* +0x14 */
    float                desired_sim_speed;      /* +0x18 */
    float                applied_sim_speed;      /* +0x1C */
    uint8_t              _pad_20[0x08];
    bool8_t              time_control_disabled;  /* +0x28 */
    bool8_t              force_apply_speed;      /* +0x29 */
    bool8_t              force_slow_mo_at_level0;/* +0x2A */
    uint8_t              _pad_2B;
} dsf_ZapTimeController;

/* Embedded at PlayerZapController+0xB0C (exact 0x2C bytes, vtable 0x00E2E204) */
typedef struct dsf_ZapSpawnValidator {
    dsf_ZapComponentBase base;           /* +0x00..+0x13 */
    uint8_t              _pad_14[0x18];
} dsf_ZapSpawnValidator;

/* Verified via 0x007D2180 (Engine+0x68C) */
typedef struct dsf_CityLockManager {
    uint8_t _pad_000[0xA63];
    bool8_t city_lock_enabled;      /* +0xA63 */
    uint8_t _pad_A64[0x20];
    bool8_t boundary_active;        /* +0xA84 */
    uint8_t _pad_A85[0x23];
    float   boundary_distance;      /* +0xAA8 >0.0f returns inside */
} dsf_CityLockManager;

/* Per-player ZapController stored at Engine+0x678 (exact stride 0xEE4!) */
typedef struct dsf_PlayerZapController {
    uint8_t                       _pad_000[0x05A];
    bool8_t                       camera_handoff_flag;        /* +0x05A */
    uint8_t                       _pad_05B[0x069];
    ptr32_t                       zap_input_controller_vtbl;  /* +0x0C4 embedded IEnableable (0x007CC1B0) */
    uint8_t                       _pad_0C8[0x040];
    ptr32_t                       online_controller_a_vtbl;   /* +0x108 embedded IEnableable (0x007CC730) */
    uint8_t                       _pad_10C[0x080];
    int32_t                       zap_mode_state;             /* +0x18C must be 0 or 6 for IsVehicleZappable */
    uint8_t                       _pad_190[0x1A8];
    dsf_ZapTargetSelector         target_selector;            /* +0x338..+0x363 (0x2C) */
    dsf_PlayerZapTransitionMgr    transition_mgr;             /* +0x364..+0x39B (0x38) */
    dsf_PlayerZapState            zap_state;                  /* +0x39C..+0x3CB (0x30) */
    dsf_ZapCameraTargetController cam_target_ctrl;            /* +0x3CC..+0x453 (0x88) */
    uint8_t                       _pad_454[0x0C8];
    bool8_t                       level6_map_inactive;        /* +0x51C gated on DAT_00F2DD84 (Level 6) */
    uint8_t                       _pad_51D[0x073];
    float                         current_height_590;         /* +0x590 */
    float                         max_height_594;             /* +0x594 */
    bool8_t                       reticle_active_598;         /* +0x598 */
    uint8_t                       _pad_599[0x00F];
    ptr32_t                       hud_element_5a8_vtbl;       /* +0x5A8 embedded IEnableable */
    uint8_t                       _pad_5AC[0x02C];
    ptr32_t                       reticle_widget_5d8_vtbl;    /* +0x5D8 embedded IEnableable */
    uint8_t                       _pad_5DC[0x010];
    uint32_t                      timer_5ec;                  /* +0x5EC */
    uint32_t                      timer_5f0;                  /* +0x5F0 */
    uint8_t                       _pad_5F4[0x008];
    dsf_ZapVehicleListMgr         vehicle_lists;              /* +0x5FC..+0xADF (0x4E4, exact zero-gap!) */
    dsf_ZapTimeController         time_controller;            /* +0xAE0..+0xB0B (0x2C) */
    dsf_ZapSpawnValidator         spawn_validator;            /* +0xB0C..+0xB37 (0x2C) */
    uint8_t                       _pad_B38[0x020];
    dsf_ZapLevelSettings          levels[9];                  /* +0xB58..+0xE4B (9 * 0x54, Band 3A/3C!) */
    float                         target_sel_params[7];       /* +0xE4C..+0xE67 Audit C3-10: all 7 floats */
    uint8_t                       _pad_E68[0x050];
    float                         leave_level0_dur_eb8;       /* +0xEB8 Audit C3-09: float 0.15f (0x007BC3B0) */
    float                         enter_l0_phase2_dur_ebc;    /* +0xEBC */
    float                         angle_rate_clamp;           /* +0xEC0 */
    ptr32_t                       settings_owner_ec4;         /* +0xEC4 */
    float                         boost_vel_scale;            /* +0xEC8 */
    float                         boost_vel_factor;           /* +0xECC */
    float                         boost_dot_min;              /* +0xED0 */
    float                         boost_dot_gain;             /* +0xED4 */
    int32_t                       local_id;                   /* +0xED8 */
    ptr32_t                       zap_camera;                 /* +0xEDC */
    bool8_t                       enter_level0_active;        /* +0xEE0 Audit C3-21 */
    uint8_t                       _pad_EE1[0x003];
} dsf_PlayerZapController;

DSF_STATIC_ASSERT(sizeof(dsf_ZapComponentBase) == 0x14, "dsf_ZapComponentBase size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapShieldZoneMgr) == 0x2C, "dsf_ZapShieldZoneMgr size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapVehicleListMgr) == 0x4E4, "dsf_ZapVehicleListMgr size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapLevelSettings) == 0x54, "dsf_ZapLevelSettings stride must be 0x54");
DSF_STATIC_ASSERT(sizeof(dsf_PlayerZapState) == 0x30, "dsf_PlayerZapState size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapTargetSelector) == 0x2C, "dsf_ZapTargetSelector size");
DSF_STATIC_ASSERT(sizeof(dsf_PlayerZapTransitionMgr) == 0x38, "dsf_PlayerZapTransitionMgr size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapCameraTargetController) == 0x88, "dsf_ZapCameraTargetController size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapTimeController) == 0x2C, "dsf_ZapTimeController size");
DSF_STATIC_ASSERT(sizeof(dsf_ZapSpawnValidator) == 0x2C, "dsf_ZapSpawnValidator size");
DSF_STATIC_ASSERT(sizeof(dsf_PlayerZapController) == 0xEE4, "dsf_PlayerZapController stride must be 0xEE4");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, target_selector) == 0x338, "target_selector");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, transition_mgr) == 0x364, "transition_mgr");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, transition_mgr) + offsetof(dsf_PlayerZapTransitionMgr, attached_vehicle) == 0x380, "attached_vehicle @ +0x380");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, transition_mgr) + offsetof(dsf_PlayerZapTransitionMgr, camera_mode_enum) == 0x388, "camera_mode_enum @ +0x388");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, zap_state) == 0x39C, "zap_state");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, cam_target_ctrl) == 0x3CC, "cam_target_ctrl");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, cam_target_ctrl) + offsetof(dsf_ZapCameraTargetController, ground_height_curr) == 0x430, "ground_height_curr @ +0x430");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, vehicle_lists) == 0x5FC, "vehicle_lists @ +0x5FC");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, vehicle_lists) + offsetof(dsf_ZapVehicleListMgr, all_locked_by_default) == 0xADC, "all_locked_by_default @ +0xADC");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, time_controller) == 0xAE0, "time_controller @ +0xAE0");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, spawn_validator) == 0xB0C, "spawn_validator @ +0xB0C");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, levels) == 0xB58, "levels @ +0xB58");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, target_sel_params) == 0xE4C, "target_sel_params @ +0xE4C");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, leave_level0_dur_eb8) == 0xEB8, "leave_level0_dur_eb8");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, local_id) == 0xED8, "local_id");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerZapController, zap_camera) == 0xEDC, "zap_camera");

#endif /* DSF_RE_ZAP_CONTROLLER_H */
