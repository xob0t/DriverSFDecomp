#include "replay/ReplaySpoolerSnap.h"

static inline ReplayVehicleEffectIterator FindEffectByVehicle(
    ReplayVehicleEffectIterator first,
    ReplayVehicleEffectIterator last,
    MatchReplayVehicleId pred) {
    for (; first != last; ++first) {
        if (pred(*first)) {
            break;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x0074B610
ReplayVehicleEffectIterator __cdecl ReplayVehicleEffectsList_RemoveByVehicle(
    ReplayVehicleEffectIterator first,
    ReplayVehicleEffectIterator last,
    MatchReplayVehicleId pred) {
    first = FindEffectByVehicle(first, last, pred);
    if (first == last) {
        return first;
    }
    ReplayVehicleEffectIterator next = first;
    ++next;
    UncheckedIteratorTag tag;
    tag.m_dummy = 0;
    return ReplayVehicleEffects_CompactCopy(next, last, first, pred, tag);
}

// FUNCTION: DRIVER 0x0074B6E0
ReplayTrafficSpoolerProxy::ReplayTrafficSpoolerProxy() {
    m_field_04 = 0;
    m_restoreState = 0;
    GetEngine()->m_trafficSpooler->m_replaySpoolerProxy = this;
}

// FUNCTION: DRIVER 0x0074B720
ReplayTrafficSpoolerProxy::~ReplayTrafficSpoolerProxy() {
    TrafficSpooler *spooler = GetEngine()->m_trafficSpooler;
    if (spooler->m_replaySpoolerProxy == this) {
        spooler->m_replaySpoolerProxy = 0;
    }
}

// FUNCTION: DRIVER 0x0074B760
int32_t ReplayTrafficSpoolerProxy::IsBusy() const {
    if (m_restoreState == 0 && GetEngine()->m_trafficSpooler->AllTrafficVehiclesLoaded()) {
        return 0;
    }
    return 1;
}

// FUNCTION: DRIVER 0x0074B910
bool ReplayTrafficSpoolerProxy::IsRequestedOrLoaded(int32_t modelId) {
    return GetEngine()->m_trafficSpooler->IsRequestedOrLoaded(modelId);
}

// FUNCTION: DRIVER 0x0074B930
bool ReplayTrafficSpoolerProxy::IsMissionVehicleLoaded(int32_t modelId) {
    return GetEngine()->m_trafficSpooler->IsMissionVehicleLoaded(modelId);
}

// FUNCTION: DRIVER 0x0074B950
void ReplayTrafficSpoolerProxy::RequestTrafficVehicles(const uint32_t *modelIds, int32_t count) {
    GetEngine()->m_trafficSpooler->RequestTrafficVehicles(modelIds, count);
}

// FUNCTION: DRIVER 0x0074B970
void ReplayTrafficSpoolerProxy::RequestMissionVehicle(int32_t modelId) {
    GetEngine()->m_trafficSpooler->RequestMissionVehicle(modelId);
}

// FUNCTION: DRIVER 0x0074B990
void ReplayTrafficSpoolerProxy::ReleaseMissionVehicle(int32_t modelId) {
    GetEngine()->m_trafficSpooler->ReleaseMissionVehicle(modelId);
}

// FUNCTION: DRIVER 0x0074B9B0
void ReplayTrafficSpoolerProxy::SetAsPlayerVehicle(int32_t modelId) {
    GetEngine()->m_trafficSpooler->SetAsPlayerVehicle(modelId);
}

static __forceinline bool IsSpoolerIdleInline() {
    TrafficSpooler *spooler = GetEngine()->m_trafficSpooler;
    return (spooler->AllTrafficVehiclesLoaded() &&
            spooler->m_playerSwapState == 0 &&
            spooler->m_pendingOpCount == 0 &&
            spooler->m_pendingQueueA == 0);
}

// FUNCTION: DRIVER 0x0074B9D0
bool __cdecl ReplayTrafficSpoolerProxy::IsSpoolerIdle() {
    return IsSpoolerIdleInline();
}

// FUNCTION: DRIVER 0x0074BB40
void ReplayTrafficSpoolerProxy::Update() {
    switch (m_restoreState) {
    case 1:
        if (IsSpoolerIdle()) {
            ExecuteRestore();
        }
        break;
    case 2:
        if (IsSpoolerIdle()) {
            m_restoreState = 0;
        }
        break;
    }
}

// FUNCTION: DRIVER 0x0074BB80
void ReplayTrafficSpoolerProxy::BeginRestore(const TrafficSpoolerSnapshot *snapshot) {
    m_pendingSnapshot = *snapshot;
    if (IsSpoolerIdleInline()) {
        ExecuteRestore();
    } else {
        m_restoreState = 1;
    }
}

// FUNCTION: DRIVER 0x0074BBF0
ReplayTrafficSpoolerProxy *ReplayTrafficSpoolerProxy::ScalarDeletingDtor(uint32_t flags) {
    this->ReplayTrafficSpoolerProxy::~ReplayTrafficSpoolerProxy();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x0074BC40
bool Quatf::IsFinite() const {
    FloatInVec normSq = LengthSqr();
    return (normSq.x == normSq.x && _finite((double)normSq.x) != 0);
}

// FUNCTION: DRIVER 0x0074BCB0
Vec3f __cdecl Vec3_Copy(const Vec3f *src) {
    Vec3f out;
    out.x = src->x;
    out.y = src->y;
    out.z = src->z;
    return out;
}

// FUNCTION: DRIVER 0x0074BCD0
ReplayCityPropStateData *ReplayCityPropSnapshot::GetStateData() {
    return &m_stateData;
}

// FUNCTION: DRIVER 0x0074BCE0
void ReplayCityPropSnapshot::SetStateData(const ReplayCityPropStateData *src) {
    m_stateData = *src;
}

// FUNCTION: DRIVER 0x0074BD00
void SpoolCentre2D::PackFromVec3(const Vec3f *src) {
    float tx = src->x;
    float tz = src->z;
    x = tx;
    z = tz;
}

// FUNCTION: DRIVER 0x0074BD20
const char * __cdecl ReplayFmt_GetVehicleDeformationGridFormat() {
    return "ddd vt";
}

// FUNCTION: DRIVER 0x0074BD30
uint32_t ReplayGameVehicle::GetHideReasonMask() const {
    return m_hideReasonMask;
}

// FUNCTION: DRIVER 0x0074BD40
uint8_t ReplayGameVehicle::GetVariant5D9() const {
    return m_variant5D9;
}

// FUNCTION: DRIVER 0x0074BD50
bool8_t ReplayGameVehicle::GetForceOpenPanels() const {
    return m_forceOpenPanels;
}

// FUNCTION: DRIVER 0x0074BD60
const char * __cdecl ReplayFmt_GetVehicleSampleFormat() {
    return "tttttttttssbbbb";
}

// FUNCTION: DRIVER 0x0074BD70
const char * __cdecl ReplayFmt_GetVehicleEffectFormat() {
    return "tvtttb";
}

// FUNCTION: DRIVER 0x0074BD80
const char * __cdecl ReplayFmt_GetSoundReplaceFormat() {
    return "ttt";
}

// FUNCTION: DRIVER 0x0074BD90
uint32_t PropSystem::GetDisabledPropTypeCount() const {
    return m_disabledPropTypeCount;
}

// FUNCTION: DRIVER 0x0074BDA0
uint64_t PropSystem::GetDisabledPropTypeEntry(int32_t index) const {
    return m_disabledPropTypes[index];
}

// FUNCTION: DRIVER 0x0074BDC0
Vec4fArr PropSystem::GetPropLinearVelocity(PropHandle handle) const {
    return handle.m_prop->GetLinearVelocity();
}

// FUNCTION: DRIVER 0x0074BDE0
const char * __cdecl ReplayFmt_GetMoodTailFormat() {
    return "tttttttss";
}

// FUNCTION: DRIVER 0x0074BDF0
ReplayGameStateFooter::ReplayGameStateFooter() {
    m_vehicleCount = 0;
    m_gunTargetCount = 0;
    m_vehicleExtraCount = 0;
    m_runtimePropCount = 0;
    m_cityPropCount = 0;
    m_trafficSpoolIdOrFlags = -1;
    m_trafficSpoolU32Count = 0;
    m_trafficSpoolU64Count = 0;
    m_moodLayerCount = 0;
    m_spoolCentreCount = 0;
    m_blastcloudCount = 0;
    m_soundReplaceCount = 0;
    m_disabledPropTypeCount = 0;
    m_playerReplayVehicleId = -1;
    m_pedDensityMultiplier = 1.0f;
    m_pedFlags[0] = 0;
    m_pedFlags[1] = 0;
    m_pedFlags[2] = 0;
    m_pedFlags[3] = 0;
}

// FUNCTION: DRIVER 0x0074BE40
const char * __cdecl ReplayFmt_GetGameStateFooterFormat() {
    return "ttttttttttttttttbbbb";
}

// FUNCTION: DRIVER 0x0074BE50
const char * __cdecl ReplayFmt_GetVehicleSnapshotHeadFormat() {
    return "vtttssssssssss";
}

// FUNCTION: DRIVER 0x0074BE60
const char * __cdecl ReplayFmt_GetVehicleGunTargetFormat() {
    return "ttv";
}

// FUNCTION: DRIVER 0x0074BE70
const char * __cdecl ReplayFmt_GetRuntimePropSnapshotFormat() {
    return "tttcttttttttttttdtss";
}
