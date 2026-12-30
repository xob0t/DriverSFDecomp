#ifndef DSF_RE_GAME_VEHICLE_H
#define DSF_RE_GAME_VEHICLE_H

/*
 * Partial typed layout for GameVehicle, DynamicVehicleActor, TowingLink,
 * VehicleSpec, VehicleSwapMgr (Engine+0x14C), PlayerVehicleMgr (Engine+0x684),
 * and PlayerControlMgr (Engine+0x688) in Driver: San Francisco (PC 1.04).
 *
 * Verified statically via Phase 3 P0 + Wave 2a P0 decompilations.
 */

#include "dsf_types.h"

#define DSF_VA_GV_LUA_CHECK           0x0064FA80u
#define DSF_VA_GV_LUA_UNWRAP          0x0064FB00u
#define DSF_VA_GV_LUA_PUSH            0x006504E0u
#define DSF_VA_GV_LUA_REGISTRY_KEY    0x00F0DC40u
#define DSF_VA_GV_REFRESH_MATRIX      0x008D2290u
#define DSF_VA_GV_GET_WORLD_MATRIX    0x008D5100u
#define DSF_VA_GV_GET_VELOCITY        0x008D4470u
#define DSF_VA_GV_GET_SPEED           0x008D5030u
#define DSF_VA_GV_GET_DAMAGE          0x008CE810u
#define DSF_VA_GV_GET_LENGTH          0x008D0DA0u
#define DSF_VA_GV_GET_WHEEL_COUNT     0x008CE580u
#define DSF_VA_GV_IS_ZAPPABLE_TYPE    0x008CF0D0u
#define DSF_VA_GV_IS_DRIVABLE_ACTIVE  0x008CD510u /* 3-byte constant return 1 */
#define DSF_VA_GV_DEACTIVATE          0x008D4B50u
#define DSF_VA_GV_SET_WORLD_MATRIX    0x008D7640u
#define DSF_VA_GV_SET_SIM_MODE        0x008D7F70u
#define DSF_VA_GV_SWAP_MODEL          0x008D88E0u
#define DSF_VA_VSWAP_SWAP_WITH_MODEL  0x008DA2F0u /* this = Engine+0x14C */
#define DSF_VA_VSWAP_IS_SWAPPING      0x008D9F30u /* this = Engine+0x14C */
#define DSF_VA_SNV_FROM_GV            0x007A5560u
#define DSF_VA_PLAYER_GET_VEHICLE     0x007A7650u
#define DSF_VA_PLAYER_ATTACH_VEHICLE  0x007A7BF0u
#define DSF_VA_PLAYER_ATTACH_CAMERA   0x007A7B70u
#define DSF_VA_PLAYER_CAR_SWAP        0x007A7CD0u
#define DSF_VA_PLAYER_REG_CONTROLLER  0x007A87F0u
#define DSF_VA_PLAYER_REM_CONTROLLER  0x007A8200u

typedef enum dsf_VehicleSimMode {
    DSF_VSIM_INACTIVE     = 0,
    DSF_VSIM_DETACHED     = 1,
    DSF_VSIM_CARRIER      = 2,
    DSF_VSIM_FULL_DYNAMIC = 3
} dsf_VehicleSimMode;

typedef enum dsf_VehicleBodyType {
    DSF_VBODY_NONE              = 0,
    DSF_VBODY_FULL_RIGID_BODY   = 1,
    DSF_VBODY_CARRIER_KINEMATIC = 2
} dsf_VehicleBodyType;

typedef struct dsf_LuaGameVehicleBox {
    ptr32_t game_vehicle; /* +0x00 dsf_GameVehicle* */
} dsf_LuaGameVehicleBox;

typedef struct dsf_RenderPoseBlock {
    uint32_t data; /* +0x00 */
} dsf_RenderPoseBlock;

typedef struct dsf_VehicleShaderParams {
    bool8_t  has_custom; /* +0x00 */
    uint8_t  _pad_01[3];
    uint32_t param1;     /* +0x04 */
} dsf_VehicleShaderParams;

/* Coupled tractor/trailer link referenced by GameVehicle+0x574 */
typedef struct dsf_TowingLink {
    ptr32_t tractor;                 /* +0x00 dsf_GameVehicle* */
    ptr32_t trailer;                 /* +0x04 dsf_GameVehicle* */
    uint8_t _pad_008[0x5C];
    float   combined_length;         /* +0x64 used by attachedPosition (0x008D51B0) */
    float   coupled_spec_metric_2c70;/* +0x68 */
    uint8_t _pad_06C[0x09];
    bool8_t is_coupled;              /* +0x75 non-zero when trailer transform/lights propagate */
    uint8_t _pad_076[0x02];
} dsf_TowingLink;

