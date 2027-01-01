#ifndef DSF_DECOMP_ORPHANAGE_ASSIST_H
#define DSF_DECOMP_ORPHANAGE_ASSIST_H

#define _HAS_EXCEPTIONS 0
#include "dsf_decomp.h"
#include "common/OBB.h"
#include "ai/AIDrivingParams.h"
#include "common/PoolListLink.h"
#include "network/SNVMgrCalls.h"
#include "vehicle/DynamicVehicleActor.h"
#include "vehicle/VehicleSpecVsct.h"
#include <stddef.h>
#include <string.h>
#include <new>
#include <algorithm>
#include <iterator>

#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

// Forward declarations
class GameVehicle;
class VehicleDynamics;
class SNV;
class CivilianTrafficManager;
class AIManager;
class AIVehicleController;
class GameVehicleManager;
class PlayerVehicleMgr;
class PlayerZapController;
class AssistManager;
class Orphanage;
class OnlineOrphanage;
class IVehicleDeletionListener;
class IOrphanage;
struct CameraFrustum;
struct AIRouteGoal;

extern void * __cdecl GameAllocator_Allocate(uint32_t size);
extern void __cdecl GameAllocator_Free(void *ptr);

// ============================================================================
// FixedPoolList
// ============================================================================
template <typename T, int Capacity>
struct FixedNodePool {
    IntrusiveNode<T> *m_freeHead;
    uint32_t          m_freeCount;
    uint32_t          m_activeCount;
    IntrusiveNode<T>  m_nodes[Capacity];

    FixedNodePool()
        : m_freeHead(&m_nodes[0]), m_freeCount(0), m_activeCount(0) {}
};

template <typename T>
struct IntrusiveListHead {
    IntrusiveNode<T> *m_prev;
    IntrusiveNode<T> *m_next;

    IntrusiveNode<T> *End() {
        return reinterpret_cast<IntrusiveNode<T> *>(this);
    }

    const IntrusiveNode<T> *End() const {
        return reinterpret_cast<const IntrusiveNode<T> *>(this);
    }

    IntrusiveListHead() {}

    IntrusiveListHead(const IntrusiveListHead &other)
        : m_prev(other.m_prev), m_next(other.m_next) {}
};

template <typename T, int Capacity>
struct PoolList {
    IntrusiveNode<T>         *m_freeHead;
    uint32_t                  m_freeCount;
    uint32_t                  m_activeCount;
    IntrusiveNode<T>          m_nodes[Capacity];
    IntrusiveListSentinel<T>  m_sentinel;

    PoolList() {
        Clear();
    }

    IntrusiveNode<T> *End() {
        return reinterpret_cast<IntrusiveNode<T> *>(&m_sentinel);
    }

    const IntrusiveNode<T> *End() const {
        return reinterpret_cast<const IntrusiveNode<T> *>(&m_sentinel);
    }

    bool IsFull() const {
        return m_freeHead == End();
    }

    void Clear() {
        m_freeHead = &m_nodes[0];
        m_freeCount = 0;
        m_activeCount = 0;
        IntrusiveNode<T> *end = End();
        m_sentinel.next = end;
        m_sentinel.prev = end;
    }

    IntrusiveNode<T> *AllocNode(const T &val) {
        IntrusiveNode<T> *node = m_freeHead;
        if (m_freeCount != 0) {
            IntrusiveNode<T> *nextFree = node->prev;
            new (&node->value) T(val);
            --m_freeCount;
            m_freeHead = nextFree;
        } else {
            new (&node->value) T(val);
            ++m_freeHead;
        }
        ++m_activeCount;
        return node;
    }

    void UnlinkAndFree(IntrusiveNode<T> *node) {
        IntrusiveNode<T> *prev = node->prev;
        IntrusiveNode<T> *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->prev = m_freeHead;
        ++m_freeCount;
        --m_activeCount;
        m_freeHead = node;
    }

    void PushFront(const T &val);
    void PushBack(const T &val);
};

// ============================================================================
// Value-Handle Wrappers
// ============================================================================
#include "common/ServiceHandle.h"

struct VehicleHandle {
    GameVehicle *ptr;
    VehicleHandle() : ptr(0) {}
    VehicleHandle(GameVehicle *p) : ptr(p) {}
    VehicleHandle(const VehicleHandle &o) : ptr(o.ptr) {}
    GameVehicle *operator->() const { return ptr; }
    bool operator==(const VehicleHandle &o) const { return ptr == o.ptr; }
    bool operator!=(const VehicleHandle &o) const { return ptr != o.ptr; }
};

