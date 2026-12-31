#ifndef DSF_RE_PHYSICS_AND_INPUT_H
#define DSF_RE_PHYSICS_AND_INPUT_H

/*
 * Typed layouts for Wave 3 P5 (Core Vehicle Physics & Collision Solver) and
 * P6 (Input, DirectInput, XInput, Force Feedback & Vehicle Control Handoff)
 * in Driver: San Francisco (PC 1.04).
 *
 * Verified statically via work/wave3/p5_physics.c & work/wave3/p6_input.c.
 */

#include "dsf_types.h"

/* =========================================================================
 * P5: Core Vehicle Physics & Collision Solver
 * ========================================================================= */

#define DSF_VA_PHYS_SET_MOTION_MODE        0x00873030u
#define DSF_VA_PHYS_SET_COLLISION_TIER     0x00876530u
#define DSF_VA_PHYS_SET_PANEL_STATE        0x00877260u
#define DSF_VA_PHYS_SYNC_DEFORM_PANELS     0x0087D1F0u
#define DSF_VA_PHYS_ON_COLLISION_RESPONSE  0x00886370u
#define DSF_VA_DYN_SET_TUNING_PARAM        0x008B14F0u
#define DSF_VA_GV_APPLY_PERF_MULTIPLIER    0x008CFB40u
#define DSF_VA_DVA_GET_WHEEL_SURFACES      0x008DB490u
#define DSF_VA_DVA_INIT                    0x008DE1F0u
#define DSF_VA_PHYSICS_LINE_CHECK_LUA      0x00635180u
#define DSF_VA_G_PHYSICS_WORLD_HANDLE      0x00FEDD74u

typedef enum dsf_PhysicsMotionMode {
    DSF_PMOTION_NORMAL          = 0,
    DSF_PMOTION_ALT_1           = 1,
    DSF_PMOTION_ALT_2           = 2,
    DSF_PMOTION_KINEMATIC_FIXED = 3
} dsf_PhysicsMotionMode;

typedef enum dsf_CollisionCallbackRegResult {
    DSF_COLL_CB_OK        = 0,
    DSF_COLL_CB_POOL_FULL = 1,
    DSF_COLL_CB_DUPLICATE = 2
} dsf_CollisionCallbackRegResult;

/* VehicleDynamics sub-object at PhysicsVehicle+0x1150 (0x008B14F0) */
typedef struct dsf_VehicleDynamics {
    uint8_t _pad_0000[0x90];
    float   tuning_param_0;          /* +0x0090 */
    float   tuning_param_1;          /* +0x0094 */
    float   performance_multiplier;  /* +0x0098 clamped [0.5f, 2.0f] */
    float   tuning_param_3;          /* +0x009C */
    uint8_t _pad_00A0[0xCE0];
    uint32_t wheel_count;              /* +0x0D80 */
    uint8_t _pad_0D84[0x2C];
    uint32_t wheels_in_contact_count;  /* +0x0DB0 */
    uint8_t _pad_0DB4[0x04];
    uint32_t loaded_wheels_count;      /* +0x0DB8 */
    uint8_t _pad_0DBC[0x4B4];
    ptr32_t vehicle_spec;            /* +0x1270 dsf_VehicleSpec* */
    uint8_t _pad_1274[0xB8];
    ptr32_t havok_rigid_body;        /* +0x132C hkpRigidBody* */
    uint8_t _pad_1330[0x10];
    float   substep_accum_dt;         /* +0x1340 */
    uint8_t _pad_1344[0x8C];
    float   barrel_roll_sign;        /* +0x13D0 */
} dsf_VehicleDynamics;

