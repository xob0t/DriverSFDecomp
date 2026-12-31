#ifndef DSF_DECOMP_AI_VEHICLE_PATHFINDER_H
#define DSF_DECOMP_AI_VEHICLE_PATHFINDER_H

#include "common/dsf_base.h"
#include "common/RoadSegment.h"
#include "ai/AIRoute.h"
#include "ai/AIDrivingParams.h"
#include "ai/AIVec4.h"
#define _HAS_EXCEPTIONS 0
#include <algorithm>
#include <functional>
#include <intrin.h>
#include <stddef.h>
#include <string.h>

#define DSF_AI_STATIC_ASSERT(cond, name) typedef char dsf_ai_static_assert_##name[(cond) ? 1 : -1]

// Forward declarations
class GameVehicle;
class CityLockManager;
class AIRoadNetwork;
class AIManager;
class VehicleTrajectoryPoolMgr;
class AIVehicleController;
class AIVehicleAgent;

// ---------------------------------------------------------------------------
// ServiceSlotRef & Handle wrappers (match VC9 ServiceSlot / smart-ptr ABI)
// ---------------------------------------------------------------------------
#include "common/ServiceSlotRef.h"

#include "ai/PtrHandleArg.h"

// ---------------------------------------------------------------------------
// Matrix and vector helpers
// ---------------------------------------------------------------------------
DSF_AI_STATIC_ASSERT(sizeof(Mat44f) == 0x40, matrix_size);
DSF_AI_STATIC_ASSERT(offsetof(Mat44f, row0) == 0x00, matrix_row0);
DSF_AI_STATIC_ASSERT(offsetof(Mat44f, row1) == 0x10, matrix_row1);
DSF_AI_STATIC_ASSERT(offsetof(Mat44f, row2) == 0x20, matrix_row2);
DSF_AI_STATIC_ASSERT(offsetof(Mat44f, row3) == 0x30, matrix_row3);

AIVec4 Vec4_InitPointOrigin_Impl();
AIVec4 Vec4_BitwiseAnd_Impl(const AIVec4 &a, const AIVec4 &b);
AIVec4 Vec4_MulAssignReturn_Impl(AIVec4 &dst, const AIVec4 &rhs);

// ---------------------------------------------------------------------------
// RoadSegment
// ---------------------------------------------------------------------------

#include "ai/AITrackedTarget.h"

// ---------------------------------------------------------------------------
// FixedPoolList with next/prev ordering matching FixedPoolList10U16
// ---------------------------------------------------------------------------
template <typename T>
struct AIFixedPoolNode;

template <typename T>
struct AIFixedPoolLink {
    union {
        AIFixedPoolLink<T> *next;
        AIFixedPoolNode<T> *nextFree;
    };
    AIFixedPoolLink<T> *prev;
};

template <typename T>
struct AIFixedPoolNode : AIFixedPoolLink<T> {
    T value;
};

DSF_AI_STATIC_ASSERT(sizeof(AIFixedPoolLink<uint16_t>) == 8, road_link_size);
DSF_AI_STATIC_ASSERT(offsetof(AIFixedPoolNode<uint16_t>, value) == 8, road_value_offset);
DSF_AI_STATIC_ASSERT(sizeof(AIFixedPoolNode<uint16_t>) == 12, road_node_size);

template <typename T, int Capacity>
struct AIFixedPoolList {
    typedef AIFixedPoolNode<T> Node;
    typedef AIFixedPoolLink<T> Link;

    Node                  *pool_free_head;  // +0x00
    uint32_t               free_count;      // +0x04
    uint32_t               active_count;    // +0x08
    AIFixedPoolNode<T>     nodes[Capacity]; // +0x0C
    Link                   sentinel;        // +0x0C + Capacity * sizeof(Node)

    AIFixedPoolList() {
        pool_free_head = nodes;
        free_count = 0;
        active_count = 0;
        sentinel.prev = &sentinel;
        sentinel.next = &sentinel;
    }

    void Clear() {
        pool_free_head = nodes;
        sentinel.prev = &sentinel;
        sentinel.next = &sentinel;
        free_count = 0;
        active_count = 0;
    }

    void PushFront(const T &val);

    void PopBack() {
        Node *last = static_cast<Node *>(sentinel.prev);
        Link *prevNode = last->prev;
        last->nextFree = pool_free_head;
        free_count++;
        active_count--;
        pool_free_head = last;
        prevNode->next = &sentinel;
        sentinel.prev = prevNode;
    }
};

// ---------------------------------------------------------------------------
// Fixed arrays
// ---------------------------------------------------------------------------
struct TrackedRoadIdArray {
    uint16_t m_items[26]; // +0x00..+0x33
    uint32_t m_count;     // +0x34
};
DSF_AI_STATIC_ASSERT(offsetof(TrackedRoadIdArray, m_count) == 0x34, tracked_road_arr_count);

typedef bool8_t (AITrackedTarget::*TrackedTargetMemberPred)(const GameVehicle *) const;

typedef std::binder2nd<std::const_mem_fun1_ref_t<bool8_t, AITrackedTarget, const GameVehicle *> > TrackedTargetBinder;

struct AITrackedTargetIter {
    typedef std::random_access_iterator_tag iterator_category;
    typedef AITrackedTarget value_type;
    typedef ptrdiff_t difference_type;
    typedef AITrackedTarget *pointer;
    typedef AITrackedTarget &reference;

    AITrackedTarget *ptr;