struct DeletionListenerHandle {
    IVehicleDeletionListener *ptr;
    DeletionListenerHandle() : ptr(0) {}
    DeletionListenerHandle(IVehicleDeletionListener *p) : ptr(p) {}
    template <typename U>
    DeletionListenerHandle(U *p) : ptr(p) {}
    DeletionListenerHandle(const DeletionListenerHandle &o) : ptr(o.ptr) {}
};

struct IOrphanageHandle {
    IOrphanage *ptr;
    IOrphanageHandle() : ptr(0) {}
    IOrphanageHandle(IOrphanage *p) : ptr(p) {}
};

#include "vehicle/VehicleDynamicsHandle.h"

struct AIVehicleControllerHandle {
    AIVehicleController *ptr;
    AIVehicleControllerHandle() : ptr(0) {}
    AIVehicleControllerHandle(AIVehicleController *p) : ptr(p) {}
};

#include "common/Vec4fInit.h"

// ============================================================================
// Shared Vehicle / Engine / Service declarations
// ============================================================================
#include "vehicle/VehicleDynamicsLeaves.h"
// Unified VehicleDynamics definition in vehicle/VehicleDynamicsLeaves.h
// (preserves bool8_t m_flag1344 at +0x1344 and exact line numbers below)


DSF_STATIC_ASSERT(offsetof(VehicleDynamics, m_flag1344) == 0x1344, vd_flag1344);

class GameVehicle {
public:
    uint8_t              m_pad_000[0x53C];
    DynamicVehicleActor *m_dynamicActor;  // +0x53C
    uint8_t              m_pad_540[0x14];
    uint32_t             m_controlMode;   // +0x554
    uint8_t              m_pad_558[0x54];
    uint32_t             m_modelId;       // +0x5AC
    uint8_t              m_pad_5B0[0x04];
    CVehicleSpecification *m_vehicleSpec; // +0x5B4

    void SetLights(int32_t targetScope, uint32_t mask, bool enable);
    void SetRoleOverride(uint32_t role);
    void SetControlMode(uint32_t mode);
    void SetVehicleRole(uint32_t role);
    bool EnsureSpatialProxy();
    void UnregisterTrafficAvoidance();
    bool ReleaseRoadTracker();
    VehicleHandle GetChildVehicle() const;
    uint32_t GetWheelsInContactCount() const;
    VehicleDynamicsHandle GetVehicleDynamicsConst() const;
};
DSF_STATIC_ASSERT(offsetof(GameVehicle, m_dynamicActor) == 0x53C, gv_dyn);
DSF_STATIC_ASSERT(offsetof(GameVehicle, m_controlMode) == 0x554, gv_ctrl);
DSF_STATIC_ASSERT(offsetof(GameVehicle, m_modelId) == 0x5AC, gv_model);
DSF_STATIC_ASSERT(offsetof(GameVehicle, m_vehicleSpec) == 0x5B4, gv_spec);

#include "network/TrafficVehicleId.h"
class SNV {
public:
    uint8_t  m_pad_00[0x04];
    bool8_t  m_isLocal;       // +0x04
    uint8_t  m_pad_05[0x07];
    int32_t  m_migrationType; // +0x0C
    uint32_t m_snvId;         // +0x10
    uint8_t m_pad_14[0xA8];
    TrafficVehicleId m_trafficIds;
};
DSF_STATIC_ASSERT(offsetof(SNV, m_isLocal) == 0x04, snv_local);
DSF_STATIC_ASSERT(offsetof(SNV, m_migrationType) == 0x0C, snv_mig);
DSF_STATIC_ASSERT(offsetof(SNV, m_snvId) == 0x10, snv_id);
DSF_STATIC_ASSERT(offsetof(SNV, m_trafficIds) == 0xBC, snv_traffic_slot);

#include "ai/AIVehicleController.h"

class AIManager {
public:
    void **m_vftable; // +0x00
    bool DetachVehicle(GameVehicle *veh);
    AIVehicleControllerHandle FindControllerByVehicle(VehicleHandle veh);
};

class GameVehicleManager {
public:
    void *m_vtables[3]; // +0x00
    bool IsOnlineSessionActive() const;
    void AddDefaultVehicleSimAnchor(GameVehicle *veh, bool flag);
    void UnregisterRoleOwner(int32_t role);
    void DestroyVehicle(GameVehicle * const *veh);
};

