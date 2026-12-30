#ifndef DSF_RE_CAMERA_AND_SCHEDULER_H
#define DSF_RE_CAMERA_AND_SCHEDULER_H

/*
 * Campaign C Band 1 (100% exhaustive closure: 140/140 functions):
 *   - 64-bit QPC FrameScheduler (Engine+0x2C), Win32Application (Engine+0x28),
 *     TimeMgr (Engine+0xCC), FrameOverrunCallbackList (0x00F0473C)
 *   - 3-Service Camera Architecture: CameraSystem (Engine+0x348),
 *     CameraController (Engine+0x34C), CameraSceneManager (Engine+0x350),
 *     dsf_Camera, and Camera Behaviour Taxonomy (0..9)
 */

#include "dsf_types.h"
#include "FelonyAndSim.h"

/* FrameScheduler & Application VAs (0x0085CF00..0x0085E200) */
#define DSF_VA_MAIN_LOOP_RUN               0x0085CF60u
#define DSF_VA_GAME_APP_RUN                0x0085D2E0u
#define DSF_VA_FRAME_OVERRUN_DISPATCH      0x0085D4B0u
#define DSF_VA_FRAME_SCHED_DESTROY         0x0085D710u
#define DSF_VA_FRAME_SCHED_REGISTER_TASK   0x0085D7A0u
#define DSF_VA_FRAME_SCHED_DISPATCH_TASKS  0x0085D820u
#define DSF_VA_FRAME_SCHED_UNREGISTER_TASK 0x0085D9B0u
#define DSF_VA_WINDOW_MESSAGE_PUMP         0x0085DAD0u
#define DSF_VA_G_SIM_BASE_RATE_SCALE       0x00F2D3ECu
#define DSF_VA_G_SIM_SPEED                 0x00F2D3F0u
#define DSF_VA_G_QPC_FREQ_FLOAT            0x00FEA750u

/* Camera System VAs (0x005AA3C0..0x005ADFE0) */
#define DSF_VA_CAMERA_SYS_INIT             0x005AA3C0u
#define DSF_VA_CAMERA_SYS_TICK_RT          0x005AAB90u
#define DSF_VA_CAMERA_GET_FOV              0x005AB5C0u
#define DSF_VA_CAMERA_SET_FOV              0x005AB600u
#define DSF_VA_CAMERA_UPDATE_MATRICES      0x005AB930u
#define DSF_VA_CAMERA_PROJECT_SCREEN_UV    0x005ABBF0u
#define DSF_VA_CAMERA_SET_VIEWPORT         0x005ABF50u
#define DSF_VA_CAMERA_SYNC_RENDER          0x005AC110u
#define DSF_VA_CAMERA_CONTROLLER_TICK      0x005AC8B0u
#define DSF_VA_CAMERA_SCENE_ADD            0x005AD5E0u
#define DSF_VA_CAMERA_SCENE_CLEAR          0x005ADF30u

/* Engine+0x2C: Circular intrusive list head for dsf_ScheduledTask (+0x04 hook) */
typedef struct dsf_FrameScheduler {
    ptr32_t list_next; /* +0x00 points to task+0x04 or self */
    ptr32_t list_prev; /* +0x04 points to tail task+0x04 or self */
} dsf_FrameScheduler;

/* Engine+0x28: ApplicationBase / Win32Application (ClassFactory 0x0A) */
typedef struct dsf_Win32Application {
    ptr32_t           vftable;                     /* +0x00 */
    bool8_t           pause_on_focus_loss_enabled; /* +0x04 */
    uint8_t           _pad_05[3];
    ptr32_t           frame_scheduler;             /* +0x08 == Engine+0x2C */
    ptr32_t           perf_handle;                 /* +0x0C */
    ptr32_t           performance_manager;         /* +0x10 == Engine+0x08 */
    uint32_t          _pad_14;
    dsf_ScheduledTask message_pump_task;           /* +0x18..+0x3F 60 Hz task */
    ptr32_t           message_pump_owner;          /* +0x40 == this */
    bool8_t           quit_requested;              /* +0x44 */
    bool8_t           is_unfocused;                /* +0x45 */
    uint8_t           _pad_46[2];
    bool8_t           force_quit_flag;             /* +0x48 */
    uint8_t           _pad_49[3];
} dsf_Win32Application;

