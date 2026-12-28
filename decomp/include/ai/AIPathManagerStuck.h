#ifndef DSF_DECOMP_AI_PATH_MANAGER_STUCK_H
#define DSF_DECOMP_AI_PATH_MANAGER_STUCK_H

#include "dsf_decomp.h"
#include "ai/AIVec4.h"
#include "ai/AIMat44.h"
#include "vehicle/TrajectoryHandles.h"
#define _HAS_EXCEPTIONS 0
#include <algorithm>
#include <functional>
#include <intrin.h>
#include <math.h>
#include <stddef.h>

// Forward declarations
class GameVehicle;
class AIVehicleController;
class AIVehicleAgent;
class AIRoute;
class HighLevelAIRoute;
class LowLevelAIDynamic;
class LowLevelAIPathRequest;
class LowLevelAIPathManager;
class HighLevelAIRouteManager;
class LowLevelAIDynamicManager;
class AIManager;
class PropSystem;
class PropFragmentManager;
class GameVehicleManager;
class VehicleTrajectoryPoolMgr;

// External C helpers
extern void    __cdecl GameAllocator_Free(void *ptr);
extern int32_t __cdecl ClassFactory_ClassOf(void *ptr);
extern void    __cdecl ClassFactory_FreeObject(int32_t classId, void *ptr);
extern void    __cdecl ClassFactory_DestroyObjectPtr(LowLevelAIPathRequest **ptr);
extern float   __cdecl Math_FastSin(float angle);

// ---------------------------------------------------------------------------
// ServiceSlotRef & PtrHandleArg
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
    operator T *() const { return ptr; }
};

// ---------------------------------------------------------------------------
// Trajectory samples and matrix helpers
// ---------------------------------------------------------------------------
extern AIVec4 __cdecl Vec4_Select(const AIVec4 &mask, const AIVec4 &a, const AIVec4 &b);

AIVec4 __cdecl Vec4_Abs_Impl(const AIVec4 &v);
AIVec4 __cdecl Vec4_CmpNeqMask_Impl(const AIVec4 &a, const AIVec4 &b);
AIVec4 __cdecl Vec4_CmpLeMask_Impl(const AIVec4 &a, const AIVec4 &b);
bool   __cdecl Vec4_AllLe_Impl(const AIVec4 &a, const AIVec4 &b);
AIVec4 __cdecl Vec4_Permute2_Impl(const AIVec4 &a, const AIVec4 &b, const AIVec4 &ctrl);
AIVec4 __cdecl Vec4_Square_Impl(const AIVec4 &v);

// ---------------------------------------------------------------------------
// VehicleSpec
// ---------------------------------------------------------------------------
struct VehicleSpecConfig;
extern float __cdecl VehicleSpec_GetConfigParam_29C4(uint32_t wheelIdx, uint32_t param48A8, const VehicleSpecConfig *cfg);

class VehicleSpec {
public:
    uint8_t  m_pad_0000[0x3800];
    AIVec4   m_wheelRestPositions[8];  // +0x3800..+0x387F
    AIVec4   m_wheelSuspensionDrops[8]; // +0x3880..+0x38FF, set by 0x0088F630
    uint8_t  m_pad_3900[0xFA8];
    uint32_t m_field_48A8;             // +0x48A8

    AIVec4 ComputeCollisionBoxHalfExtents(int32_t idx, const VehicleSpecConfig *cfg) const;
};
DSF_AI2_STATIC_ASSERT(offsetof(VehicleSpec, m_wheelRestPositions) == 0x3800, vspec_wheel_pos);
DSF_AI2_STATIC_ASSERT(offsetof(VehicleSpec, m_wheelSuspensionDrops) == 0x3880, vspec_wheel_drop);
DSF_AI2_STATIC_ASSERT(offsetof(VehicleSpec, m_pad_3900) == 0x3900, vspec_wheel_end);
DSF_AI2_STATIC_ASSERT(offsetof(VehicleSpec, m_field_48A8) == 0x48A8, vspec_48a8);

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

    void FindSampleAtTime(float time, uint32_t *outIdx, float *outFrac) const;
};
DSF_AI2_STATIC_ASSERT(offsetof(VehicleTrajectoryBuffer, m_invSampleDt) == 0x1C, traj_invdt);