typedef struct dsf_PhysicsListenerNode {
    ptr32_t prev;  /* +0x00 */
    ptr32_t next;  /* +0x04 */
    ptr32_t owner; /* +0x08 */
} dsf_PhysicsListenerNode;

/*
 * Intermediate wrapper at GameVehicle+0x53C when sim_mode == 3 (0x008DE1F0).
 * Audit A1-05 / A3-002 fix: +0xA30/+0xAEC/+0x11D0/+0x1324 belong to dsf_PhysicsVehicle
 * (pointed to by +0x08), NOT directly to dsf_DynamicVehicleActor!
 */
typedef struct dsf_DynamicVehicleActor {
    uint8_t                 _pad_000[0x08];
    ptr32_t                 physics_vehicle;       /* +0x008 dsf_PhysicsVehicle* (unwrapped by 0x008DAFF0/0x008DB290) */
    ptr32_t                 owner_game_vehicle;    /* +0x00C dsf_GameVehicle* */
    uint8_t                 _pad_010[0x10];
    dsf_vec4f               com_offset;            /* +0x020 */
    float                   spawn_height_offset;   /* +0x030 */
    uint8_t                 _pad_034[0x08];
    uint32_t                wheel_count;           /* +0x03C */
    uint8_t                 _pad_040[0x08];
    float                   stuck_timer;           /* +0x048 */
    uint8_t                 _pad_04C[0x09];
    bool8_t                 stuck_tracking_active; /* +0x055 */
    uint8_t                 _pad_056[0x25A];
    dsf_PhysicsListenerNode physics_listener_node;       /* +0x2B0 */
    ptr32_t                 controller_link;             /* +0x2BC from Engine+0x138 (perf mult at +0xE74) */
    ptr32_t                 collision_blame_attacker;    /* +0x2C0 dsf_GameVehicle* (0x008DB100) */
    bool8_t                 spline_deviated_flag;        /* +0x2C4 (0x008DC840) */
    bool8_t                 spline_collision_event_flag; /* +0x2C5 (0x008DC840) */
    uint8_t                 _pad_2C6[0x02];
} dsf_DynamicVehicleActor;