class PlayerVehicleMgr {
public:
    Vec4fInit *GetPlayerPosition(Vec4fInit *outPos, int32_t playerIndex);
};

class PlayerZapController {
public:
    void **m_vftable; // +0x00
    Vec4f GetZapCameraTargetPos() const;
};

class Engine {
public:
    uint8_t                           m_pad_000[0x138];
    AIManager                        *m_aiManager;          // +0x138
    uint8_t                           m_pad_13C[0x51C];
    SNVMgr                           *m_snvManager;         // +0x658
    uint8_t                           m_pad_65C[0x1C];
    PlayerZapController              *m_zapController;      // +0x678
    uint8_t                           m_pad_67C[0x08];
    PlayerVehicleMgr * volatile       m_playerVehicleMgr;   // +0x684
    uint8_t                           m_pad_688[0xD0];
    CivilianTrafficManager * volatile m_trafficManager;     // +0x758
    uint8_t                           m_pad_75C[0x38];
    GameVehicleManager * volatile     m_gameVehicleManager; // +0x794
};
DSF_STATIC_ASSERT(offsetof(Engine, m_aiManager) == 0x138, eng_ai);
DSF_STATIC_ASSERT(offsetof(Engine, m_snvManager) == 0x658, eng_snv);
DSF_STATIC_ASSERT(offsetof(Engine, m_zapController) == 0x678, eng_zap);
DSF_STATIC_ASSERT(offsetof(Engine, m_playerVehicleMgr) == 0x684, eng_pvm);
DSF_STATIC_ASSERT(offsetof(Engine, m_trafficManager) == 0x758, eng_traf);
DSF_STATIC_ASSERT(offsetof(Engine, m_gameVehicleManager) == 0x794, eng_gvm);

extern Engine *g_Engine;
extern Engine * __cdecl Engine_GetSingleton();

static inline Engine *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

static inline ServiceHandle<AIManager> GetAIManager() {
    return ServiceHandle<AIManager>(GetEngine()->m_aiManager);
}

static inline ServiceHandle<CivilianTrafficManager> GetTrafficManager() {
    return ServiceHandle<CivilianTrafficManager>(GetEngine()->m_trafficManager);
}

static inline ServiceHandle<GameVehicleManager> GetGameVehicleManager() {
    return ServiceHandle<GameVehicleManager>(GetEngine()->m_gameVehicleManager);
}

static inline ServiceHandle<SNVMgr> GetSNVMgr() {
    return ServiceHandle<SNVMgr>(GetEngine()->m_snvManager);
}

static inline void VolatileStoreZero(uint32_t *slot) {
    *static_cast<uint32_t volatile *>(slot) = 0;
}

static inline void VolatileStoreNull(void **slot) {
    *static_cast<void * volatile *>(slot) = 0;
}

// ============================================================================
// Base Interfaces (all derive from common IActiveLifeBehaviour root)
// ============================================================================
class IVehicleManagerListener : public IActiveLifeBehaviour {
public:
    virtual bool RemoveVehicle(VehicleHandle veh) = 0; // +0x04
};

class IVehicleDeletionListener : public IActiveLifeBehaviour {
public:
};

class IAIEvictionHandler : public IActiveLifeBehaviour {
public:
    virtual bool EvictFarthestActiveEntry() = 0;
    virtual bool EvictOneDespawnableActiveEntry() = 0;
};

class IOrphanage : public IActiveLifeBehaviour {
public:
    virtual bool AddVehicle(
        GameVehicle *veh, uint32_t s0, uint32_t s1, uint32_t s2, uint32_t s3,
        uint32_t s4, uint32_t s5, float param, int32_t role) { return false; }           // +0x04
    virtual bool RemoveVehicle(VehicleHandle veh) { return false; }                      // +0x08
    virtual bool IsVehicleWrecked(GameVehicle *veh) { return false; }                    // +0x0C
    virtual void Update() {}                                                             // +0x10
    virtual void TryDespawnIfOffscreen(GameVehicle *veh) {}                              // +0x14
    virtual void OnVehicleSlotIdChanged(int32_t idA, int32_t idB) {}                     // +0x18
    virtual GameVehicle *FindBestVehicleCandidate(uint32_t p0, uint32_t p1) { return 0; } // +0x1C
    virtual void PurgeAllEntries(bool param1, bool param2) {}                            // +0x20
    virtual void ClearLocalEntries() {}                                                  // +0x24
    virtual void VSlot10() {}                                                            // +0x28 (held)
    virtual struct OnlineOrphanEntry *FindEntryByVehicle(GameVehicle *veh) { return 0; } // +0x2C
    virtual void ReleaseTrafficSlot(uint32_t slotId, int32_t keyA, int32_t keyB) {}      // +0x30
    virtual void OnVehicleLocalityOrControlChanged(VehicleHandle veh, bool isLocal) {}   // +0x34

