#ifndef DSF_SPIKE_LANE_TRACK_TRAJECTORY_H
#define DSF_SPIKE_LANE_TRACK_TRAJECTORY_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "common/WaitForSingleObject.h"
#include "dsf_decomp.h"
#include "vehicle/LaneTrackDataService.h"
#include "vehicle/VehicleTrajectoryBuffer.h"
#include "ai/AIMat44.h"
#include "common/PerformanceCounter.h"
#include <stddef.h>
#include <algorithm>
#include <intrin.h>
#include <new>

#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

// ============================================================================
// Math types with VC9 Sony vectormath / FloatInVec semantics
// ============================================================================
struct FloatInVec {
    float x;
    float y;
    float z;
    float w;

    FloatInVec() {}
    FloatInVec(float v) : x(v), y(v), z(v), w(v) {}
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

#include "common/ClassFactoryHandle.h"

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
class TrafficAvoidanceManager;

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

extern void __cdecl LaneTrackData_ThreadProc(void *arg);

// ============================================================================
// VehicleSpatialRoadProxy (0xBC bytes)
// ============================================================================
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

__forceinline bool LaneTrackDataService::TryFreeLaneTrackData(LaneTrackData *ptr) {
    if (m_jobInFlight == 1 && m_inFlightStaging == ptr) {
        return false;
    }
    ClassFactory_DestroyObject(ptr);
    return true;
}

// ============================================================================
// TrafficAvoidanceManager (external callee)
// ============================================================================
struct TrafficAvoidanceTrackHandle;
struct VehicleHandle;

class TrafficAvoidanceManager {
public:
    TrafficAvoidanceTrackHandle FindVehicleTrackData(VehicleHandle veh);
    bool RegisterVehicle(VehicleHandle veh);
    bool UnregisterVehicle(VehicleHandle veh);
    bool SwapCompletedTrackData(LaneTrackData *targetData, LaneTrackData *stagingData);
};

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

extern bool8_t g_TrajectoryUseCubicTangent;
extern bool8_t g_TrajectoryUseCubicVelocity;

struct VehicleTrajectoryFullStorage {
    VehicleTrajectoryKeyframe m_keyframes[96]; // +0x0000..+0x1DFF
    VehicleTrajectoryControl  m_controls[96];  // +0x1E00..+0x257F

    __declspec(noinline) VehicleTrajectoryFullStorage();
};

DSF_STATIC_ASSERT(offsetof(VehicleTrajectoryFullStorage, m_controls) == 0x1E00, full_ctrl_off);

class VehicleTrajectoryCompactBuffer : public VehicleTrajectoryBuffer {
public:
    VehicleTrajectoryKeyframe m_storage[20];
    uint8_t                   m_pad_668[8]; // +0x668..+0x66F (PC 1.04 0x00DBEFF1: pool 0x4B size 0x670)

    __forceinline VehicleTrajectoryCompactBuffer()
        : VehicleTrajectoryBuffer()
    {
    }
};

class VehicleTrajectoryFullBuffer : public VehicleTrajectoryBuffer {
public:
    VehicleTrajectoryFullStorage m_storage;
    uint8_t                      m_pad_25A8[8]; // +0x25A8..+0x25AF (PC 1.04 0x00DBF021: pool 0x4C size 0x25B0)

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
DSF_STATIC_ASSERT(sizeof(VehicleTrajectoryCompactBuffer) == 0x670, compact_buf_size);
DSF_STATIC_ASSERT(sizeof(VehicleTrajectoryFullBuffer) == 0x25B0, full_buf_size);

#endif // DSF_SPIKE_LANE_TRACK_TRAJECTORY_H