/* Engine+0xCC: TimeMgr embedding scaled 120 Hz simulation task at +0x168 */
typedef struct dsf_SimTask120Hz {
    dsf_ScheduledTask base;         /* +0x00..+0x27 (is_paused == +0x20) */
    float             speed_scale;  /* +0x28 written by 0x0053A910 */
    float             base_rate_hz; /* +0x2C 120.0f */
} dsf_SimTask120Hz;

typedef struct dsf_TimeMgr {
    uint8_t          _pad_000[0x160];
    ptr32_t          pause_flow_listener[2]; /* +0x160..+0x167 */
    dsf_SimTask120Hz sim_task;               /* +0x168..+0x197 (sim_task.base.is_paused == +0x188) */
    uint8_t          _pad_198[0x08];         /* +0x198..+0x19F (PC 1.04 0x007977C0: new(0x1A0)) */
} dsf_TimeMgr;

/* Complete Camera Behaviour Taxonomy (dsf_Camera+0x1F0, Band 1B 0x005AA4C0..0x005AAA50) */
typedef enum dsf_CameraBehaviourType {
    DSF_CAM_BEHAV_BASE              = 0, /* ClassFactory 0x97 */
    DSF_CAM_BEHAV_VEHICLE_CHASE     = 1, /* ClassFactory 0x98, near_z = 0.02f */
    DSF_CAM_BEHAV_VEHICLE_CHASE_TGT = 2, /* ClassFactory 0x9D, near_z = 0.02f */
    DSF_CAM_BEHAV_VEHICLE_BUMPER    = 3, /* ClassFactory 0x99, near_z = 0.014f */
    DSF_CAM_BEHAV_DRIVER_EYE        = 4, /* ClassFactory 0x9B, near_z = 0.0035f */
    DSF_CAM_BEHAV_DRIVER_EYE_TGT    = 5, /* ClassFactory 0x9C, near_z = 0.0035f */
    DSF_CAM_BEHAV_ZAP               = 6, /* ClassFactory 0x9F, step_type = 1 (RealTime) */
    DSF_CAM_BEHAV_SPHERICAL         = 7, /* ClassFactory 0xA0 */
    DSF_CAM_BEHAV_INTELLIGENT       = 8, /* ClassFactory 0xA3 (ICam) */
    DSF_CAM_BEHAV_BONNET            = 9  /* ClassFactory 0x9A, near_z = 0.0026f */
} dsf_CameraBehaviourType;

typedef enum dsf_CameraStepType {
    DSF_CAM_STEP_SIMULATION = 0,
    DSF_CAM_STEP_REALTIME   = 1
} dsf_CameraStepType;

/* Engine+0x348: Top-level CameraSystem facade (vtable 0x00DE5090) */
typedef struct dsf_CameraSystem {
    ptr32_t vftable;      /* +0x00 0x00DE5090 */
    bool8_t is_suspended; /* +0x04 checked by CameraController_Tick (0x005AC8B0) */
    uint8_t _pad_05[3];
} dsf_CameraSystem;

/* 32-byte camera effect broadcast packet (Ram=2, Nitro=3, Type4=4; 0x005AB260/0x005AB310/0x005AB3B0)
 * Audit D0 C1-01 fix: effect_type is at +0x1C, NOT +0x00! */
typedef struct dsf_CameraEffectParams {
    float    param_0;       /* +0x00 */
    float    param_1;       /* +0x04 */
    float    param_2;       /* +0x08 */
    float    param_3;       /* +0x0C */
    int32_t  state_or_mode; /* +0x10 */
    float    param_5;       /* +0x14 */
    uint32_t flags;         /* +0x18 */
    int32_t  effect_type;   /* +0x1C 1..4 (2=Ram, 3=Nitro, 4=Type4) */
} dsf_CameraEffectParams;