    void PurgeAllOnlineEntries(bool param1, bool param2);
    void PurgeAllSPEntries(bool param1, bool param2);
};

// ============================================================================
// OnlineOrphanage
// ============================================================================
struct OrphanSplineSlotFields {
    void    *m_splineTarget;       // +0x00 (+0x04 in OrphanEntry)
    int32_t  m_laneTrackId;        // +0x04 (+0x08)
    uint32_t m_field0C;            // +0x08 (+0x0C)
    int32_t  m_trafficVehicleIdx;  // +0x0C (+0x10)
    uint32_t m_slotReservation;    // +0x10 (+0x14)
    float    m_field18;            // +0x14 (+0x18)

};

struct OrphanSplineSlotInfo : OrphanSplineSlotFields {
    OrphanSplineSlotInfo() {
        m_laneTrackId = 0;
        m_trafficVehicleIdx = 0;
        m_field0C = 0;
        m_splineTarget = 0;
        m_slotReservation = 0;
        m_field18 = 0.0f;
    }
};
DSF_STATIC_ASSERT(offsetof(OrphanSplineSlotFields, m_slotReservation) == 0x10, oss_reservation);
DSF_STATIC_ASSERT(sizeof(OrphanSplineSlotFields) == 0x18, oss_fields_size);
DSF_STATIC_ASSERT(sizeof(OrphanSplineSlotInfo) == 0x18, ossi_size);

struct OnlineOrphanEntry {
    GameVehicle *m_vehicle;                // +0x00
    uint8_t      m_pad_04[0x18];
    int32_t      m_state;                  // +0x1C
    SNV         *m_snv;                    // +0x20
    uint8_t      m_pad_24[0x0C];
    float        m_wreckDespawnTime;       // +0x30
    uint8_t      m_pad_34[0x04];
    float        m_idleDespawnTime;        // +0x38
    uint8_t      m_pad_3C[0x0C];
    bool8_t      m_hasAI;                  // +0x48
    uint8_t      m_pad_49[0x03];
    Vec4f        m_pulloverGoalPos;        // +0x4C
    int32_t      m_aiMode;                 // +0x5C
    OrphanSplineSlotFields m_splineInfo;    // +0x60
};
DSF_STATIC_ASSERT(sizeof(OnlineOrphanEntry) == 0x78, ooe_size);
DSF_STATIC_ASSERT(offsetof(OnlineOrphanEntry, m_state) == 0x1C, ooe_state);
DSF_STATIC_ASSERT(offsetof(OnlineOrphanEntry, m_snv) == 0x20, ooe_snv);
DSF_STATIC_ASSERT(offsetof(OnlineOrphanEntry, m_hasAI) == 0x48, ooe_ai);
DSF_STATIC_ASSERT(offsetof(OnlineOrphanEntry, m_splineInfo) == 0x60, ooe_60);