// ---------------------------------------------------------------------------
// AIVehicleSimState & AITrajectoryHistory
// ---------------------------------------------------------------------------
#include "ai/AIVehicleAgentState.h"

// ---------------------------------------------------------------------------
// Fixed pointer arrays
// ---------------------------------------------------------------------------
struct RequestPtrArray24 {
    void    *m_items[24]; // +0x00..+0x5F
    uint32_t m_count;     // +0x60

    struct Iter {
        typedef std::bidirectional_iterator_tag iterator_category;
        typedef void *value_type;
        typedef ptrdiff_t difference_type;
        typedef void **pointer;
        typedef void *&reference;

        void **ptr;

        void *&operator*() const { return *ptr; }
        Iter &operator++() { ++ptr; return *this; }
        Iter operator+(ptrdiff_t n) const { Iter r = { ptr + n }; return r; }
        bool operator!=(const Iter &o) const { return ptr != o.ptr; }
        bool operator==(const Iter &o) const { return ptr == o.ptr; }
    };

    Iter Begin() { Iter r = { m_items }; return r; }
    Iter End() { Iter r = { m_items + m_count }; return r; }

    __declspec(noinline) Iter Erase(Iter it);
};
DSF_AI2_STATIC_ASSERT(offsetof(RequestPtrArray24, m_count) == 0x60, arr24_count);

struct RequestPtrArray25 {
    HighLevelAIRoute *m_items[25]; // +0x00..+0x63
    uint32_t          m_count;     // +0x64

    struct Iter {
        typedef std::bidirectional_iterator_tag iterator_category;
        typedef HighLevelAIRoute *value_type;
        typedef ptrdiff_t difference_type;
        typedef HighLevelAIRoute **pointer;
        typedef HighLevelAIRoute *&reference;

        HighLevelAIRoute **ptr;

        HighLevelAIRoute *&operator*() const { return *ptr; }
        Iter &operator++() { ++ptr; return *this; }
        Iter operator+(ptrdiff_t n) const { Iter r = { ptr + n }; return r; }
        bool operator!=(const Iter &o) const { return ptr != o.ptr; }
        bool operator==(const Iter &o) const { return ptr == o.ptr; }
    };

    Iter Begin() { Iter r = { m_items }; return r; }
    Iter End() { Iter r = { m_items + m_count }; return r; }

    Iter Erase(Iter it); // extern 0x008F8CB0
};
DSF_AI2_STATIC_ASSERT(offsetof(RequestPtrArray25, m_count) == 0x64, arr25_count);

// ---------------------------------------------------------------------------
// Route & Request classes
// ---------------------------------------------------------------------------
class AIRoute {
public:
    void Clear();
    ~AIRoute() { Clear(); }
    static void operator delete(void *p) { GameAllocator_Free(p); }
};

class HighLevelAIRoute {
public:
    uint8_t  m_pad_000[0x240];
    bool8_t  m_isActive;            // +0x240
    bool8_t  m_field_241;           // +0x241
    uint8_t  m_pad_242[0xE];        // +0x242..+0x24F
    int32_t  m_requestId;           // +0x250
    uint32_t m_field_254;           // +0x254
    void    *m_completionCallback;  // +0x258
    AIRoute *m_resultRoute;         // +0x25C
    void    *m_workspace;           // +0x260

    ~HighLevelAIRoute();
    void Deactivate();
    static void operator delete(void *p) { GameAllocator_Free(p); }
};
DSF_AI2_STATIC_ASSERT(offsetof(HighLevelAIRoute, m_field_241) == 0x241, hlr_241);
DSF_AI2_STATIC_ASSERT(offsetof(HighLevelAIRoute, m_requestId) == 0x250, hlr_reqid);
DSF_AI2_STATIC_ASSERT(offsetof(HighLevelAIRoute, m_completionCallback) == 0x258, hlr_cb);