    AITrackedTarget &operator*() const { return *ptr; }
    AITrackedTarget *operator->() const { return ptr; }
    AITrackedTargetIter &operator++() { ++ptr; return *this; }
    AITrackedTargetIter operator+(ptrdiff_t n) const {
        AITrackedTargetIter r = { ptr + n };
        return r;
    }
    bool operator!=(const AITrackedTargetIter &o) const { return ptr != o.ptr; }
    bool operator==(const AITrackedTargetIter &o) const { return ptr == o.ptr; }
};

// VC9 <algorithm> overload used by std::find_if for tracked targets.
namespace std {
    template<class In, class Pred>
    inline In __cdecl _Find_if(In, In, Pred);
}

template <>
__declspec(noinline) AITrackedTargetIter __cdecl std::_Find_if(
    AITrackedTargetIter begin,
    AITrackedTargetIter end,
    TrackedTargetBinder pred);

inline AITrackedTargetIter AITrackedTargetArray_Begin(const AITrackedTargetArray &arr) {
    AITrackedTargetIter r = { const_cast<AITrackedTarget *>(arr.m_items) };
    return r;
}

inline AITrackedTargetIter AITrackedTargetArray_End(const AITrackedTargetArray &arr) {
    AITrackedTargetIter r = { const_cast<AITrackedTarget *>(arr.m_items) + arr.m_count };
    return r;
}

inline AITrackedTargetIter AITrackedTargetArray_Erase(AITrackedTargetArray &arr, AITrackedTargetIter it) {
    arr.Erase(it.ptr);
    return it;
}

inline bool AITrackedTargetArray::Contains(const GameVehicle *target) const {
    AITrackedTargetIter found = std::_Find_if(
        AITrackedTargetArray_Begin(*this),
        AITrackedTargetArray_End(*this),
        std::bind2nd(std::mem_fun_ref(&AITrackedTarget::MatchesVehicle), target));
    return found != AITrackedTargetArray_End(*this);
}

// ---------------------------------------------------------------------------
// Spatial proxy & GameVehicle handles
// ---------------------------------------------------------------------------
#include "world/SpatialRoadProxy.h"


typedef PtrHandleArg<GameVehicle>         GameVehicleHandle;
typedef PtrHandleArg<AIVehicleController> ControllerHandle;

class GameVehicle {
public:
    void *m_vftable; // +0x00
    GameVehicleHandle      GetParentVehicle() const;
    PtrHandleArg<SpatialRoadProxy> GetSpatialRoadProxy() const;
    void                   DetachTrailer(bool8_t flag);
    void                   SetControlMode(uint32_t mode);
};

// ---------------------------------------------------------------------------
// AIRouteIterator
// ---------------------------------------------------------------------------
inline AIRouteIterator AIRoute::End() const {
    return AIRouteIterator(const_cast<AIRoute *>(this), -1, 0);
}

// ---------------------------------------------------------------------------
// AIRouteGoal & AIRouteGoalPayload
// ---------------------------------------------------------------------------
struct AIRouteGoalPayload {
    uint8_t  m_data[0x64];    // +0x00..+0x63  (Goal +0x04..+0x67)
    uint32_t m_dataSize;      // +0x64         (Goal +0x68)
    uint32_t m_targetPos[4];  // +0x68..+0x77  (Goal +0x6C..+0x7B)
    uint32_t m_field_78;      // +0x78         (Goal +0x7C)
    AIRoute *m_routePtr;      // +0x7C         (Goal +0x80)
    float    m_field_80;      // +0x80         (Goal +0x84)
    float    m_field_84;      // +0x84         (Goal +0x88)
    uint32_t m_field_88;      // +0x88         (Goal +0x8C)
    uint16_t m_field_8C;      // +0x8C         (Goal +0x90)
    bool8_t  m_isValidFlag;   // +0x8E         (Goal +0x92)
    uint8_t  m_pad_8F;        // +0x8F         (Goal +0x93)

    AIRouteGoalPayload &CopyFrom(const AIRouteGoalPayload &src);
};
DSF_AI_STATIC_ASSERT(sizeof(AIRouteGoalPayload) == 0x90, airoutegoal_payload_size);
DSF_AI_STATIC_ASSERT(offsetof(AIRouteGoalPayload, m_targetPos) == 0x68, payload_tpos);
DSF_AI_STATIC_ASSERT(offsetof(AIRouteGoalPayload, m_routePtr) == 0x7C, payload_route);

struct AIRouteGoal {
    void               **m_vftable;   // +0x00
    AIRouteGoalPayload   m_payload;   // +0x04..+0x93
    int32_t              m_goalType;  // +0x94

    AIRouteGoal();
    ~AIRouteGoal();
    void Reset();

    AIRouteGoal &operator=(const AIRouteGoal &rhs) {
        m_payload.CopyFrom(rhs.m_payload);
        m_goalType = rhs.m_goalType;
        return *this;
    }
};
DSF_AI_STATIC_ASSERT(sizeof(AIRouteGoal) == 0x98, airoutegoal_size);
DSF_AI_STATIC_ASSERT(offsetof(AIRouteGoal, m_goalType) == 0x94, airoutegoal_type);

// ---------------------------------------------------------------------------
// AIRouteDifficultyConfig
// ---------------------------------------------------------------------------
extern const float g_AIRouteDifficultyWeight0Lut[8];
extern const float g_AIRouteDifficultyWeight1Lut[8];
extern const float g_AIRouteDifficultyWeight2Lut[8];
extern const float g_AIRouteDifficultyWeight3Lut[8];