class OnlineOrphanage
    : public IVehicleManagerListener
    , public IAIEvictionHandler
    , public IOrphanage
{
public:
    float                                m_maxWreckedTimeSec;         // +0x0C
    Mat44f                               m_viewportCameraMatrices[2]; // +0x10
    Vec4f                                m_viewportNegForward[2];     // +0x90
    PoolList<OnlineOrphanEntry, 32>      m_orphanPool;                // +0xB0
    float                                m_lastUpdateTime;            // +0x10C4
    uint8_t                              m_pad_10C8[0x04];
    uint32_t                             m_activeAICount;             // +0x10CC
    int32_t                              m_maxOrphanCap;              // +0x10D0
    int32_t                              m_targetOrphanCount;         // +0x10D4
    bool8_t                              m_highDensityMode;           // +0x10D8
    uint8_t                              m_pad_10D9[0x03];

    __declspec(noinline) virtual ~OnlineOrphanage();
    OnlineOrphanage *ScalarDeletingDtor(uint8_t flags);

    virtual bool EvictFarthestActiveEntry() { return false; }
    virtual bool EvictOneDespawnableActiveEntry() { return false; }

    void ReleaseEntrySNV(OnlineOrphanEntry *entry);
    bool DetachAIAndReleaseSlot(OnlineOrphanEntry *entry);
    virtual bool AddVehicle(
        GameVehicle *veh, uint32_t s0, uint32_t s1, uint32_t s2, uint32_t s3,
        uint32_t s4, uint32_t s5, float param, int32_t role) { return false; }
    virtual bool RemoveVehicle(VehicleHandle veh);
    virtual bool IsVehicleWrecked(GameVehicle *veh);
    virtual void Update() {}
    virtual void TryDespawnIfOffscreen(GameVehicle *veh) {}
    virtual void OnVehicleSlotIdChanged(int32_t idA, int32_t idB);
    virtual GameVehicle *FindBestVehicleCandidate(uint32_t p0, uint32_t p1) { return 0; }
    virtual void PurgeAllEntries(bool param1, bool param2) {}
    virtual void ClearLocalEntries() {}
    virtual void VSlot10() {}
    virtual OnlineOrphanEntry *FindEntryByVehicle(GameVehicle *veh);
    virtual void ReleaseTrafficSlot(uint32_t slotId, int32_t keyA, int32_t keyB);
    virtual void OnVehicleLocalityOrControlChanged(VehicleHandle veh, bool isLocal);
};
DSF_STATIC_ASSERT(offsetof(OnlineOrphanage, m_orphanPool) == 0xB0, oo_pool);
DSF_STATIC_ASSERT(offsetof(OnlineOrphanage, m_activeAICount) == 0x10CC, oo_ai_cnt);
DSF_STATIC_ASSERT(sizeof(OnlineOrphanage) == 0x10DC, oo_size);

// ============================================================================
// AIRouteGoal / OBB
// ============================================================================
struct AIRouteGoalData {
    uint8_t  m_buffer[0x64]; // +0x00
    uint32_t m_dataSize;     // +0x64
    uint32_t m_fields[6];    // +0x68..+0x7F
    float    m_float80;      // +0x80
    float    m_float84;      // +0x84
    uint32_t m_field88;      // +0x88
    uint16_t m_field8C;      // +0x8C
    bool8_t  m_isValidFlag;  // +0x8E
    uint8_t  m_pad_8F;       // +0x8F

    AIRouteGoalData &operator=(const AIRouteGoalData &other);
};
DSF_STATIC_ASSERT(sizeof(AIRouteGoalData) == 0x90, argd_size);

struct AIRouteGoal {
    virtual ~AIRouteGoal() {} // vftable at +0x00
    AIRouteGoalData m_data;     // +0x04
    int32_t         m_goalType; // +0x94

    AIRouteGoal();
    AIRouteGoal(const AIRouteGoal &other);
};
DSF_STATIC_ASSERT(offsetof(AIRouteGoal, m_data) == 0x04, arg_data);
DSF_STATIC_ASSERT(offsetof(AIRouteGoal, m_goalType) == 0x94, arg_type);
DSF_STATIC_ASSERT(sizeof(AIRouteGoal) == 0x98, arg_size);

// ============================================================================
// Single-Player Orphanage
// ============================================================================
struct OrphanEntry {
    GameVehicle         *m_vehicle;            // +0x00
    OrphanSplineSlotInfo m_splineInfo;         // +0x04..+0x1B
    int32_t              m_aiState;            // +0x1C
    int32_t              m_vehicleRole;        // +0x20
    float                m_distSqToFocus;      // +0x24
    float                m_reentryTimerSec;    // +0x28
    float                m_aiAgeSec;           // +0x2C
    float                m_offscreenTimerSec;  // +0x30
    bool8_t              m_hasBeenEvaluated;   // +0x34
    bool8_t              m_hasAI;              // +0x35
    bool8_t              m_usingCrowdedParams; // +0x36
    bool8_t              m_pendingParamRelax;  // +0x37

    OrphanEntry() {}
    OrphanEntry(GameVehicle *veh, OrphanSplineSlotInfo splineInfo, int32_t role);
};
DSF_STATIC_ASSERT(sizeof(OrphanEntry) == 0x38, oe_size);
DSF_STATIC_ASSERT(offsetof(OrphanEntry, m_aiState) == 0x1C, oe_state);

struct CameraFrustum {
    uint8_t m_data[0x84];
};

struct OrphanPoolIter {
    typedef std::bidirectional_iterator_tag iterator_category;
    typedef OrphanEntry value_type;
    typedef int32_t difference_type;
    typedef OrphanEntry *pointer;
    typedef OrphanEntry &reference;