/* Core Camera object (vtable 0x00DE50B8, Band 1B + 1C + Audit D0 C1-07/C1-19) */
typedef struct dsf_Camera {
    ptr32_t    vftable;                 /* +0x000 0x00DE50B8 */
    ptr32_t    render_listener_vftable; /* +0x004 0x00DE50B4 (g_CameraRegistry 0x016ED53C[128]) */
    dsf_mat44f view_matrix;        /* +0x008 (row-vector view) */
    dsf_mat44f proj_matrix;        /* +0x048 */
    dsf_mat44f view_proj_matrix;   /* +0x088 view_matrix * proj_matrix (row-vector order, C1-13) */
    dsf_mat44f render_matrix;      /* +0x0C8 */
    dsf_mat44f matrix;             /* +0x108 */
    dsf_mat44f prev_matrix;        /* +0x148 */
    dsf_vec4f  aux_vectors_188[4]; /* +0x188 */
    dsf_vec4f  proj_row3_offset;   /* +0x1C8 */
    float      near_z;             /* +0x1D8 */
    float      far_z;              /* +0x1DC */
    float      fov_radians;        /* +0x1E0 */
    float      prev_fov_radians;   /* +0x1E4 */
    float      aspect_ratio;       /* +0x1E8 */
    int32_t    viewport;           /* +0x1EC */
    int32_t    behaviour_type;     /* +0x1F0 dsf_CameraBehaviourType */
    uint32_t   handle;             /* +0x1F4 Audit C1-07: unsigned (0xFFFFFFFF sentinel) */
    int32_t    step_type;          /* +0x1F8 dsf_CameraStepType */
    bool8_t    flag_1fc;           /* +0x1FC */
    bool8_t    flag_1fd;           /* +0x1FD */
    uint8_t    _pad_1FE[0x06];
    bool8_t    matrices_dirty;     /* +0x204 */
    bool8_t    fov_scale_near_z;   /* +0x205 Audit C1-02: eff_near = (56.0f / fov_radians) * near_z */
    uint8_t    _pad_206[0x02];
} dsf_Camera;

DSF_STATIC_ASSERT(sizeof(dsf_FrameScheduler) == 0x08, "dsf_FrameScheduler size");
DSF_STATIC_ASSERT(sizeof(dsf_SimTask120Hz) == 0x30, "dsf_SimTask120Hz size");
DSF_STATIC_ASSERT(sizeof(dsf_CameraSystem) == 0x08, "dsf_CameraSystem size");
DSF_STATIC_ASSERT(offsetof(dsf_Win32Application, message_pump_task) == 0x18, "Win32App::message_pump_task");
DSF_STATIC_ASSERT(offsetof(dsf_Win32Application, quit_requested) == 0x44, "Win32App::quit_requested");
DSF_STATIC_ASSERT(offsetof(dsf_Win32Application, force_quit_flag) == 0x48, "Win32App::force_quit_flag");
DSF_STATIC_ASSERT(offsetof(dsf_TimeMgr, sim_task) == 0x168, "TimeMgr::sim_task");
DSF_STATIC_ASSERT(offsetof(dsf_TimeMgr, sim_task.speed_scale) == 0x190, "TimeMgr::speed_scale");
DSF_STATIC_ASSERT(offsetof(dsf_TimeMgr, sim_task.base_rate_hz) == 0x194, "TimeMgr::base_rate_hz");
DSF_STATIC_ASSERT(sizeof(dsf_TimeMgr) == 0x1A0, "dsf_TimeMgr size");
DSF_STATIC_ASSERT(sizeof(dsf_CameraEffectParams) == 0x20, "dsf_CameraEffectParams size");
DSF_STATIC_ASSERT(offsetof(dsf_CameraEffectParams, effect_type) == 0x1C, "CameraEffectParams::effect_type @ +0x1C (C1-01)");
DSF_STATIC_ASSERT(offsetof(dsf_Camera, view_matrix) == 0x008, "Camera::view_matrix");
DSF_STATIC_ASSERT(offsetof(dsf_Camera, view_proj_matrix) == 0x088, "Camera::view_proj_matrix");
DSF_STATIC_ASSERT(offsetof(dsf_Camera, render_matrix) == 0x0C8, "Camera::render_matrix");
DSF_STATIC_ASSERT(offsetof(dsf_Camera, matrix) == 0x108, "Camera::matrix");
DSF_STATIC_ASSERT(offsetof(dsf_Camera, prev_matrix) == 0x148, "Camera::prev_matrix");
DSF_STATIC_ASSERT(offsetof(dsf_Camera, near_z) == 0x1D8, "Camera::near_z");
DSF_STATIC_ASSERT(offsetof(dsf_Camera, fov_radians) == 0x1E0, "Camera::fov_radians");
DSF_STATIC_ASSERT(offsetof(dsf_Camera, behaviour_type) == 0x1F0, "Camera::behaviour_type");
DSF_STATIC_ASSERT(offsetof(dsf_Camera, matrices_dirty) == 0x204, "Camera::matrices_dirty");
DSF_STATIC_ASSERT(offsetof(dsf_Camera, fov_scale_near_z) == 0x205, "Camera::fov_scale_near_z");

#endif /* DSF_RE_CAMERA_AND_SCHEDULER_H */