struct AIRouteDifficultyConfig {
    float                         m_costWeights[4];       // +0x00
    uint32_t                      m_hintSlots[4];         // +0x10..+0x1F (set to 2,2,2,2)
    float                         m_field_20;             // +0x20 (set to 0.0f)
    uint32_t                      m_field_24;             // +0x24 (set to 4)
    uint32_t                      m_field_28;             // +0x28 (set to 0)
    uint32_t                      m_field_2C;             // +0x2C (set to 0)
    bool8_t                       m_preferLeftTurnCoin;   // +0x30
    bool8_t                       m_field_31;             // +0x31
    uint8_t                       m_pad_32[2];            // +0x32..+0x33
    AIFixedPoolList<uint16_t, 10> m_recentRoads;          // +0x34..+0xBF
    int32_t                       m_currentPreset;        // +0xC0

    AIRouteDifficultyConfig() {
        ResetHistory();
        m_currentPreset = 1;
        // The default uses entry 1 of table 3 for all three 250.0 weights.
        m_costWeights[3] = g_AIRouteDifficultyWeight3Lut[1];
        m_costWeights[2] = g_AIRouteDifficultyWeight3Lut[1];
        m_costWeights[0] = g_AIRouteDifficultyWeight0Lut[1];
        m_costWeights[1] = g_AIRouteDifficultyWeight3Lut[1];
    }

    __declspec(noinline) void SetPreset(AIVehicleController * volatile controller, int32_t preset);
    __declspec(noinline) void ResetHistory();
    void PushRecentRoad(const uint16_t &road);
};
DSF_AI_STATIC_ASSERT(offsetof(AIRouteDifficultyConfig, m_preferLeftTurnCoin) == 0x30, diff_coin);
DSF_AI_STATIC_ASSERT(offsetof(AIRouteDifficultyConfig, m_recentRoads) == 0x34, diff_pool);
DSF_AI_STATIC_ASSERT(offsetof(AIRouteDifficultyConfig, m_currentPreset) == 0xC0, diff_preset);
DSF_AI_STATIC_ASSERT(sizeof(AIRouteDifficultyConfig) == 0xC4, diff_size);

// ---------------------------------------------------------------------------
// AIVehicleNavState
// ---------------------------------------------------------------------------
struct AIVehicleNavState {
    AIRouteGoal             m_routeGoal;        // +0x000..+0x097
    AIVec4                  m_orientationA;     // +0x098..+0x0A7
    AIVec4                  m_orientationB;     // +0x0A8..+0x0B7
    uint32_t                m_pad_B8;           // +0x0B8
    float                   m_field_BC;         // +0x0BC
    uint8_t                 m_pad_C0[0x44];     // +0x0C0..+0x103
    float                   m_distanceSentinel; // +0x104
    uint32_t                m_pad_108;          // +0x108
    int32_t                 m_activeFlag10C;    // +0x10C
    int32_t                 m_invalidHandle110; // +0x110
    uint32_t                m_navFlags;         // +0x114
    uint16_t                m_navState;         // +0x118
    uint16_t                m_pad_11A;          // +0x11A
    AIRouteDifficultyConfig m_routeDifficulty;  // +0x11C..+0x1DF

    AIVehicleNavState();
    void Reset();
    void SetFlag(uint32_t mask, bool8_t enable);
    void SetGoal(const AIRouteGoal &goal);
};
DSF_AI_STATIC_ASSERT(offsetof(AIVehicleNavState, m_navFlags) == 0x114, nav_flags);
DSF_AI_STATIC_ASSERT(offsetof(AIVehicleNavState, m_routeDifficulty) == 0x11C, nav_diff);
DSF_AI_STATIC_ASSERT(sizeof(AIVehicleNavState) == 0x1E0, nav_size);

// ---------------------------------------------------------------------------
// VehicleTrajectoryBuffer
// ---------------------------------------------------------------------------
class VehicleTrajectoryBuffer {
public:
    void     *m_keyframes;         // +0x00
    void     *m_controls;          // +0x04
    uint32_t  m_sampleCount;       // +0x08
    uint32_t  m_capacity;          // +0x0C
    float     m_startTime;         // +0x10
    float     m_endTime;           // +0x14
    float     m_sampleDt;          // +0x18
    float     m_invSampleDt;       // +0x1C
    float     m_defaultBlendParam; // +0x20
    uint32_t  m_flags;             // +0x24
};

// ---------------------------------------------------------------------------
// AIDrivingParams
// ---------------------------------------------------------------------------
extern AIDrivingParams g_AIDrivingParamsPresets[];

// ---------------------------------------------------------------------------
// Manoeuvre preview & Agent subobjects
// ---------------------------------------------------------------------------
struct AIManoeuvreCommand {
    uint8_t m_pad_00[0x20];
    AIVec4  m_targetPos;      // +0x20
    uint8_t m_pad_30[0x0B];
    bool8_t m_hasTargetPos;   // +0x3B
    uint8_t m_pad_3C[4];
};
DSF_AI_STATIC_ASSERT(sizeof(AIManoeuvreCommand) == 0x40, manoeuvre_cmd_size);

struct AIManoeuvreRunner {
    uint8_t m_pad_00[4];
    int32_t m_takedownActive; // +0x04
    uint8_t m_pad_08[0x10];

    AIManoeuvreCommand EvaluateCommandPreview(ControllerHandle controller) const;
};
DSF_AI_STATIC_ASSERT(offsetof(AIManoeuvreRunner, m_takedownActive) == 4, runner_takedown);
DSF_AI_STATIC_ASSERT(sizeof(AIManoeuvreRunner) == 0x18, runner_size);

