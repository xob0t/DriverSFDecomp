#include "zap/ZapCameraCtrls.h"
#include "common/Vec4fInit.h"
#include <intrin.h>

// FUNCTION: DRIVER 0x007B5FC0
ZapCameraHeightController::ZapCameraHeightController()
    : m_baseHeight(0.0f)
    , m_maxHeight(0.0f)
    , m_obstructionAvoidanceEnabled(1)
    , m_isOverheadClear(1) {
    m_probeClearanceHeights[0] = 6.0f;
    m_probeClearanceHeights[1] = 6.0f;
    m_probeClearanceHeights[2] = 6.0f;
}

// FUNCTION: DRIVER 0x007B6010
ZapCameraHeightController::~ZapCameraHeightController() {
}

// FUNCTION: DRIVER 0x007B6590
ZapCameraHeightController *ZapCameraHeightController::ScalarDeletingDtor(uint32_t flags) {
    this->ZapCameraHeightController::~ZapCameraHeightController();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007B65C0
void ZapCamera::EvaluateOrbitPositionAtYaw(float yawRad, Vec4f *outPos) {
    float dummy1;
    float dummy2;
    ComputeClampedOrbitPosition(
        m_orbitRadius,
        yawRad,
        m_height,
        m_lowLevelFlagA,
        m_lowLevelFlagB,
        m_lowLevelFlagB && m_preserveSlantDist,
        outPos,
        &dummy1,
        &dummy2);
}

// FUNCTION: DRIVER 0x007B6620
ZapCameraYawController::ZapCameraYawController()
    : m_mode(0) {
}

// FUNCTION: DRIVER 0x007B6640
ZapCameraYawController::~ZapCameraYawController() {
}

// FUNCTION: DRIVER 0x007B6B80
ZapCameraYawController *ZapCameraYawController::ScalarDeletingDtor(uint32_t flags) {
    this->ZapCameraYawController::~ZapCameraYawController();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007B6D10
ZapCameraRollController::~ZapCameraRollController() {
}

// FUNCTION: DRIVER 0x007B6DC0
ZapCameraRollController::ZapCameraRollController() {
    new (&m_rollSmoother) AsymmetricFloatFilter(0.05f, 0.05f);
}

// FUNCTION: DRIVER 0x007B6E10
ZapCameraRollController *ZapCameraRollController::ScalarDeletingDtor(uint32_t flags) {
    this->ZapCameraRollController::~ZapCameraRollController();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007B6E40
ZapComponentBase::~ZapComponentBase() {
}

// FUNCTION: DRIVER 0x007B6E50
ZapCameraRoadBoundaryController::ZapCameraRoadBoundaryController()
    : m_collisionState(0)
    , m_cooldownElapsed(0.0f)
    , m_flag1C(0) {
}

// FUNCTION: DRIVER 0x007B6E80
ZapCameraRoadBoundaryController::~ZapCameraRoadBoundaryController() {
}

// FUNCTION: DRIVER 0x007B7A80
ZapCameraRoadBoundaryController *ZapCameraRoadBoundaryController::ScalarDeletingDtor(uint32_t flags) {
    this->ZapCameraRoadBoundaryController::~ZapCameraRoadBoundaryController();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007B7B90
ZapRoadTracker::~ZapRoadTracker() {
}

// FUNCTION: DRIVER 0x007B81B0
ZapRoadTracker *ZapRoadTracker::ScalarDeletingDtor(uint32_t flags) {
    this->ZapRoadTracker::~ZapRoadTracker();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007C0010
void ZapCameraTargetController::SyncGroundHeight() {
    m_groundHeightSmoother.SetTarget(m_owner->m_roadTracker.GetRoadSamplePos().y);
    m_groundHeightSmoother.SnapToTarget();
}

// FUNCTION: DRIVER 0x007C0080
ZapCameraTargetController::ZapCameraTargetController()
    : m_groundHeightOffset(0.0f)
    , m_mode(0)
    , m_field78(0)
    , m_trackedVehicle(0)
    , m_secondaryTrackedVehicle(0)
    , m_flag84(1)
    , m_selectionEnabled(1)
    , m_allowWallSlide(0)
    , m_breakTrackOnInput(1) {
}

// FUNCTION: DRIVER 0x007C0160
ZapCameraTargetController::~ZapCameraTargetController() {
}

// FUNCTION: DRIVER 0x007C1710
ZapCameraTargetController *ZapCameraTargetController::ScalarDeletingDtor(uint32_t flags) {
    this->ZapCameraTargetController::~ZapCameraTargetController();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// ===========================================================================
// AsymmetricFloatFilter & ZapCamera leaves (TU-10: 4 functions)
// ===========================================================================

// FUNCTION: DRIVER 0x005B3770
void AsymmetricFloatFilter::Update(const float &targetVal) {
    float target = targetVal;
    float cur = m_current;
    m_target = target;
    float rate = (target - cur > 0.0f) ? m_lerpUp : m_lerpDown;
    m_current = cur - (cur - target) * rate;
}

// FUNCTION: DRIVER 0x005B9150
Vec4f ZapCamera::GetPosition() const {
    return m_matrix.row3;
}


// FUNCTION: DRIVER 0x005B91B0
Vec4f ZapCamera::GetSmoothedPosition() const {
    return Vec4fInit(
        m_eyePosFilters[0][0],
        m_eyePosFilters[1][0],
        m_eyePosFilters[2][0],
        1.0f);
}

// FUNCTION: DRIVER 0x007B6650 SIZE 10
void ZapCameraYawController::Init(PlayerZapController *owner) {
    m_owner = owner;
}

// FUNCTION: DRIVER 0x007B6BB0 SIZE 10
void ZapCameraRollController::Init(PlayerZapController *owner) {
    m_owner = owner;
}

// FUNCTION: DRIVER 0x007B7BA0 SIZE 10
void ZapRoadTracker::Init(PlayerZapController *owner) {
    m_owner = owner;
}

// FUNCTION: DRIVER 0x007B5340 SIZE 16
void ZapComponentBase::SetEnabled(bool enabled) {
    m_enabled = enabled;
    m_tickCountdown = m_tickInterval;
}
