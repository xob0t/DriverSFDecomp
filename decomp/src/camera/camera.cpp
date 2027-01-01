#include <algorithm>
#include "camera/HeliCamBehavior.h"
#include "camera/CameraActionLeaves.h"
#include "camera/CameraSystem.h"

// Camera transforms, targets and effects.

// FUNCTION: DRIVER 0x005AB4B0
void Camera::InterpolateRenderMatrix(float alpha) {
    Mat44f tmp;
    m_renderMatrix = *Mat4_InterpolateBasisAndPos(&tmp, &m_prevMatrix, &m_matrix, alpha, 1, 2);
    m_matricesDirty = 1;
}

// FUNCTION: DRIVER 0x005AB500
void Camera::SnapshotPreviousState() {
    m_prevFovRadians = m_fovRadians;
    m_prevMatrix = m_matrix;
    m_matricesDirty = 1;
}

// FUNCTION: DRIVER 0x005AB530
int32_t Camera::GetViewport() const {
    return m_viewport;
}

// FUNCTION: DRIVER 0x005AB540
void Camera::SetMatrix(const Mat44f &matrix) {
    m_matrix = matrix;
    m_matricesDirty = 1;
}

// FUNCTION: DRIVER 0x005AB570
const Mat44f &Camera::GetMatrix() const {
    return m_matrix;
}

// FUNCTION: DRIVER 0x005AB580
void Camera::SetPrevMatrix(const Mat44f &matrix) {
    m_prevMatrix = matrix;
    m_matricesDirty = 1;
}

// FUNCTION: DRIVER 0x005AB5B0
const Mat44f &Camera::GetPrevMatrix() const {
    return m_prevMatrix;
}

// FUNCTION: DRIVER 0x005AB5C0
float Camera::GetFov() const {
    return m_fovRadians;
}

// FUNCTION: DRIVER 0x005AB600
void Camera::SetFov(float fovRadians) {
    m_fovRadians = fovRadians;
    m_matricesDirty = 1;
}

// FUNCTION: DRIVER 0x005AB620
void Camera::SetPrevFov(float prevFovRadians) {
    m_prevFovRadians = prevFovRadians;
    m_matricesDirty = 1;
}

// FUNCTION: DRIVER 0x005AB640
float Camera::GetAspectRatio() const {
    return m_aspectRatio;
}

// FUNCTION: DRIVER 0x005AB650
void Camera::SetAspectRatio(float aspectRatio) {
    m_aspectRatio = aspectRatio;
    m_matricesDirty = 1;
}

// FUNCTION: DRIVER 0x005AB670
float Camera::GetNearZ() const {
    return m_nearZ;
}

// FUNCTION: DRIVER 0x005AB680
void Camera::SetNearZ(float nearZ) {
    m_nearZ = nearZ;
    m_matricesDirty = 1;
}

// ============================================================================
// Consolidated TU-10 Camera Modes, Filters & Math Leaves (14 functions)
// ============================================================================

static __forceinline SpecFloatValue GetSpecFloatAt(const CVehicleSpecification *spec, uint32_t specOffset) {
    return spec->m_config.GetParamByOffset(specOffset - 0x310);
}

static inline Vec4f SplatFloatInVec(float d) {
    Vec4f r;
    r.x = d;
    r.y = d;
    r.z = d;
    r.w = d;
    return r;
}

static __forceinline Vec4f Vec4Add(const Vec4f &a, const Vec4f &b) {
    Vec4f r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    r.w = a.w + b.w;
    return r;
}

static __forceinline Vec4f Vec4Sub(const Vec4f &a, const Vec4f &b) {
    Vec4f r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    r.w = a.w - b.w;
    return r;
}

static __forceinline Vec4f Vec4Scale(const Vec4f &a, float s) {
    Vec4f r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    r.w = a.w * s;
    return r;
}