/* Core native PhysicsVehicle (created by Engine+0x78C) */
typedef struct dsf_PhysicsVehicle {
    uint8_t   _pad_0000[0xA30];
    dsf_vec4f death_collision_point;            /* +0x0A30 */
    uint8_t   _pad_0A40[0x10];
    ptr32_t   owner_game_vehicle;               /* +0x0A50 dsf_GameVehicle* */
    uint8_t   _pad_0A54[0x3C];
    float     last_collision_sim_time;          /* +0x0A90 */
    uint8_t   _pad_0A94[0x10];
    ptr32_t   vehicle_spec;                     /* +0x0AA4 dsf_VehicleSpec* */
    uint8_t   _pad_0AA8[0x04];
    ptr32_t   detachable_part_descs;            /* +0x0AAC */
    uint8_t   _pad_0AB0[0x24];
    ptr32_t   detachable_part_indices;          /* +0x0AD4 */
    uint8_t   _pad_0AD8[0x08];
    uint32_t  detachable_part_count;            /* +0x0AE0 */
    uint8_t   _pad_0AE4[0x04];
    ptr32_t   handling_and_variant_spec;        /* +0x0AE8 */
    uint32_t  dynamic_flags;                    /* +0x0AEC Audit A3-002: copied from GameVehicle+0x548 */
    uint8_t   _pad_0AF0[0x10];
    dsf_vec4f fx_impact_param_vec;              /* +0x0B00 */
    uint8_t   _pad_0B10[0xF4];
    ptr32_t   deform_panel_states;              /* +0x0C04 */
    uint8_t   _pad_0C08[0x20];
    float     boost_params[9];                  /* +0x0C28 */
    uint8_t   _pad_0C4C[0x06];
    bool8_t   panel2_is_open;                   /* +0x0C52 */
    uint8_t   _pad_0C53;
    bool8_t   panel2_requested_state;           /* +0x0C54 */
    uint8_t   _pad_0C55[0x03];
    int16_t   active_panel_anim_count;          /* +0x0C58 */
    uint8_t   _pad_0C5A[0x02];
    uint32_t  collision_fx_packet_template[40]; /* +0x0C5C..+0x0CFB */
    uint8_t   _pad_0CFC[0x454];
    ptr32_t   vehicle_dynamics;                 /* +0x1150 dsf_VehicleDynamics* */
    uint8_t   _pad_1154[0x28];
    float     impact_shake_duration;            /* +0x117C */
    float     impact_shake_remaining;           /* +0x1180 */
    uint8_t   _pad_1184[0x14];
    int32_t   active_collision_tier;            /* +0x1198 */
    int32_t   requested_collision_tier;         /* +0x119C */
    int32_t   forced_tier7_refcount;            /* +0x11A0 */
    uint8_t   _pad_11A4[0x08];
    float     sim_priority_sqrt;                /* +0x11AC */
    uint8_t   _pad_11B0[0x18];
    float     normalized_damage;                /* +0x11C8 Wave D3 tu26_part3: 0..1 damage (0x0087EDE0/0x00881A00) */
    float     last_deform_damage;               /* +0x11CC Wave D3 tu26_part3: -1.0f init, 1% delta gate (0x00886370) */
    float     dirt_value;                       /* +0x11D0 Audit C2-10: float dirt synced with GameVehicle+0x520 */
    uint8_t   _pad_11D4[0x04];
    uint32_t  special_part_indices[5];          /* +0x11D8 */
    float     front_engine_damage;              /* +0x11EC */
    uint8_t   _pad_11F0[0x3E];
    bool8_t   skip_wheel_slot_init;             /* +0x122E */
    uint8_t   _pad_122F[0x7C];
    bool8_t   is_player_controlled;             /* +0x12AB */
    bool8_t   enable_impact_shake_alt;          /* +0x12AC */
    uint8_t   _pad_12AD[0x0F];
    int32_t   motion_mode;                      /* +0x12BC dsf_PhysicsMotionMode */
    uint8_t   _pad_12C0[0x40];
    ptr32_t   render_damage_instance;           /* +0x1300 */
    dsf_vec4f player_glow_colors[2];            /* +0x1304..+0x1323 */
    bool8_t   player_glow_enabled[2];           /* +0x1324..+0x1325 Audit A3-003: 2 local players */
    uint8_t   _pad_1326[0x6A];
    float     landing_dust_timer;               /* +0x1390 Wave D3 tu26_part2/3: Landing Dust FX timer (0x00875A70/0x00887850) */
    bool8_t   landing_dust_active;              /* +0x1394 Wave D3 tu26_part2/3: Landing Dust FX pending/active */
    uint8_t   _pad_1395[0x03];
} dsf_PhysicsVehicle;

typedef struct dsf_ListNode {
    ptr32_t prev; /* +0x00 */
    ptr32_t next; /* +0x04 */
} dsf_ListNode;