    IntrusiveNode<OrphanEntry> *m_node;
    OrphanPoolIter() : m_node(0) {}
    OrphanPoolIter(IntrusiveNode<OrphanEntry> *n) : m_node(n) {}
    OrphanEntry &operator*() const { return m_node->value; }
    OrphanPoolIter &operator++() { m_node = m_node->next; return *this; }
    bool operator!=(const OrphanPoolIter &o) const { return m_node != o.m_node; }
    bool operator==(const OrphanPoolIter &o) const { return m_node == o.m_node; }
};

static inline bool operator==(const OrphanEntry &e, GameVehicle *v) {
    return e.m_vehicle == v;
}

class Orphanage
    : public IVehicleManagerListener
    , public IVehicleDeletionListener
    , public IAIEvictionHandler
    , public IOrphanage
{
public:
    bool8_t                     m_crowdedMode;        // +0x10
    bool8_t                     m_useZapCameraPos;    // +0x11
    bool8_t                     m_allowTrafficReentry;// +0x12
    uint8_t                     m_pad_13;             // +0x13
    PoolList<OrphanEntry, 5>    m_activePool;         // +0x14
    PoolList<OrphanEntry, 16>   m_wreckedPool;        // +0x168
    AIDrivingParams             m_crowdedParams;      // +0x57C
    AIDrivingParams             m_normalParams;       // +0x650

    Orphanage();
    __declspec(noinline) virtual ~Orphanage();
    Orphanage *ScalarDeletingDtor(uint8_t flags);

    bool IsVehicleOrTrailerInFrustum(const OrphanEntry *entry, const CameraFrustum *frustum);
    void BuildCameraFrustum(CameraFrustum *outFrustum);
    bool DemoteEntryToWreckedPool(OrphanEntry *entry);
    bool EvictActiveEntryForNew(OrphanEntry *entry);
    void UpdateEntryDistanceToTarget(const Vec4fInit *refPos, OrphanEntry *entry);

    void ResetEntryToAmbientDrive(OrphanEntry *entry, AIVehicleController *ctrl);
    bool IsOutsideMinDespawnRadius(const OrphanEntry *entry) const {
        if (!m_crowdedMode) {
            int32_t role = entry->m_vehicleRole;
            if (role == 2 || role == 0x0E || role == 0x0C || role == 5) {
                return entry->m_distSqToFocus > 10000.0f;
            }
            return entry->m_distSqToFocus > 2500.0f;
        }
        return entry->m_distSqToFocus > 3600.0f;
    }

    bool CanDespawnEntry(OrphanEntry *entry, const CameraFrustum *frustum);
    bool DetachAIAndReleaseSlot(OrphanEntry *entry);
    virtual bool AddVehicle(
        GameVehicle *veh, uint32_t s0, uint32_t s1, uint32_t s2, uint32_t s3,
        uint32_t s4, uint32_t s5, float param, int32_t role) { return false; }
    virtual bool RemoveVehicle(VehicleHandle veh) { return false; }
    virtual bool IsVehicleWrecked(GameVehicle *veh);
    virtual void Update() {}
    virtual void TryDespawnIfOffscreen(GameVehicle *veh) {}
    virtual void OnVehicleSlotIdChanged(int32_t idA, int32_t idB) {}
    virtual GameVehicle *FindBestVehicleCandidate(uint32_t p0, uint32_t p1) { return 0; }
    virtual void PurgeAllEntries(bool param1, bool param2) {}
    virtual void ClearLocalEntries() {}
    virtual void VSlot10() {}
    virtual OnlineOrphanEntry *FindEntryByVehicle(GameVehicle *veh) { return 0; }
    virtual void ReleaseTrafficSlot(uint32_t slotId, int32_t keyA, int32_t keyB) {}
    virtual void OnVehicleLocalityOrControlChanged(VehicleHandle veh, bool isLocal) {}
    Vec4fInit GetReferencePosition();
    void UpdateActivePoolDistances();
    void UpdateWreckedPoolDistances();
    void DetachSNVAndMarkTowed(OrphanEntry *entry);
    void DestroyOrphanVehicle(OrphanEntry *entry);
    virtual bool EvictFarthestActiveEntry();
    virtual bool EvictOneDespawnableActiveEntry();
    bool AddActiveEntry(OrphanEntry *entry);
};
DSF_STATIC_ASSERT(offsetof(Orphanage, m_crowdedMode) == 0x10, orph_crowd);
DSF_STATIC_ASSERT(offsetof(Orphanage, m_activePool) == 0x14, orph_act);
DSF_STATIC_ASSERT(offsetof(Orphanage, m_wreckedPool) == 0x168, orph_wrk);
DSF_STATIC_ASSERT(offsetof(Orphanage, m_crowdedParams) == 0x57C, orph_cp);
DSF_STATIC_ASSERT(sizeof(Orphanage) == 0x724, orph_size);

