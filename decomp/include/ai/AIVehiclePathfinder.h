#ifndef DSF_DECOMP_AI_VEHICLE_PATHFINDER_H
#define DSF_DECOMP_AI_VEHICLE_PATHFINDER_H

#include "dsf_decomp.h"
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
class RoadSegment;
class CityLockManager;
class AIRoadNetwork;
class AIManager;
class VehicleTrajectoryPoolMgr;
class AIRoute;
class AIRouteNode;
class AIVehicleController;
class AIVehicleAgent;

extern void __cdecl GameAllocator_Free(void *ptr);

// ---------------------------------------------------------------------------
// ServiceSlotRef & Handle wrappers (match VC9 ServiceSlot / smart-ptr ABI)
// ---------------------------------------------------------------------------
template <typename T>
struct ServiceSlotRef {
    T *ptr;
    T *operator->() const { return ptr; }
    operator T *() const { return ptr; }
};

template <typename T>
struct PtrHandleArg {
    T *ptr;
    PtrHandleArg() : ptr(0) {}
    PtrHandleArg(T *p) : ptr(p) {}
    PtrHandleArg(const PtrHandleArg &o) : ptr(o.ptr) {}
    T *operator->() const { return ptr; }
};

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
// RoadSegment & AIRoadHandle
// ---------------------------------------------------------------------------
class RoadSegment {
public:
    float   m_length;       // +0x00
    uint8_t m_pad_04[0x30]; // +0x04..+0x33 (stride = 0x34)

    uint32_t GetIndex() const;
};
DSF_AI_STATIC_ASSERT(sizeof(RoadSegment) == 0x34, road_segment_size);

extern RoadSegment *g_RoadSegmentTable;

struct AIRoadHandle {
    uint16_t m_raw;

    AIRoadHandle() {}
    explicit AIRoadHandle(uint16_t raw) : m_raw(raw) {}

    RoadSegment *GetSegmentPtr() const;
    bool         operator==(const AIRoadHandle &other) const;
    bool         operator!=(const AIRoadHandle &other) const;
    float        GetSegmentLength() const;
};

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

struct AITrackedTarget {
    GameVehicle  *m_vehicle; // +0x00
    AIRoadHandle  m_road;    // +0x04
    uint16_t      m_pad_06;  // +0x06

    bool8_t MatchesVehicle(const GameVehicle *target) const;
};
DSF_AI_STATIC_ASSERT(sizeof(AITrackedTarget) == 8, tracked_target_size);

struct AITrackedTargetArray {
    AITrackedTarget m_items[25]; // +0x00..+0xC7
    uint32_t        m_count;     // +0xC8

    AITrackedTarget *Begin() { return m_items; }
    const AITrackedTarget *Begin() const { return m_items; }
    AITrackedTarget *End() { return m_items + m_count; }
    const AITrackedTarget *End() const { return m_items + m_count; }

    AITrackedTarget *Erase(AITrackedTarget *it) {
        stdext::checked_array_iterator<AITrackedTarget *> dest =
            stdext::make_checked_array_iterator(m_items, sizeof(m_items) / sizeof(m_items[0])) + (it - m_items);
        std::copy(it + 1, End(), dest);
        m_count--;
        return it;
    }

    bool Contains(const GameVehicle *target) const;
};
DSF_AI_STATIC_ASSERT(offsetof(AITrackedTargetArray, m_count) == 0xC8, tracked_target_arr_count);
DSF_AI_STATIC_ASSERT(sizeof(AITrackedTargetArray) == 0xCC, tracked_target_arr_size);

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
struct SpatialRoadProxy {
    uint8_t      m_pad_00[0x78];
    RoadSegment *m_roadSegment; // +0x78
};

typedef PtrHandleArg<SpatialRoadProxy>    SpatialRoadProxyHandle;
typedef PtrHandleArg<GameVehicle>         GameVehicleHandle;
typedef PtrHandleArg<AIVehicleController> ControllerHandle;
typedef PtrHandleArg<AIRouteNode>         AIRouteNodeHandle;

class GameVehicle {
public:
    GameVehicleHandle      GetParentVehicle() const;
    SpatialRoadProxyHandle GetSpatialRoadProxy() const;
    void                   DetachTrailer(bool8_t flag);
    void                   SetControlMode(uint32_t mode);
};