/* Collision event payload dispatched to PhysicsVehicle_OnCollisionResponse (0x00886370) */
typedef struct dsf_VehicleCollisionEvent {
    dsf_ListNode link;                  /* +0x000 intrusive pool node */
    ptr32_t   primary_vehicle;          /* +0x008 dsf_PhysicsVehicle* */
    ptr32_t   other_vehicle;            /* +0x00C dsf_PhysicsVehicle* */
    uint8_t   _pad_010[0x10];
    float     contact_normal[3];        /* +0x020 */
    float     normal_impulse;           /* +0x02C */
    dsf_vec4f contact_point_world;      /* +0x030 */
    dsf_vec4f contact_point_local;      /* +0x040 */
    uint8_t   _pad_050[0x190];
    ptr32_t   self_rigid_body;          /* +0x1E0 */
    uint8_t   _pad_1E4[0x130];
    ptr32_t   other_rigid_body;         /* +0x314 */
    uint8_t   _pad_318[0x18];
    float     rollover_contact_metric;  /* +0x330 */
    uint8_t   _pad_334[0x04];
    float     zone_impulses[8];         /* +0x338..+0x357 */
    uint8_t   _pad_358[0x04];
    uint32_t  event_flags;              /* +0x35C */
    uint8_t   _pad_360[0x10];
    uint32_t  damage_source_flags;      /* +0x370 */
    uint8_t   _pad_374[0x04];
    uint32_t  other_body_uid;           /* +0x378 */
    uint32_t  collision_type;           /* +0x37C */
    bool8_t   is_active_collision;      /* +0x380 */
    uint8_t   _pad_381[0x03];
} dsf_VehicleCollisionEvent;

/* CollisionCallbackMgr at Engine+0x3CC (0x0062D4B0 / 0x0062D5D0) */
typedef struct dsf_CollisionCallbackMgr {
    uint8_t      _pad_000[0x04];
    ptr32_t      free_list_head;       /* +0x004 */
    uint32_t     free_count;           /* +0x008 */
    uint32_t     active_count;         /* +0x00C */
    uint8_t      _pad_010[0x420];
    dsf_ListNode active_list_sentinel; /* +0x430 sentinel */
} dsf_CollisionCallbackMgr;

/* =========================================================================
 * P6: Input, DirectInput, XInput & Force Feedback
 * ========================================================================= */

#define DSF_VA_INPUT_MGR_UPDATE            0x00852F10u
#define DSF_VA_INPUT_CHECK_CTRL_STATUS     0x008502B0u
#define DSF_VA_INPUT_APPLY_DEADZONES       0x00851620u
#define DSF_VA_PROFILE_LOAD_FFB_INI        0x00505660u
#define DSF_VA_AK_RUMBLE_DI_INIT           0x00CD0E50u
#define DSF_VA_GV_APPLY_CONTROL_INPUT      0x008CEC20u
#define DSF_VA_GV_SET_CONTROL_MODE         0x008D1D00u
#define DSF_VA_G_FFB_INI_KEYS              0x00F04C68u

/* 24-byte (0x18, 23 initialized bytes + 1B tail pad) vehicle control input passed by ptr (0x008CEC20) */
typedef struct dsf_VehicleControlInput {
    float   throttle_minus_brake;   /* +0x00 action 0x4C - 0x4F */
    float   steering;               /* +0x04 action 0x49 */
    float   dual_pedal_overlap;     /* +0x08 min(0x4C, 0x4F) */
    float   aux_axis;               /* +0x0C */
    bool8_t handbrake_or_action_51; /* +0x10 */
    bool8_t digital_action_4e;      /* +0x11 */
    bool8_t reserved_flags[5];      /* +0x12..+0x16 */
    uint8_t _pad_17;                /* +0x17 Audit A3-004: 4-byte alignment tail pad */
} dsf_VehicleControlInput;

