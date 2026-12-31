#include "vehicle/VehicleDynamicsLeaves.h"
#include "vehicle/DynamicVehicleActorLeavesP2.h"

#include <intrin.h>

static __forceinline float ClampUnit(float v) {
    if (v > 1.0f) {
        return 1.0f;
    }
    if (0.0f <= v) {
        return v;
    }
    return 0.0f;
}

static inline Vec4f Vec4_SplatDot(const Vec4f &a, const Vec4f &b) {
    float d = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    Vec4f r;
    r.x = d;
    r.y = d;
    r.z = d;
    r.w = d;
    return r;
}

static inline Vec4f MakeVec4fZero() {
    Vec4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
    return v;
}

static __forceinline float Vec4LengthSqrt(const Vec4f &v) {
    Vec4f dot = Vec4_SplatDot(v, v);
    return sqrtf(dot.x);
}

static __forceinline float ClampFloat01(float v) {
    float r = (v > 1.0f) ? 1.0f : v;
    return (r < 0.0f) ? 0.0f : r;
}

// FUNCTION: DRIVER 0x008DB1B0
float __stdcall Vec4_NormalizedLengthRamp(const Vec4f *vec, float minLen, float maxLen) {
    float len = Vec4LengthSqrt(*vec);
    float clamped = (len > maxLen) ? maxLen : len;
    if (clamped < minLen) {
        clamped = minLen;
    }
    float span = maxLen - minLen;
    if (span < 1e-5f) {
        return 0.0f;
    }
    return 1.0f - ClampFloat01((maxLen - clamped) / span);
}

// FUNCTION: DRIVER 0x008DB2A0
VehicleDynamicsHandle DynamicVehicleActor::GetVehicleDynamicsConst() const {
    return VehicleDynamicsHandle(m_physicsVehicle->m_vehicleDynamics);
}

// FUNCTION: DRIVER 0x008DB2C0
MutableVehicleDynamicsHandle DynamicVehicleActor::GetVehicleDynamics() {
    return MutableVehicleDynamicsHandle(m_physicsVehicle->m_vehicleDynamics);
}

// FUNCTION: DRIVER 0x008DC160
uint8_t DynamicVehicleActor::GetWheelAudioDamageFlag(int32_t wheelIndex) const {
    return m_physicsVehicle->m_wheelAudioDamageFlags[wheelIndex];
}

// FUNCTION: DRIVER 0x008DC780
void DynamicVehicleActor::TickTimers() {
    float dt = 1.0f / 120.0f;
    float t1 = m_rehitchCooldownTimer - dt;
    m_rehitchCooldownTimer = (t1 > 0.0f) ? t1 : 0.0f;
    float t2 = m_collisionBlameTimer - dt;
    m_collisionBlameTimer = (t2 > 0.0f) ? t2 : 0.0f;
}

// FUNCTION: DRIVER 0x008DC840
void DynamicVehicleActor::ResetTrackState() {
    m_stuckTrackingActive = 1;
    m_stuckTimer = 0.0f;
    m_trackState50 = 0.0f;
    _ReadWriteBarrier();
    m_trackRecoveryActive = 0;
    m_splineDeviatedFlag = 0;
    m_splineCollisionEventFlag = 0;
    _ReadWriteBarrier();
    m_splineErrorVec = MakeVec4fZero();
    m_trackAccumVecA = MakeVec4fZero();
    m_splineAccumulatedImpulse = MakeVec4fZero();
    m_splineCollisionScale = 0.0f;
    m_splineStoppedFlag = false;
    m_splineDeviationTime = 0.0f;
}

// FUNCTION: DRIVER 0x008DE6E0
void DynamicVehicleTrajectoryInput::Reset() {
    AIMat44 id;
    id.SetIdentity();
    m_worldMatrix = id;
    m_vec40 = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_vec50 = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_vec60 = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_vec70 = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_f80 = 0.0f;
    m_f84 = 0.0f;
    m_f88 = 0.0f;
    m_f8C = 0.0f;
    m_f90 = 0.0f;
    m_f94 = 0.0f;
    m_u98 = 0;
    m_u9C = 0;
    m_fA0 = 0.0f;
    m_modeA4 = 9;
    m_fA8 = 0.0f;
    m_fAC = 0.0f;
    m_fB0 = 0.0f;
    m_fB4 = 0.0f;
    m_simTime = 0.0f;
    m_fB8 = 0.0f;
    m_flags[0] = 0;
    m_flags[1] = 0;
    m_flags[2] = 0;
    m_flags[3] = 0;
    m_flags[4] = 0;
    m_flags[5] = 0;
    m_flags[6] = 0;
    m_flags[7] = 0;
    m_flags[8] = 0;
    m_flags[9] = 0;
    m_flags[10] = 0;
}

// FUNCTION: DRIVER 0x008DEB10
void AIControlSolverInput::SetBoundsAndMass(const Vec4f *extents, uint32_t param2, float param3) {
    m_extents = *extents;
    m_param2 = param2;
    m_param3 = param3;
}

// FUNCTION: DRIVER 0x008DEB60
void Mat3x4Ops::SetIdentity() {
    row0 = Vec4fInit(1.0f, 0.0f, 0.0f, 0.0f);
    row1 = Vec4fInit(0.0f, 1.0f, 0.0f, 0.0f);
    row2 = Vec4fInit(0.0f, 0.0f, 1.0f, 0.0f);
}