// FUNCTION: DRIVER 0x005AF6B0
float DynamicVehicleChaseCamera::ComputeNormalizedSpeed(
    uint32_t unusedA,
    uint32_t unusedB,
    const Vec4f *velocity,
    const CVehicleSpecification *spec) const
{
    (void)unusedA;
    (void)unusedB;
    SpecFloatValue maxSpeed = GetSpecFloatAt(spec, 0x314C);
    float x = velocity->x;
    float y = velocity->y;
    float z = velocity->z;
    Vec4f d3 = SplatFloatInVec(x * x + y * y + z * z);
    if (d3.x < 1.0f) {
        return 0.0f;
    }
    Vec4f d4 = SplatFloatInVec(velocity->w * velocity->w + x * x + y * y + z * z);
    return sqrtf(d4.x) / maxSpeed.value;
}

// FUNCTION: DRIVER 0x005B3660
WrappedAngle::WrappedAngle(float radians) {
    while (radians > 3.1415927410125732f) {
        radians -= 6.2831854820251465f;
    }
    while (radians < -3.1415927410125732f) {
        radians += 6.2831854820251465f;
    }
    m_radians = radians;
}

// FUNCTION: DRIVER 0x005B36B0
WrappedAngle __cdecl operator-(const WrappedAngle &lhs, const WrappedAngle &rhs) {
    WrappedAngle a = lhs;
    float diff = a.m_radians - rhs.m_radians;
    while (diff > 3.1415927410125732f) {
        diff -= 6.2831854820251465f;
    }
    while (diff < -3.1415927410125732f) {
        diff += 6.2831854820251465f;
    }
    WrappedAngle out;
    out.m_radians = diff;
    return out;
}

// FUNCTION: DRIVER 0x005B37C0
Vec4f Vec4HistoryBuffer5::ComputeMeanDelta() const {
    Vec4f out;
    Vec4f prev = m_samples[0];
    out = Vec4Scale(prev, 0.0f);
    const Vec4f *end = m_samples + m_count;
    const Vec4f *it = m_samples;
    if (it != end) {
        ++it;
        while (it != end) {
            out = Vec4Add(out, Vec4Sub(*it, prev));
            prev = *it;
            ++it;
        }
    }
    if (m_count > 1) {
        out = Vec4Scale(out, 1.0f / static_cast<float>(m_count - 1));
    }
    return out;
}

// FUNCTION: DRIVER 0x005B3AE0
Vec4HistoryBuffer5::Iter Vec4HistoryBuffer5::EraseAt(Vec4HistoryBuffer5::Iter elemIt) {
    Vec4f *dst = elemIt.ptr;
    Vec4f *src = dst + 1;
    Vec4f *end = m_samples + m_count;
    if (src != end) {
        do {
            *dst = *src;
            ++src;
            ++dst;
        } while (src != end);
    }
    --m_count;
    return elemIt;
}

static __forceinline float Wrap2PiRet(float angle) {
    float r = angle - static_cast<float>(static_cast<int32_t>(angle * 0.15915493667125702f)) * 6.2831854820251465f;
    if (angle < 0.0f) {
        return r + 6.2831854820251465f;
    }
    return r;
}

// FUNCTION: DRIVER 0x005B4880
float __cdecl Math_SignedAngleDeltaRadians(float fromRad, float toRad) {
    float a = Wrap2PiRet(fromRad);
    float b = Wrap2PiRet(toRad);
    float delta = b - a;
    if (delta > 3.1415927410125732f) {
        return delta - 6.2831854820251465f;
    }
    if (delta < -3.1415927410125732f) {
        return delta + 6.2831854820251465f;
    }
    return delta;
}

// FUNCTION: DRIVER 0x005B5890
float __cdecl FloatArray_MinWithScalar(float scalar, IndexedFloatRef elem) {
    float v = elem.m_vec[elem.m_lane];
    return (v > scalar) ? scalar : v;
}

// FUNCTION: DRIVER 0x005B5920
void CameraEffectShake::AddRandomJitterXY(Vec4f *ioPos, Vec4f amplitude) {
    float signX = m_rng.NextBool() ? -1.0f : 1.0f;
    float ampX = amplitude.x;
    ioPos->x = static_cast<float>((static_cast<double>(signX) * m_rng.NextFloat01()) * ampX + ioPos->x);

    float signY = m_rng.NextBool() ? -1.0f : 1.0f;
    float ampY = amplitude.y;
    ioPos->y = static_cast<float>((static_cast<double>(m_rng.NextFloat01()) * signY) * static_cast<double>(ampY) + ioPos->y);
}