/* InputMgr singleton at Engine+0x68 (0x00852F10 / 0x008502B0) */
typedef struct dsf_InputMgr {
    uint8_t  _pad_000[0x04];
    bool8_t  initialized;                  /* +0x004 */
    uint8_t  _pad_005;
    bool8_t  auto_rescan_enabled;          /* +0x006 */
    uint8_t  _pad_007;
    ptr32_t  hwnd;                         /* +0x008 Wave D2 tu25_part2: Win32 HWND (g_DirectInput8 @ 0x0143D118) */
    uint8_t  _pad_00C[0x04];
    bool8_t  keyboard_connected;           /* +0x010 */
    uint8_t  _pad_011[0x307];
    bool8_t  mouse_connected;              /* +0x318 */
    uint8_t  _pad_319[0xD7];
    bool8_t  di_connected_flag;            /* +0x3F0 Audit A3-007: verified in 0x00852F10 (stride 0x16C) */
    uint8_t  _pad_3F1[0x16F];
    uint32_t xi_connected_flag;            /* +0x560 Audit A3-007: verified in 0x00852F10 (stride 0x174) */
    uint8_t  _pad_564[0xC4];
    uint32_t xi_poll_status[6];            /* +0x628..+0x63F */
    uint32_t poll_counter;                 /* +0x640 double-buffer toggle (& 1) */
    uint8_t  _pad_644[0x10];
    uint16_t di_device_count;              /* +0x654 Wave D2 tu25_part2: DirectInput (type 1) connected count */
    uint16_t xi_device_count;              /* +0x656 Wave D2 tu25_part2: XInput (type 2) connected count */
    uint8_t  _pad_658[0x02];
    bool8_t  frame_activity_device_a;      /* +0x65A */
    bool8_t  frame_activity_gamepad;       /* +0x65B */
    bool8_t  frame_activity_kbm_override;  /* +0x65C */
    bool8_t  active_device_a;              /* +0x65D */
    bool8_t  active_gamepad_mode;          /* +0x65E (0x008502B0 returns 5 vs 2) */
    uint8_t  _pad_65F;
} dsf_InputMgr;

/* Partial prefix of Wwise Motion DirectInput rumble controller (0x00CD0E50; full size unverified, Audit A3-009) */
typedef struct dsf_AkRumbleControllerDirectInput {
    ptr32_t vftable;   /* +0x00 */
    ptr32_t di_effect; /* +0x04 zeroed in Init (0x00CD0E50) */
    ptr32_t di_device; /* +0x08 IDirectInputDevice8A* (Acquire at vt+0x1C) */
} dsf_AkRumbleControllerDirectInput;

/* Intrusive links and fixed-capacity action pools used by InputActionMap. */
typedef struct dsf_InputActionLink {
    ptr32_t prev;                       /* +0x00 dsf_InputActionLink* */
    ptr32_t next;                       /* +0x04 dsf_InputActionLink* */
} dsf_InputActionLink;

typedef struct dsf_InputActionDigitalNode {
    dsf_InputActionLink link;           /* +0x00 */
    int32_t key;                        /* +0x08 */
    ptr32_t value;                      /* +0x0C IDigitalInputActionEvaluator* */
    bool8_t prev_pressed;                      /* +0x10 */
    uint8_t padding[3];                 /* +0x11 */
} dsf_InputActionDigitalNode;

typedef struct dsf_InputActionUncachedNode {
    dsf_InputActionLink link;           /* +0x00 */
    int32_t key;                        /* +0x08 */
    ptr32_t value;                      /* +0x0C IInputActionEvaluator* */
} dsf_InputActionUncachedNode;

typedef struct dsf_InputActionDigitalPool {
    ptr32_t free_head;                 /* +0x000 */
    uint32_t free_count;               /* +0x004 */
    uint32_t active_count;             /* +0x008 */
    dsf_InputActionDigitalNode nodes[128]; /* +0x00C */
    dsf_InputActionLink sentinel;       /* +0xA0C */
} dsf_InputActionDigitalPool;

typedef struct dsf_InputActionUncachedPool {
    ptr32_t free_head;                 /* +0x000 */
    uint32_t free_count;               /* +0x004 */
    uint32_t active_count;             /* +0x008 */
    dsf_InputActionUncachedNode nodes[128]; /* +0x00C */
    dsf_InputActionLink sentinel;       /* +0x80C */
} dsf_InputActionUncachedPool;

/* 32-bit addresses of IInputActionEvaluator objects, followed by their count. */
typedef struct dsf_InputEvaluatorPtrArray {
    ptr32_t entries[128];
    uint32_t count;
} dsf_InputEvaluatorPtrArray;