typedef struct dsf_GameVehicle {
    ptr32_t    vftable;                 /* +0x000 virtual table (non-RTTI /GR-) */
    dsf_vec4f  zap_attack_glow_color;   /* +0x004 (0x008CE440) */
    dsf_vec4f  override_glow_color;     /* +0x014 Audit C2-11 */
    dsf_vec4f  player_glow_colors[2];   /* +0x024..+0x043 (0x00870190) */
    dsf_mat44f cached_world_matrix;     /* +0x044 120Hz-cached 4x4 world transform */
    dsf_vec4f  cached_velocity;         /* +0x084 120Hz-cached linear velocity */
    dsf_vec4f  cached_angular_velocity; /* +0x094 Band 2A resolved (Audit A1-16): 0x008D4740/0x008D4960 */
    uint8_t    _pad_0A4[0x0C];
    float      softness_override;                  /* +0x0B0 Band 2B: 0x008D2680 (dirty_flags bit 0) */
    float      damage_received_multiplier;         /* +0x0B4 */
    float      damage_dealt_multiplier;            /* +0x0B8 */
    float      critical_damage_threshold_override; /* +0x0BC */
    float      max_allowed_damage;                 /* +0x0C0 Band 2A/2B: 0x008D11C0 (dirty_flags bit 2) */
    float      single_impact_damage_cap;           /* +0x0C4 */
    float      forced_steering_override;           /* +0x0C8 */
    float      forward_speed_cap;                  /* +0x0CC */
    float      performance_multiplier;             /* +0x0D0 default 1.0f (performance override) */
    float      physics_param_1;                    /* +0x0D4 default 0.0f */
    float      physics_param_2;                    /* +0x0D8 default 1.0f */
    float      emergency_brake_decel_time;         /* +0x0DC */
    float      emergency_brake_prev_speed;         /* +0x0E0 */
    float      collision_damping_scale;            /* +0x0E4 */
    float      post_collision_spin_damping;        /* +0x0E8 */
    uint16_t   dirty_flags;             /* +0x0EC bit0=softness, bit2=max_allowed_damage */
    uint8_t    _pad_0EE[0x02];
    dsf_mat44f          render_world_matrix;       /* +0x0F0..+0x12F Band 2B: 0x008D1260 / 0x008D56A0 */
    uint8_t             _pad_130[0x30];
    dsf_RenderPoseBlock render_pose_block;         /* +0x160 */
    uint8_t             _pad_164[0x34C];
    float      paint_color_rgb[3];      /* +0x4B0..0x4BB from VehicleSpec+0x20 + colour_index*0x30 */
    float      width;                   /* +0x4BC Band 2B: VehicleSpec+0x48DC */
    float      height;                  /* +0x4C0 Band 2B: VehicleSpec+0x48E0 */
    float      length;                  /* +0x4C4 from VehicleSpec+0x48E4 (0x008D0DA0) */
    float      spec_param_2cd4;         /* +0x4C8 from VehicleSpec+0x2CD4 */
    uint32_t   spec_param_3884;         /* +0x4CC from VehicleSpec+0x3884 */
    float      spec_computed_4d0;       /* +0x4D0 */
    uint8_t    _pad_4D4[0x1C];
    float      spawn_time;              /* +0x4F0 Band 2B: 0x008D1380 / 0x008D1ED0 */
    uint8_t    _pad_4F4[0x0C];
    float      last_render_matrix_time; /* +0x500 Audit C2-11 (0x008D1260) */
    uint8_t    _pad_504[0x04];
    float      cached_damage;           /* +0x508 fallback when sim_mode != 3 (0x008CE810) */
    uint16_t   pending_damage_entries[8];/* +0x50C..+0x51B Band 2A */
    uint32_t   pending_damage_count;    /* +0x51C Band 2A: cap 8 */
    float      dirt_value;              /* +0x520 Band 2A/2C: 0x008D2830 (synced to PhysicsVehicle+0x11D0) */
    float      last_collision_heading;  /* +0x524 (0x00886370) */
    float      role_param_528;          /* +0x528 */
    int32_t    init_sentinel_52c;       /* +0x52C */
    uint32_t   cached_light_mask;       /* +0x530 bit 2 = headlights */
    int32_t    trailer_attach_lua_ref;  /* +0x534 sentinel -2 */
    int32_t    trailer_detach_lua_ref;  /* +0x538 sentinel -2 */
    ptr32_t    dynamic_actor;           /* +0x53C dsf_DynamicVehicleActor* (sim_mode==3) */
    ptr32_t    carrier_actor;           /* +0x540 carrier actor (sim_mode==2) */
    int32_t    sim_mode;                /* +0x544 dsf_VehicleSimMode */
    uint32_t   visual_lod_hint;         /* +0x548 */
    ptr32_t    control_proxy_player;    /* +0x54C player control proxy / full body (mode==1) */
    ptr32_t    control_proxy_mode2;     /* +0x550 AI/carrier proxy (mode==2) */
    uint32_t   control_mode;            /* +0x554 dsf_VehicleBodyType (control_mode in 0x008D1D00) */
    ptr32_t    render_damage_component; /* +0x558 */
    ptr32_t    lights_component;        /* +0x55C */
    ptr32_t    trail_component;         /* +0x560 */
    ptr32_t    pulse_effect_component;  /* +0x564 */
    ptr32_t    zap_flash_slots[2];      /* +0x568..0x56F */
    ptr32_t    alert_fx_component;      /* +0x570 */
    ptr32_t    towing_link;             /* +0x574 dsf_TowingLink* */
    ptr32_t    spatial_road_proxy;      /* +0x578 Audit C2-11 (formerly carrier_owner) */
    float      last_matrix_time;        /* +0x57C 120Hz cache timestamp */
    float      last_velocity_time;      /* +0x580 120Hz cache timestamp */
    float      last_angular_velocity_time; /* +0x584 120Hz cache timestamp (0x008D6CC0) */
    float      cached_speed;            /* +0x588 (0x008D5030) */
    float      last_speed_time;         /* +0x58C cached vs Engine+0x584+0x0C */
    float      cached_ground_distance;  /* +0x590 (0x008D2110, 50m downward raycast) */
    float      last_ground_check_time;  /* +0x594 20 Hz cache */
    ptr32_t    spatial_next_vehicle;    /* +0x598 */
    ptr32_t    spatial_prev_vehicle;    /* +0x59C */
    int32_t    spatial_cell_id;         /* +0x5A0 */
    dsf_VehicleShaderParams shader_params; /* +0x5A4..+0x5AB */
    uint32_t   model_id;                /* +0x5AC Vehicle model UID */
    uint32_t   lua_registry_id;         /* +0x5B0 DAT_00F0DC40 key */
    ptr32_t    vehicle_spec;            /* +0x5B4 VehicleSpec* (length @ +0x48E4, wheel_count @ +0x48F4) */
    int32_t    vehicle_role;            /* +0x5B8 */
    uint32_t   vehicle_role_override;   /* +0x5BC Audit A1-12: sentinel 0x10; overrides role for 24x24 collision matrix */
    uint32_t   physics_priority;        /* +0x5C0 1=player, 4=high (0x008CFA30) */
    int16_t    saved_occupant_slots[4]; /* +0x5C4..+0x5CB Band 2A/2B/2C */
    int16_t    occupant_slots[4];       /* +0x5CC..+0x5D3 Band 2A/2B/2C (4 seats, sentinel -1) */
    uint16_t   occupant_slot_flags;     /* +0x5D4 Band 2A/2B/2C: bits 0..3 active, 4..7 backup, 8..11 visible (init 0x0F00) */
    uint8_t    cutscene_ctrl_sync_flags;/* +0x5D6 (0x008D6CC0) */
    uint8_t    sim_mode_lock_mask;      /* +0x5D7 */
    uint8_t    hide_reason_mask;        /* +0x5D8 Band 2A/2C: 5-bit hide mask (0x008D66D0..0x008D6850) */
    uint8_t    variant_5d9;             /* +0x5D9 */
    uint8_t    colour_index;            /* +0x5DA */
    uint8_t    init_byte_5db;           /* +0x5DB */
    bool8_t    zap_attack_glow_enabled; /* +0x5DC (0x008CE440) */
    bool8_t    player_glow_enabled[2];  /* +0x5DD..0x5DE Audit A1-11: 2 local players */
    bool8_t    initial_transform_pending; /* +0x5DF Audit C2-11 */
    uint8_t    _pad_5E0[0x02];
    bool8_t    disable_all_damage;      /* +0x5E2 Band 2A */
    bool8_t    damage_visual_override;  /* +0x5E3 */
    bool8_t    is_burnt_out;            /* +0x5E4 Band 2A/2C: 0x008D27C0 */
    bool8_t    occupants_upgraded;      /* +0x5E5 Band 2A/2C */
    bool8_t    is_motion_keyframed;     /* +0x5E6 */
    bool8_t    is_active;               /* +0x5E7 */
    bool8_t    is_ghost;                /* +0x5E8 Band 2A/2C: 0x008D4160 / 0x008D6990 */
    bool8_t    force_open_panels;       /* +0x5E9 Audit C2-11: 0x008D2740 (Replay 0x15) */
    bool8_t    zap_highlight_pass_flag; /* +0x5EA */
    bool8_t    is_cutscene_physics_locked; /* +0x5EB Band 2B: 0x008D0D20 */
    bool8_t    damage_grace_guard;      /* +0x5EC Audit C2-11 */
    bool8_t    has_valid_towed_render_matrix; /* +0x5ED Audit C2-16: written in 0x008D1260 via 0x008D0510 (hypothesis: is_visible) */
    bool8_t    flag_5ee;                /* +0x5EE */
    bool8_t    has_deletion_listeners;  /* +0x5EF Band 2C */
    bool8_t    siren_active;            /* +0x5F0 Band 2C */
    uint8_t    _pad_5F1;
    bool8_t    has_pending_visual_damage; /* +0x5F2 Band 2A */
    uint8_t    _pad_5F3;
} dsf_GameVehicle;