extern IOrphanageHandle __cdecl Orphanage_Create();

// ============================================================================
// TrafficSpawnPattern
// ============================================================================
struct TrafficSpawnSlot {
    float   m_offsetM;
    int32_t m_slotKind;
};
DSF_STATIC_ASSERT(sizeof(TrafficSpawnSlot) == 0x08, tss_size);

struct TrafficSpawnListSentinel : dsf::PoolListLink<TrafficSpawnSlot> {
    typedef dsf::PoolListLink<TrafficSpawnSlot> Link;
    typedef dsf::PoolListNode<TrafficSpawnSlot> Node;

    void MergeSortByFloatKey();
};
DSF_STATIC_ASSERT(offsetof(TrafficSpawnListSentinel, prev) == 0x00, tsls_prev);
DSF_STATIC_ASSERT(offsetof(TrafficSpawnListSentinel, next) == 0x04, tsls_next);
DSF_STATIC_ASSERT(sizeof(TrafficSpawnListSentinel) == 0x08, tsls_size);
DSF_STATIC_ASSERT(offsetof(TrafficSpawnListSentinel::Node, value) == 0x08, tsln_value);
DSF_STATIC_ASSERT(offsetof(TrafficSpawnSlot, m_offsetM) == 0x00, tss_offset);
DSF_STATIC_ASSERT(sizeof(TrafficSpawnListSentinel::Node) == 0x10, tsln_size);

struct TrafficSpawnSlotPool
    : public FixedNodePool<TrafficSpawnSlot, 100>
    , public IntrusiveListHead<TrafficSpawnSlot>
{
    TrafficSpawnSlotPool();
    TrafficSpawnSlotPool(const TrafficSpawnSlotPool &other);

    IntrusiveNode<TrafficSpawnSlot> *AllocNode(const TrafficSpawnSlot &val) {
        IntrusiveNode<TrafficSpawnSlot> *node = m_freeHead;
        if (m_freeCount != 0) {
            IntrusiveNode<TrafficSpawnSlot> *nextFree = node->prev;
            new (&node->value) TrafficSpawnSlot(val);
            --m_freeCount;
            m_freeHead = nextFree;
        } else {
            new (&node->value) TrafficSpawnSlot(val);
            ++m_freeHead;
        }
        ++m_activeCount;
        return node;
    }
};
DSF_STATIC_ASSERT(sizeof(TrafficSpawnSlotPool) == 0x654, tssp_size);

class TrafficSpawnPattern {
public:
    PoolList<TrafficSpawnSlot, 100> m_slotListPool;     // +0x000
    float                           m_patternPeriodM;   // +0x654
    float                           m_laneMetaId;       // +0x658
    float                           m_baseSlotSpacingM; // +0x65C

    void Reset();
};
DSF_STATIC_ASSERT(offsetof(TrafficSpawnPattern, m_patternPeriodM) == 0x654, tsp_period);
DSF_STATIC_ASSERT(sizeof(TrafficSpawnPattern) == 0x660, tsp_size);

// ============================================================================
// AssistManager & AssistSettings
// ============================================================================
struct AssistSettings {
    float    m_maxRangeM;                  // +0x00
    float    m_fovAngleDeg;                // +0x04
    float    m_headingAlignDeg;            // +0x08
    float    m_orphanAssistDurationSec;    // +0x0C
    float    m_collisionAssistDurationSec; // +0x10
    float    m_zapArriveAssistDurationSec; // +0x14
    float    m_minCollisionImpulse;        // +0x18
    uint32_t m_minBehaviourPriority;       // +0x1C

    __declspec(noinline) AssistSettings();
};
DSF_STATIC_ASSERT(sizeof(AssistSettings) == 0x20, as_size);

class AssistManager : public IVehicleDeletionListener {
public:
    bool8_t IsEnabled() const;
    const AssistSettings *GetSettings() const;
    AssistSettings *ChangeSettings();
    void Enable(bool8_t enabled);

