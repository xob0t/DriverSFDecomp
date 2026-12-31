#ifndef DSF_DYNAMICVEHICLEACTORLEAVESP2_H
#define DSF_DYNAMICVEHICLEACTORLEAVESP2_H

#include "dsf_decomp.h"
#include "network/ObjPtrHandle.h"
#include "ai/AIMat44.h"
#include "common/Mat34f.h"
#include "common/Vec4fInit.h"
#include <math.h>
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class GameVehicle;
class VehicleDynamics;

#include "vehicle/VehicleDynamicsHandle.h"

struct MutableVehicleDynamicsHandle {
    VehicleDynamics *ptr;
    MutableVehicleDynamicsHandle() : ptr(0) {}
    MutableVehicleDynamicsHandle(VehicleDynamics *p) : ptr(p) {}
};

class PhysicsVehicle {
public:
    __declspec(noinline) void ConfigureBoostParams(float p1, float p2, float p3, float p4, float p5,
                              float p6, float p7, float p8, float p9);
    void            **m_vftable;                 // +0x0000
    uint8_t           m_pad_0004[0x604];         // +0x0004..+0x0607
    uint8_t           m_wheelAudioDamageFlags[8];// +0x0608..+0x060F
    uint8_t           m_pad_0610[0x618];
    float             m_boostParams[9];         // +0xC28
    uint8_t           m_pad_0C4C[0x504];
    VehicleDynamics  *m_vehicleDynamics;         // +0x1150
    uint8_t           m_pad_1154[0x1D4];         // +0x1154..+0x1327
};

class DynamicVehicleActor {
public:
    void           *m_vftable;                  // +0x000
    float           m_splineCollisionScale;     // +0x004
    PhysicsVehicle *m_physicsVehicle;           // +0x008
    GameVehicle    *m_ownerGameVehicle;         // +0x00C
    Vec4f           m_splineErrorVec;           // +0x010
    uint8_t         m_pad_020[0x20];            // +0x020..+0x03F
    float           m_splineDeviationTime;      // +0x040
    float           m_forcedOffTrackUntilTime;  // +0x044
    float           m_stuckTimer;               // +0x048
    uint32_t        m_runtimeState4C;           // +0x04C
    float           m_trackState50;             // +0x050
    bool8_t         m_trackRecoveryActive;      // +0x054
    bool8_t         m_stuckTrackingActive;      // +0x055
    bool8_t         m_isForcedOffTrack;         // +0x056
    bool            m_splineStoppedFlag;        // +0x057
    float           m_rehitchCooldownTimer;     // +0x058
    float           m_collisionBlameTimer;      // +0x05C
    uint8_t         m_pad_060[0x220];           // +0x060..+0x27F
    Vec4f           m_trackAccumVecA;           // +0x280
    Vec4f           m_splineAccumulatedImpulse; // +0x290
    uint8_t         m_pad_2A0[0x24];            // +0x2A0..+0x2C3
    bool8_t         m_splineDeviatedFlag;       // +0x2C4
    bool8_t         m_splineCollisionEventFlag; // +0x2C5
    uint8_t         m_pad_2C6[0x02];            // +0x2C6..+0x2C7

    __declspec(noinline) void ConfigureBoostParams(float p1, float p2, float p3, float p4, float p5,
                              float p6, float p7, float p8, float p9);
    bool8_t IsOffSplineTrack() const;
    ObjPtrHandle<const PhysicsVehicle> GetPhysicsVehicleConst() const;
    VehicleDynamicsHandle GetVehicleDynamicsConst() const;
    MutableVehicleDynamicsHandle GetVehicleDynamics();
    uint8_t GetWheelAudioDamageFlag(int32_t wheelIndex) const;
    void TickTimers();
    void ResetTrackState();

    bool8_t HasSplineCollisionImpulse() const;
    void ClearSplineCollisionImpulse();
    float GetLastTrackDisturbanceTime() const;
    float GetTrailerRehitchCooldown() const;
    void SetTrailerRehitchCooldown(float seconds);
};