#include "ai/AIVehicleAgentState.h"

// ---------------------------------------------------------------------------
// AIVehicleAgent (0xBBC bytes, embedded at AIVehicleController + 0x04)
// ---------------------------------------------------------------------------
template <typename T>
struct ZeroInitPtr {
    T *ptr;
    ZeroInitPtr() : ptr(0) {}
    ZeroInitPtr &operator=(T *p) { ptr = p; return *this; }
    operator T *&() { return ptr; }
    operator T *() const { return ptr; }
    T *operator->() const { return ptr; }
    T **operator&() { return &ptr; }
};

class AIVehicleAgent {
public:
    AITrajectoryHistory                  m_trajectoryHistory;           // +0x000..+0xABF
    AIVehicleSimState                    m_simState;                    // +0xAC0..+0xB5B
    AIManoeuvreRunner                    m_manoeuvreRunner;             // +0xB5C..+0xB73
    ZeroInitPtr<VehicleTrajectoryBuffer> m_trajectoryBuffer;            // +0xB74
    ZeroInitPtr<AIVehicleController>     m_controller;                  // +0xB78
    ZeroInitPtr<AIRoute>                 m_activeBehaviour;             // +0xB7C
    float                                m_pathAgeSec;                  // +0xB80
    float                                m_field_B84;                   // +0xB84
    bool8_t                              m_hasValidPath;                // +0xB88
    bool8_t                              m_field_B89;                   // +0xB89
    bool8_t                              m_isInitialised;               // +0xB8A
    bool8_t                              m_field_B8B;                   // +0xB8B
    bool8_t                              m_field_B8C;                   // +0xB8C
    uint8_t                              m_pad_B8D[3];                  // +0xB8D..+0xB8F
    int32_t                              m_pendingPathRequestId;        // +0xB90
    int32_t                              m_pendingRouteRequestId;       // +0xB94
    int32_t                  m_pendingDynamicRequestCount;  // +0xB98
    float                    m_lastPathTargetSpeed;         // +0xB9C
    float                    m_maxCornerAccel;              // +0xBA0
    float                    m_vehicleMass;                 // +0xBA4
    float                    m_cogHeight;                   // +0xBA8
    float                    m_rollArmHeight;               // +0xBAC
    float                    m_vehicleLength;               // +0xBB0
    float                    m_vehicleWidth;                // +0xBB4
    float                    m_suspensionStiffness;         // +0xBB8

    AIVehicleAgent();
    ~AIVehicleAgent();

    void OnPathRequestCancelled(const int32_t &requestId);
    bool GetActiveTakedownTargetPos(AIVec4 &outPos) const;
    void SetRoutePreset(int32_t preset);
    void InvalidatePath();
    __declspec(noinline) void ClearBehaviour();
    int32_t RequestRoute(void *callback, uint32_t routeFlags);
    void NotifyPassedFrontNode(uint32_t passedCount);
    void RequestDynamicPath(void *callback);
    void SetRoute(AIRoute *newRoute);
    void SeedVelocityTrajectory(float initialSpeed);
    void Shutdown(bool8_t resetPendingHandles);
    void CancelPathRequest(const int32_t &requestId);
    void CancelRouteRequest(const int32_t &requestId);

    void RequeuePendingPathOnLodChange();
    void TrimRouteBeyondHorizon();

    ServiceSlotRef<AIVehicleController> GetController() const {
        ServiceSlotRef<AIVehicleController> ref;
        ref.ptr = m_controller;
        return ref;
    }

    int32_t GetTakedownActive() const {
        return m_manoeuvreRunner.m_takedownActive;
    }
};
DSF_AI_STATIC_ASSERT(offsetof(AIVehicleAgent, m_trajectoryHistory) == 0x000, agent_history);
DSF_AI_STATIC_ASSERT(offsetof(AIVehicleAgent, m_simState) == 0xAC0, agent_sim);
DSF_AI_STATIC_ASSERT(offsetof(AIVehicleAgent, m_manoeuvreRunner) == 0xB5C, agent_runner);
DSF_AI_STATIC_ASSERT(offsetof(AIVehicleAgent, m_trajectoryBuffer) == 0xB74, agent_traj);
DSF_AI_STATIC_ASSERT(offsetof(AIVehicleAgent, m_pendingPathRequestId) == 0xB90, agent_pathid);
DSF_AI_STATIC_ASSERT(sizeof(AIVehicleAgent) == 0xBBC, agent_size);

#include "common/IActiveLifeBehaviour.h"
#include "ai/AIVehicleController.h"

// ---------------------------------------------------------------------------
// Engine services & external helpers
// ---------------------------------------------------------------------------
class HighLevelAIRouteManager {
public:
    void   **m_vftable; // +0x00
    uint8_t  m_data[0x101FC]; // +0x04

    int32_t RequestRoute(AIVehicleController *ctrl, void *callback, uint32_t flags);
    void    OnPassedFrontNode(ControllerHandle ctrl, AIRoute *route, uint32_t passedCount);
    bool8_t CancelRequest(const int32_t *reqId);
};
DSF_AI_STATIC_ASSERT(sizeof(HighLevelAIRouteManager) == 0x10200, hlrm_size);

class LowLevelAIPathManager {
public:
    void   **m_vftable; // +0x00
    uint8_t  m_data[0x618DC]; // +0x04