class LowLevelAIDynamic {
public:
    void                *m_groundProbeHandle;  // +0x0000
    uint8_t              m_pad_0004[0x153C];
    AIVehicleController *m_ownerController;    // +0x1540
    void                *m_completionCallback; // +0x1544
    int32_t              m_requestId;          // +0x1548
    int32_t              m_state;              // +0x154C
    bool8_t              m_enableGroundProbes; // +0x1550
    bool8_t              m_isActive;           // +0x1551
    uint8_t              m_pad_1552[2];

    ~LowLevelAIDynamic();
    void Deactivate();
    static void operator delete(void *p) { GameAllocator_Free(p); }
};
DSF_AI2_STATIC_ASSERT(offsetof(LowLevelAIDynamic, m_completionCallback) == 0x1544, lld_cb);
DSF_AI2_STATIC_ASSERT(offsetof(LowLevelAIDynamic, m_requestId) == 0x1548, lld_reqid);
DSF_AI2_STATIC_ASSERT(offsetof(LowLevelAIDynamic, m_enableGroundProbes) == 0x1550, lld_probe);

class IPathRequestBase {
public:
    virtual ~IPathRequestBase() {}
};

class LowLevelAIPathRequest : public IPathRequestBase {
public:
    int32_t                  m_state;               // +0x04
    bool8_t                  m_isNotCancelled;      // +0x08
    bool8_t                  m_isActive;            // +0x09
    bool                     m_isReverseRecovery;   // +0x0A
    uint8_t                  m_field_0B;            // +0x0B
    AIVehicleController     *m_ownerController;     // +0x0C
    void                    *m_completionCallback;  // +0x10
    VehicleTrajectoryBuffer *m_outputTrajectory;    // +0x14
    float                    m_spliceStartTime;     // +0x18
    float                    m_phaseElapsedSec;     // +0x1C
    float                    m_buildStartTime;      // +0x20
    float                    m_planStartTime;       // +0x24
    float                    m_sampleDt;            // +0x28
    uint32_t                 m_waitForRouteRetries; // +0x2C
    int32_t                  m_requestId;           // +0x30

    LowLevelAIPathRequest();
    virtual ~LowLevelAIPathRequest();
    virtual void Deactivate();
    virtual void VFunc08() {}
    virtual void VFunc0C() {}
    virtual void VFunc10() {}
    virtual void VFunc14() {}
    virtual void SetRequestId(const int32_t &id) { m_requestId = id; }

    LowLevelAIPathRequest *ScalarDeletingDtor(uint8_t flags);
    void Init(AIVehicleController *ctrl, void *cb, float spliceStart, float planStart, float sampleDt, bool isReverseRecovery);
    const char *GetStateName() const;
};
DSF_AI2_STATIC_ASSERT(offsetof(LowLevelAIPathRequest, m_state) == 0x04, req_state);
DSF_AI2_STATIC_ASSERT(offsetof(LowLevelAIPathRequest, m_isNotCancelled) == 0x08, req_notcanc);
DSF_AI2_STATIC_ASSERT(offsetof(LowLevelAIPathRequest, m_ownerController) == 0x0C, req_ctrl);
DSF_AI2_STATIC_ASSERT(offsetof(LowLevelAIPathRequest, m_outputTrajectory) == 0x14, req_traj);
DSF_AI2_STATIC_ASSERT(offsetof(LowLevelAIPathRequest, m_requestId) == 0x30, req_id);

__declspec(noinline) void __cdecl ClassFactory_DestroyAIRoutePtr_Impl(AIRoute **ptr);
__declspec(noinline) void __cdecl ClassFactory_DestroyHighLevelAIRoutePtr_Impl(HighLevelAIRoute **ptr);
__declspec(noinline) void __cdecl ClassFactory_DestroyLowLevelAIDynamicPtr_Impl(LowLevelAIDynamic **ptr);

