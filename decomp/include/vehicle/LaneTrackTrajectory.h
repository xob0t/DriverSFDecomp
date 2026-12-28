#ifndef DSF_SPIKE_LANE_TRACK_TRAJECTORY_H
#define DSF_SPIKE_LANE_TRACK_TRAJECTORY_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "dsf_decomp.h"
#include "common/LaggedFibRng.h"
#include "vehicle/TrajectoryHandles.h"
#include "vehicle/TrajectoryVector.h"
#include "ai/AIMat44.h"
#include "common/PerformanceCounter.h"
#include <stddef.h>
#include <algorithm>
#include <bitset>
#include <intrin.h>
#include <new>

#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

extern "C" {
    __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *hHandle, unsigned long dwMilliseconds);
}

// ============================================================================
// Math types with VC9 Sony vectormath / FloatInVec semantics
// ============================================================================
struct FloatInVec {
    float x;
    float y;
    float z;
    float w;

    FloatInVec() {}
    FloatInVec(float ix, float iy, float iz, float iw) : x(ix), y(iy), z(iz), w(iw) {}

    static __forceinline FloatInVec Splat(float v) {
        return FloatInVec(v, v, v, v);
    }

    FloatInVec operator-(const FloatInVec &rhs) const {
        FloatInVec out;
        out.x = x - rhs.x;
        out.y = y - rhs.y;
        out.z = z - rhs.z;
        out.w = w - rhs.w;
        return out;
    }

    FloatInVec operator/(const FloatInVec &rhs) const {
        return FloatInVec(x / rhs.x, y / rhs.y, z / rhs.z, w / rhs.w);
    }

    float ToFloat() const {
        return x;
    }
};

DSF_STATIC_ASSERT(sizeof(FloatInVec) == 0x10, floatinvec_size);

static __forceinline Vec4 operator*(float s, const Vec4 &v) {
    return Vec4(s * v.x, s * v.y, s * v.z, s * v.w);
}

DSF_STATIC_ASSERT(sizeof(Vec4) == 0x10, vec4_size);

struct Vec4ZeroInit : public Vec4 {
    Vec4ZeroInit() {
        *static_cast<Vec4 *>(this) = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    }
};

struct Mat44 {
    Vec4 row0;
    Vec4 row1;
    Vec4 row2;
    Vec4 row3;
};

DSF_STATIC_ASSERT(sizeof(Mat44) == 0x40, mat44_size);

extern void __cdecl Mat4_SetZero(Mat44 *mat);

struct Mat44ZeroInit : public Mat44 {
    Mat44ZeroInit() {
        Mat4_SetZero(this);
    }
};

DSF_STATIC_ASSERT(sizeof(Mat44ZeroInit) == 0x40, mat44zero_size);

extern Mat44 * __cdecl Mat4_InterpolateBasisAndPos(
    Mat44 *out,
    const Mat44 &from,
    const Mat44 &to,
    float alpha,
    int32_t axis1,
    int32_t axis2
);

// ============================================================================
// External engine / runtime / Lua declarations
// ============================================================================
struct lua_State;

extern lua_State *g_lua_State;

extern "C" {
    void __cdecl lua_rawgeti(lua_State *L, int32_t idx, int32_t n);
    int32_t __cdecl luaL_ref(lua_State *L, int32_t t);
}

extern void * __cdecl ObjectPool_Alloc(int32_t poolId);
extern void __cdecl ObjectPool_Create(int32_t poolId, int32_t capacity);
extern void __cdecl ObjectPool_Destroy(int32_t poolId);
extern uint32_t __cdecl ObjectPool_GetFreeCount(int32_t poolId);
extern int32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(int32_t poolId, void *obj);
extern const char * __cdecl ClassFactory_GetClassInfo(uint32_t classId);

struct ClassFactoryHandle {
    void *m_ptr;
    ClassFactoryHandle() {}
    ClassFactoryHandle(void *p) : m_ptr(p) {}
};

extern ClassFactoryHandle __cdecl ClassFactory_MakeObject(uint32_t classId);

template <typename T>
static __forceinline void ClassFactory_DestroyObject(T *obj) {
    int32_t poolId = ClassFactory_ClassOf(obj);
    if (poolId != 0x5B) {
        obj->~T();
        ClassFactory_FreeObject(poolId, obj);
    } else {
        if (obj != 0) {
            obj->~T();
            operator delete(obj);
        }
    }
}