    void    BuildNetworkOrExtrapolatedTrajectory(AIVehicleController *ctrl, VehicleTrajectoryBuffer *buf, uint32_t flags);
    void    BuildLinearTrajectory(AIVehicleController *ctrl, VehicleTrajectoryBuffer *buf, float speed, uint32_t flags);
    bool8_t CancelRequest(const int32_t *reqId);
};
DSF_AI_STATIC_ASSERT(sizeof(LowLevelAIPathManager) == 0x618E0, llpm_size);

class LowLevelAIDynamicManager {
public:
    void   **m_vftable; // +0x00
    uint8_t  m_data[0x70]; // +0x04

    void QueueRequest(AIVehicleController *ctrl, void *callback);
};
DSF_AI_STATIC_ASSERT(sizeof(LowLevelAIDynamicManager) == 0x74, lldm_size);

class AIManager {
public:
    uint8_t                  m_pad_000[0x550];
    HighLevelAIRouteManager  m_highLevelRouteManager;  // +0x550
    LowLevelAIPathManager    m_lowLevelPathManager;    // +0x10750
    LowLevelAIDynamicManager m_lowLevelDynamicManager; // +0x72030
};
DSF_AI_STATIC_ASSERT(offsetof(AIManager, m_highLevelRouteManager) == 0x550, aimgr_hl);
DSF_AI_STATIC_ASSERT(offsetof(AIManager, m_lowLevelPathManager) == 0x10750, aimgr_llp);
DSF_AI_STATIC_ASSERT(offsetof(AIManager, m_lowLevelDynamicManager) == 0x72030, aimgr_lld);

class AIRoadNetwork {
public:
    uint16_t m_bucket0Roads[360];
    uint32_t m_bucket0Count;
    uint16_t m_bucket1Connectors[120];
    uint32_t m_bucket1Count;
    uint16_t m_bucket2Freeways[300];
    uint32_t m_bucket2Count;
    uint16_t m_bucket3Special[256];
    uint32_t m_bucket3Count;

    void ClearBuckets();
    void ClearBucketsAlt();
    AIRoadHandle GetVehicleRoadHandle(GameVehicle *veh) const;
    AIRoadHandle GetVehicleRoadLocationSimple(GameVehicleHandle veh, float *outDist, float *outLat) const;
};

#include "citylock/CityLockManager.h"

struct VehicleTrajectoryBufferHandle;

class VehicleTrajectoryPoolMgr {
public:
    void Init();
    void Shutdown();
    void FreeBuffer(VehicleTrajectoryBuffer **buf);
    VehicleTrajectoryBufferHandle AllocCompactBuffer();
    VehicleTrajectoryBufferHandle AllocFullBuffer();
};

struct AIEngineDirectory {
    uint8_t                            m_pad_000[0x138];
    AIManager                         *m_aiManager;                // +0x138
    uint8_t                            m_pad_13C[0x8];
    AIRoadNetwork                     *m_aiRoadNetwork;           // +0x144
    uint8_t                            m_pad_148[0x544];
    CityLockManager                   *m_cityLockManager;          // +0x68C
    uint8_t                            m_pad_690[0x110];
    VehicleTrajectoryPoolMgr * volatile m_vehicleTrajectoryPoolMgr;// +0x7A0

    static AIEngineDirectory *Get();

    static inline ServiceSlotRef<AIManager> GetAIManager() {
        ServiceSlotRef<AIManager> ref;
        ref.ptr = Get()->m_aiManager;
        return ref;
    }

    ServiceSlotRef<AIRoadNetwork> ReadAIRoadNetwork() const {
        ServiceSlotRef<AIRoadNetwork> ref;
        ref.ptr = *const_cast<AIRoadNetwork * const volatile *>(&m_aiRoadNetwork);
        return ref;
    }

    static inline ServiceSlotRef<AIRoadNetwork> GetAIRoadNetwork() {
        ServiceSlotRef<AIRoadNetwork> ref;
        ref.ptr = Get()->m_aiRoadNetwork;
        return ref;
    }

    static inline ServiceSlotRef<CityLockManager> GetCityLockManager() {
        ServiceSlotRef<CityLockManager> ref;
        ref.ptr = Get()->m_cityLockManager;
        return ref;
    }

    static inline ServiceSlotRef<VehicleTrajectoryPoolMgr> GetTrajectoryPoolMgr() {
        ServiceSlotRef<VehicleTrajectoryPoolMgr> ref;
        ref.ptr = Get()->m_vehicleTrajectoryPoolMgr;
        return ref;
    }
};
DSF_AI_STATIC_ASSERT(offsetof(AIEngineDirectory, m_aiManager) == 0x138, eng_ai);
DSF_AI_STATIC_ASSERT(offsetof(AIEngineDirectory, m_aiRoadNetwork) == 0x144, eng_roadnet);
DSF_AI_STATIC_ASSERT(offsetof(AIEngineDirectory, m_cityLockManager) == 0x68C, eng_citylock);
DSF_AI_STATIC_ASSERT(offsetof(AIEngineDirectory, m_vehicleTrajectoryPoolMgr) == 0x7A0, eng_trajpool);

extern AIEngineDirectory *g_EngineSingleton;
extern AIEngineDirectory * __cdecl Engine_GetSingleton();

inline AIEngineDirectory *AIEngineDirectory::Get() {
    if (g_EngineSingleton == 0) {
        g_EngineSingleton = Engine_GetSingleton();
    }
    return g_EngineSingleton;
}