// ---------------------------------------------------------------------------
// Path/Route/Dynamic Managers
// ---------------------------------------------------------------------------
class HighLevelAIRouteManager {
public:
    void             **m_vftable;       // +0x00
    RequestPtrArray25  m_activeRequests;// +0x04..+0x6B (m_count at +0x68)
    uint32_t           m_field_6C;      // +0x6C
    HighLevelAIRoute  *m_asyncTasks[1]; // +0x70
    uint8_t            m_pad_74[0x1018C];

    bool8_t CancelRequest(const int32_t &requestId);
};
DSF_AI2_STATIC_ASSERT(offsetof(HighLevelAIRouteManager, m_activeRequests) == 0x04, hlrm_arr);
DSF_AI2_STATIC_ASSERT(offsetof(HighLevelAIRouteManager, m_asyncTasks) == 0x70, hlrm_async);
DSF_AI2_STATIC_ASSERT(sizeof(HighLevelAIRouteManager) == 0x10200, hlrm_size);

class LowLevelAIPathManager {
public:
    void                  **m_vftable;       // +0x00
    RequestPtrArray24       m_pendingTasks;  // +0x04..+0x67 (m_count at +0x64)
    uint32_t                m_nextRequestId; // +0x68
    LowLevelAIPathRequest  *m_activeTasks[1];// +0x6C
    uint8_t                 m_pad_70[0x61870];

    __declspec(noinline) bool8_t IsCurrentRequest(PtrHandleArg<LowLevelAIPathRequest> req) const;
    __declspec(noinline) PtrHandleArg<LowLevelAIPathRequest> FindRequestById(const int32_t &requestId);
    __declspec(noinline) bool8_t CancelRequest(const int32_t &requestId);
    int32_t SubmitRequest(AIVehicleController *ctrl, void *cb, float spliceStart, float planStart, float sampleDt, bool isReverseRecovery);
};
DSF_AI2_STATIC_ASSERT(offsetof(LowLevelAIPathManager, m_pendingTasks) == 0x04, llpm_arr);
DSF_AI2_STATIC_ASSERT(offsetof(LowLevelAIPathManager, m_activeTasks) == 0x6C, llpm_active);
DSF_AI2_STATIC_ASSERT(sizeof(LowLevelAIPathManager) == 0x618E0, llpm_size);

class LowLevelAIDynamicManager {
public:
    void              **m_vftable;       // +0x00
    RequestPtrArray24   m_activeRequests;// +0x04..+0x67 (m_count at +0x64)
    LowLevelAIDynamic  *m_lastUpdated;   // +0x68
    LowLevelAIDynamic  *m_activeTasks[1];// +0x6C
    void               *m_asyncHandle;   // +0x70

    __declspec(noinline) bool8_t CancelRequest(const int32_t &requestId);
};
DSF_AI2_STATIC_ASSERT(offsetof(LowLevelAIDynamicManager, m_activeRequests) == 0x04, lldm_arr);
DSF_AI2_STATIC_ASSERT(offsetof(LowLevelAIDynamicManager, m_activeTasks) == 0x6C, lldm_active);
DSF_AI2_STATIC_ASSERT(sizeof(LowLevelAIDynamicManager) == 0x74, lldm_size);

class AIManager {
public:
    uint8_t                  m_pad_000[0x550];
    HighLevelAIRouteManager  m_highLevelRouteManager;  // +0x550
    LowLevelAIPathManager    m_lowLevelPathManager;    // +0x10750
    LowLevelAIDynamicManager m_lowLevelDynamicManager; // +0x72030
};
DSF_AI2_STATIC_ASSERT(offsetof(AIManager, m_highLevelRouteManager) == 0x550, aimgr_hl);
DSF_AI2_STATIC_ASSERT(offsetof(AIManager, m_lowLevelPathManager) == 0x10750, aimgr_llp);
DSF_AI2_STATIC_ASSERT(offsetof(AIManager, m_lowLevelDynamicManager) == 0x72030, aimgr_lld);

