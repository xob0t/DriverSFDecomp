#include "vehicle/TrailerPath.h"
#include "vehicle/TrafficAndPanelQueries.h"
#include "vehicle/CollisionSystem.h"
#include "vehicle/VehiclePowertrain.h"
#include "vehicle/VehicleSmallLeaves.h"
#include "vehicle/VehicleRenderAiMathLeaves.h"
#include "vehicle/VehicleDynamicsLeaves.h"
#include <math.h>
#include <string.h>

// FUNCTION: DRIVER 0x005596E0
const char *CharacterOccupantModelMgr::GetOccupantModelEntry(uint16_t modelId) {
    OccupantModelTable *table = m_table;
    if (modelId < table->m_count) {
        return table->m_entries[modelId].m_name;
    }
    return table->m_entries[0].m_name;
}

// FUNCTION: DRIVER 0x008E93C0
void VehiclePulseOverlayComponent::Trigger(uint32_t effectId) {
    m_effectId = effectId;
    m_timer = 1.0f;
}

// FUNCTION: DRIVER 0x008ED5A0
void VehicleSpatialRoadProxy::SetUpdateCountdown(uint32_t countdown) {
    m_updateCountdown = static_cast<uint8_t>(countdown);
}

// FUNCTION: DRIVER 0x007F6050
DrivingInAnAlleyTracker::DrivingInAnAlleyTracker() {
    m_value = 0.0f;
}

// FUNCTION: DRIVER 0x007F6370
HighSpeedDrivingTracker::HighSpeedDrivingTracker() {
    m_value = 0.0f;
}

// FUNCTION: DRIVER 0x008E8930
bool VehicleTrailComponent::HasActiveTrails() const {
    return m_activeTrailCount != 0;
}

static __forceinline float ClampUnit(float v) {
    float r = (v > 1.0f) ? 1.0f : v;
    return (r < 0.0f) ? 0.0f : r;
}

// FUNCTION: DRIVER 0x008AB060
float __cdecl VehicleRender_ComputeWheelSpinBlur(float wheelAngularVel) {
    float v = static_cast<float>(fabs(static_cast<double>(wheelAngularVel))) * (1.0f / 70.0f);
    return ClampUnit(v);
}

// FUNCTION: DRIVER 0x008B2C60
Vec4f __cdecl FastMath_RsqrtVec4(const Vec4f *inVec) {
    return Vec4fInit(
        1.0f / static_cast<float>(sqrt(static_cast<double>(inVec->x))),
        1.0f / static_cast<float>(sqrt(static_cast<double>(inVec->y))),
        1.0f / static_cast<float>(sqrt(static_cast<double>(inVec->z))),
        1.0f / static_cast<float>(sqrt(static_cast<double>(inVec->w))));
}

// FUNCTION: DRIVER 0x008B2D90
float AIVehicleDynamicsModel::LookupDriveForce(float speed) const {
    if (m_useConstantForce == 0) {
        int32_t idx = static_cast<int32_t>((m_speedOffset + speed) * m_invSpeedRange * 64.0f);
        if (idx < 0 || idx >= 64) {
            return 0.0f;
        }
        return m_forceTable[idx];
    }
    return m_forceTable[0];
}

// FUNCTION: DRIVER 0x008B6640
AIVehicleSimStateBase::AIVehicleSimStateBase() {
    m_orientationQuat = Vec4fInit(0.0f, 0.0f, 0.0f, 1.0f);
    for (int i = 0; i < 4; ++i) {
        m_vecs[i] = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    }
    m_throttle = 0.0f;
    m_brake = 0.0f;
    m_steer = 0.0f;
    m_gripScale = 0.5f;
    m_handbrake = 0.0f;
}

namespace {

static __forceinline float MinFloat(float a, float b) {
    return (a > b) ? b : a;
}

static __forceinline float MaxFloat(float a, float b) {
    return (a < b) ? b : a;
}

} // namespace

// FUNCTION: DRIVER 0x00887580
float __cdecl Math_LerpClamped(float a, float b, float t) {
    float c = MaxFloat(MinFloat(t, 1.0f), 0.0f);
    return (1.0f - c) * a + c * b;
}

// FUNCTION: DRIVER 0x00887850
void VehicleVfxConfig::InitDefaults() {
    m_param_00 = 0.03f;
    m_param_04 = 0.045f;
    m_param_08 = 0.01f;
    m_param_0C = 0.2f;
    m_param_10 = 5.0f;
    m_param_14 = 1.0f;
    m_param_18 = 0.15f;
    m_param_1C = 0.6f;
    m_param_20 = 0.5f;
    m_param_24 = 8.94f;
    m_param_28 = 31.29f;
    m_param_2C = 0.35f;
    m_param_30 = 0.01f;
    m_param_34 = 15.0f;
    m_param_38 = 0.05f;
    m_param_3C = 3.8f;
    m_param_40 = 0.05f;
    m_param_44 = 3.8f;
    m_param_48 = -10.0f;
    m_param_4C = 1.2f;
    m_param_50 = 1.0f;
}

// ============================================================================
// VehicleRender panel damage leaf (000F07EF)
// ============================================================================

struct PanelVec4ElemRef {
    float  *m_vec;
    int32_t m_idx;

    __forceinline PanelVec4ElemRef(float *v, int32_t i) : m_vec(v), m_idx(i) {}
    __forceinline void operator=(float val) { m_vec[m_idx] = val; }
    __forceinline void operator+=(float val) { m_vec[m_idx] += val; }
};