// ============================================================================
// Forward declarations & Engine directory
// ============================================================================
class LaneTrackData;
class LaneTrackDataService;
class TrafficAvoidanceManager;
struct VehicleTrajectoryKeyframe;

struct LaneTrackEngineDirectory {
    uint8_t                          m_pad_000[0x7A8];
    LaneTrackDataService * volatile  m_laneTrackDataService; // +0x7A8
    uint8_t                          m_pad_7AC[0x08];
    TrafficAvoidanceManager         *m_trafficAvoidanceMgr;  // +0x7B4
};

DSF_STATIC_ASSERT(offsetof(LaneTrackEngineDirectory, m_laneTrackDataService) == 0x7A8, eng_ltds);
DSF_STATIC_ASSERT(offsetof(LaneTrackEngineDirectory, m_trafficAvoidanceMgr) == 0x7B4, eng_tam);

extern LaneTrackEngineDirectory *g_Engine;
extern LaneTrackEngineDirectory * __cdecl Engine_GetSingleton();

static __forceinline LaneTrackEngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

// ============================================================================
// WorkerThreadBase (0x2C bytes, +0x48..+0x73 inside LaneTrackDataService)
// ============================================================================
typedef void (__cdecl *WorkerThreadProc)(void *arg);

extern void __cdecl LaneTrackData_ThreadProc(void *arg);

class LaneTrackWorkerThread {
public:
    uint32_t m_field_00;              // +0x00 (+0x48)
    uint32_t m_field_04;              // +0x04 (+0x4C)
    void    *m_wakeupSemaphore;       // +0x08 (+0x50)
    void    *m_doneHandle;            // +0x0C (+0x54)
    uint8_t  m_pad_10[0x18];          // +0x10..+0x27 (+0x58..+0x6F)
    bool8_t  m_signaled;              // +0x28 (+0x70)
    uint8_t  m_pad_29[3];             // +0x29..+0x2B (+0x71..+0x73)

    LaneTrackWorkerThread();
    ~LaneTrackWorkerThread();

    void Start(WorkerThreadProc proc, void *userData, int32_t affinity, uint32_t stackSize, int32_t priority, const char *name);
    void Stop();
};

DSF_STATIC_ASSERT(sizeof(LaneTrackWorkerThread) == 0x2C, worker_size);

// ============================================================================
// RoadLocationTracker (0xA0 bytes) & VehicleSpatialRoadProxy (0xBC bytes)
// ============================================================================
struct RoadSegment;

class RoadLocationTracker {
public:
    float        m_distanceAlongRoad;         // +0x00
    float        m_lateralOffset;             // +0x04
    uint8_t      m_pad_08[0x10];              // +0x08..+0x17
    Vec4         m_roadPoint;                 // +0x18
    Mat44        m_roadBasisMatrix;           // +0x28
    Vec4         m_lastQueryWorldPos;         // +0x68
    RoadSegment *m_currentRoadSegment;        // +0x78
    int32_t      m_currentLaneIndex;          // +0x7C
    int32_t      m_roadDirection;             // +0x80
    int32_t      m_headingDirection;          // +0x84
    int32_t      m_junctionEndFlag;           // +0x88
    int32_t      m_roadSegmentIndex;          // +0x8C
    bool8_t      m_isWithTrafficDirection;    // +0x90
    uint8_t      m_pad_91[3];                 // +0x91..+0x93
    float        m_maxSameDirSpeedLimit;      // +0x94
    float        m_maxOppositeDirSpeedLimit;  // +0x98
    uint16_t     m_roadZoneId;                // +0x9C
    uint8_t      m_pad_9E[2];                 // +0x9E..+0x9F

    RoadLocationTracker();
    ~RoadLocationTracker();
};

DSF_STATIC_ASSERT(sizeof(RoadLocationTracker) == 0xA0, rlt_size);

class VehicleSpatialRoadProxy : public RoadLocationTracker {
public:
    uint32_t m_extraState[4];                 // +0xA0
    bool8_t  m_isInitialized;                 // +0xB0
    uint8_t  m_pad_B1[3];                     // +0xB1..+0xB3
    float    m_lastUpdateTime;                // +0xB4
    bool8_t  m_enableLanePrediction;          // +0xB8
    uint8_t  m_updateCountdown;               // +0xB9
    uint8_t  m_pad_BA[2];                     // +0xBA..+0xBB