// ---------------------------------------------------------------------------
// AIRoute & AIRouteIterator
// ---------------------------------------------------------------------------
struct AIRouteIterator {
    AIRoute *m_route;         // +0x00
    int32_t  m_nodeIndex;     // +0x04
    bool8_t  m_wrapIfLooping; // +0x08
    uint8_t  m_pad_09[3];

    AIRouteIterator() {}
    AIRouteIterator(AIRoute *r, int32_t idx, bool8_t wrap = 0)
        : m_route(r), m_nodeIndex(idx), m_wrapIfLooping(wrap) {}

    AIRouteNodeHandle GetCurrentNode() const;
    AIRouteIterator  &Advance();
    bool              operator!=(const AIRouteIterator &other) const;
};

class AIRoute {
public:
    AIRouteNode *m_nodes[128];   // +0x000..+0x1FF
    uint32_t     m_nodeCount;    // +0x200
    uint8_t      m_pad_204[0x2D];
    bool8_t      m_isLooping;    // +0x231
    uint8_t      m_pad_232[2];

    ~AIRoute() {
        Clear();
    }

    static void operator delete(void *p) {
        GameAllocator_Free(p);
    }

    AIRouteIterator End() const {
        return AIRouteIterator(const_cast<AIRoute *>(this), -1, 0);
    }

    int32_t         GetNodeCount() const;
    AIRouteIterator FindNodeByRoad(const AIRoadHandle &road, int32_t dirMode, bool8_t flag) const;
    void            SetAnchorPos(const uint32_t *pos);
    void            Clear();
    void            ComputeCornerSpeeds(float maxCornerAccel, float corneringAccuracy);
};
DSF_AI_STATIC_ASSERT(offsetof(AIRoute, m_nodeCount) == 0x200, airoute_nodecount);
DSF_AI_STATIC_ASSERT(offsetof(AIRoute, m_isLooping) == 0x231, airoute_islooping);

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
extern float g_AIRouteDifficultyWeight0Lut[8];
extern float g_AIRouteDifficultyWeight1Lut[8];
extern float g_AIRouteDifficultyWeight2Lut[8];
extern float g_AIRouteDifficultyWeight3Lut[8];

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
        m_costWeights[3] = g_AIRouteDifficultyWeight3Lut[1];
        m_costWeights[2] = g_AIRouteDifficultyWeight2Lut[1];
        m_costWeights[0] = g_AIRouteDifficultyWeight0Lut[1];
        m_costWeights[1] = g_AIRouteDifficultyWeight1Lut[1];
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
// AILowLodDriveState
// ---------------------------------------------------------------------------
struct AILowLodDriveState {
    AIVec4       m_direction;       // +0x00
    AIVec4       m_position;        // +0x10
    AIRoadHandle m_roadHandle;      // +0x20
    uint16_t     m_pad_22;          // +0x22
    float        m_lateralOffset;   // +0x24 (Controller +0xF80)
    float        m_field_28;        // +0x28 (Controller +0xF84)
    float        m_distAlong;       // +0x2C (Controller +0xF88)
    float        m_field_30;        // +0x30 (Controller +0xF8C)
    float        m_field_34;        // +0x34 (Controller +0xF90)
    bool8_t      m_isValid;         // +0x38 (Controller +0xF94)
    uint8_t      m_pad_39[3];

    __declspec(noinline) void Reset();
    void SetLateralOffsetAndReset(float offset) {
        m_lateralOffset = offset;
        m_field_28 = 0.0f;
        Reset();
    }
};
DSF_AI_STATIC_ASSERT(offsetof(AILowLodDriveState, m_isValid) == 0x38, lowlod_valid);
DSF_AI_STATIC_ASSERT(sizeof(AILowLodDriveState) == 0x3C, lowlod_size);