// ---------------------------------------------------------------------------
// AIVehicleAgent, AIVehicleNavState, AIVehicleController
// ---------------------------------------------------------------------------
struct AIVehicleNavState {
    uint8_t m_pad_000[0x98];
    AIVec4  m_orientationA; // +0x98
    uint8_t m_pad_0A8[0x138];

    void SetStuckPosition(const AIVec4 &pos);
};
DSF_AI2_STATIC_ASSERT(offsetof(AIVehicleNavState, m_orientationA) == 0x98, nav_orienta);
DSF_AI2_STATIC_ASSERT(sizeof(AIVehicleNavState) == 0x1E0, nav_size);

class AIVehicleAgent {
public:
    uint8_t                  m_pad_000[0xB74];
    VehicleTrajectoryBuffer *m_trajectoryBuffer;           // +0xB74
    AIVehicleController     *m_controller;                 // +0xB78
    AIRoute                 *m_activeBehaviour;            // +0xB7C
    float                    m_pathAgeSec;                 // +0xB80
    float                    m_field_B84;                  // +0xB84
    bool8_t                  m_hasValidPath;               // +0xB88
    bool8_t                  m_field_B89;                  // +0xB89
    bool8_t                  m_isInitialised;              // +0xB8A
    bool8_t                  m_field_B8B;                  // +0xB8B
    bool8_t                  m_field_B8C;                  // +0xB8C
    uint8_t                  m_pad_B8D[3];                 // +0xB8D..+0xB8F
    int32_t                  m_pendingPathRequestId;       // +0xB90
    int32_t                  m_pendingRouteRequestId;      // +0xB94
    int32_t                  m_pendingDynamicRequestCount; // +0xB98
    uint8_t                  m_pad_B9C[0x20];              // +0xB9C..+0xBBB

    ~AIVehicleAgent();
    void Shutdown(bool8_t resetPendingHandles);
    void ApplyPlannedTrajectory(VehicleTrajectoryBuffer *traj);
    void CancelDynamicRequest(const int32_t &requestId);
    void RequeuePendingPathOnLodChange();
    void OnPathCompleted(VehicleTrajectoryBuffer *traj, uint32_t unusedFlag);
    void OnDynamicPathCompleted(VehicleTrajectoryBuffer *traj);
};
DSF_AI2_STATIC_ASSERT(offsetof(AIVehicleAgent, m_trajectoryBuffer) == 0xB74, agent_traj);
DSF_AI2_STATIC_ASSERT(offsetof(AIVehicleAgent, m_pendingPathRequestId) == 0xB90, agent_pathid);
DSF_AI2_STATIC_ASSERT(offsetof(AIVehicleAgent, m_pendingDynamicRequestCount) == 0xB98, agent_dyn);
DSF_AI2_STATIC_ASSERT(sizeof(AIVehicleAgent) == 0xBBC, agent_size);

class AIVehicleController {
public:
    uint8_t      m_pad_000[0xF98];
    GameVehicle *m_gameVehicle; // +0xF98

    void SetIndicators(uint32_t a, uint32_t b);
    GameVehicle *ReadGameVehicle() const {
        return *const_cast<GameVehicle * const volatile *>(&m_gameVehicle);
    }
};
DSF_AI2_STATIC_ASSERT(offsetof(AIVehicleController, m_gameVehicle) == 0xF98, ctrl_veh);

// ---------------------------------------------------------------------------
// PropEntity, PropSystem, PropFragmentManager, GameVehicleManager, StuckDetector
// ---------------------------------------------------------------------------
struct PropTypeProxy {
    uint32_t m_words[28]; // 0x70 bytes
};
DSF_AI2_STATIC_ASSERT(sizeof(PropTypeProxy) == 0x70, prop_proxy_size);

struct PropEntity {
    uint8_t       m_pad_00[0xC8];
    PropTypeProxy m_typeProxy; // +0xC8..+0x137
};
DSF_AI2_STATIC_ASSERT(offsetof(PropEntity, m_typeProxy) == 0xC8, prop_entity_proxy);