/* InputActionMap created via ClassFactory(0x0B) */
typedef struct dsf_InputActionMap {
    dsf_InputActionDigitalPool action_pool_0; /* +0x0000 */
    uint8_t  _pad_A14[0x04];
    dsf_InputActionUncachedPool action_pool_1;  /* +0x0A18 */
    uint8_t  _pad_122C[0x04];
    dsf_InputActionUncachedPool action_pool_2;  /* +0x1230 */
    uint8_t  _pad_1A44[0x04];
    ptr32_t  action_profile_obj;       /* +0x1A48 ClassFactory 0xF0 */
    ptr32_t  action_remap_service;     /* +0x1A4C */
    ptr32_t  input_pad_handle;         /* +0x1A50 */
    dsf_InputEvaluatorPtrArray owned_digital_evals; /* +0x1A54; count +0x1C54 */
    dsf_InputEvaluatorPtrArray owned_analog_evals;  /* +0x1C58; count +0x1E58 */
} dsf_InputActionMap;

/* 26 uint16_t ForceFeedback.ini parameters loaded into ProfileManager+0xD2..+0x105 (0x00505660) */
typedef struct dsf_ForceFeedbackProfileBlock {
    uint16_t SelfCentering_MinGripAngle;      /* +0x00 (ProfileMgr +0xD2) */
    uint16_t SelfCentering_MaxGripAngle;      /* +0x02 */
    uint16_t SelfCentering_Coefficient;       /* +0x04 */
    uint16_t SelfCentering_CoefficientOutCar; /* +0x06 */
    uint16_t SelfCentering_Saturation;        /* +0x08 */
    uint16_t SelfCentering_DeadBand;          /* +0x0A */
    uint16_t Nitro_Period;                    /* +0x0C */
    uint16_t Nitro_Magnitude;                 /* +0x0E */
    uint16_t Ram_Period;                      /* +0x10 */
    uint16_t Ram_Magnitude;                   /* +0x12 */
    uint16_t Collision_Period;                /* +0x14 */
    uint16_t Collision_Magnitude;             /* +0x16 */
    uint16_t Collision_Duration;              /* +0x18 */
    uint16_t GroundDirty_Duration;            /* +0x1A */
    uint16_t GroundDirty_Period;              /* +0x1C */
    uint16_t GroundDirty_Magnitude;           /* +0x1E */
    uint16_t GroundCobbles_Period;            /* +0x20 */
    uint16_t GroundCobbles_Magnitude;         /* +0x22 */
    uint16_t Collision_MinDamage;             /* +0x24 */
    uint16_t SelfCentering_Strength;          /* +0x26 */
    uint16_t Effect_Strength;                 /* +0x28 */
    uint16_t GlobalEnable;                    /* +0x2A (ProfileMgr +0xFC) */
    uint16_t steering_sensitivity; /* +0x2C (ProfileMgr +0xFE) */
    uint16_t pedals_sensitivity;   /* +0x2E (ProfileMgr +0x100) */
    uint16_t steering_deadzone;    /* +0x30 (ProfileMgr +0x102, 0..100 -> *100.0f DIPROP_DEADZONE) */
    uint16_t pedals_deadzone;      /* +0x32 (ProfileMgr +0x104, 0..100 -> *100.0f DIPROP_DEADZONE) */
} dsf_ForceFeedbackProfileBlock;