    ~VehicleSpatialRoadProxy();
    void SetUpdateCountdown(uint32_t countdown);
};

DSF_STATIC_ASSERT(sizeof(VehicleSpatialRoadProxy) == 0xBC, proxy_size);

// ============================================================================
// LaneTrackDataEntry (0x78 bytes) & LaneTrackData (0xC4C bytes)
// ============================================================================
struct LaneTrackDataEntry {
    uint8_t m_pad_00[0x34];         // +0x00..+0x33
    void   *m_laneTrack;            // +0x34
    uint8_t m_pad_38[0x10];         // +0x38..+0x47
    float   m_laneDistance;         // +0x48
    uint8_t m_pad_4C[0x10];         // +0x4C..+0x5B
    float   m_laneDirectionSign;    // +0x5C
    float   m_signedSpeedAlongLane; // +0x60
    uint8_t m_pad_64[0x12];         // +0x64..+0x75
    bool8_t m_isDominantBlocker;    // +0x76
    uint8_t m_pad_77;               // +0x77

    // Declared extern (defined out-of-TU) so VC9 does not dead-eliminate loop calls in Clear().
    ~LaneTrackDataEntry();
};

DSF_STATIC_ASSERT(sizeof(LaneTrackDataEntry) == 0x78, ltde_size);

struct LaneTrackDataEntryArray {
    LaneTrackDataEntry m_entries[26]; // +0x000..+0xC2F
    uint32_t           m_count;       // +0xC30

    void Clear();
};

DSF_STATIC_ASSERT(sizeof(LaneTrackDataEntryArray) == 0xC34, ltdea_size);

struct LaneTrackDataHandle {
    LaneTrackData *m_ptr;
    LaneTrackDataHandle() {}
    LaneTrackDataHandle(LaneTrackData *p) : m_ptr(p) {}
    LaneTrackDataHandle(const LaneTrackDataHandle &other) : m_ptr(other.m_ptr) {}
};

class LaneTrackData {
public:
    float                   m_lastUpdateTime;       // +0x000
    Vec4                    m_lastVelocity;         // +0x004
    LaneTrackDataEntryArray m_entries;              // +0x014..+0xC47
    bool8_t                 m_isValid;              // +0xC48
    bool8_t                 m_asyncJobPending;      // +0xC49
    bool8_t                 m_isPriorityOrOnline;   // +0xC4A
    uint8_t                 m_pad_C4B;              // +0xC4B

    __forceinline LaneTrackData()
        : m_lastUpdateTime(-1.0f)
    {
        m_lastVelocity = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
        m_entries.m_count = 0;
        m_isValid = 0;
        m_asyncJobPending = 0;
        m_isPriorityOrOnline = 0;
    }

    ~LaneTrackData();

    void RebuildOccupancy(
        float simTime,
        const Mat44 *worldMat,
        const Vec4 *velocity,
        const Vec4 *extents,
        float radius,
        const RoadLocationTracker *roadTracker
    );

    bool UpdateOrDispatchAsync(
        int32_t async,
        float simTime,
        const Mat44 *worldMat,
        const Vec4 *velocity,
        const Vec4 *extents,
        float radius,
        const RoadLocationTracker *roadTracker
    );
};

DSF_STATIC_ASSERT(offsetof(LaneTrackData, m_entries) == 0x14, ltd_entries);
DSF_STATIC_ASSERT(offsetof(LaneTrackData, m_isValid) == 0xC48, ltd_valid);
DSF_STATIC_ASSERT(offsetof(LaneTrackData, m_asyncJobPending) == 0xC49, ltd_pending);
DSF_STATIC_ASSERT(offsetof(LaneTrackData, m_isPriorityOrOnline) == 0xC4A, ltd_prio);
DSF_STATIC_ASSERT(sizeof(LaneTrackData) == 0xC4C, ltd_size);