extern float    __cdecl AIRng_RandFloat();
extern uint32_t __cdecl AIRng_RandRangeInt(int32_t lo, int32_t hi);
extern void     __cdecl GameAllocator_Free(void *ptr);
extern uint32_t __cdecl ClassFactory_ClassOf(void *ptr);
extern void     __cdecl ClassFactory_FreeObject(uint32_t classId, void *ptr);
extern void     __cdecl ClassFactory_DestroyAIRoutePtr_Impl(AIRoute **routePtr);

#define DSF_AI_VEHICLE_PATHFINDER_STATIC_ASSERT(cond, name) typedef char dsf_ai_vehicle_pathfinder_sa_##name[(cond) ? 1 : -1]
DSF_AI_VEHICLE_PATHFINDER_STATIC_ASSERT(sizeof(VehicleTrajectoryBuffer) == 0x28, VehicleTrajectoryBuffer_size);
DSF_AI_VEHICLE_PATHFINDER_STATIC_ASSERT(offsetof(VehicleTrajectoryBuffer, m_keyframes) == 0, VehicleTrajectoryBuffer_m_keyframes);
DSF_AI_VEHICLE_PATHFINDER_STATIC_ASSERT(offsetof(VehicleTrajectoryBuffer, m_sampleCount) == 8, VehicleTrajectoryBuffer_m_sampleCount);
DSF_AI_VEHICLE_PATHFINDER_STATIC_ASSERT(offsetof(VehicleTrajectoryBuffer, m_invSampleDt) == 0x1C, VehicleTrajectoryBuffer_m_invSampleDt);
DSF_AI_VEHICLE_PATHFINDER_STATIC_ASSERT(offsetof(VehicleTrajectoryBuffer, m_flags) == 0x24, VehicleTrajectoryBuffer_m_flags);
DSF_AI_VEHICLE_PATHFINDER_STATIC_ASSERT(offsetof(SpatialRoadProxy, m_roadSegment) == 0x78, SpatialRoadProxy_m_roadSegment);
#undef DSF_AI_VEHICLE_PATHFINDER_STATIC_ASSERT

DSF_LAYOUT_ASSERT(offsetof(AIRoadNetwork, m_bucket0Count) == 0x2D0, road_bucket0);
DSF_LAYOUT_ASSERT(offsetof(AIRoadNetwork, m_bucket1Count) == 0x3C4, road_bucket1);
DSF_LAYOUT_ASSERT(offsetof(AIRoadNetwork, m_bucket2Count) == 0x620, road_bucket2);
DSF_LAYOUT_ASSERT(offsetof(AIRoadNetwork, m_bucket3Count) == 0x824, road_bucket3);

struct RouteSearchEndpoint {
    float x;
    float z;
    uint32_t packed_road_dir_side;
    float road_dist;
    float extra_cost;
    uint8_t pad14[4];

    RouteSearchEndpoint();
    bool DominatesOrMatches(const RouteSearchEndpoint &other) const;
    bool MatchesGoal(const RouteSearchEndpoint &goal) const;
};

DSF_LAYOUT_ASSERT(sizeof(RouteSearchEndpoint) == 0x18, route_endpoint_size);
DSF_LAYOUT_ASSERT(offsetof(RouteSearchEndpoint, packed_road_dir_side) == 0x8, RouteSearchEndpoint_packed_road_dir_side);
DSF_LAYOUT_ASSERT(offsetof(RouteSearchEndpoint, road_dist) == 0xC, RouteSearchEndpoint_road_dist);
DSF_LAYOUT_ASSERT(offsetof(RouteSearchEndpoint, extra_cost) == 0x10, RouteSearchEndpoint_extra_cost);

class AIVehicleObstacleGatherer {
public:
    AIRoute *route;
    AIVehicleController *controller;
    uint8_t pad08[0x94];
    AIVehicleObstacleGatherer *self;

    AIVehicleObstacleGatherer();
};

class AIRouteNode {
public:
    uint32_t field00;
    uint8_t pad04[4];
    uint32_t field08;
    uint8_t pad0C[12];
    uint16_t roadId;
    uint16_t flags;

    void Init(uint16_t id, int32_t reverse, uint16_t extraFlags, bool8_t special);
};

class HighLevelAIRoute;
class AStarRoadCostEvaluator {
public:
    uint8_t goals[0x1E0];
    uint32_t goalCount;
    uint8_t pad1E4[4];
    float offroadPenalty;
    float preferredWidth;
    float avoidPenalty;
    void *graphData;
    void *dynamicCostContext;
    const HighLevelAIRoute *routeRequest;
    uint16_t forbiddenRoad;
    bool8_t flag202;
    bool8_t flag203;
    bool8_t preferStraight;

    AStarRoadCostEvaluator();
    void Init(void *graph, void *costContext, const HighLevelAIRoute *request,
              float offroad, float width, float avoid, uint16_t road, bool prefer);
    void ClearContext();
};