// FUNCTION: DRIVER 0x005B5B20 SIZE 0x58
WrappedAngle __cdecl Angle_ScaleAndWrapPi(float scale, const WrappedAngle &inAngle) {
    WrappedAngle a = inAngle;
    float val = a.m_radians * scale;
    while (val > 3.1415927410125732f) {
        val -= 6.2831854820251465f;
    }
    while (val < -3.1415927410125732f) {
        val += 6.2831854820251465f;
    }
    WrappedAngle out;
    out.m_radians = val;
    return out;
}

static __forceinline float ClampMinMax(float v, float minV, float maxV) {
    if (v > maxV) {
        v = maxV;
    }
    return (minV > v) ? minV : v;
}

// FUNCTION: DRIVER 0x005B6C20
void DriverEyeCamera::ClampEyeOffset(Vec4f *ioEyeLocal) {
    CVehicleSpecification *spec = m_targetVehicle->m_vehicleSpec;
    Vec4f rest = m_eyeOffsetRest;
    Vec4f diff = Vec4Sub(*ioEyeLocal, rest);

    float maxUp = GetSpecFloatAt(spec, 0x33A4).value;
    float minDown = -GetSpecFloatAt(spec, 0x33A8).value;
    float clampedY = ClampMinMax(diff.y, minDown, maxUp);

    float maxFwd = GetSpecFloatAt(spec, 0x32FC).value;
    float minBack = -GetSpecFloatAt(spec, 0x32F8).value;
    float clampedZ = ClampMinMax(diff.z, minBack, maxFwd);

    Vec4f clamped;
    clamped.x = 0.0f;
    clamped.y = clampedY;
    clamped.z = clampedZ;
    clamped.w = 0.0f;
    *ioEyeLocal = Vec4Add(rest, clamped);
}

// FUNCTION: DRIVER 0x005B90F0
IndexedFloatRef IndexedFloatRef::operator=(const Vec4f &src) {
    Vec4f tmp = src;
    const float *lanes = &tmp.x;
    m_vec[m_lane] = lanes[m_lane];
    return *this;
}

// FUNCTION: DRIVER 0x005BA4A0
void SphericalCamera::StepInertiaAndDamping() {
    if (m_flag460 == 0) {
        m_polarAngleRad -= static_cast<float>(m_polarDir) * m_polarSpeed;
        m_azimuthAngleRad -= static_cast<float>(m_azimuthDir) * m_rotation;
        m_polarSpeed = m_damping * m_polarSpeed;
        m_rotation = m_damping * m_rotation;
        if (m_polarSpeed < 0.0001f) {
            m_polarSpeed = 0.0f;
        }
        if (m_rotation < 0.0001f) {
            m_rotation = 0.0f;
        }
        m_flag460 = 1;
    }
}

// FUNCTION: DRIVER 0x005BA5D0
void SphericalCamera::SetAzimuthVelocity(float speed) {
    m_rotation = speed;
    m_flag460 = 0;
    if (speed < 0.0f) {
        m_rotation = speed * -1.0f;
        m_azimuthDir = -1;
    } else {
        m_azimuthDir = 1;
    }
}

// FUNCTION: DRIVER 0x005BB0C0
uint32_t __cdecl Int64_LessThan(int64_t a, int64_t b) {
    return (a < b) ? 1u : 0u;
}

// FUNCTION: DRIVER 0x005BF150
void ICamShake::SetChannelEnabled(int index, bool8_t value) {
    m_channelEnabled[index] = value;
}

// FUNCTION: DRIVER 0x005BF240
void ICamShake::SetChannel0Params(float a, float b, float c, float d, float e) {
    m_ch0AngleParams[0] = a;
    m_ch0AngleParams[1] = b;
    m_ch0AngleParams[2] = c;
    m_ch0AngleParams[3] = d;
    m_ch0AngleParams[4] = e;
}