/* PlayerVehicleMgr (Engine+0x684) */
typedef struct dsf_PlayerVehicleMgr {
    uint8_t  _pad_000[0x678];
    ptr32_t  attached_vehicle[2];       /* +0x678 dsf_GameVehicle* per localID */
    ptr32_t  attached_camera[2];        /* +0x680 Camera* per localID (0x007A7B70) */
    uint32_t attachment_is_camera[2];   /* +0x688 0=vehicle, non-zero=camera */
    uint32_t saved_physics_priority[2]; /* +0x690 restored on detach (0x007A7710/0x007A7880) */
    uint8_t  _pad_698[0x02];
    bool8_t  attach_special_flag[2];    /* +0x69A */
    bool8_t  enable_tanner[2];          /* +0x69C */
    uint8_t  _pad_69E[0x02];
} dsf_PlayerVehicleMgr;

/* PlayerControlMgr (Engine+0x688) */
typedef struct dsf_PlayerControlMgr {
    uint8_t  _pad_000[0x520];
    ptr32_t  controller_obj[2];         /* +0x520 ClassFactory(0x0B) driving controller */
    ptr32_t  input_pad_handle[2];       /* +0x528 input device handle */
    uint32_t control_active_flag[2];    /* +0x530 */
    uint8_t  _pad_538[0x10];
    bool8_t  is_registered[2];          /* +0x548 */
    uint8_t  _pad_54A[0x02];
} dsf_PlayerControlMgr;