DSF_LAYOUT_ASSERT(offsetof(AIVehicleObstacleGatherer, route) == 0x0, AIVehicleObstacleGatherer_route);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleObstacleGatherer, controller) == 0x4, AIVehicleObstacleGatherer_controller);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleObstacleGatherer, self) == 0x9C, AIVehicleObstacleGatherer_self);
DSF_LAYOUT_ASSERT(offsetof(AIRouteNode, field00) == 0x0, AIRouteNode_field00);
DSF_LAYOUT_ASSERT(offsetof(AIRouteNode, field08) == 0x8, AIRouteNode_field08);
DSF_LAYOUT_ASSERT(offsetof(AIRouteNode, roadId) == 0x18, AIRouteNode_roadId);
DSF_LAYOUT_ASSERT(offsetof(AIRouteNode, flags) == 0x1A, AIRouteNode_flags);
DSF_LAYOUT_ASSERT(offsetof(AStarRoadCostEvaluator, goalCount) == 0x1E0, AStarRoadCostEvaluator_goalCount);
DSF_LAYOUT_ASSERT(offsetof(AStarRoadCostEvaluator, offroadPenalty) == 0x1E8, AStarRoadCostEvaluator_offroadPenalty);
DSF_LAYOUT_ASSERT(offsetof(AStarRoadCostEvaluator, preferredWidth) == 0x1EC, AStarRoadCostEvaluator_preferredWidth);
DSF_LAYOUT_ASSERT(offsetof(AStarRoadCostEvaluator, avoidPenalty) == 0x1F0, AStarRoadCostEvaluator_avoidPenalty);
DSF_LAYOUT_ASSERT(offsetof(AStarRoadCostEvaluator, graphData) == 0x1F4, AStarRoadCostEvaluator_graphData);
DSF_LAYOUT_ASSERT(offsetof(AStarRoadCostEvaluator, dynamicCostContext) == 0x1F8, AStarRoadCostEvaluator_dynamicCostContext);
DSF_LAYOUT_ASSERT(offsetof(AStarRoadCostEvaluator, routeRequest) == 0x1FC, AStarRoadCostEvaluator_routeRequest);
DSF_LAYOUT_ASSERT(offsetof(AStarRoadCostEvaluator, forbiddenRoad) == 0x200, AStarRoadCostEvaluator_forbiddenRoad);
DSF_LAYOUT_ASSERT(offsetof(AStarRoadCostEvaluator, flag202) == 0x202, AStarRoadCostEvaluator_flag202);
DSF_LAYOUT_ASSERT(offsetof(AStarRoadCostEvaluator, flag203) == 0x203, AStarRoadCostEvaluator_flag203);
DSF_LAYOUT_ASSERT(offsetof(AStarRoadCostEvaluator, preferStraight) == 0x204, AStarRoadCostEvaluator_preferStraight);

struct AStarRouteNode {
    AStarRouteNode *m_parent;     // +0x00
    AStarRouteNode *m_child;      // +0x04
    uint32_t        m_pad_08[2];  // +0x08..+0x0F
    float           m_fScore;     // +0x10
    uint32_t        m_pad_14[7];  // +0x14..+0x2F
};
DSF_LAYOUT_ASSERT(sizeof(AStarRouteNode) == 0x30, astar_node_size);
DSF_LAYOUT_ASSERT(offsetof(AStarRouteNode, m_parent) == 0x00, astar_node_parent);
DSF_LAYOUT_ASSERT(offsetof(AStarRouteNode, m_child) == 0x04, astar_node_child);
DSF_LAYOUT_ASSERT(offsetof(AStarRouteNode, m_fScore) == 0x10, astar_node_fscore);

struct AStarNodePool {
    struct Link {
        Link *prev;
        Link *next;
    };
    struct Node : Link {
        AStarRouteNode value;
    };

    Node    *m_freeHead;    // +0x00
    uint32_t m_freeCount;   // +0x04
    uint32_t m_activeCount; // +0x08
    uint32_t m_pad_0C;      // +0x0C
    Node     m_nodes[1121]; // +0x10..+0xF547
    Link     m_sentinel;    // +0xF548..+0xF54F

    void AllocNode(const AStarRouteNode &initVal);
};
DSF_LAYOUT_ASSERT(sizeof(AStarNodePool::Link) == 0x08, astar_pool_link_size);
DSF_LAYOUT_ASSERT(sizeof(AStarNodePool::Node) == 0x38, astar_pool_node_size);
DSF_LAYOUT_ASSERT(offsetof(AStarNodePool::Node, value) == 0x08, astar_pool_node_val);
DSF_LAYOUT_ASSERT(offsetof(AStarNodePool, m_sentinel) == 0xF548, astar_pool_sentinel);
DSF_LAYOUT_ASSERT(sizeof(AStarNodePool) == 0xF550, astar_pool_size);

class AStarRouteSearch {
public:
    AStarRouteNode *m_openHeap[300];   // +0x0000..+0x04AF
    uint32_t        m_openCount;       // +0x04B0
    AStarRouteNode *m_closedList[800]; // +0x04B4..+0x1133
    uint32_t        m_closedCount;     // +0x1134
    uint8_t         m_pad_1138[0x64];  // +0x1138..+0x119B
    AStarRouteNode *m_startNode;       // +0x119C
    AStarRouteNode *m_goalNode;        // +0x11A0
    uint32_t        m_pad_11A4;        // +0x11A4
    int32_t         m_state;           // +0x11A8
    uint8_t         m_pad_11AC[0x0D];  // +0x11AC..+0x11B8
    uint8_t         m_pathNodeCount;   // +0x11B9
    uint8_t         m_pad_11BA[2];