    PoolList<GameVehicle *, 20> m_trackedVehicles;   // +0x04..+0x107
    uint8_t                     m_pad_108[0x04];     // +0x108
    AssistSettings              m_settings;          // +0x10C
    GameVehicle                *m_prevZappedVehicle; // +0x12C
    bool8_t                     m_isEnabled;         // +0x130
    uint8_t                     m_pad_131[0x03];

    AssistManager();
    virtual ~AssistManager();

    void UpdateTrackedVehicles();
    void Update(float dt);
    void OnZapLeaveVehicle(GameVehicle *veh);
    void Init();
    void TriggerForOrphanedVehicle(VehicleHandle veh);
    int32_t IsEligibleHeavyVehicle(VehicleHandle veh);
    bool TryBoostVehicle(VehicleHandle veh);
};
DSF_STATIC_ASSERT(offsetof(AssistManager, m_trackedVehicles) == 0x04, am_pool);
DSF_STATIC_ASSERT(offsetof(AssistManager, m_settings) == 0x10C, am_set);
DSF_STATIC_ASSERT(offsetof(AssistManager, m_prevZappedVehicle) == 0x12C, am_prev);
DSF_STATIC_ASSERT(offsetof(AssistManager, m_isEnabled) == 0x130, am_en);

// ============================================================================
// DynamicAtrdSpatialGrid
// ============================================================================
struct AtrdDynamicRecord {
    uint32_t m_field00;    // +0x00 (+0x08 in node)
    uint32_t m_recordType; // +0x04 (+0x0C in node)
    uint8_t  m_data[0x14]; // +0x08..+0x1B
};
DSF_STATIC_ASSERT(sizeof(AtrdDynamicRecord) == 0x1C, adr_size);

struct AtrdRecordIter {
    typedef std::bidirectional_iterator_tag iterator_category;
    typedef AtrdDynamicRecord value_type;
    typedef int32_t difference_type;
    typedef AtrdDynamicRecord *pointer;
    typedef AtrdDynamicRecord &reference;

    IntrusiveNode<AtrdDynamicRecord> *m_node;

    AtrdDynamicRecord &operator*() const { return m_node->value; }
    AtrdRecordIter &operator++() { m_node = m_node->next; return *this; }
    AtrdRecordIter &operator--() { m_node = m_node->prev; return *this; }
    bool operator==(const AtrdRecordIter &o) const { return m_node == o.m_node; }
    bool operator!=(const AtrdRecordIter &o) const { return m_node != o.m_node; }
};

class IAtrdTypeHandler {
public:
    virtual void VSlot0() = 0;
    virtual void Clear() {} // +0x04
    ~IAtrdTypeHandler() {}
};

class DynamicAtrdSpatialGrid {
public:
    PoolList<AtrdDynamicRecord, 1000> m_recordPool;           // +0x0000..+0x8CB3
    IntrusiveNode<AtrdDynamicRecord> *m_cellBuckets[257];     // +0x8CB4..+0x90B7
    uint32_t                          m_nextInstanceId;       // +0x90B8
    IAtrdTypeHandler                 *m_typeHandlers[19];     // +0x90BC..+0x9107
    void                             *m_defaultTypeHandlers[19]; // +0x9108..+0x9153

    void Clear();
};
DSF_STATIC_ASSERT(offsetof(DynamicAtrdSpatialGrid, m_cellBuckets) == 0x8CB4, dasg_buckets);
DSF_STATIC_ASSERT(offsetof(DynamicAtrdSpatialGrid, m_typeHandlers) == 0x90BC, dasg_handlers);
DSF_STATIC_ASSERT(sizeof(DynamicAtrdSpatialGrid) == 0x9154, dasg_size);

struct StubAssignSelf {
    StubAssignSelf &operator=(const StubAssignSelf &);
};

struct IcfVtableStub {
    uint32_t ReturnZero(uint32_t);
    void RemoveNoOp(void *);
};

DSF_STATIC_ASSERT(sizeof(OBB) == 0x40, obb_size);
DSF_STATIC_ASSERT(offsetof(OBB, m_origin) == 0, obb_origin);
DSF_STATIC_ASSERT(offsetof(OBB, m_axisX) == 0x10, obb_axis_x);
DSF_STATIC_ASSERT(offsetof(OBB, m_axisY) == 0x20, obb_axis_y);
DSF_STATIC_ASSERT(offsetof(OBB, m_axisZ) == 0x30, obb_axis_z);

#endif // DSF_DECOMP_ORPHANAGE_ASSIST_H