DSF_STATIC_ASSERT(sizeof(dsf_LuaGameVehicleBox) == 4, "dsf_LuaGameVehicleBox size");
DSF_STATIC_ASSERT(sizeof(dsf_RenderPoseBlock) == 4, "dsf_RenderPoseBlock size");
DSF_STATIC_ASSERT(sizeof(dsf_VehicleShaderParams) == 8, "dsf_VehicleShaderParams size");
DSF_STATIC_ASSERT(offsetof(dsf_TowingLink, combined_length) == 0x64, "TowingLink::combined_length");
DSF_STATIC_ASSERT(offsetof(dsf_TowingLink, is_coupled) == 0x75, "TowingLink::is_coupled");
DSF_STATIC_ASSERT(sizeof(dsf_PhysicsListenerNode) == 0x0C, "dsf_PhysicsListenerNode size");
DSF_STATIC_ASSERT(offsetof(dsf_DynamicVehicleActor, physics_vehicle) == 0x008, "DynamicVehicleActor::physics_vehicle");
DSF_STATIC_ASSERT(offsetof(dsf_DynamicVehicleActor, physics_listener_node) == 0x2B0, "DynamicVehicleActor::physics_listener_node");
DSF_STATIC_ASSERT(offsetof(dsf_DynamicVehicleActor, controller_link) == 0x2BC, "DynamicVehicleActor::controller_link");
DSF_STATIC_ASSERT(offsetof(dsf_DynamicVehicleActor, collision_blame_attacker) == 0x2C0, "DynamicVehicleActor::collision_blame_attacker");
DSF_STATIC_ASSERT(offsetof(dsf_DynamicVehicleActor, spline_deviated_flag) == 0x2C4, "DynamicVehicleActor::spline_deviated_flag");
DSF_STATIC_ASSERT(sizeof(dsf_DynamicVehicleActor) == 0x2C8, "DynamicVehicleActor size");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, cached_world_matrix) == 0x044, "GameVehicle::cached_world_matrix");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, cached_velocity) == 0x084, "GameVehicle::cached_velocity");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, length) == 0x4C4, "GameVehicle::length");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, cached_damage) == 0x508, "GameVehicle::cached_damage");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, sim_mode) == 0x544, "GameVehicle::sim_mode");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, control_mode) == 0x554, "GameVehicle::control_mode");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, last_matrix_time) == 0x57C, "GameVehicle::last_matrix_time");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, cached_speed) == 0x588, "GameVehicle::cached_speed");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, cached_ground_distance) == 0x590, "GameVehicle::cached_ground_distance");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, model_id) == 0x5AC, "GameVehicle::model_id");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, lua_registry_id) == 0x5B0, "GameVehicle::lua_registry_id");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, physics_priority) == 0x5C0, "GameVehicle::physics_priority");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, saved_occupant_slots) == 0x5C4, "GameVehicle::saved_occupant_slots");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, occupant_slots) == 0x5CC, "GameVehicle::occupant_slots");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, occupant_slot_flags) == 0x5D4, "GameVehicle::occupant_slot_flags");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, hide_reason_mask) == 0x5D8, "GameVehicle::hide_reason_mask");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, is_burnt_out) == 0x5E4, "GameVehicle::is_burnt_out");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, is_active) == 0x5E7, "GameVehicle::is_active");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, is_ghost) == 0x5E8, "GameVehicle::is_ghost");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, has_valid_towed_render_matrix) == 0x5ED, "GameVehicle::has_valid_towed_render_matrix");
DSF_STATIC_ASSERT(offsetof(dsf_GameVehicle, siren_active) == 0x5F0, "GameVehicle::siren_active");
DSF_STATIC_ASSERT(sizeof(dsf_GameVehicle) == 0x5F4, "dsf_GameVehicle size must be 0x5F4");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerVehicleMgr, attached_camera) == 0x680, "PlayerVehicleMgr::attached_camera");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerVehicleMgr, saved_physics_priority) == 0x690, "PlayerVehicleMgr::saved_physics_priority");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerVehicleMgr, enable_tanner) == 0x69C, "PlayerVehicleMgr::enable_tanner");
DSF_STATIC_ASSERT(offsetof(dsf_PlayerControlMgr, is_registered) == 0x548, "PlayerControlMgr::is_registered");

#endif /* DSF_RE_GAME_VEHICLE_H */