// FUNCTION: DRIVER 0x005BF280
void ICamShake::SetChannel1Params(float a, float b, float c, float d, float e) {
    m_ch1SpeedParams[0] = a;
    m_ch1SpeedParams[1] = b;
    m_ch1SpeedParams[2] = c;
    m_ch1SpeedParams[3] = d;
    m_ch1SpeedParams[4] = e;
}

// FUNCTION: DRIVER 0x005BF2F0
void ICamShake::SetChannel3Params(float a, float b, float c, float d, float e) {
    m_ch3HandheldParams[0] = a;
    m_ch3HandheldParams[1] = b;
    m_ch3HandheldParams[2] = c;
    m_ch3HandheldParams[3] = d;
    m_ch3HandheldParams[4] = e;
}

// FUNCTION: DRIVER 0x005C2900
bool ICamShot::IsTransitionActive() {
    return m_flytoState.m_transitionActiveFlag != -1;
}

// FUNCTION: DRIVER 0x005D4720
void CameraSceneAction::OnEnd() {
    if (!m_isEnded) m_isEnded = 1;
}

// FUNCTION: DRIVER 0x005D4740
void CameraSceneAction::SetStartTime(float v) {
    m_startTime = v;
}

// FUNCTION: DRIVER 0x005D4750
void CameraSceneAction::SetEndTime(float v) {
    m_endTime = v;
}

// FUNCTION: DRIVER 0x005D4760
float CameraSceneAction::GetStartTime() {
    return m_startTime;
}

// FUNCTION: DRIVER 0x005D4770
float CameraSceneAction::GetEndTime() {
    return m_endTime;
}

// FUNCTION: DRIVER 0x005D4780
float CameraSceneAction::GetDuration() {
    return m_endTime - m_startTime;
}

// FUNCTION: DRIVER 0x005D4790
bool8_t CameraSceneAction::IsParallelOrInstantFlag() {
    return m_triggerFlag;
}

// FUNCTION: DRIVER 0x005D47B0
bool8_t CameraSceneAction::GetFlag5A() {
    return m_flag5a;
}

// FUNCTION: DRIVER 0x005D47E0
void CameraSceneAction::SetTrackingBlock(CameraSceneTrackingBlock v) {
    m_trackingBlock = v;
}

// FUNCTION: DRIVER 0x005D4800
void CameraSceneAction::SetTargetBinding(const CameraSceneTarget *v) {
    m_targetBinding = *v;
}

// FUNCTION: DRIVER 0x005C29B0
void ICamShot::AdvanceElapsedTime(float seconds) {
    shot_elapsed_sec += seconds;
}

// FUNCTION: DRIVER 0x005C2E40
void ICamShot::SetQualityScoreClamped(float score) {
    if (score > 1.0f) {
        score = 1.0f;
    } else if (score < -1.0f) {
        quality_score = -1.0f;
        return;
    }
    quality_score = score;
}

// FUNCTION: DRIVER 0x005BBBF0
int32_t IntelligentCamera::GetTargetCount() const {
    return m_targetCount;
}

// FUNCTION: DRIVER 0x005C6210
void ICamRoadCandidatePool::Clear() {
    m_count = 0;
    m_cursor = 0;
}

// FUNCTION: DRIVER 0x005C6800
void ICamTarget::SetUseCustomForward(bool8_t enabled) {
    m_useCustomForward = enabled;
}

// FUNCTION: DRIVER 0x005D07D0
bool8_t CameraEffectNitro::IsFinished() const {
    return m_isFinished;
}

// FUNCTION: DRIVER 0x005D6E30
void __cdecl ShiftRenderFlags_AndMask(uint8_t *flag, uint8_t mask) {
    *flag &= mask;
}

// FUNCTION: DRIVER 0x005D02D0
void CameraEffectPullBack::Stop(CameraEffectArgs) {
    m_isActive = 0;
}

// FUNCTION: DRIVER 0x005D02E0
void CameraEffectPullBack::Resume(CameraEffectArgs) {
    m_isActive = 1;
    m_isFinished = 0;
}

// FUNCTION: DRIVER 0x005D07B0
void CameraEffectNitro::Stop(CameraEffectArgs) {
    m_isStopping = 1;
}