// ============================================================================
// LaneTrackDataJobInput (0x108 bytes = 0x42 dwords)
// ============================================================================
struct LaneTrackDataJobInput {
    float               m_simTime;      // +0x000
    Mat44ZeroInit       m_worldMat;     // +0x004
    Vec4ZeroInit        m_velocity;     // +0x044
    Vec4ZeroInit        m_extents;      // +0x054
    float               m_radius;       // +0x064
    RoadLocationTracker m_roadTracker;  // +0x068..+0x107

    __declspec(noinline) LaneTrackDataJobInput();
};

DSF_STATIC_ASSERT(sizeof(LaneTrackDataJobInput) == 0x108, job_input_size);

// ============================================================================
// TrafficAvoidanceManager (external callee)
// ============================================================================
class TrafficAvoidanceManager {
public:
    bool SwapCompletedTrackData(LaneTrackData *targetData, LaneTrackData *stagingData);
};

// ============================================================================
// LaneTrackDataService (0x194 bytes)
// ============================================================================
struct DeferredFreeArray {
    LaneTrackData *m_data[1]; // +0x00
    int32_t        m_count;   // +0x04

    DeferredFreeArray() : m_count(0) {}

    LaneTrackData **Begin() { return m_data; }
    LaneTrackData **End() { return m_data + m_count; }

    LaneTrackData **Erase(LaneTrackData **it) {
        LaneTrackData **src = it + 1;
        LaneTrackData **end = End();
        if (src != end) {
            LaneTrackData **dst = it;
            do {
                *dst = *src;
                ++dst;
                ++src;
            } while (src != end);
        }
        --m_count;
        return it;
    }

    void PushBack(LaneTrackData *ptr) {
        if (m_count != 1) {
            LaneTrackData **slot = &m_data[m_count];
            if (slot != 0) {
                *slot = ptr;
            }
            ++m_count;
        }
    }
};

DSF_STATIC_ASSERT(sizeof(DeferredFreeArray) == 8, def_arr_size);

class LaneTrackDataService {
public:
    LaggedFibRng          m_rng;                 // +0x000..+0x047
    LaneTrackWorkerThread m_worker;              // +0x048..+0x073
    bool8_t               m_jobInFlight;         // +0x074
    uint8_t               m_pad_75[3];           // +0x075..+0x077
    LaneTrackData        *m_targetData;          // +0x078
    LaneTrackDataJobInput m_jobInput;            // +0x07C..+0x183
    LaneTrackData        *m_stagingData;         // +0x184
    LaneTrackData        *m_inFlightStaging;     // +0x188
    DeferredFreeArray     m_deferredFrees;       // +0x18C..+0x193

    LaneTrackDataService();
    ~LaneTrackDataService();

    bool SubmitAsyncJob(
        LaneTrackData *targetData,
        float simTime,
        const Mat44 *worldMat,
        const Vec4 *velocity,
        const Vec4 *extents,
        float radius,
        const RoadLocationTracker *roadTracker
    );

    __forceinline bool CancelPendingJobForInline(LaneTrackDataHandle targetData) {
        if (m_jobInFlight == 1 && m_targetData == targetData.m_ptr) {
            m_targetData = 0;
            return true;
        }
        return false;
    }

    __forceinline bool TryFreeLaneTrackData(LaneTrackData *ptr) {
        if (m_jobInFlight == 1 && m_inFlightStaging == ptr) {
            return false;
        }
        ClassFactory_DestroyObject(ptr);
        return true;
    }

    __declspec(noinline) bool CancelPendingJobFor(LaneTrackDataHandle targetData);
    __declspec(noinline) void StartWorkerThread();
    LaneTrackDataHandle *AllocLaneTrackData(LaneTrackDataHandle *outHandle);
    SpatialRoadProxyHandle AllocSpatialRoadProxy();
    __declspec(noinline) void FlushDeferredFrees();
    __declspec(noinline) void StopWorkerAndFreeStaging();
    bool FreeLaneTrackData(LaneTrackData **dataPtr);
    __declspec(noinline) bool WaitAndCommitJob();
    void FreeSpatialRoadProxy(VehicleSpatialRoadProxy **proxyPtr);
    bool PollAndFlush();
};

