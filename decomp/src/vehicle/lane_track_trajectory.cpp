#include "vehicle/LaneTrackTrajectory.h"

// ============================================================================
// LaneTrackData & LaneTrackDataEntry
// ============================================================================

// FUNCTION: DRIVER 0x008F07B0
bool LaneTrackData::UpdateOrDispatchAsync(
    int32_t async,
    float simTime,
    const Mat44 *worldMat,
    const Vec4 *velocity,
    const Vec4 *extents,
    float radius,
    const RoadLocationTracker *roadTracker)
{
    bool result = false;
    if (async == 0) {
        if (m_asyncJobPending != 0) {
            LaneTrackDataService *svc = GetEngine()->m_laneTrackDataService;
            svc->CancelPendingJobFor(LaneTrackDataHandle(this));
        }
        RebuildOccupancy(simTime, worldMat, velocity, extents, radius, roadTracker);
        result = true;
    } else {
        LaneTrackDataService *svc = GetEngine()->m_laneTrackDataService;
        if (svc->SubmitAsyncJob(this, simTime, worldMat, velocity, extents, radius, roadTracker)) {
            m_asyncJobPending = 1;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x008F0870 SIZE 0x3C
void LaneTrackDataEntryArray::Clear() {
    LaneTrackDataEntry *end = m_entries + m_count;
    for (LaneTrackDataEntry *it = m_entries; it != end; ) {
        (it++)->~LaneTrackDataEntry();
    }
    m_count = 0;
}

// FUNCTION: DRIVER 0x008F08B0
LaneTrackData * __cdecl LaneTrackData_PoolAllocAndConstruct(int32_t poolId) {
    void *mem = ObjectPool_Alloc(poolId);
    if (mem != 0) {
        return new (mem) LaneTrackData();
    }
    return 0;
}

// ============================================================================
// LaneTrackDataService
// ============================================================================

// FUNCTION: DRIVER 0x008F0CE0
bool LaneTrackDataService::CancelPendingJobFor(LaneTrackDataHandle targetData) {
    if (m_jobInFlight == 1 && m_targetData == targetData.m_ptr) {
        m_targetData = 0;
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x008F0D00
void LaneTrackDataService::StartWorkerThread() {
    m_jobInFlight = 0;
    m_worker.Start(&LaneTrackData_ThreadProc, this, -1, 0x8000, 0, "LaneTrackData_Thread");
    if (ObjectPool_GetFreeCount(0x58) > 0) {
        ClassFactoryHandle h = ClassFactory_MakeObject(0x10F);
        LaneTrackData *data = static_cast<LaneTrackData *>(h.m_ptr);
        ClassFactory_GetClassInfo(0x10F);
        m_stagingData = data;
        m_inFlightStaging = data;
        return;
    }
    m_stagingData = 0;
    m_inFlightStaging = 0;
}

// FUNCTION: DRIVER 0x008F0D80
LaneTrackDataHandle *LaneTrackDataService::AllocLaneTrackData(LaneTrackDataHandle *outHandle) {
    if (ObjectPool_GetFreeCount(0x58) > 0) {
        ClassFactoryHandle h = ClassFactory_MakeObject(0x10F);
        outHandle->m_ptr = static_cast<LaneTrackData *>(h.m_ptr);
        ClassFactory_GetClassInfo(0x10F);
        return outHandle;
    }
    outHandle->m_ptr = 0;
    return outHandle;
}

// FUNCTION: DRIVER 0x008F0DD0
LaneTrackDataService::LaneTrackDataService()
    : m_rng()
    , m_worker()
    , m_jobInput()
    , m_stagingData(0)
    , m_inFlightStaging(0)
    , m_deferredFrees()
{
    ObjectPool_Create(0x57, 0x30);
    ObjectPool_Create(0x58, 0x14);
    uint64_t qpc;
    QueryPerformanceCounter(&qpc);
    m_rng.Seed(static_cast<uint32_t>(qpc));
    StartWorkerThread();
}

// FUNCTION: DRIVER 0x008F0E40
SpatialRoadProxyHandle LaneTrackDataService::AllocSpatialRoadProxy() {
    if (ObjectPool_GetFreeCount(0x57) > 0) {
        ClassFactoryHandle h = ClassFactory_MakeObject(0x10E);
        VehicleSpatialRoadProxy *proxy = static_cast<VehicleSpatialRoadProxy *>(h.m_ptr);
        ClassFactory_GetClassInfo(0x10E);
        proxy->SetUpdateCountdown(static_cast<uint8_t>(static_cast<int32_t>(m_rng.NextFloat01() * 5.0f)));
        return SpatialRoadProxyHandle(proxy);
    }
    return SpatialRoadProxyHandle(0);
}

// FUNCTION: DRIVER 0x008F0ED0
void LaneTrackDataService::FlushDeferredFrees() {
    LaneTrackData **it = m_deferredFrees.Begin();
    while (it != m_deferredFrees.End()) {
        if (TryFreeLaneTrackData(*it)) {
            it = m_deferredFrees.Erase(it);
        } else {
            ++it;
        }
    }
}

// FUNCTION: DRIVER 0x008F0FA0
void LaneTrackDataService::StopWorkerAndFreeStaging() {
    m_worker.Stop();
    m_jobInFlight = 0;
    if (m_stagingData != 0) {
        LaneTrackData *staging = m_stagingData;
        m_stagingData = 0;
        m_inFlightStaging = 0;
        ClassFactory_DestroyObject(staging);
    }
}

// FUNCTION: DRIVER 0x008F1010
bool LaneTrackDataService::FreeLaneTrackData(LaneTrackData **dataPtr) {
    CancelPendingJobForInline(LaneTrackDataHandle(*dataPtr));
    LaneTrackData *ptr = *dataPtr;
    if (m_jobInFlight == 1 && m_inFlightStaging == ptr) {
        if (m_deferredFrees.m_count == 1) {
            return true;
        }
        _ReadWriteBarrier();
        LaneTrackData **slot = m_deferredFrees.m_data + m_deferredFrees.m_count;
        if (slot != 0) {
            *slot = ptr;
        }
        ++m_deferredFrees.m_count;
        return true;
    }
    ClassFactory_DestroyObject(ptr);
    return true;
}

// FUNCTION: DRIVER 0x008F10B0
LaneTrackDataService::~LaneTrackDataService() {
    StopWorkerAndFreeStaging();
    FlushDeferredFrees();
    ObjectPool_Destroy(0x58);
    ObjectPool_Destroy(0x57);
}

// FUNCTION: DRIVER 0x008F10F0
bool LaneTrackDataService::WaitAndCommitJob() {
    bool swapped = false;
    if (m_worker.m_signaled) {
        WaitForSingleObject(m_worker.m_doneHandle, 0xFFFFFFFF);
        m_worker.m_signaled = 0;
    }
    if (m_targetData != 0) {
        LaneTrackData *staging = m_stagingData;
        TrafficAvoidanceManager *mgr = GetEngine()->m_trafficAvoidanceMgr;
        swapped = mgr->SwapCompletedTrackData(m_targetData, staging);
        if (swapped) {
            m_stagingData = m_targetData;
            m_inFlightStaging = m_targetData;
            m_targetData = 0;
        }
    }
    m_jobInput = LaneTrackDataJobInput();
    m_jobInFlight = 0;
    return swapped;
}

// FUNCTION: DRIVER 0x008F1190
void LaneTrackDataService::FreeSpatialRoadProxy(VehicleSpatialRoadProxy **proxyPtr) {
    if (*proxyPtr != 0) {
        VehicleSpatialRoadProxy *proxy = *proxyPtr;
        ClassFactory_DestroyObject(proxy);
    }
}

// FUNCTION: DRIVER 0x008F11E0
bool LaneTrackDataService::PollAndFlush() {
    bool committed = false;
    if (m_jobInFlight == 1) {
        committed = WaitAndCommitJob();
    }
    FlushDeferredFrees();
    return committed;
}

// FUNCTION: DRIVER 0x008F1200
LaneTrackDataJobInput::LaneTrackDataJobInput()
    : m_simTime(0.0f)
    , m_worldMat()
    , m_velocity()
    , m_extents()
    , m_radius(0.0f)
    , m_roadTracker()
{
}

// ============================================================================
// VehicleTrajectoryBuffer
// ============================================================================

// FUNCTION: DRIVER 0x008F1710
VehicleTrajectoryBuffer::VehicleTrajectoryBuffer() {
    m_startTime = 0.0f;
    m_endTime = 0.0f;
    m_sampleDt = 0.0f;
    m_invSampleDt = 0.0f;
    m_keyframes = 0;
    m_controls = 0;
    m_sampleCount = 0;
    m_capacity = 0;
    m_defaultBlendParam = 0.5f;
    m_flags.reset();
}

// FUNCTION: DRIVER 0x008F1750
VehicleTrajectoryBuffer::~VehicleTrajectoryBuffer() {
}

// FUNCTION: DRIVER 0x008F1760
void VehicleTrajectoryBuffer::InitKeyframesOnly(VehicleTrajectoryKeyframe *keyframes, uint32_t capacity) {
    m_keyframes = keyframes;
    m_startTime = 0.0f;
    m_endTime = 0.0f;
    m_sampleDt = 0.0f;
    m_invSampleDt = 0.0f;
    m_controls = 0;
    m_sampleCount = 0;
    m_capacity = capacity;
    m_defaultBlendParam = 0.5f;
    m_flags.reset();
}

// FUNCTION: DRIVER 0x008F17A0
void VehicleTrajectoryBuffer::InitWithControls(void *storage, uint32_t capacity) {
    VehicleTrajectoryFullStorage *full = static_cast<VehicleTrajectoryFullStorage *>(storage);
    m_keyframes = full->m_keyframes;
    m_controls = full->m_controls;
    m_startTime = 0.0f;
    m_endTime = 0.0f;
    m_sampleDt = 0.0f;
    m_invSampleDt = 0.0f;
    m_sampleCount = 0;
    m_capacity = capacity;
    m_defaultBlendParam = 0.5f;
    m_flags = 0;
}

// FUNCTION: DRIVER 0x008F17F0
bool VehicleTrajectoryBuffer::IsExpiredAtTime(float time) const {
    bool expired = false;
    if (m_sampleCount == 0 || time > m_endTime) {
        expired = true;
    }
    return expired;
}

// FUNCTION: DRIVER 0x008F1830
void VehicleTrajectoryBuffer::DebugNoop(int32_t) const {
}

// FUNCTION: DRIVER 0x008F1880
Vec4 VehicleTrajectoryBuffer::ComputeFiniteDiffVelocityAtIndex(int32_t index) const {
    const Vec4 &prev = m_keyframes[index].m_pose.row0;
    const Vec4 &next = m_keyframes[index + 1].m_pose.row0;
    Vec4 diff = next - prev;
    Vec4 vel;
    vel = m_invSampleDt * diff;
    return vel;
}

// FUNCTION: DRIVER 0x008F1920
Vec4 VehicleTrajectoryBuffer::ComputeLinearAccelAtIndex(uint32_t index) const {
    Vec4 vCur;
    Vec4 vNext;
    uint32_t lastIdx = m_sampleCount - 2;
    if (index >= lastIdx) {
        vNext = ComputeFiniteDiffVelocityAtIndex(lastIdx);
        if (m_sampleCount > 2) {
            vCur = ComputeFiniteDiffVelocityAtIndex(m_sampleCount - 3);
        } else {
            vCur = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
        }
    } else {
        vNext = ComputeFiniteDiffVelocityAtIndex(index + 1);
        vCur = ComputeFiniteDiffVelocityAtIndex(index);
    }
    Vec4 accel;
    accel = (vNext - vCur) * m_invSampleDt;
    return accel;
}

// FUNCTION: DRIVER 0x008F24D0
Vec4 VehicleTrajectoryBuffer::SampleTangentAtIndex(int32_t index, float alpha) const {
    if (g_TrajectoryUseCubicTangent && m_flags[5]) {
        return m_keyframes[index].EvaluateCubicTangent(alpha, m_keyframes[index + 1]);
    }
    return m_keyframes[index].m_pose.row2;
}

// FUNCTION: DRIVER 0x008F3820
float VehicleTrajectoryBuffer::SampleSpeedAtTime(float time) const {
    uint32_t idx;
    float alpha;
    FindSampleAtTime(time, &idx, &alpha);
    FloatInVec t0 = m_keyframes[idx].GetRelTime();
    FloatInVec t1 = m_keyframes[idx + 1].GetRelTime();
    FloatInVec dt = t1 - t0;
    FloatInVec s0 = m_keyframes[idx].GetArcLength();
    FloatInVec s1 = m_keyframes[idx + 1].GetArcLength();
    FloatInVec ds = s1 - s0;
    FloatInVec speed;
    speed = ds / dt;
    return speed.ToFloat();
}

// FUNCTION: DRIVER 0x008F3900
Vec4 VehicleTrajectoryBuffer::SampleTangentAtTime(float time) const {
    if (time > m_endTime) {
        return m_keyframes[m_sampleCount - 2].m_pose.row2;
    }
    if (time < m_startTime) {
        return m_keyframes[0].m_pose.row2;
    }
    uint32_t idx = 0;
    float alpha = 0.0f;
    FindSampleAtTime(time, &idx, &alpha);
    return SampleTangentAtIndex(idx, alpha);
}

// FUNCTION: DRIVER 0x008F39A0
Vec4 VehicleTrajectoryBuffer::SampleVelocityAtTime(float time) const {
    if (time > m_endTime) {
        return ComputeFiniteDiffVelocityAtIndex(m_sampleCount - 2);
    }
    if (time < m_startTime) {
        return ComputeFiniteDiffVelocityAtIndex(0);
    }
    uint32_t idx = 0;
    float alpha = 0.0f;
    FindSampleAtTime(time, &idx, &alpha);
    return SampleVelocityAtIndex(idx, alpha);
}

// FUNCTION: DRIVER 0x008F3A40
void VehicleTrajectoryBuffer::SampleFiniteDiffVelocityAtTime(Vec4f *outVelocity, float time) const {
    uint32_t idx = 0;
    float alpha = 0.0f;
    FindSampleAtTime(time, &idx, &alpha);
    *outVelocity = ComputeFiniteDiffVelocityAtIndex(idx);
}

// FUNCTION: DRIVER 0x008F3B10
Vec4 VehicleTrajectoryBuffer::SampleAngularVelocityAtTime(float time) const {
    uint32_t idx = 0;
    float alpha = 0.0f;
    FindSampleAtTime(time, &idx, &alpha);
    return ComputeAngularVelocityAtIndex(idx);
}

// FUNCTION: DRIVER 0x008F3B60
Vec4 VehicleTrajectoryBuffer::SampleLinearAccelAtTime(float time) const {
    uint32_t idx = 0;
    float alpha = 0.0f;
    FindSampleAtTime(time, &idx, &alpha);
    return ComputeLinearAccelAtIndex(idx);
}

// FUNCTION: DRIVER 0x008F3BB0
VehicleTrajectoryControl *VehicleTrajectoryBuffer::GetControlAtTime(float time) const {
    VehicleTrajectoryControl *controls = m_controls;
    if (controls != 0) {
        uint32_t idx;
        float alpha;
        FindSampleAtTime(time, &idx, &alpha);
        return &controls[idx];
    }
    return 0;
}

// FUNCTION: DRIVER 0x008F3BF0
Mat44 *VehicleTrajectoryBuffer::SampleWorldMatrixAtIndex(Mat44 *out, int32_t index, float alpha) const {
    if (m_flags[5]) {
        m_keyframes[index].EvaluateCubicWorldMatrix(out, alpha, m_keyframes[index + 1]);
        return out;
    }
    Mat4_InterpolateBasisAndPos(
        out,
        m_keyframes[index].ToWorldMatrix(),
        m_keyframes[index + 1].ToWorldMatrix(),
        alpha,
        1,
        2
    );
    return out;
}

// ============================================================================
// VehicleTrajectoryPoolMgr & Buffers
// ============================================================================

// FUNCTION: DRIVER 0x008F4310
void VehicleTrajectoryPoolMgr::Init() {
    ObjectPool_Create(0x4B, 700);
    ObjectPool_Create(0x4C, 0x4C);
}

// FUNCTION: DRIVER 0x008F4330
void VehicleTrajectoryPoolMgr::Shutdown() {
    ObjectPool_Destroy(0x4B);
    ObjectPool_Destroy(0x4C);
}

// FUNCTION: DRIVER 0x008F4350
void VehicleTrajectoryPoolMgr::FreeBuffer(VehicleTrajectoryBuffer **bufPtr) {
    VehicleTrajectoryBuffer *buf = *bufPtr;
    if (buf->m_controls != 0) {
        ClassFactory_FreeObject(0x4C, buf);
        *bufPtr = 0;
        return;
    }
    ClassFactory_FreeObject(0x4B, buf);
    *bufPtr = 0;
}

// FUNCTION: DRIVER 0x008F4390
VehicleTrajectoryBufferHandle VehicleTrajectoryPoolMgr::AllocCompactBuffer() {
    VehicleTrajectoryCompactBuffer *buf = static_cast<VehicleTrajectoryCompactBuffer *>(ObjectPool_Alloc(0x4B));
    if (buf != 0) {
        new (buf) VehicleTrajectoryCompactBuffer();
    }
    buf->InitKeyframesOnly(buf->m_storage, 20);
    return VehicleTrajectoryBufferHandle(buf);
}

// FUNCTION: DRIVER 0x008F43E0
VehicleTrajectoryBufferHandle VehicleTrajectoryPoolMgr::AllocFullBuffer() {
    VehicleTrajectoryFullBuffer *buf = static_cast<VehicleTrajectoryFullBuffer *>(ObjectPool_Alloc(0x4C));
    if (buf != 0) {
        new (buf) VehicleTrajectoryFullBuffer();
    }
    buf->InitWithControls(&buf->m_storage, 96);
    return VehicleTrajectoryBufferHandle(buf);
}

// FUNCTION: DRIVER 0x008F4420 SIZE 0x61
VehicleTrajectoryFullStorage::VehicleTrajectoryFullStorage() {
}

// FUNCTION: DRIVER 0x008F4490
VehicleTrajectoryCompactBuffer * __cdecl VehicleTrajectoryCompactBuffer_PoolAlloc(int32_t poolId) {
    void *mem = ObjectPool_Alloc(poolId);
    if (mem != 0) {
        return new (mem) VehicleTrajectoryCompactBuffer();
    }
    return 0;
}

// ============================================================================
// VehicleTrajectoryKeyframe
// ============================================================================

// FUNCTION: DRIVER 0x008F4540
VehicleTrajectoryKeyframe::VehicleTrajectoryKeyframe(const RawTrajectorySample &raw) {
    m_pose.BuildPoseFromRaw(raw);
}

// FUNCTION: DRIVER 0x008F4560
VehicleTrajectoryKeyframe::VehicleTrajectoryKeyframe(const Vec4 &pos, const Vec4 &fwd, const Vec4 &up) {
    m_pose.row0 = pos;
    m_pose.row1 = fwd;
    m_pose.row2 = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    m_pose.row3 = up;
}

// ============================================================================
// VehicleCarrierCallbackMgr
// ============================================================================

// FUNCTION: DRIVER 0x008F6290
void VehicleCarrierCallbackMgr::InitNoop() {
}

// FUNCTION: DRIVER 0x008F62A0
void VehicleCarrierCallbackMgr::SetUnlinkLuaCallback(int32_t luaRef) {
    if (m_luaUnlinkCallbackRef == -1) {
        lua_rawgeti(g_lua_State, -10000, luaRef);
        m_luaUnlinkCallbackRef = luaL_ref(g_lua_State, -10000);
    }
}

// PC 1.04 initial values in .data.
bool8_t g_TrajectoryUseCubicTangent = 1; // 0x00F3FCB0