bool __cdecl Pointer_IsNull_Impl(void * const *ptr);

// The stack visitors install their own vtables at +0x00 before enumeration.
class IPropVisitor {
public:
    void **m_vftable; // +0x00
};

struct AIStuckRuntimePropVisitor : public IPropVisitor {
    AIVec4   m_pos;     // +0x04
    float    m_radius;  // +0x14
    bool8_t  m_hit;     // +0x18
    uint8_t  m_pad_19[3];
};
DSF_AI2_STATIC_ASSERT(sizeof(AIStuckRuntimePropVisitor) == 0x1C, stuck_prop_vis_size);

class IPhysicsFragmentVisitor {
public:
    void **m_vftable; // +0x00
};

struct AIStuckPropFragmentVisitor : public IPhysicsFragmentVisitor {
    AIVec4   m_pos;     // +0x04
    float    m_radius;  // +0x14
    bool8_t  m_hit;     // +0x18
    uint8_t  m_pad_19[3];
};
DSF_AI2_STATIC_ASSERT(sizeof(AIStuckPropFragmentVisitor) == 0x1C, stuck_frag_vis_size);

extern void *g_vftable_AIStuckRuntimePropVisitor[];
extern void *g_vftable_AIStuckPropFragmentVisitor[];

class PropSystem {
public:
    PropTypeProxy CopyPropTypeProxy(const PropEntity *entity, uint32_t handleTag) const;
    bool8_t EnumerateActiveRuntimeProps(IPropVisitor *visitor);
};

class PropFragmentManager {
public:
    bool ForEachPhysicsFragment(IPhysicsFragmentVisitor *visitor);
};

struct VehicleQueryList700 {
    void    *m_freeHead;
    uint32_t m_freeCount;
    uint32_t m_activeCount;

    // Both targets store the same links. Keeping the data in each concrete
    // type preserves standard layout for the offset checks below.
    struct LinkTarget {
        struct Links {
            LinkTarget *prev;
            LinkTarget *next;
        };
    };
    struct Sentinel : LinkTarget {
        Links links;
    };
    struct Node : LinkTarget {
        Links        links;
        GameVehicle *value;
    };
    Node     m_nodes[700];
    Sentinel m_sentinel;

    VehicleQueryList700() {
        m_freeHead = m_nodes;
        m_freeCount = 0;
        m_activeCount = 0;
        m_sentinel.links.next = &m_sentinel;
        m_sentinel.links.prev = &m_sentinel;
    }
};
DSF_AI2_STATIC_ASSERT(sizeof(VehicleQueryList700::Sentinel) == 0x08, vql_sentinel_size);
DSF_AI2_STATIC_ASSERT(offsetof(VehicleQueryList700::Sentinel, links.prev) == 0, vql_sent_prev);
DSF_AI2_STATIC_ASSERT(offsetof(VehicleQueryList700::Sentinel, links.next) == 4, vql_sent_next);
DSF_AI2_STATIC_ASSERT(offsetof(VehicleQueryList700::Node, value) == 0x08, vql_value);
DSF_AI2_STATIC_ASSERT(sizeof(VehicleQueryList700::Node) == 0x0C, vql_node);
DSF_AI2_STATIC_ASSERT(offsetof(VehicleQueryList700, m_nodes) == 0x0C, vql_nodes);
DSF_AI2_STATIC_ASSERT(offsetof(VehicleQueryList700, m_sentinel) == 0x20DC, vql_sent);
DSF_AI2_STATIC_ASSERT(sizeof(VehicleQueryList700) == 0x20E4, vql_size);

class GameVehicleManager {
public:
    void QueryVehiclesInRadius(const AIVec4 *pos, float radius, VehicleQueryList700 *outList, void *filter, bool8_t includeCoupled, bool8_t includeUncoupled, bool8_t useObb);
};

class VehicleTrajectoryPoolMgr {
public:
    void FreeBuffer(VehicleTrajectoryBuffer **buf);
    VehicleTrajectoryBufferHandle AllocFullBuffer();
};