static __forceinline PanelVec4ElemRef PanelVec4Elem(AIVec4 *v, int32_t idx) {
    return PanelVec4ElemRef(v->m, idx);
}

// FUNCTION: DRIVER 0x008A3300
void __cdecl VehicleRender_PackPanelDamageVec4(
    const VehicleRenderPanelDesc *partDesc,
    AIVec4 *outVec4,
    float interpT,
    bool8_t detachedFlag,
    const VehiclePanelDamageSlot *damageSlot) {
    float primaryAvg = 0.0f;
    float primaryDiff = 0.0f;
    float secondaryAvg = 0.0f;
    float secondaryDiff = 0.0f;
    uint8_t damageStage = 0;

    if (partDesc->m_detachedSlot != -1) {
        if (detachedFlag != 0) {
            primaryAvg = 1.0f;
            secondaryAvg = 1.0f;
            damageStage = 3;
        }
    } else if (partDesc->m_panelIndex != -1 && damageSlot != 0) {
        float v0 = damageSlot->m_currPrimary0 * interpT + (1.0f - interpT) * damageSlot->m_prevPrimary0;
        float v1 = damageSlot->m_prevPrimary1 * (1.0f - interpT) + damageSlot->m_currPrimary1 * interpT;
        damageStage = damageSlot->m_damageStage;
        primaryAvg = (v1 + v0) * 0.5f;
        primaryDiff = (v0 - v1) * 0.5f;
        secondaryAvg = (damageSlot->m_secondary0 + damageSlot->m_secondary1) * 0.5f;
        secondaryDiff = (damageSlot->m_secondary0 - damageSlot->m_secondary1) * 0.5f;
    }

    PanelVec4Elem(outVec4, 0) = primaryAvg;
    PanelVec4Elem(outVec4, 1) = secondaryAvg * 0.5f + static_cast<float>(damageStage);
    PanelVec4Elem(outVec4, 3) = primaryDiff + 0.5f;
    const int32_t kPackMul = 10;
    PanelVec4Elem(outVec4, 3) += static_cast<float>(static_cast<int32_t>((secondaryDiff + 0.5f) * 100.0f) * kPackMul);
}

// ============================================================================
// VehicleDynamics pure leaves (000F07EF)
// ============================================================================

// FUNCTION: DRIVER 0x008ABB40
Mat44f VehicleDynamics::GetPrevWorldMatrix() const {
    return m_prevWorldMatrix;
}

// FUNCTION: DRIVER 0x008AC4C0
void VehicleDynamics::ResetAccelCache() {
    for (int i = 0; i < 2; ++i) {
        (i == 0 ? m_worldAcceleration : m_filteredLocalAcceleration) = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    }
    m_prevLinearVelocity = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
}

static inline Vec4f Vec4_Dot3Splat(const Vec4f &a, const Vec4f &b) {
    float d = a.x * b.x + a.y * b.y + a.z * b.z;
    Vec4f r;
    r.x = d;
    r.y = d;
    r.z = d;
    r.w = d;
    return r;
}

// FUNCTION: DRIVER 0x008AC590
void VehicleDynamics::SetSafeGroundPlane(const Vec4f *normal, const Vec4f *point) {
    Vec4f dot = Vec4_Dot3Splat(*normal, *normal);
    if (dot.x > 0.9f) {
        m_safeGroundPlaneCountdown = 2;
        m_safeGroundNormal = *normal;
        m_safeGroundPoint = *point;
    } else {
        m_safeGroundPlaneCountdown = 0;
    }
}

// FUNCTION: DRIVER 0x008AC630
bool VehicleDynamics::GetSafeGroundPlane(Vec4f *outNormal, Vec4f *outPoint) const {
    if (m_safeGroundPlaneCountdown == 0) {
        return false;
    }
    *outNormal = m_safeGroundNormal;
    *outPoint = m_safeGroundPoint;
    return true;
}

// FUNCTION: DRIVER 0x008AD600
void VehicleDynamics::ClearWheelSkidBit(uint32_t wheelIdx, bool8_t clearFlag) {
    if (clearFlag != 0) {
        m_wheelSkidMask &= static_cast<uint8_t>(~(1u << wheelIdx));
    }
}

// FUNCTION: DRIVER 0x008AD640
Vec4f VehicleDynamics::GetWorldAcceleration() const {
    return m_worldAcceleration;
}

// FUNCTION: DRIVER 0x008AD9D0
void VehicleDynamics::ResetBoostState() {
    m_boostState = 0;
    m_boostTimer = 0.0f;
    m_boostIntensity = 0.0f;
}

// FUNCTION: DRIVER 0x008ADF80
int32_t VehicleDynamics::GetBoostStatus(
    float *outIntensity,
    float *outTimer,
    float *outMeter,
    int32_t *outState) const {
    *outIntensity = m_boostIntensity;
    *outTimer = m_boostTimer;
    *outState = m_boostState;
    *outMeter = m_boostMeter;
    return (m_boostIntensity > 0.0f) ? 1 : 0;
}

// FUNCTION: DRIVER 0x008AF740
float VehicleDynamics::GetEffectiveThrottleDisplay() const {
    const VehicleDynamicsSpec *spec = static_cast<const VehicleDynamicsSpec *>(m_vehicleSpec);
    if (m_dualPedalOverlap > spec->GetPedalOverlapThreshold().value &&
        m_throttleInput > 0.5f &&
        m_throttleMinusBrake >= 0.0f) {
        return 1.1f;
    }
    return m_throttleMinusBrake;
}