DSF_STATIC_ASSERT(offsetof(LaneTrackDataService, m_worker) == 0x48, ltds_worker);
DSF_STATIC_ASSERT(offsetof(LaneTrackDataService, m_jobInFlight) == 0x74, ltds_inflight);
DSF_STATIC_ASSERT(offsetof(LaneTrackDataService, m_targetData) == 0x78, ltds_target);
DSF_STATIC_ASSERT(offsetof(LaneTrackDataService, m_jobInput) == 0x7C, ltds_input);
DSF_STATIC_ASSERT(offsetof(LaneTrackDataService, m_stagingData) == 0x184, ltds_staging);
DSF_STATIC_ASSERT(offsetof(LaneTrackDataService, m_inFlightStaging) == 0x188, ltds_ifstaging);
DSF_STATIC_ASSERT(offsetof(LaneTrackDataService, m_deferredFrees) == 0x18C, ltds_defarr);

// ============================================================================
// VehicleTrajectoryKeyframe (0x50 bytes) & VehicleTrajectoryControl (0x14 bytes)
// ============================================================================
struct VehicleTrajectoryKeyframe {
    AIMat44 m_pose;          // +0x00 position, forward, tangent, up
    float m_relTime;         // +0x40
    float m_arcLength;       // +0x44
    float m_bezierHandleLen; // +0x48
    float m_pad_4C;          // +0x4C

    // Declared extern so VC9 keeps constructor loops in AllocCompactBuffer/FullStorage/PoolAlloc.
    VehicleTrajectoryKeyframe();
    VehicleTrajectoryKeyframe(const RawTrajectorySample &raw);
    VehicleTrajectoryKeyframe(const Vec4 &pos, const Vec4 &fwd, const Vec4 &up);

    FloatInVec GetRelTime() const { return FloatInVec::Splat(m_relTime); }
    FloatInVec GetArcLength() const { return FloatInVec::Splat(m_arcLength); }

    // External methods
    Mat44 ToWorldMatrix() const;
    Vec4 EvaluateCubicTangent(float alpha, const VehicleTrajectoryKeyframe &next) const;
    Vec4 EvaluateCubicVelocity(float alpha, const VehicleTrajectoryKeyframe &next) const;
    Mat44 *EvaluateCubicWorldMatrix(Mat44 *out, float alpha, const VehicleTrajectoryKeyframe &next) const;
};

DSF_STATIC_ASSERT(offsetof(VehicleTrajectoryKeyframe, m_pose) == 0x00, kf_pose);
DSF_STATIC_ASSERT(offsetof(VehicleTrajectoryKeyframe, m_relTime) == 0x40, kf_rel_time);
DSF_STATIC_ASSERT(sizeof(VehicleTrajectoryKeyframe) == 0x50, kf_size);

struct VehicleTrajectoryControl {
    float m_blend;      // +0x00
    float m_steer;      // +0x04
    float m_latAccel;   // +0x08
    float m_lonAccel;   // +0x0C
    float m_targetSpeed;// +0x10

    VehicleTrajectoryControl()
        : m_blend(0.5f)
        , m_steer(0.0f)
        , m_latAccel(0.0f)
        , m_lonAccel(0.0f)
    {
    }
};

DSF_STATIC_ASSERT(sizeof(VehicleTrajectoryControl) == 0x14, ctrl_size);

// ============================================================================
// VehicleTrajectoryBuffer (0x28 bytes)
// ============================================================================
extern bool8_t g_TrajectoryUseCubicTangent;
extern bool8_t g_TrajectoryUseCubicVelocity;

class VehicleTrajectoryBuffer {
public:
    VehicleTrajectoryKeyframe *m_keyframes;         // +0x00
    VehicleTrajectoryControl  *m_controls;          // +0x04
    uint32_t                   m_sampleCount;       // +0x08
    uint32_t                   m_capacity;          // +0x0C
    float                      m_startTime;         // +0x10
    float                      m_endTime;           // +0x14
    float                      m_sampleDt;          // +0x18
    float                      m_invSampleDt;       // +0x1C
    float                      m_defaultBlendParam; // +0x20
    std::bitset<32>            m_flags;             // +0x24

    __declspec(noinline) VehicleTrajectoryBuffer();
    __declspec(noinline) ~VehicleTrajectoryBuffer();

    __declspec(noinline) void InitKeyframesOnly(VehicleTrajectoryKeyframe *keyframes, uint32_t capacity);
    __declspec(noinline) void InitWithControls(void *storage, uint32_t capacity);
    bool IsExpiredAtTime(float time) const;
    void DebugNoop(int32_t unused) const;