// ---------------------------------------------------------------------------
// VehicleTrajectoryBuffer
// ---------------------------------------------------------------------------
struct VehicleTrajectoryBuffer {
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

// ---------------------------------------------------------------------------
// ActiveLifeBehaviour base & subcontroller
// ---------------------------------------------------------------------------
class IActiveLifeBehaviour {
public:
    virtual ~IActiveLifeBehaviour() {}
};

class ActiveLifeBehaviourSub {
public:
    uint8_t m_data[0x1C];
    ~ActiveLifeBehaviourSub();
};
DSF_AI_STATIC_ASSERT(sizeof(ActiveLifeBehaviourSub) == 0x1C, alb_sub_size);

// ---------------------------------------------------------------------------
// AIVehicleController
// ---------------------------------------------------------------------------
class AIVehicleController : public IActiveLifeBehaviour {
public:
    AIVehicleAgent          m_agent;                   // +0x0004..+0x0BBF
    AITrackedTargetArray    m_trackedTargets;          // +0x0BC0..+0x0C8B
    ActiveLifeBehaviourSub  m_behaviourSubcontroller;  // +0x0C8C..+0x0CA7
    AIDrivingParams         m_drivingParams;           // +0x0CA8..+0x0D7B
    AIVehicleNavState       m_navState;                // +0x0D7C..+0x0F5B
    AILowLodDriveState      m_lowLodDriveState;        // +0x0F5C..+0x0F97
    GameVehicle            *m_gameVehicle;             // +0x0F98
    uint8_t                 m_pad_F9C[0x148];          // +0x0F9C..+0x10E3
    int32_t                 m_aiLodLevel;              // +0x10E4

    virtual ~AIVehicleController();
    AIVehicleController *ScalarDeletingDtor(uint8_t flags);

    void    Shutdown(bool8_t arg);
    void    ApplyDrivingParams(const AIDrivingParams *params);
    void    ApplyDrivingParamsThunk(int32_t presetIdx);
    void    SetIndicators(uint32_t a, uint32_t b);

    void    CollectTrackedTargetRoads(TrackedRoadIdArray *outRoads);
    void    SetLodLevel(int32_t lodLevel);
    bool    DetachTrailerIfRoadLocked();
    bool    HasTrackedTarget(const GameVehicle *target) const;
    bool    PollTrackedTargetRoadChanged();
    int32_t FindPredefinedRouteJoinNode(const AIRoute *route) const;

    GameVehicle *ReadGameVehicle() const {
        return *const_cast<GameVehicle * const volatile *>(&m_gameVehicle);
    }
};
DSF_AI_STATIC_ASSERT(offsetof(AIVehicleController, m_agent) == 0x004, ctrl_agent);
DSF_AI_STATIC_ASSERT(offsetof(AIVehicleController, m_trackedTargets) == 0xBC0, ctrl_targets);
DSF_AI_STATIC_ASSERT(offsetof(AIVehicleController, m_behaviourSubcontroller) == 0xC8C, ctrl_behav);
DSF_AI_STATIC_ASSERT(offsetof(AIVehicleController, m_drivingParams) == 0xCA8, ctrl_params);
DSF_AI_STATIC_ASSERT(offsetof(AIVehicleController, m_navState) == 0xD7C, ctrl_nav);
DSF_AI_STATIC_ASSERT(offsetof(AIVehicleController, m_lowLodDriveState) == 0xF5C, ctrl_lowlod);
DSF_AI_STATIC_ASSERT(offsetof(AIVehicleController, m_gameVehicle) == 0xF98, ctrl_veh);
DSF_AI_STATIC_ASSERT(offsetof(AIVehicleController, m_aiLodLevel) == 0x10E4, ctrl_lod);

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
    AIRoadHandle GetVehicleRoadHandle(GameVehicle *veh) const;
    AIRoadHandle GetVehicleRoadLocationSimple(GameVehicleHandle veh, float *outDist, float *outLat) const;
};

class CityLockManager {
public:
    bool IsRoadAllowed(uint32_t roadIndex);
};

class VehicleTrajectoryPoolMgr {
public:
    void FreeBuffer(VehicleTrajectoryBuffer **buf);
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
extern int32_t  __cdecl ClassFactory_ClassOf(void *ptr);
extern void     __cdecl ClassFactory_FreeObject(int32_t classId, void *ptr);
extern void     __cdecl ClassFactory_DestroyAIRoutePtr_Impl(AIRoute **routePtr);

#endif // DSF_DECOMP_AI_VEHICLE_PATHFINDER_H