// FUNCTION: DRIVER 0x008AF800
int32_t VehicleDynamics::IsBrakingHardAtIdle() const {
    const VehicleDynamicsSpec *spec = static_cast<const VehicleDynamicsSpec *>(m_vehicleSpec);
    if (spec->GetBrakeIdleA().value * spec->GetBrakeIdleB().value >= m_frontBrakeBudget &&
        static_cast<float>(fabs(static_cast<double>(m_throttleInput))) < 0.1f) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x008BBD60
VehicleWheel *VehicleDynamics::GetWheel(uint32_t wheelIdx) {
    if (wheelIdx <= 7u && m_wheelValidFlags[wheelIdx] != 0) {
        return &m_wheels[wheelIdx];
    }
    return 0;
}

// FUNCTION: DRIVER 0x008BBD90
const VehicleWheel *VehicleDynamics::GetWheelConst(uint32_t wheelIdx) const {
    if (wheelIdx <= 7u && m_wheelValidFlags[wheelIdx] != 0) {
        return &m_wheels[wheelIdx];
    }
    return 0;
}

// FUNCTION: DRIVER 0x008BBDE0
float VehicleDynamics::GetDamagePowerScale() const {
    float scale = 1.0f;
    if (m_normalizedDamage > 0.9f) {
        scale = 0.8f;
    }
    return scale;
}

static inline float Vec4_Dot4(const Vec4f &a, const Vec4f &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

// FUNCTION: DRIVER 0x008BC3D0
float VehicleDynamics::GetForwardSpeed() const {
    return Vec4_Dot4(m_cachedWorldMatrix.row2, m_cachedLinearVelocity);
}

// FUNCTION: DRIVER 0x008BCAF0
void VehicleDynamics::ApplyGravityOrAirborneAccel(
    const VehicleDynamicsSpec *spec,
    VehicleStepForces *stepForces) const {
    if (m_loadedWheelsCount > 0u) {
        stepForces->m_extraAccel = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
        VehicleDynamicsSpecFloat grav = spec->GetGroundGravity();
        VehicleDynamicsSpecFloat mass = spec->GetMass();
        float g = grav.value;
        float m = mass.value;
        stepForces->m_linearImpulse.y += (m * g) * 0.04f;
    } else {
        stepForces->m_extraAccel = Vec4fInit(0.0f, spec->GetAirGravity().value, 0.0f, 0.0f);
    }
}

// ============================================================================
// VehicleWheel & WheelInitDesc pure leaves (000F07EF)
// ============================================================================

extern const PhysicsMaterialProperty g_PhysicsMaterialPropertyTable[128] = {
    { 0.55f, 0.84f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [0]
    { 0.55f, 0.84f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [1]
    { 0.01f, 0.9f, 1.0f, 0.7f, 0x96965460u, 0.25f, 1.0f, 1.0f }, // [2]
    { 0.55f, 0.84f, 1.1f, 0.7f, 0x18180060u, 0.2f, 1.0f, 1.0f }, // [3]
    { 0.2f, 0.9f, 1.0f, 0.7f, 0x60606080u, 0.15f, 1.0f, 1.0f }, // [4]
    { 0.55f, 0.84f, 1.0f, 1.0f, 0x24303060u, 0.0f, 1.0f, 0.0f }, // [5]
    { 0.25f, 0.7f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [6]
    { 0.2f, 0.9f, 1.0f, 0.7f, 0x60606080u, 0.0f, 1.0f, 1.0f }, // [7]
    { 0.55f, 0.84f, 1.0f, 1.0f, 0x60606080u, 0.2f, 1.0f, 0.0f }, // [8]
    { 0.01f, 0.35f, 0.5f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [9]
    { 0.8f, 0.9f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [10]
    { 0.2f, 0.8f, 1.0f, 1.0f, 0x60606080u, 0.2f, 1.0f, 0.0f }, // [11]
    { 0.55f, 0.84f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [12]
    { 0.2f, 0.9f, 1.1f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [13]
    { 0.6f, 0.9f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [14]
    { 0.55f, 0.84f, 0.8f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [15]
    { 0.55f, 0.84f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [16]
    { 0.0f, 0.0f, 0.0f, 0.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [17]
    { 0.4f, 0.3f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [18]
    { 0.95f, 0.3f, 0.1f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [19]
    { 0.2f, 0.7f, 1.0f, 0.5f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [20]
    { 0.55f, 0.84f, 1.0f, 1.0f, 0x60606080u, 0.1f, 1.0f, 0.0f }, // [21]
    { 0.65f, 0.84f, 1.0f, 2.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [22]
    { 0.65f, 0.84f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [23]
    { 0.1f, 0.9f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [24]
    { 0.55f, 0.84f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [25]
    { 0.01f, 0.35f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [26]
    { 0.2f, 2.0f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [27]
    { 0.4f, 0.0f, 1.0f, 0.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [28]
    { 0.55f, 0.84f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [29]
    { 0.55f, 0.84f, 1.0f, 1.0f, 0x24303060u, 0.1f, 1.0f, 0.0f }, // [30]
    { 0.6f, 0.9f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [31]
    { 0.6f, 0.9f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [32]
    { 0.6f, 0.9f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [33]
    { 0.6f, 0.9f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [34]
    { 0.6f, 0.9f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [35]
    { 0.6f, 0.9f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [36]
    { 0.6f, 0.9f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [37]
    { 0.6f, 0.9f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [38]
    { 0.25f, 0.7f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [39]
    { 0.25f, 0.7f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [40]
    { 0.55f, 0.84f, 0.8f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [41]
    { 0.55f, 0.84f, 0.8f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [42]
    { 0.55f, 0.84f, 0.8f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [43]
    { 0.6f, 0.9f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [44]
    { 0.6f, 0.9f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [45]
    { 0.25f, 0.7f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [46]
    { 0.55f, 0.84f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [47]
    { 0.55f, 0.84f, 0.8f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [48]
    { 0.55f, 0.84f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [49]
    { 0.55f, 0.84f, 0.8f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [50]
    { 0.6f, 0.9f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [51]
    { 0.55f, 0.84f, 0.8f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [52]
    { 0.6f, 0.9f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [53]
    { 0.6f, 0.9f, 1.0f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [54]
    { 0.55f, 0.84f, 0.8f, 1.0f, 0x60606080u, 0.0f, 1.0f, 0.0f }, // [55]
    { 0.55f, 0.84f, 1.0f, 1.0f, 0x60606080u, 0.1f, 1.0f, 0.0f }, // [56]
    { 0.55f, 0.84f, 1.0f, 1.0f, 0x24303060u, 0.0f, 1.0f, 0.0f }  // [57]
};

static __forceinline float ClampFloat(float v, float lo, float hi) {
    float r = (v > hi) ? hi : v;
    return (r < lo) ? lo : r;
}

static inline Vec4f Vec4_Sub(const Vec4f &a, const Vec4f &b) {
    Vec4f r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    r.w = a.w - b.w;
    return r;
}

static __forceinline const PhysicsMaterialProperty *GetSurfaceEntryPtr(int32_t id) {
    if (id >= 0x80) {
        return &g_PhysicsMaterialPropertyTable[id - 0x80];
    }
    return &g_PhysicsMaterialPropertyTable[id];
}

static __forceinline float LookupSurfaceGripInline(int32_t id) {
    if (id == -2) {
        return 0.0f;
    }
    if (id != -1) {
        return GetSurfaceEntryPtr(id)->m_gripMultiplier;
    }
    return 1.0f;
}

static __forceinline float LookupSurfaceRollingDragInline(int32_t id) {
    if (id == -2) {
        return 0.0f;
    }
    if (id != -1) {
        return GetSurfaceEntryPtr(id)->m_rollingResistanceScale;
    }
    return 1.0f;
}

// FUNCTION: DRIVER 0x008B6E70
WheelInitDesc::WheelInitDesc() {
    m_mountPos = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_wheelSlotFlags = 4;
    m_isSteered = 0;
    m_isDriven = 0;
    m_hasHandbrake = 0;
    m_restCompression = 0.0f;
}

// FUNCTION: DRIVER 0x008B6ED0
Vec4f VehicleWheel::GetNegatedLateralAxis() const {
    return Vec4fInit(
        -m_contactFrame.row1.x,
        -m_contactFrame.row1.y,
        -m_contactFrame.row1.z,
        -m_contactFrame.row1.w);
}

static __forceinline Vec4f Vec4_AddInline(const Vec4f &a, const Vec4f &b) {
    return Vec4fInit(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w);
}

static __forceinline Vec4f Vec4_SubInline(const Vec4f &a, const Vec4f &b) {
    return Vec4fInit(a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w);
}

static __forceinline Vec4f Vec4_MulInline(const Vec4f &a, const Vec4f &b) {
    return Vec4fInit(a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w);
}

// FUNCTION: DRIVER 0x008B7640
void VehicleWheel::SetTireHeat(float heat) {
    m_tireHeat = ClampFloat(heat, 0.0f, 1.0f);
}

// FUNCTION: DRIVER 0x008B7B40
Vec4f VehicleWheel::GetSuspensionForce() const {
    return m_suspensionForce;
}

// FUNCTION: DRIVER 0x008B7B70
Vec4f VehicleWheel::GetLateralTireForce() const {
    return m_lateralTireForce;
}

// FUNCTION: DRIVER 0x008B7BA0
Vec4f VehicleWheel::GetLongitudinalTireForce() const {
    return m_longitudinalTireForce;
}

// FUNCTION: DRIVER 0x008B7BD0
Vec4f VehicleWheel::GetRollingResistanceForce() const {
    return m_rollingResistanceForce;
}

// FUNCTION: DRIVER 0x008B7C80
void VehicleWheel::ZeroStepForces() {
    m_suspensionForce = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_lateralTireForce = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_longitudinalTireForce = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_rollingResistanceForce = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    if (!(m_suspensionCompression > -m_maxSuspensionDrop) || m_surfaceMaterialId == -2) {
        m_microSlipDisplacement = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
        m_drivenReactionForce = 0.0f;
        m_surfaceVelocity = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    }
    m_field_158 = 0.0f;
}

static inline Vec4f Vec4_Splat(float s) {
    Vec4f r;
    r.x = s;
    r.y = s;
    r.z = s;
    r.w = s;
    return r;
}

// FUNCTION: DRIVER 0x008B7E40
void VehicleWheel::ComputeForceLeverArm(
    Vec4f *outArm,
    const Mat44f *chassisWorld,
    const VehicleWheelSpec *spec) const {
    *outArm = m_contactPointWorld;
    float dropLimit = spec->GetLeverArmDropLimit().value;
    if (dropLimit > m_suspensionCompression) {
        Vec4f delta = Vec4_Splat(dropLimit - m_suspensionCompression);
        *outArm = Vec4_AddInline(*outArm, Vec4_MulInline(chassisWorld->row1, delta));
    }
    *outArm = Vec4_SubInline(*outArm, chassisWorld->row3);
}

// FUNCTION: DRIVER 0x008B7F90
float VehicleWheel::GetSurfaceGripMultiplier() const {
    int32_t id = m_surfaceMaterialId;
    if (id == -2) {
        return 0.0f;
    }
    if (id != -1) {
        return GetSurfaceEntryPtr(id)->m_gripMultiplier;
    }
    return 1.0f;
}

// FUNCTION: DRIVER 0x008B7FC0
float VehicleWheel::GetSurfaceSoftnessFactor() const {
    int32_t id = m_surfaceMaterialId;
    if (id == -2) {
        return 0.0f;
    }
    if (id != -1) {
        return GetSurfaceEntryPtr(id)->m_softnessFactor;
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x008B7FF0
float VehicleWheel::GetSurfaceRoughnessAmplitude() const {
    int32_t id = m_surfaceMaterialId;
    if (id == -2) {
        return 0.0f;
    }
    if (id != -1) {
        return GetSurfaceEntryPtr(id)->m_roughnessAmplitude;
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x008B8040
bool VehicleWheel::IsGroundedOnStaticSurface() const {
    if (m_rayHitFraction == 0.0f) {
        return false;
    }
    if (!(m_suspensionCompression > -m_maxSuspensionDrop)) {
        return false;
    }
    if (m_surfaceMaterialId == -2) {
        return false;
    }
    if (m_isOnMovingBody != 0) {
        return false;
    }
    return true;
}

static inline Vec4f Vec4_Dot4SplatWYZx(const Vec4f &a, const Vec4f &b) {
    float d = ((a.w * b.w + a.y * b.y) + a.z * b.z) + a.x * b.x;
    Vec4f r;
    r.x = d;
    r.y = d;
    r.z = d;
    r.w = d;
    return r;
}

// FUNCTION: DRIVER 0x008B8090
void VehicleWheel::UpdateSuspensionCompressionFromRay(const Mat44f *chassisWorld) {
    m_prevSuspensionCompression = m_suspensionCompression;
    Vec4f diff = Vec4_Sub(m_contactPointWorld, m_rayStartWorld);
    m_suspensionCompression = Vec4_Dot4SplatWYZx(chassisWorld->row1, diff).x;
}

// FUNCTION: DRIVER 0x008B9780
float VehicleWheel::EstimateLateralCorneringForce(const VehicleWheelSpec *spec) const {
    float stiffness = spec->GetCorneringStiffness().value;
    float maxLat = spec->GetMaxLateralForce().value;
    float force = ClampFloat(m_slipAngleRad * stiffness, -maxLat, maxLat);
    return LookupSurfaceGripInline(m_surfaceMaterialId) * force;
}

// FUNCTION: DRIVER 0x008B9830
void VehicleWheel::UpdateStandaloneSpinAndHeat(float groundSpeed) {
    m_groundLongitudinalSpeed = groundSpeed;
    m_field_13C = 0.0f;
    if (groundSpeed * groundSpeed < 5.0f) {
        float slip = (groundSpeed - m_wheelSurfaceSpeed) * 0.04f + m_microSlipDisplacement.z;
        m_microSlipDisplacement.z = ClampFloat(slip, -0.03f, 0.03f);
    }
    if (static_cast<float>(fabs(static_cast<double>(groundSpeed - m_wheelSurfaceSpeed))) > 5.0f) {
        m_tireHeat = (1.0f - m_tireHeat) * 0.04f + m_tireHeat;
    } else {
        m_tireHeat = (-m_tireHeat) * 0.01f + m_tireHeat;
    }
}

static inline float Vec4_Dot4ZWYX1(const Vec4f &a, const Vec4f &b) {
    return a.z * b.z + a.w * b.w + a.y * b.y + a.x * b.x;
}

static inline float Vec4_Dot4ZWYX2(const Vec4f &a, const Vec4f &b) {
    return b.x * a.x + b.y * a.y + b.w * a.w + b.z * a.z;
}

static inline Vec4f Vec4_Mul4S(const Vec4f &a, float s) {
    Vec4f r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    r.w = a.w * s;
    return r;
}

static inline Vec4f Vec4_Abs(const Vec4f &v) {
    Vec4f tmp = v;
    uint32_t u[4];
    memcpy(u, &tmp, sizeof(u));
    u[0] &= 0x7FFFFFFFu;
    u[1] &= 0x7FFFFFFFu;
    u[2] &= 0x7FFFFFFFu;
    u[3] &= 0x7FFFFFFFu;
    memcpy(&tmp, u, sizeof(tmp));
    return tmp;
}

// FUNCTION: DRIVER 0x008BA760
void VehicleWheel::SolveRollingResistance(
    const VehicleWheelSpec *spec,
    const VehicleStepForces *stepForces,
    uint32_t wheelCount) {
    float baseDrag = (spec->GetRollingDragCoeff().value * (-0.25f)) / static_cast<float>(wheelCount);
    float surfDrag = LookupSurfaceRollingDragInline(m_surfaceMaterialId);
    float powerScale = stepForces->m_powerScale;
    float scaledDrag = surfDrag * baseDrag;
    float clamped = (powerScale < 0.0f) ? 0.0f : powerScale;
    float coeff = clamped * scaledDrag;
    float fwdSpeed1 = Vec4_Dot4ZWYX1(m_contactFrame.row0, m_contactVelocity);
    float absSpeed = Vec4_Abs(Vec4_Splat(fwdSpeed1)).x;
    float speedFactor = (absSpeed > 1.0f) ? 1.0f : absSpeed;
    float k = speedFactor * coeff;
    float fwdSpeed2 = Vec4_Dot4ZWYX2(m_contactFrame.row0, m_contactVelocity);
    Vec4f scaledAxis = Vec4_Mul4S(m_contactFrame.row0, k);
    m_rollingResistanceForce = Vec4_MulInline(scaledAxis, Vec4_Splat(fwdSpeed2));
}

// FUNCTION: DRIVER 0x008BBE20
__declspec(noinline) uint32_t VehicleDynamics::GetWheelsInContactCount() const {
    return m_wheelsInContactCount;
}

// FUNCTION: DRIVER 0x008AD990
__declspec(noinline) uint32_t VehicleDynamics::GetWheelsInContactCountThunk() const {
    return GetWheelsInContactCount();
}

// FUNCTION: DRIVER 0x008AC6E0
uint32_t VehicleDynamics::GetWheelCount() const {
    return m_wheelCount;
}

// FUNCTION: DRIVER 0x008ABB60
void *VehicleDynamics::GetRigidBody() const {
    return m_havokRigidBody;
}

// FUNCTION: DRIVER 0x008ABB70
int32_t VehicleDynamics::GetSimState() const {
    return m_dynamicsSimState;
}

// FUNCTION: DRIVER 0x008AD620
void *VehicleDynamics::GetPowertrain() {
    return &m_powertrain;
}

// FUNCTION: DRIVER 0x008AD630
const void *VehicleDynamics::GetPowertrainConst() const {
    return &m_powertrain;
}

// FUNCTION: DRIVER 0x008AD6D0
float VehicleDynamics::GetThrottleMinusBrake() const {
    return m_throttleMinusBrake;
}

// FUNCTION: DRIVER 0x008AD710
float VehicleDynamics::GetSteeringInput() const {
    return m_steeringInput;
}

// FUNCTION: DRIVER 0x008AD800
float VehicleDynamics::GetThrottleInput() const {
    return m_throttleInput;
}

// FUNCTION: DRIVER 0x008AD810
float VehicleDynamics::GetThrottleMinusBrakeConst() const {
    return m_throttleMinusBrake;
}

// FUNCTION: DRIVER 0x008AD9A0
uint32_t VehicleDynamics::GetWheelsOnMovingBodyCount() const {
    return m_wheelsOnMovingBodyCount;
}

// FUNCTION: DRIVER 0x008B7C00
int32_t VehicleWheel::GetSurfaceMaterialId() const {
    return m_surfaceMaterialId;
}

// FUNCTION: DRIVER 0x008B7C30
float VehicleWheel::GetGroundLongitudinalSpeed() const {
    return m_groundLongitudinalSpeed;
}

// FUNCTION: DRIVER 0x008B7C40
void VehicleWheel::SetSurfaceSpeed(float speed) {
    m_wheelSurfaceSpeed = speed;
}

// FUNCTION: DRIVER 0x008B7C60
void *VehicleWheel::GetContactFrame() {
    return this;
}

// FUNCTION: DRIVER 0x008BBD40
float VehicleDynamics::GetSteerAngleScaled() const {
    return m_steerAngleScaled;
}

// FUNCTION: DRIVER 0x008C2400
VehiclePowertrain::VehiclePowertrain() { isInitialized = 0; }

// FUNCTION: DRIVER 0x008C2410
VehiclePowertrain::~VehiclePowertrain() {}

// FUNCTION: DRIVER 0x008C27D0
float VehiclePowertrain::GetEngineRpm() const { return engineRpm; }

// FUNCTION: DRIVER 0x008C27E0
void VehiclePowertrain::SetEngineRpm(float rpm) { engineRpm = rpm; }

// FUNCTION: DRIVER 0x008C2810
void VehiclePowertrain::SetSmoothedLoad(float load) { smoothedLoad = load; }

// FUNCTION: DRIVER 0x008C2880
float VehiclePowertrain::GetDrivetrainSpeed() const { return drivetrainRpm * (wheelRadiusScaled * finalDriveRatio * 0.10471976f); }

// FUNCTION: DRIVER 0x008C28A0
float VehiclePowertrain::ComputeSpeedForGearAndRpm(int gear, float rpm) const { return rpm * (gearRatios[gear] * wheelRadiusScaled * finalDriveRatio * 0.10471976f); }

// FUNCTION: DRIVER 0x008C28C0
float VehiclePowertrain::GetEngineAngularAccel() const { return engineAngularAccel; }

// FUNCTION: DRIVER 0x008C2740
void VehiclePowertrain::ResetState() {
    engineRpm = idleRpm;
    clutchDisengaged = 1;
    currentGear = 1;
    clutchEngagement = 0.0f;
    drivetrainRpm = 0.0f;
    throttleInput = 0.0f;
    isReverseRequested = 0;
    wheelGroundSpeed = 0.0f;
    lockFlags = 0;
}

// FUNCTION: DRIVER 0x008C28D0
void VehiclePowertrain::SetGearAndClutch(int gear, bool8_t clutch) {
    currentGear = gear;
    clutchDisengaged = clutch;
    isShifting = clutch;
    if (clutch) throttleInput = 0.0f;
}

// FUNCTION: DRIVER 0x008C2900
float VehiclePowertrain::ComputeClutchSlipNorm() const {
    float speed = wheelGroundSpeed / (gearRatios[currentGear] * wheelRadiusScaled * finalDriveRatio * 0.10471976f);
    if (speed < idleRpm) speed = idleRpm;
    return (engineRpm - speed) / (redlineRpm - idleRpm);
}

// FUNCTION: DRIVER 0x008B6F40
void VehicleWheel::SetDrivenFlag(bool8_t driven) { m_isDriven = driven; }

// FUNCTION: DRIVER 0x0062C910
void CollisionSystem::Shutdown() {}

// FUNCTION: DRIVER 0x0062C920
void **CollisionSystem::GetCallbackList() {
    return &callback_list_pool_head;
}

// FUNCTION: DRIVER 0x0062C930
void CollisionSystem::OnCallbackRegistered() {}

// FUNCTION: DRIVER 0x0062C940
int32_t CollisionCallbackPayload::GetLuaFuncRef() {
    return lua_func_ref;
}

// FUNCTION: DRIVER 0x0062C9A0
GameVehicle **CollisionCallbackPayload::GetGameVehicle(GameVehicle **out) {
    *out = game_vehicle;
    return out;
}

// FUNCTION: DRIVER 0x0062C9B0
bool CollisionCallbackPayload::MatchesWhereIWasHitMask(int zone) {
    if (where_i_was_hit_mask & (1u << zone))
        return true;
    return false;
}

// FUNCTION: DRIVER 0x004990D0
bool __cdecl SurfaceMaterial_IsSparkableHard(int id) {
    if (id == 2 || id == 3 || id == 4 || id == 17 || id == 6 || id == 0x86 || id == 15 ||
        id == 0x8f || id == 10 || id == 0x8a || id == 18 || id == 0x92 || id == 12 || id == 0x8c)
        return true;
    return false;
}

// FUNCTION: DRIVER 0x00499130
bool __cdecl SurfaceMaterial_IsSoftOrDusty(int id) {
    if (id == 11 || id == 14 || id == 0x8b || id == 0x8e ||
        id == 9 || id == 23 || id == 26 || id == 22)
        return true;
    return false;
}

// FUNCTION: DRIVER 0x008E93E0
float VehiclePulseOverlayComponent::GetIntensity() const {
    return (1.0f - static_cast<float>(fabs(m_timer + m_timer - 1.0f))) * 0.75f;
}

// FUNCTION: DRIVER 0x008ED5B0
bool VehicleSpatialRoadProxy::TickUpdateCountdown() {
    if (!m_updateCountdown) {
        m_updateCountdown = 4;
        return true;
    }
    --m_updateCountdown;
    return false;
}

// FUNCTION: DRIVER 0x0086FF50
int32_t VehiclePanelState::IsPanel2Idle() const {
    if (panel2Active == 0 && !panel2Open) return 1;
    return 0;
}

// FUNCTION: DRIVER 0x008730F0
DeformPanelState *VehiclePanelState::GetDeformPanelState(int32_t index) const {
    if (panels && partCount > 0) return panels + index;
    return 0;
}

// FUNCTION: DRIVER 0x00875A50
void VehiclePanelState::SetInCarArmsMatrix(const Mat44f *matrix) {
    inCarArms = *matrix;
}

// FUNCTION: DRIVER 0x008DB930
Vec4f *VehicleActorVelocity::GetLinearVelocity(Vec4f *out) {
    physics->GetLinearVelocity(out);
    return out;
}

// FUNCTION: DRIVER 0x008DC760
Vec4f *VehicleActorVelocity::GetFullBodyLinearVelocity(Vec4f *out, uint32_t) {
    physics->GetLinearVelocity(out);
    return out;
}

// FUNCTION: DRIVER 0x0077A160
bool CivilianLaneRestrictions::IsLaneTrackStopped(const TrafficLaneChain *lane) const {
    if (enabled) {
        int32_t id = lane->trackId;
        const Link *end = &tracks;
        const Link *it = tracks.next;
        while (it != end && static_cast<const Node *>(it)->trackId != id) it = it->next;
        return it == end;
    }
    return false;
}

// FUNCTION: DRIVER 0x0077A1B0
bool CivilianLaneRestrictions::IsLaneTrackAbandoned(const TrafficLaneChain *lane) const {
    if (enabled && checkAbandoned) {
        int32_t id = lane->trackId;
        const Link *end = &tracks;
        const Link *it = tracks.next;
        while (it != end && static_cast<const Node *>(it)->trackId != id) it = it->next;
        return it == end;
    }
    return false;
}

// FUNCTION: DRIVER 0x005594A0 SIZE 78
bool CharacterOccupantModelMgr::SelectPot(uint32_t hash) {
    m_selectedPot = 0;
    for (uint16_t i = 0; i < m_table->m_potCount; ++i) {
        if (m_table->m_pots[i].hash == hash) {
            m_selectedPot = &m_table->m_pots[i];
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x008EC2E0 SIZE 28
void TrailerPathBuffer96::ResetTiming() {
    startTime = 0.0f;
    sampleDt = 0.0f;
    invSampleDt = 0.0f;
}

// FUNCTION: DRIVER 0x008ECAE0 SIZE 38
void TrailerPathBuffer96::Clear() {
    sample_count = 0;
    startTime = 0.0f;
    sampleDt = 0.0f;
    invSampleDt = 0.0f;
}

// FUNCTION: DRIVER 0x008EC3D0 SIZE 12
bool TrailerPathBuffer96::HasSamples() const {
    return sample_count != 0;
}

// FUNCTION: DRIVER 0x008EC340 SIZE 7
float TrailerPathBuffer96::GetStartTime() const {
    return startTime;
}

// FUNCTION: DRIVER 0x008EC320 SIZE 17
void TrailerPathBuffer96::SetStartTime(float value) {
    startTime = value;
}

// FUNCTION: DRIVER 0x008EC380 SIZE 7
float TrailerPathBuffer96::GetSampleDt() const {
    return sampleDt;
}

// FUNCTION: DRIVER 0x008EC350 SIZE 37
void TrailerPathBuffer96::SetSampleDt(float value) {
    sampleDt = value;
    invSampleDt = 1.0f / value;
}

// FUNCTION: DRIVER 0x008EC3B0 SIZE 7
uint32_t TrailerPathBuffer96::GetCount() const {
    return sample_count;
}

// FUNCTION: DRIVER 0x008EC390 SIZE 6
uint32_t TrailerPathBuffer96::GetCapacity() const {
    return 96;
}

// FUNCTION: DRIVER 0x008EC3C0 SIZE 14
TrailerPathSample *TrailerPathBuffer96::GetSample(uint32_t index) {
    return &samples[index];
}

// FUNCTION: DRIVER 0x008EC3E0 SIZE 20
float TrailerPathBuffer96::GetEndTime() const {
    return startTime + samples[sample_count - 1].pos_xyz_and_time_w.w;
}

// FUNCTION: DRIVER 0x008EC300 SIZE 28
void TrailerPathBuffer20::ResetTiming() {
    startTime = 0.0f;
    sampleDt = 0.0f;
    invSampleDt = 0.0f;
}

// FUNCTION: DRIVER 0x008ED0D0 SIZE 38
void TrailerPathBuffer20::Clear() {
    sample_count = 0;
    startTime = 0.0f;
    sampleDt = 0.0f;
    invSampleDt = 0.0f;
}

// FUNCTION: DRIVER 0x008ECDC0 SIZE 12
bool TrailerPathBuffer20::HasSamples() const {
    return sample_count != 0;
}

// FUNCTION: DRIVER 0x008ECD60 SIZE 7
float TrailerPathBuffer20::GetStartTime() const {
    return startTime;
}

// FUNCTION: DRIVER 0x008ECD40 SIZE 17
void TrailerPathBuffer20::SetStartTime(float value) {
    startTime = value;
}

// FUNCTION: DRIVER 0x008ECDA0 SIZE 7
float TrailerPathBuffer20::GetSampleDt() const {
    return sampleDt;
}

// FUNCTION: DRIVER 0x008ECD70 SIZE 37
void TrailerPathBuffer20::SetSampleDt(float value) {
    sampleDt = value;
    invSampleDt = 1.0f / value;
}

// FUNCTION: DRIVER 0x008ECDB0 SIZE 7
uint32_t TrailerPathBuffer20::GetCount() const {
    return sample_count;
}

// FUNCTION: DRIVER 0x008ECDD0 SIZE 20
float TrailerPathBuffer20::GetEndTime() const {
    return startTime + samples[sample_count - 1].pos_xyz_and_time_w.w;
}

float g_VehiclePowertrainLaunchSpeedFactor = 2.5f; // 0x00F3F36C

// FUNCTION: DRIVER 0x008ABC70 SIZE 0xD
float VehicleDynamics::GetSubstepInterpAlpha() const {
    return m_substepAccumDt * 25.0f;
}

// FUNCTION: DRIVER 0x008AD7F0 SIZE 0x7
int32_t VehicleDynamics::GetCurrentGear() const {
    return m_powertrain.currentGear;
}

// FUNCTION: DRIVER 0x008BBDC0 SIZE 0xC
bool VehicleDynamics::IsInReverseGear() const {
    return m_powertrain.currentGear == 0;
}

// FUNCTION: DRIVER 0x008BBD50 SIZE 0xD
float VehicleDynamics::GetSteerAngleRad() const {
    return m_steerAngleScaled * 0.0015339808305725455f;
}

// FUNCTION: DRIVER 0x008C2800 SIZE 0x7
float VehiclePowertrain::GetSmoothedLoad() const {
    return smoothedLoad;
}

// FUNCTION: DRIVER 0x008C2960 SIZE 0x1B
float VehiclePowertrain::GetMinFirstGearSpeed() const {
    float speed = idleRpm * (gearRatios[1] * wheelRadiusScaled * finalDriveRatio * 0.10471976f);
    return fabsf(speed) * g_VehiclePowertrainLaunchSpeedFactor;
}

// FUNCTION: DRIVER 0x008B7940
void VehicleWheel::Init(const WheelInitDesc *desc) {
    m_localMountPos = desc->m_mountPos;
    ResetContactFrame();
    m_suspensionCompression = desc->m_restCompression;
    m_prevSuspensionCompression = desc->m_restCompression;
    m_microSlipDisplacement = Vec4fInit(0, 0, 0, 0);
    m_isSteered = desc->m_isSteered;
    m_isDriven = desc->m_isDriven;
    m_hasHandbrake = desc->m_hasHandbrake;
    m_field_158 = 0.0f;
}

// FUNCTION: DRIVER 0x008B7A00
void VehicleWheel::ResetContactFrame() {
    m_rayStartWorld = Vec4fInit(0, 0, 0, 0);
    m_contactPointWorld = Vec4fInit(0, 0, 0, 0);
    m_rayHitFraction = 0;
    m_field_004 = 0;
    m_field_008 = 0;
    m_contactNormalWorld = Vec4fInit(0, 0, 0, 0);
    m_surfaceMaterialId = -2;
    m_contactRigidBody = 0;
    m_field_098 = -1;
    m_contactFrame.SetIdentity();
    m_contactOffset84 = Vec4fInit(0, 0, 0, 0);
    m_field_094 = 0;
    m_isOnMovingBody = false;
    m_field_09D = false;
}