DSF_STATIC_ASSERT(offsetof(dsf_VehicleDynamics, performance_multiplier) == 0x98, "VehicleDynamics::performance_multiplier");
DSF_STATIC_ASSERT(offsetof(dsf_VehicleDynamics, wheel_count) == 0xD80, "VehicleDynamics::wheel_count");
DSF_STATIC_ASSERT(offsetof(dsf_VehicleDynamics, wheels_in_contact_count) == 0xDB0, "VehicleDynamics::wheels_in_contact_count");
DSF_STATIC_ASSERT(offsetof(dsf_VehicleDynamics, loaded_wheels_count) == 0xDB8, "VehicleDynamics::loaded_wheels_count");
DSF_STATIC_ASSERT(offsetof(dsf_VehicleDynamics, vehicle_spec) == 0x1270, "VehicleDynamics::vehicle_spec");
DSF_STATIC_ASSERT(offsetof(dsf_VehicleDynamics, havok_rigid_body) == 0x132C, "VehicleDynamics::havok_rigid_body");
DSF_STATIC_ASSERT(offsetof(dsf_VehicleDynamics, substep_accum_dt) == 0x1340, "VehicleDynamics::substep_accum_dt");
DSF_STATIC_ASSERT(offsetof(dsf_VehicleDynamics, barrel_roll_sign) == 0x13D0, "VehicleDynamics::barrel_roll_sign");
DSF_STATIC_ASSERT(sizeof(dsf_VehicleDynamics) == 0x13D4, "dsf_VehicleDynamics size");
DSF_STATIC_ASSERT(offsetof(dsf_PhysicsVehicle, handling_and_variant_spec) == 0xAE8, "PhysicsVehicle::handling_and_variant_spec");
DSF_STATIC_ASSERT(offsetof(dsf_PhysicsVehicle, special_part_indices) == 0x11D8, "PhysicsVehicle::special_part_indices");
DSF_STATIC_ASSERT(offsetof(dsf_PhysicsVehicle, front_engine_damage) == 0x11EC, "PhysicsVehicle::front_engine_damage");
DSF_STATIC_ASSERT(offsetof(dsf_PhysicsVehicle, dynamic_flags) == 0x0AEC, "PhysicsVehicle::dynamic_flags");
DSF_STATIC_ASSERT(offsetof(dsf_PhysicsVehicle, boost_params) == 0x0C28, "PhysicsVehicle::boost_params");
DSF_STATIC_ASSERT(offsetof(dsf_PhysicsVehicle, vehicle_dynamics) == 0x1150, "PhysicsVehicle::vehicle_dynamics");
DSF_STATIC_ASSERT(offsetof(dsf_PhysicsVehicle, active_collision_tier) == 0x1198, "PhysicsVehicle::active_collision_tier");
DSF_STATIC_ASSERT(offsetof(dsf_PhysicsVehicle, dirt_value) == 0x11D0, "PhysicsVehicle::dirt_value");
DSF_STATIC_ASSERT(offsetof(dsf_PhysicsVehicle, motion_mode) == 0x12BC, "PhysicsVehicle::motion_mode");
DSF_STATIC_ASSERT(offsetof(dsf_PhysicsVehicle, player_glow_enabled) == 0x1324, "PhysicsVehicle::player_glow_enabled");
DSF_STATIC_ASSERT(offsetof(dsf_PhysicsVehicle, landing_dust_active) == 0x1394, "PhysicsVehicle::landing_dust_active");
DSF_STATIC_ASSERT(sizeof(dsf_ListNode) == 8, "ListNode size");
DSF_STATIC_ASSERT(offsetof(dsf_VehicleCollisionEvent, link) == 0, "VehicleCollisionEvent::link");
DSF_STATIC_ASSERT(offsetof(dsf_VehicleCollisionEvent, normal_impulse) == 0x2C, "VehicleCollisionEvent::normal_impulse");
DSF_STATIC_ASSERT(offsetof(dsf_VehicleCollisionEvent, zone_impulses) == 0x338, "VehicleCollisionEvent::zone_impulses");
DSF_STATIC_ASSERT(offsetof(dsf_VehicleCollisionEvent, is_active_collision) == 0x380, "VehicleCollisionEvent::is_active_collision");
DSF_STATIC_ASSERT(sizeof(dsf_ListNode) == 0x08, "dsf_ListNode size");
DSF_STATIC_ASSERT(offsetof(dsf_CollisionCallbackMgr, active_list_sentinel) == 0x430, "CollisionCallbackMgr::active_list_sentinel");
DSF_STATIC_ASSERT(sizeof(dsf_VehicleControlInput) == 0x18, "dsf_VehicleControlInput size must be 0x18");
DSF_STATIC_ASSERT(offsetof(dsf_VehicleControlInput, handbrake_or_action_51) == 0x10, "VehicleControlInput::handbrake");
DSF_STATIC_ASSERT(offsetof(dsf_InputMgr, di_connected_flag) == 0x3F0, "InputMgr::di_connected_flag");
DSF_STATIC_ASSERT(offsetof(dsf_InputMgr, xi_connected_flag) == 0x560, "InputMgr::xi_connected_flag");
DSF_STATIC_ASSERT(offsetof(dsf_InputMgr, xi_poll_status) == 0x628, "InputMgr::xi_poll_status");
DSF_STATIC_ASSERT(offsetof(dsf_InputMgr, poll_counter) == 0x640, "InputMgr::poll_counter");
DSF_STATIC_ASSERT(offsetof(dsf_InputMgr, active_gamepad_mode) == 0x65E, "InputMgr::active_gamepad_mode");
DSF_STATIC_ASSERT(offsetof(dsf_AkRumbleControllerDirectInput, di_device) == 0x08, "AkRumbleControllerDirectInput::di_device");
DSF_STATIC_ASSERT(sizeof(dsf_InputActionLink) == 0x08, "InputActionLink size");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionLink, next) == 0x04, "InputActionLink::next");
DSF_STATIC_ASSERT(sizeof(dsf_InputActionDigitalNode) == 0x14, "InputActionDigitalNode size");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionDigitalNode, key) == 0x08, "InputActionDigitalNode::key");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionDigitalNode, value) == 0x0C, "InputActionDigitalNode::value");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionDigitalNode, prev_pressed) == 0x10, "InputActionDigitalNode::prev_pressed");
DSF_STATIC_ASSERT(sizeof(dsf_InputActionUncachedNode) == 0x10, "InputActionUncachedNode size");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionUncachedNode, key) == 0x08, "InputActionUncachedNode::key");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionUncachedNode, value) == 0x0C, "InputActionUncachedNode::value");
DSF_STATIC_ASSERT(sizeof(dsf_InputActionDigitalPool) == 0xA14, "InputActionDigitalPool size");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionDigitalPool, nodes) == 0x0C, "InputActionDigitalPool::nodes");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionDigitalPool, sentinel) == 0xA0C, "InputActionDigitalPool::sentinel");
DSF_STATIC_ASSERT(sizeof(dsf_InputActionUncachedPool) == 0x814, "InputActionUncachedPool size");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionUncachedPool, nodes) == 0x0C, "InputActionUncachedPool::nodes");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionUncachedPool, sentinel) == 0x80C, "InputActionUncachedPool::sentinel");
DSF_STATIC_ASSERT(sizeof(dsf_InputEvaluatorPtrArray) == 0x204, "InputEvaluatorPtrArray size");
DSF_STATIC_ASSERT(offsetof(dsf_InputEvaluatorPtrArray, count) == 0x200, "InputEvaluatorPtrArray::count");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionMap, action_pool_0) == 0x0000, "InputActionMap::action_pool_0");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionMap, action_pool_1) == 0x0A18, "InputActionMap::action_pool_1");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionMap, action_pool_2) == 0x1230, "InputActionMap::action_pool_2");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionMap, action_remap_service) == 0x1A4C, "InputActionMap::action_remap_service");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionMap, owned_digital_evals) == 0x1A54, "InputActionMap::owned_digital_evals");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionMap, owned_analog_evals) == 0x1C58, "InputActionMap::owned_analog_evals");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionMap, action_profile_obj) == 0x1A48, "InputActionMap::action_profile_obj");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionMap, input_pad_handle) == 0x1A50, "InputActionMap::input_pad_handle");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionMap, owned_digital_evals) + offsetof(dsf_InputEvaluatorPtrArray, count) == 0x1C54, "InputActionMap::owned_digital_eval_count");
DSF_STATIC_ASSERT(offsetof(dsf_InputActionMap, owned_analog_evals) + offsetof(dsf_InputEvaluatorPtrArray, count) == 0x1E58, "InputActionMap::owned_analog_eval_count");
DSF_STATIC_ASSERT(sizeof(dsf_InputActionMap) == 0x1E5C, "dsf_InputActionMap size");
DSF_STATIC_ASSERT(sizeof(dsf_ForceFeedbackProfileBlock) == 0x34, "ForceFeedbackProfileBlock size (26 uint16_t)");

#endif /* DSF_RE_PHYSICS_AND_INPUT_H */