// FUNCTION: DRIVER 0x008DEC10
DynamicVehicleTrajectoryFollower::DynamicVehicleTrajectoryFollower() {
    m_spawnHeightOffset = 0.0f;
    m_frontAxleZ = 0.0f;
    m_rearAxleZ = 0.0f;
    m_wheelCount = 0;
    m_recoveryStartTime = 0.0f;
    m_recoveryHoldUntil = 0.0f;
    m_lastRejoinCheckTime = 0.0f;
    m_offtrackStartTime = 0.0f;
    m_isOffTrack = 0;
    m_isOnTrajectory = 1;
    m_recoveryHoldActive = 0;
    m_recoveryWindowEnabled = 0;
    m_timer48 = 0.0f;
    m_timer4C = 0.0f;
    m_lastSolverMode = 2;
    m_recoveryState = 0;
    m_nextRecoveryUpdate = 0.0f;
}

// FUNCTION: DRIVER 0x008DFF00
float Vec4RampOps::NormalizedLengthInRange(float minLen, float maxLen) const {
    float len = Vec4LengthSqrt(*this);
    float clamped = (len > maxLen) ? maxLen : len;
    if (clamped < minLen) {
        clamped = minLen;
    }
    float span = maxLen - minLen;
    if (span < 1e-5f) {
        return 0.0f;
    }
    return 1.0f - ClampFloat01((maxLen - clamped) / span);
}

// =========================================================================
// VehicleTireSprayFX (0x0086D190, 0x0086D260)
// =========================================================================

// FUNCTION: DRIVER 0x0086D190
void VehicleTireSprayFX::QueueSplashBurst(
    const Vec4f *localPos, int32_t frameCount, float intensity) {
    splash_burst_local_pos = *localPos;
    splash_burst_frames_remaining = frameCount;
    splash_burst_param = intensity;
}

// FUNCTION: DRIVER 0x0086D260
void VehicleTireSprayFX::Init(PhysicsVehicle *owner) {
    owner_physics_vehicle = owner;
    Vec4fInit origin(0.0f, 0.0f, 0.0f, 1.0f);
    splash_burst_frames_remaining = 0;
    splash_burst_local_pos = origin;
    splash_burst_param = 0.0f;
}

// =========================================================================
// Body-Type Predicate (0x0086EE40)
// =========================================================================

// FUNCTION: DRIVER 0x0086EE40
int32_t __cdecl PhysicsCollision_IsVehicleOrDynamicBodyType(int32_t bodyType) {
    if (bodyType == 1 || bodyType == 9 || bodyType == 10 ||
        bodyType == 4 || bodyType == 5 || bodyType == 7 || bodyType == 8) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x008DAFC0
bool8_t DynamicVehicleActor::IsOffSplineTrack() const {
    return m_splineDeviatedFlag;
}

// FUNCTION: DRIVER 0x008DB290
ObjPtrHandle<const PhysicsVehicle> DynamicVehicleActor::GetPhysicsVehicleConst() const {
    return ObjPtrHandle<const PhysicsVehicle>(m_physicsVehicle);
}

// FUNCTION: DRIVER 0x008DAFD0
bool8_t DynamicVehicleActor::HasSplineCollisionImpulse() const {
    return m_splineCollisionEventFlag;
}

// FUNCTION: DRIVER 0x008DAFE0
void DynamicVehicleActor::ClearSplineCollisionImpulse() {
    m_splineCollisionEventFlag = 0;
}

// FUNCTION: DRIVER 0x008DBC30
float DynamicVehicleActor::GetLastTrackDisturbanceTime() const {
    return m_splineDeviationTime;
}

// FUNCTION: DRIVER 0x008DC2B0
float DynamicVehicleActor::GetTrailerRehitchCooldown() const {
    return m_rehitchCooldownTimer;
}

// FUNCTION: DRIVER 0x008DC2C0
void DynamicVehicleActor::SetTrailerRehitchCooldown(float seconds) {
    m_rehitchCooldownTimer = seconds;
}

// FUNCTION: DRIVER 0x0086D1D0
VehicleTireSprayFX *VehicleTireSprayFX::ResetOwner() {
    owner_physics_vehicle = 0;
    return this;
}

// FUNCTION: DRIVER 0x00872060
void PhysicsVehicle::ConfigureBoostParams(float p1, float p2, float p3, float p4, float p5,
                              float p6, float p7, float p8, float p9) {
    m_boostParams[0] = p1;
    m_boostParams[1] = p9;
    m_boostParams[2] = p2;
    m_boostParams[3] = p3;
    m_boostParams[4] = p4;
    m_boostParams[5] = p5;
    m_boostParams[6] = p6;
    m_boostParams[7] = p7;
    m_boostParams[8] = p8;
    m_vehicleDynamics->ResetBoostState();
}

// FUNCTION: DRIVER 0x008DB3E0
void DynamicVehicleActor::ConfigureBoostParams(float p1, float p2, float p3, float p4, float p5,
                              float p6, float p7, float p8, float p9) {
    m_physicsVehicle->ConfigureBoostParams(p1, p2, p3, p4, p5, p6, p7, p8, p9);
}

// FUNCTION: DRIVER 0x008AD730 SIZE 147
float VehicleDynamics::GetAverageActiveWheelSpeed() const {
    float total = 0.0f;
    float active = 0.0f;
    uint32_t count = m_wheelCount;
    for (uint32_t i = 0; i != count; ++i) {
        if (static_cast<const VehicleSpecWheelMask *>(m_vehicleSpec)->present[i]) {
            total += GetWheelConst(i)->m_wheelSurfaceSpeed;
            active += 1.0f;
        }
    }
    if (active > 0.0f)
        total /= active;
    return total;
}