// FUNCTION: DRIVER 0x005D0DA0
void CameraEffectRam::Stop(CameraEffectArgs) {
    m_isStopping = 1;
}

// FUNCTION: DRIVER 0x005D47C0 SIZE 10
void CameraSceneAction::SetFlag5A(bool8_t value) {
    m_flag5a = value;
}

// FUNCTION: DRIVER 0x005C6870
bool8_t ICamTarget::IsActive() const {
    return m_isActive;
}

// FUNCTION: DRIVER 0x005C68A0
int32_t ICamTarget::GetKind() const {
    return m_targetKind;
}

// FUNCTION: DRIVER 0x005D0DB0
bool8_t CameraEffectRam::IsFinished() const {
    return m_isFinished;
}

// FUNCTION: DRIVER 0x005BB160 SIZE 30
void IntelligentCamera::SignalMode5() {
    if (m_activeEventMode == 5) {
        m_queueFlag403c = 1;
        m_eventFlag40a5 = 1;
        m_eventFlag40a3 = 1;
    }
}

// FUNCTION: DRIVER 0x005AB5D0 SIZE 7
float Camera::GetMinimumFov() const {
    return 0.7853981852531433f;
}

// FUNCTION: DRIVER 0x005AB5E0 SIZE 7
float Camera::GetMaximumFov() const {
    return 1.5707963705062866f;
}

// FUNCTION: DRIVER 0x005AB5F0 SIZE 7
float Camera::GetFovSlot11() const {
    return -1.0f;
}

// FUNCTION: DRIVER 0x005B5A70 SIZE 7
float BaseCamera::GetMinimumFov() const {
    return m_defaultAngleQuarterPi;
}

// FUNCTION: DRIVER 0x005B5A80 SIZE 7
float BaseCamera::GetMaximumFov() const {
    return m_defaultAngleHalfPi;
}

float g_ICamFovMin_Normal = 0.1745329350233078f;

// FUNCTION: DRIVER 0x005BEF70 SIZE 7
float IntelligentCamera::GetMinimumFov() const {
    return g_ICamFovMin_Normal;
}

float g_ICamFovMax_Normal = 1.5707963705062866f;

// FUNCTION: DRIVER 0x005BEF80 SIZE 7
float IntelligentCamera::GetMaximumFov() const {
    return g_ICamFovMax_Normal;
}

// FUNCTION: DRIVER 0x005C6860 SIZE 11
bool ICamTarget::Reset(uint32_t) {
    m_isActive = 0;
    m_listenerRegistered = 0;
    return false;
}

// FUNCTION: DRIVER 0x005CB020 SIZE 0x1A
Mat44f *HeliCamBehavior::GetCachedFlightMatrix(Mat44f *out) const {
    *out = m_cachedFlightMatrix;
    return out;
}

// FUNCTION: DRIVER 0x005CB6F0 SIZE 0x2A
void HeliCamBehavior::SetWobbleMax(const Vec4f *value) {
    m_wobbleMax = *value;
}

// FUNCTION: DRIVER 0x005CB790 SIZE 0x11
void HeliCamBehavior::SetCameraCatchupFactor(float value) {
    m_transformLerpFilter.m_catchupFactor = value;
}

// FUNCTION: DRIVER 0x005C6830 SIZE 30
void ICamTarget::SetCustomForward(const Vec4f *direction) {
    m_customForward = *direction;
}

// FUNCTION: DRIVER 0x005AED60 SIZE 82
void CameraEffectSystem::AddListener(CameraEffectCompletionListener *listener) {
    if (listener && std::find(m_listeners.Begin(), m_listeners.End(), listener) == m_listeners.End()
            && m_listeners.m_size < 4) {
        m_listeners.PushBack(listener);
    }
}

// FUNCTION: DRIVER 0x005AEDC0 SIZE 89
void CameraEffectSystem::RemoveListener(CameraEffectCompletionListener *listener) {
    CameraEffectCompletionListener **it = std::find(m_listeners.Begin(), m_listeners.End(), listener);
    if (it != m_listeners.End()) {
        m_listeners.Erase(it);
    }
}