// ---------------------------------------------------------------------------
// Engine directory
// ---------------------------------------------------------------------------
struct AIEngineDirectory {
    uint8_t                             m_pad_000[0x138];
    AIManager                          *m_aiManager;               // +0x138
    uint8_t                             m_pad_13C[0x108];
    PropSystem                         *m_propSystem;              // +0x244
    PropFragmentManager                *m_propFragmentManager;     // +0x248
    uint8_t                             m_pad_24C[0x548];
    GameVehicleManager                 *m_gameVehicleManager;      // +0x794
    uint8_t                             m_pad_798[0x8];
    VehicleTrajectoryPoolMgr * volatile m_vehicleTrajectoryPoolMgr;// +0x7A0

    static AIEngineDirectory *Get();

    static inline ServiceSlotRef<AIManager> GetAIManager() {
        ServiceSlotRef<AIManager> ref;
        ref.ptr = Get()->m_aiManager;
        return ref;
    }

    static inline ServiceSlotRef<PropSystem> GetPropSystem() {
        ServiceSlotRef<PropSystem> ref;
        ref.ptr = Get()->m_propSystem;
        return ref;
    }

    static inline ServiceSlotRef<PropFragmentManager> GetPropFragmentManager() {
        ServiceSlotRef<PropFragmentManager> ref;
        ref.ptr = Get()->m_propFragmentManager;
        return ref;
    }

    static inline ServiceSlotRef<GameVehicleManager> GetGameVehicleManager() {
        ServiceSlotRef<GameVehicleManager> ref;
        ref.ptr = Get()->m_gameVehicleManager;
        return ref;
    }

    static inline ServiceSlotRef<VehicleTrajectoryPoolMgr> GetTrajectoryPoolMgr() {
        ServiceSlotRef<VehicleTrajectoryPoolMgr> ref;
        ref.ptr = Get()->m_vehicleTrajectoryPoolMgr;
        return ref;
    }
};
DSF_AI2_STATIC_ASSERT(offsetof(AIEngineDirectory, m_aiManager) == 0x138, eng_ai);
DSF_AI2_STATIC_ASSERT(offsetof(AIEngineDirectory, m_propSystem) == 0x244, eng_prop);
DSF_AI2_STATIC_ASSERT(offsetof(AIEngineDirectory, m_propFragmentManager) == 0x248, eng_frag);
DSF_AI2_STATIC_ASSERT(offsetof(AIEngineDirectory, m_gameVehicleManager) == 0x794, eng_gvm);
DSF_AI2_STATIC_ASSERT(offsetof(AIEngineDirectory, m_vehicleTrajectoryPoolMgr) == 0x7A0, eng_trajpool);

extern AIEngineDirectory *g_EngineSingleton;
extern AIEngineDirectory * __cdecl Engine_GetSingleton();

inline AIEngineDirectory *AIEngineDirectory::Get() {
    if (g_EngineSingleton == 0) {
        g_EngineSingleton = Engine_GetSingleton();
    }
    return g_EngineSingleton;
}

extern bool8_t __cdecl AIStuckDetector_TestStaticBarrierObstacle(const AIVehicleController *ctrl, const AIVec4 *pos, const AIVec4 *pos2, const float *radiusSq);
__declspec(noinline) bool8_t __cdecl AIStuckDetector_TestPropObstacle_Impl(const AIVec4 *pos, float radius);
__declspec(noinline) bool8_t __cdecl AIStuckDetector_TestPropFragmentObstacle_Impl(const AIVec4 *pos, float radius);
__declspec(noinline) bool __cdecl AIStuckDetector_TestVehicleObstacle_Impl(const AIVehicleController *ctrl, const AIVec4 *pos, const float *radiusSq);
int32_t __cdecl AIStuckDetector_HasAnyObstacleInFront_Impl(const AIVehicleController * volatile ctrl, const AIVec4 *pos, const AIVec4 *pos2, float radius, const float *radiusSq);

#endif // DSF_DECOMP_AI_PATH_MANAGER_STUCK_H