    int32_t ReconstructPath(AStarRouteNode *goalNode);
};
DSF_LAYOUT_ASSERT(offsetof(AStarRouteSearch, m_openCount) == 0x04B0, astar_open_cnt);
DSF_LAYOUT_ASSERT(offsetof(AStarRouteSearch, m_closedList) == 0x04B4, astar_closed);
DSF_LAYOUT_ASSERT(offsetof(AStarRouteSearch, m_closedCount) == 0x1134, astar_closed_cnt);
DSF_LAYOUT_ASSERT(offsetof(AStarRouteSearch, m_startNode) == 0x119C, astar_start);
DSF_LAYOUT_ASSERT(offsetof(AStarRouteSearch, m_goalNode) == 0x11A0, astar_goal);
DSF_LAYOUT_ASSERT(offsetof(AStarRouteSearch, m_state) == 0x11A8, astar_state);
DSF_LAYOUT_ASSERT(offsetof(AStarRouteSearch, m_pathNodeCount) == 0x11B9, astar_path_cnt);
DSF_LAYOUT_ASSERT(sizeof(AStarRouteSearch) == 0x11BC, astar_search_size);

struct AIPotentialFieldGrid {
    uint16_t cost_grid[2952];
    uint8_t surface_nibble_grid[1476];

    void SetCellSurfaceNibble(uint32_t cell, int8_t surface);
};

DSF_LAYOUT_ASSERT(offsetof(AIPotentialFieldGrid, surface_nibble_grid) == 0x1710, potential_surface_tags);

struct AIVehiclePredictionTask;
struct AIVehiclePredictionData {
    uint8_t      m_pad_000[0xBC8]; // +0x000..+0xBC7 (node +0x008..+0xBCF)
    GameVehicle *m_vehicle;        // +0xBC8          (node +0xBD0)
    uint8_t      m_pad_BCC[0x19];  // +0xBCC..+0xBE4 (node +0xBD4..+0xBEC)
    bool8_t      m_isValid;        // +0xBE5          (node +0xBED)
    uint8_t      m_pad_BE6[2];     // +0xBE6..+0xBE7 (node +0xBEE..+0xBEF)
};

DSF_LAYOUT_ASSERT(offsetof(AIVehiclePredictionData, m_vehicle) == 0xBC8, pred_data_vehicle);
DSF_LAYOUT_ASSERT(offsetof(AIVehiclePredictionData, m_isValid) == 0xBE5, pred_data_valid);
DSF_LAYOUT_ASSERT(sizeof(AIVehiclePredictionData) == 0xBE8, pred_data_size);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(AIVehiclePredictionData) == 4, pred_data_align);
#endif


struct PredictionLink {
    PredictionLink *prev;
    PredictionLink *next;
};

struct AIVehiclePredictionNode : PredictionLink {
    AIVehiclePredictionData data;
};

DSF_LAYOUT_ASSERT(offsetof(AIVehiclePredictionNode, data) == 8, prediction_data);
DSF_LAYOUT_ASSERT(sizeof(AIVehiclePredictionNode) == 0xBF0, prediction_node_size);

struct PredictionTaskArray24 {
    AIVehiclePredictionTask *m_items[24]; // +0x00..+0x5F
    uint32_t                 m_count;     // +0x60

    AIVehiclePredictionTask **Begin() { return m_items; }
    AIVehiclePredictionTask **End() { return m_items + m_count; }
};

DSF_LAYOUT_ASSERT(offsetof(PredictionTaskArray24, m_count) == 0x60, pred_task_arr_count);
DSF_LAYOUT_ASSERT(sizeof(PredictionTaskArray24) == 0x64, pred_task_arr_size);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(PredictionTaskArray24) == 4, pred_task_arr_align);
#endif


struct AIVehiclePredictionManager {
    void **m_vftable;
    PredictionTaskArray24 m_pendingTasks;
    uint32_t m_pad_68;
    AIVehiclePredictionTask *m_activeTasks[1];
    uint8_t m_pad_0070[0x2FE0];
    PredictionLink m_entrySentinel;

    PtrHandleArg<PredictionLink> FindEntryIter(GameVehicle *vehicle);
    AIVehiclePredictionData *GetPredictionData(GameVehicle *vehicle);
    PtrHandleArg<AIVehiclePredictionTask> PeekNextPendingTask();
};

DSF_LAYOUT_ASSERT(offsetof(AIVehiclePredictionManager, m_pendingTasks) == 0x4, AIVehiclePredictionManager_m_pendingTasks);
DSF_LAYOUT_ASSERT(offsetof(AIVehiclePredictionManager, m_activeTasks) == 0x6C, AIVehiclePredictionManager_m_activeTasks);
DSF_LAYOUT_ASSERT(offsetof(AIVehiclePredictionManager, m_entrySentinel) == 0x3050, AIVehiclePredictionManager_m_entrySentinel);

DSF_LAYOUT_ASSERT(sizeof(PredictionLink) == 8, prediction_link_size);
DSF_LAYOUT_ASSERT(offsetof(PredictionLink, next) == 4, prediction_link_next);
DSF_LAYOUT_ASSERT(offsetof(PredictionTaskArray24, m_items) == 0, prediction_items);

struct HighLevelAIRouteWorkspace {
    struct Output {
        uint8_t storage[0xC00];
        uint32_t count;
        __forceinline void Init() { if (this) count = 0; }
    };

    void *taskGroup;
    uint8_t pad04[0xF55C];
    Output output;
    HighLevelAIRouteWorkspace();
};

DSF_LAYOUT_ASSERT(offsetof(HighLevelAIRouteWorkspace, output) == 0xF560, route_workspace_output);
DSF_LAYOUT_ASSERT(offsetof(HighLevelAIRouteWorkspace::Output, count) == 0xC00, route_workspace_count);

#endif // DSF_DECOMP_AI_VEHICLE_PATHFINDER_H