// FUNCTION: DRIVER 0x005C60F0
void ICamShotCandidateBank::ResetCursors() {
    fixed_pool.cursor = 0;
    vehicle_pool.cursor = 0;
    road_pool.m_cursor = 0;
    round_robin_pool_index = 0;
}

// FUNCTION: DRIVER 0x005C64F0
void ICamShotCandidateBank::ClearAll() {
    road_pool.m_count = 0;
    road_pool.m_cursor = 0;
    vehicle_pool.count = 0;
    vehicle_pool.cursor = 0;
    fixed_pool.count = 0;
    fixed_pool.cursor = 0;
}

// FUNCTION: DRIVER 0x005BA560
void SphericalCamera::SetDamping(float value) {
    m_damping = value;
}

// FUNCTION: DRIVER 0x005C63E0
void ICamVehicleCandidatePool::Push(GameVehicle *vehicle, Vec4f position, float time) {
    if (count != 32) {
        vehicles[count++] = vehicle;
        lastQueryPosition = position;
        lastQueryTime = time;
    }
}

// FUNCTION: DRIVER 0x005AF030
ListenerNotifyBinder __cdecl CameraEffectListener_ForEachNotify(
    void **first,
    void **last,
    ListenerNotifyBinder binder) {
    for (; first != last; ++first) {
        binder.m_fn(*first, binder.m_effectType);
    }
    return binder;
}

// FUNCTION: DRIVER 0x005BE7C0
float __cdecl Math_Clamp01(float value) {
    float r = (value > 1.0f) ? 1.0f : value;
    return (r < 0.0f) ? 0.0f : r;
}

// FUNCTION: DRIVER 0x005BE800
float ICamCandidateQueue::GetTopScore() const {
    return (m_count == 0) ? -1.0f : m_entries[0].m_qualityScore;
}

// FUNCTION: DRIVER 0x005BF2C0
void ICamShake::AddImpactShake(float deltaAmplitude, float period) {
    float *params = m_ch2ImpactParams;
    params[0] = params[0] + deltaAmplitude;
    params[1] = period;
}

// FUNCTION: DRIVER 0x005C6880
Vec4f ICamTarget::GetPredictedPosition() const {
    return m_predictedPosition;
}

// FUNCTION: DRIVER 0x005C70F0
dsf::ObjectHandle<GameVehicle> ICamTarget::GetVehicle() const {
    dsf::ObjectHandle<GameVehicle> result(0);
    if (m_targetKind == 0) {
        result.ptr = m_vehicle;
    }
    return result;
}

// FUNCTION: DRIVER 0x005D02A0
CameraEffectPullBack::CameraEffectPullBack()
    : m_param0(0.0f)
    , m_pullbackDistance(0.0f)
    , m_behaviourScale(0.0f)
    , m_isActive(0)
    , m_isFinished(0) {
}

// FUNCTION: DRIVER 0x005D02F0
void CameraEffectPullBack::UpdateParams(CameraEffectParams params) {
    m_param0 = params.m_param0;
    m_pullbackDistance = params.m_param1;
}

// FUNCTION: DRIVER 0x005D0EF0
void CameraEffectRam::UpdateParams(CameraEffectParams params) {
    if (params.m_param0 != -3.4028234663852886e+38f) {
        m_chargeRatio = params.m_param0;
        m_impactStrength = params.m_param1;
    }
    if (params.m_stateOrMode != 5) {
        m_ramPhase = params.m_stateOrMode;
    }
}

// FUNCTION: DRIVER 0x005D6E40
void __cdecl ShiftRenderFlags_ApplyOverride(bool8_t *flag, int32_t overrideMode) {
    switch (overrideMode) {
    case 1:
        *flag = 1;
        break;
    case 2:
        *flag = 0;
        break;
    }
}

// FUNCTION: DRIVER 0x005C5010
void ICamShot::Deactivate() {
    quality_score = -1.0f;
    m_flytoState.Reset();
}

// FUNCTION: DRIVER 0x005BB140
void IntelligentCamera::ResetActiveShot() {
    m_activeShot.Deactivate();
    m_activeTargetIndex = -1;
}