    Vec4 ComputeFiniteDiffVelocityAtIndex(int32_t index) const;
    __declspec(noinline) Vec4 SampleTangentAtIndex(int32_t index, float alpha) const;
    __declspec(noinline) Vec4 SampleVelocityAtIndex(int32_t index, float alpha) const;
    void TruncateAfterTime(float time);
    float SampleSpeedAtTime(float time) const;
    float SampleArcLengthAtTime(float time) const;
    Vec4 SampleTangentAtTime(float time) const;
    Vec4 SampleVelocityAtTime(float time) const;
    void SampleFiniteDiffVelocityAtTime(Vec4f *outVelocity, float time) const;
    Vec4 SampleAngularVelocityAtTime(float time) const;
    Vec4 SampleLinearAccelAtTime(float time) const;
    VehicleTrajectoryControl *GetControlAtTime(float time) const;
    Mat44 *SampleWorldMatrixAtIndex(Mat44 *out, int32_t index, float alpha) const;

    // External methods
    void FindSampleAtTime(float time, uint32_t *outIndex, float *outAlpha) const;
    Vec4 ComputeAngularVelocityAtIndex(uint32_t index) const;
    Vec4 ComputeLinearAccelAtIndex(uint32_t index) const;
};

DSF_STATIC_ASSERT(sizeof(VehicleTrajectoryBuffer) == 0x28, vtb_size);

struct VehicleTrajectoryFullStorage {
    VehicleTrajectoryKeyframe m_keyframes[96]; // +0x0000..+0x1DFF
    VehicleTrajectoryControl  m_controls[96];  // +0x1E00..+0x257F

    __declspec(noinline) VehicleTrajectoryFullStorage();
};

DSF_STATIC_ASSERT(offsetof(VehicleTrajectoryFullStorage, m_controls) == 0x1E00, full_ctrl_off);

class VehicleTrajectoryCompactBuffer : public VehicleTrajectoryBuffer {
public:
    VehicleTrajectoryKeyframe m_storage[20];

    __forceinline VehicleTrajectoryCompactBuffer()
        : VehicleTrajectoryBuffer()
    {
    }
};

class VehicleTrajectoryFullBuffer : public VehicleTrajectoryBuffer {
public:
    VehicleTrajectoryFullStorage m_storage;

    __forceinline VehicleTrajectoryFullBuffer()
        : VehicleTrajectoryBuffer()
        , m_storage()
    {
    }
};

class VehicleTrajectoryPoolMgr {
public:
    void Init();
    void Shutdown();
    void FreeBuffer(VehicleTrajectoryBuffer **bufPtr);
    VehicleTrajectoryBufferHandle AllocCompactBuffer();
    VehicleTrajectoryBufferHandle AllocFullBuffer();
};

// ============================================================================
// VehicleCarrierCallbackMgr
// ============================================================================
class VehicleCarrierCallbackMgr {
public:
    uint8_t                        m_pad_00[0x3C];
    IntrusiveListSentinel<int32_t> m_mountCallbacksSentinel; // +0x3C
    int32_t                        m_luaUnlinkCallbackRef;   // +0x44

    void InitNoop();
    void SetUnlinkLuaCallback(int32_t luaRef);
};

DSF_STATIC_ASSERT(sizeof(IntrusiveListSentinel<int32_t>) == 0x08, vccm_sentinel_size);
DSF_STATIC_ASSERT(offsetof(VehicleCarrierCallbackMgr, m_mountCallbacksSentinel) == 0x3C, vccm_sentinel);
DSF_STATIC_ASSERT(offsetof(VehicleCarrierCallbackMgr, m_mountCallbacksSentinel.prev) == 0x3C, vccm_prev);
DSF_STATIC_ASSERT(offsetof(VehicleCarrierCallbackMgr, m_mountCallbacksSentinel.next) == 0x40, vccm_next);
DSF_STATIC_ASSERT(offsetof(VehicleCarrierCallbackMgr, m_luaUnlinkCallbackRef) == 0x44, vccm_ref);
DSF_STATIC_ASSERT(sizeof(VehicleCarrierCallbackMgr) == 0x48, vccm_size);

#endif // DSF_SPIKE_LANE_TRACK_TRAJECTORY_H