struct DynamicVehicleTrajectoryInput {
    AIMat44  m_worldMatrix;   // +0x000..+0x03F
    Vec4f    m_vec40;         // +0x040..+0x04F
    Vec4f    m_vec50;         // +0x050..+0x05F
    Vec4f    m_vec60;         // +0x060..+0x06F
    Vec4f    m_vec70;         // +0x070..+0x07F
    float    m_f80;           // +0x080
    float    m_f84;           // +0x084
    float    m_f88;           // +0x088
    float    m_f8C;           // +0x08C
    float    m_f90;           // +0x090
    float    m_f94;           // +0x094
    uint32_t m_u98;           // +0x098
    uint32_t m_u9C;           // +0x09C
    float    m_fA0;           // +0x0A0
    int32_t  m_modeA4;        // +0x0A4 (reset to 9)
    float    m_fA8;           // +0x0A8
    float    m_fAC;           // +0x0AC
    float    m_fB0;           // +0x0B0
    float    m_fB4;           // +0x0B4
    float    m_fB8;           // +0x0B8
    uint8_t  m_pad_BC[0x44];  // +0x0BC..+0x0FF
    float    m_simTime;       // +0x100
    bool8_t  m_flags[11];     // +0x104..+0x10E
    uint8_t  m_pad_10F;       // +0x10F

    void Reset();
};

struct AIControlSolverInput {
    uint8_t  m_pad_00[0x84];
    Vec4f    m_extents; // +0x84..+0x93
    uint32_t m_param2;  // +0x94
    float    m_param3;  // +0x98

    void SetBoundsAndMass(const Vec4f *extents, uint32_t param2, float param3);
};

struct Mat3x4Ops : public Mat34f {
    void SetIdentity();
};

struct ZeroInitVec4 : public Vec4f {
    ZeroInitVec4() {
        *static_cast<Vec4f *>(this) = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    }
};

struct DynamicVehicleTrajectoryFollower {
    ZeroInitVec4 m_errorVec;             // +0x00..+0x0F
    ZeroInitVec4 m_comOffset;            // +0x10..+0x1F
    float    m_spawnHeightOffset;    // +0x20
    float    m_frontAxleZ;           // +0x24
    float    m_rearAxleZ;            // +0x28
    uint32_t m_wheelCount;           // +0x2C
    float    m_recoveryStartTime;    // +0x30
    float    m_recoveryHoldUntil;    // +0x34
    float    m_lastRejoinCheckTime;  // +0x38
    uint32_t m_pad_3C;               // +0x3C
    float    m_offtrackStartTime;    // +0x40
    bool8_t  m_isOffTrack;           // +0x44
    bool8_t  m_isOnTrajectory;       // +0x45
    bool8_t  m_recoveryHoldActive;   // +0x46
    bool8_t  m_recoveryWindowEnabled;// +0x47
    float    m_timer48;              // +0x48
    float    m_timer4C;              // +0x4C
    int32_t  m_lastSolverMode;       // +0x50
    int32_t  m_recoveryState;        // +0x54
    float    m_nextRecoveryUpdate;   // +0x58
    uint32_t m_pad_5C;               // +0x5C

    DynamicVehicleTrajectoryFollower();
};

struct Vec4RampOps : public Vec4f {
    float NormalizedLengthInRange(float minLen, float maxLen) const;
};

float __stdcall Vec4_NormalizedLengthRamp(const Vec4f *vec, float minLen, float maxLen);

DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_wheelAudioDamageFlags) == 0x608, dva_p2_pv_wheel_flags);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_vehicleDynamics) == 0x1150, dva_p2_pv_dyn);
DSF_LAYOUT_ASSERT(sizeof(PhysicsVehicle) == 0x1328, dva_p2_pv_size);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_splineCollisionScale) == 0x004, dva_p2_scale);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_physicsVehicle) == 0x008, dva_p2_phys);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_splineErrorVec) == 0x010, dva_p2_err);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_splineDeviationTime) == 0x040, dva_p2_dev_time);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_stuckTimer) == 0x048, dva_p2_stuck);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_trackState50) == 0x050, dva_p2_state50);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_trackRecoveryActive) == 0x054, dva_p2_rec);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_stuckTrackingActive) == 0x055, dva_p2_stuck_act);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_splineStoppedFlag) == 0x057, dva_p2_stopped);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_rehitchCooldownTimer) == 0x058, dva_p2_rehitch);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_collisionBlameTimer) == 0x05C, dva_p2_blame);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_trackAccumVecA) == 0x280, dva_p2_accum_a);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_splineAccumulatedImpulse) == 0x290, dva_p2_imp);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_splineDeviatedFlag) == 0x2C4, dva_p2_dev_flag);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_splineCollisionEventFlag) == 0x2C5, dva_p2_coll_flag);
DSF_LAYOUT_ASSERT(sizeof(DynamicVehicleTrajectoryInput) == 0x110, dvti_size);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleTrajectoryInput, m_modeA4) == 0xA4, dvti_mode);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleTrajectoryInput, m_simTime) == 0x100, dvti_sim_time);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleTrajectoryInput, m_flags) == 0x104, dvti_flags);
DSF_LAYOUT_ASSERT(offsetof(AIControlSolverInput, m_extents) == 0x84, aicsi_extents);
DSF_LAYOUT_ASSERT(offsetof(AIControlSolverInput, m_param2) == 0x94, aicsi_p2);
DSF_LAYOUT_ASSERT(offsetof(AIControlSolverInput, m_param3) == 0x98, aicsi_p3);
DSF_LAYOUT_ASSERT(sizeof(Mat3x4Ops) == 0x30, mat3x4_ops_size);
DSF_LAYOUT_ASSERT(sizeof(DynamicVehicleTrajectoryFollower) == 0x60, dvtf_size);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleTrajectoryFollower, m_comOffset) == 0x10, dvtf_com);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleTrajectoryFollower, m_isOnTrajectory) == 0x45, dvtf_on_traj);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleTrajectoryFollower, m_lastSolverMode) == 0x50, dvtf_solver_mode);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleTrajectoryFollower, m_nextRecoveryUpdate) == 0x58, dvtf_next_rec);

// =========================================================================
// VehicleTireSprayFX (0x0086D190, 0x0086D260)
// =========================================================================

class VehicleTireSprayFX {
public:
    PhysicsVehicle *owner_physics_vehicle;         // +0x00
    Vec4f           splash_burst_local_pos;        // +0x04
    int32_t         splash_burst_frames_remaining; // +0x14
    float           splash_burst_param;            // +0x18

    VehicleTireSprayFX *ResetOwner();
    void QueueSplashBurst(const Vec4f *localPos, int32_t frameCount, float intensity);
    void Init(PhysicsVehicle *owner);
};

DSF_LAYOUT_ASSERT(offsetof(VehicleTireSprayFX, owner_physics_vehicle) == 0x00, spray_owner);
DSF_LAYOUT_ASSERT(offsetof(VehicleTireSprayFX, splash_burst_local_pos) == 0x04, spray_pos);
DSF_LAYOUT_ASSERT(offsetof(VehicleTireSprayFX, splash_burst_frames_remaining) == 0x14, spray_frames);
DSF_LAYOUT_ASSERT(offsetof(VehicleTireSprayFX, splash_burst_param) == 0x18, spray_intensity);
DSF_LAYOUT_ASSERT(sizeof(VehicleTireSprayFX) == 0x1C, spray_size);


// =========================================================================
// Body-Type Predicate (0x0086EE40)
// =========================================================================

int32_t __cdecl PhysicsCollision_IsVehicleOrDynamicBodyType(int32_t bodyType);

DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_boostParams) == 0xC28, PhysicsVehicle_m_boostParams);

#endif // DSF_DYNAMICVEHICLEACTORLEAVESP2_H
