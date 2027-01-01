#ifndef DSF_SPIKE_TU20_NETWORK_EVENT_SNO_H
#define DSF_SPIKE_TU20_NETWORK_EVENT_SNO_H

#include "common/dsf_base.h"
#include "network/NetBitStream.h"
#include "network/MakeVec4f.h"
#include "network/SNVMgrCalls.h"
#include "minimap/TrafficSplineLaneTrack.h"
#include <stddef.h>
#include <string.h>

inline void * __cdecl operator new(size_t, void *p) {
    return p;
}

inline void __cdecl operator delete(void *, void *) {
}

#include "network/IsTrivialDtor.h"

// =========================================================================
// Helper Value Types
// =========================================================================

#include "network/TrafficVehicleId.h"

struct TrafficClaimEntry {
    TrafficVehicleId m_ids;        // +0x00
    uint32_t         timestamp_ms; // +0x08

    TrafficClaimEntry();
    void SetIds(const TrafficVehicleId &ids);

    __forceinline TrafficVehicleId GetIds() const {
        return m_ids;
    }
};

// =========================================================================
// Intrusive Fixed-Pool Doubly-Linked List
// =========================================================================

#include "network/NetReplicatedBase.h"

template <typename T>
struct SnoPoolIter {
    PoolNode<T> *node;

    SnoPoolIter() : node(0) {}
    SnoPoolIter(PoolNode<T> *n) : node(n) {}
};

template <typename T, int Capacity>
struct FixedPoolListTU20 : public PoolStorageBase<T, Capacity>, public PoolListBase<T> {
    typedef PoolNode<T> Node;
    typedef SnoPoolIter<T> Iter;

    __forceinline FixedPoolListTU20() : PoolStorageBase<T, Capacity>() {
        this->next = End();
        this->prev = End();
    }

    __forceinline FixedPoolListTU20(PoolNoInitTag tag) : PoolStorageBase<T, Capacity>(tag) {}

    __forceinline void InitEmpty() {
        this->pool_free_head = reinterpret_cast<Node *>(this->storage);
        this->free_count = 0;
        this->active_count = 0;
        this->next = End();
        this->prev = End();
    }

    FixedPoolListTU20(const FixedPoolListTU20 &src);

    __forceinline ~FixedPoolListTU20() {
        if (!IsTrivialDtor<T>::value) {
            Node *end = End();
            for (Node *it = this->next; it != end; it = it->next) {
                it->value.T::~T();
            }
        }
    }

    __forceinline Node *Begin() { return this->next; }
    __forceinline const Node *Begin() const { return this->next; }
    __forceinline Node *End() { return reinterpret_cast<Node *>(&this->prev); }
    __forceinline const Node *End() const { return reinterpret_cast<const Node *>(&this->prev); }

    Node *AllocNode(const T &val);
    void PushBack(const T &val);
    void PushFront(const T &val);
    void SpliceNode(Iter insertBefore, FixedPoolListTU20 &srcList, Iter node);

    __forceinline void PushBackInline(const T &val) {
        Node *node = this->pool_free_head;
        if (this->free_count != 0) {
            Node *nextFree = node->prev;
            new (&node->value) T(val);
            --this->free_count;
            this->pool_free_head = nextFree;
        } else {
            new (&node->value) T(val);
            ++this->pool_free_head;
        }
        ++this->active_count;
        Node *end = End();
        node->prev = this->prev;
        node->next = end;
        this->prev->next = node;
        this->prev = node;
    }

    __forceinline void PushBackWithTail(Node *&tail, Node *end, const T &val) {
        Node *node = this->pool_free_head;
        if (this->free_count != 0) {
            Node *nextFree = node->prev;
            new (&node->value) T(val);
            --this->free_count;
            this->pool_free_head = nextFree;
        } else {
            new (&node->value) T(val);
            ++this->pool_free_head;
        }
        ++this->active_count;
        node->prev = tail;
        node->next = end;
        tail->next = node;
        this->prev = node;
        tail = node;
    }

    __forceinline void ReturnToFreeList(Node *node) {
        node->prev = this->pool_free_head;
        ++this->free_count;
        --this->active_count;
        this->pool_free_head = node;
    }

    __forceinline void FreeNode(Node *node) {
        Node *prev = node->prev;
        Node *next = node->next;
        prev->next = next;
        next->prev = prev;
        if (!IsTrivialDtor<T>::value) {
            node->value.T::~T();
        }
        ReturnToFreeList(node);
    }
};

struct Pool20List40 : public FixedPoolListTU20<TrafficClaimEntry, 40> {
    PoolNode<TrafficClaimEntry> *AllocNodeExt(const TrafficClaimEntry &val);

    __forceinline void PushBackExt(const TrafficClaimEntry &val) {
        Node *node = AllocNodeExt(val);
        Node *end = End();
        node->prev = this->prev;
        node->next = end;
        this->prev->next = node;
        this->prev = node;
    }
};

// =========================================================================
// External Engine / Network / Traffic / ScriptedBuffer Services
// =========================================================================

class NetworkClock {
public:
    uint8_t  m_pad_00[0x0C];
    float    m_simTimeSec; // +0x0C
    float m_pendingSlew;
    float m_maxSlew;
    uint32_t m_simTimeMs;  // +0x18
    int32_t m_syncMode;

    void ApplyFrameOverrunSlew(const float *overrun);
    void OnFrameOverrunCallback(const float *overrun);
};

#include "network/NetZSessionManager.h"

class OnlineSessionBaseManager {
public:
    uint8_t m_pad_00[0x3C];
    int32_t m_onlineSessionActive; // +0x3C
};

class NetObjectMgrBase;
class NetReplicatedObject;
class TrafficEventNetObj;

class NetMsgBase;

#include "network/NetzNetworkController.h"

#include "common/ServiceSlotRef.h"

class Engine;
extern Engine *g_Engine;
extern Engine *__cdecl Engine_GetSingleton();

class FramePerformance {
public:
    virtual void Reserved00() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved0C() = 0;
    virtual void Reserved10() = 0;
    virtual void Reserved14() = 0;
    virtual float GetFrameRate() = 0;
};

class Engine {
public:
    uint8_t                       m_pad_000[8];
    FramePerformance             *performance_manager;
    uint8_t                       m_pad_00C[0x570];
    NetZSessionManager           *m_netzSessionManager;      // +0x57C
    uint8_t                       m_pad_580[0x04];
    NetworkClock                 *m_networkClock;            // +0x584
    NetworkController * volatile  m_netzNetworkController;   // +0x588
    uint8_t                       m_pad_58C[0xA4];
    OnlineSessionBaseManager     *m_onlineSessionBaseManager;// +0x630
    uint8_t                       m_pad_634[0x24];
    SNVMgr                       *m_snvManager;              // +0x658


    static __forceinline Engine *Get() {
        if (g_Engine == 0) {
            g_Engine = Engine_GetSingleton();
        }
        return g_Engine;
    }

    static inline ServiceSlotRef<NetworkClock> GetNetworkClock() {
        ServiceSlotRef<NetworkClock> ref;
        ref.ptr = Get()->m_networkClock;
        return ref;
    }

    static inline ServiceSlotRef<OnlineSessionBaseManager> GetOnlineSession() {
        ServiceSlotRef<OnlineSessionBaseManager> ref;
        ref.ptr = Get()->m_onlineSessionBaseManager;
        return ref;
    }
};

struct TrafficLaneMeta {
    TrafficLaneTrack *m_laneTrack; // +0x00
    float             m_startDist; // +0x04
    float             m_endDist;   // +0x08
    uint8_t           m_pad_0C[0x24];
    float             m_speed;     // +0x30
    uint8_t           m_pad_34[0x08]; // total 0x3C (60B)
};

// ScriptedBufferContainer provided by network/NetReplicatedBase.h

extern void __cdecl CallLuaFunction(const char *funcName, const char *fmt, ...);

// =========================================================================
// TrafficPromotionArbiter (0x007A0050 .. 0x007A0D40)
// =========================================================================

class NetPromotionMsg;

class OnlinePlayerManagerBase {
public:
    OnlinePlayerManagerBase();
    virtual void OnPlayerJoined(uint8_t playerId, uint32_t stationId) = 0; // +0x00
    virtual void OnPlayerLeft(uint8_t playerId) = 0;                       // +0x04
    virtual void Update() = 0;                                             // +0x08
    virtual ~OnlinePlayerManagerBase();                                    // +0x0C
    virtual void OnNetworkMessage(uint32_t senderId, NetPromotionMsg *msg) = 0; // +0x10

    uint8_t m_localPlayerIds[2]; // +0x04
    bool8_t m_playerActive[8];   // +0x06
    uint8_t m_pad_0E[2];
    int32_t m_activePlayerCount; // +0x10
    int32_t m_localPlayerCount;  // +0x14
};

struct PromotionEntry12 {
    uint32_t d0;
    uint32_t d1;
    uint32_t d2;
};

class NetPromotionMsg {
public:
    virtual void Serialize(void *dstBuf) = 0; // +0x00
};

struct LoopbackMsgEntry {
    uint8_t  payload[160]; // +0x00
    uint32_t timestamp_ms; // +0xA0
};

class TrafficPromotionArbiter : public OnlinePlayerManagerBase {
public:
    FixedPoolListTU20<PromotionEntry12, 100> m_hostPendingPromotions;   // +0x18
    uint8_t                                  m_hostPlayerId;            // +0x7FC
    uint8_t                                  m_pad_7FD[3];
    FixedPoolListTU20<PromotionEntry12, 40>  m_clientCooldownRequests;  // +0x800
    FixedPoolListTU20<LoopbackMsgEntry, 10>  m_localLoopbackMsgPool;    // +0xB34

    TrafficPromotionArbiter();
    virtual void OnPlayerJoined(uint8_t playerId, uint32_t stationId) {}
    virtual void OnPlayerLeft(uint8_t playerId) {}
    virtual void Update() {}
    virtual ~TrafficPromotionArbiter();
    virtual void OnNetworkMessage(uint32_t senderId, NetPromotionMsg *msg) {}

    void SendOrEnqueueLocal(NetPromotionMsg *msg, uint32_t targetPlayerId);
    TrafficPromotionArbiter *ScalarDeletingDtor(uint8_t flags);
};

// =========================================================================
// Shared Virtual Base (models ICF-folded pure/base vtable 0x00EA5C30)
// =========================================================================

#include "network/INetBase.h"

// =========================================================================
// NetReplicatedObject / TrafficEventNetObj / SNO
// =========================================================================

// NetComponent provided by network/NetReplicatedBase.h

enum SNOInitTag { kSNOInit };

class NetReplicatedObject : public INetBase {
public:
    bool8_t  m_isLocal;          // +0x04
    uint8_t  m_unk05;            // +0x05
    int8_t   m_ownerPlayerId;    // +0x06
    uint8_t  m_pad07;            // +0x07
    uint32_t m_migrationType;    // +0x08
    uint32_t m_replicationState; // +0x0C
    int32_t  m_netId;            // +0x10
    void    *m_netReplicaHandle; // +0x14
    FixedPoolListTU20<NetComponent *, 2> m_components; // +0x18

    __forceinline NetReplicatedObject()
        : INetBase()
        , m_unk05(0)
        , m_ownerPlayerId(-1)
        , m_replicationState(3)
        , m_netId(0)
        , m_components(kPoolNoInit) {
        m_isLocal = 1;
        m_migrationType = 1;
        m_netReplicaHandle = 0;
        m_components.InitEmpty();
    }

    __forceinline NetReplicatedObject(SNOInitTag)
        : INetBase()
        , m_components(kPoolNoInit) {
        *const_cast<volatile uint8_t *>(&m_unk05) = 0;
        *const_cast<volatile int8_t *>(&m_ownerPlayerId) = -1;
        m_replicationState = 3;
        m_netId = 0;
        *const_cast<volatile bool8_t *>(&m_isLocal) = 1;
        *const_cast<volatile uint32_t *>(&m_migrationType) = 1;
        m_netReplicaHandle = 0;
        m_components.InitEmpty();
    }

    NetReplicatedObject(const NetReplicatedObject &rhs)
        : INetBase()
        , m_isLocal(rhs.m_isLocal)
        , m_unk05(rhs.m_unk05)
        , m_ownerPlayerId(rhs.m_ownerPlayerId)
        , m_migrationType(rhs.m_migrationType)
        , m_replicationState(rhs.m_replicationState)
        , m_netId(rhs.m_netId)
        , m_netReplicaHandle(rhs.m_netReplicaHandle)
        , m_components(rhs.m_components) {}

    // Object setters precede the replication hooks. NetComponent uses +0x10/+0x18.
    virtual void SetIsLocal(bool8_t isLocal);                                          // +0x04
    virtual void SetNetId(int32_t netId);                                              // +0x08
    virtual bool8_t ShouldExcludeFromReplication(void *station, float distance) { return 0; } // +0x0C
    virtual bool8_t ShouldReplicateToStation(void *station, float distance) { return 0; }     // +0x10
    virtual void SetMigrationType(uint32_t migrationType);                                    // +0x14
    virtual int32_t PackUpdate(void *station, int32_t mode, NetBitStream *stream) = 0;        // +0x18
    virtual void UnpackUpdate(NetBitStream *stream) = 0;                                      // +0x1C
    virtual bool8_t ShouldSerializeMode(int32_t mode, void *context) { return 0; }            // +0x20
    virtual void PackInitialState(void *station, int32_t mode, NetBitStream *stream) = 0;     // +0x24
    virtual Vec4f GetPosition() const = 0;                                                    // +0x28
    virtual void AttachComponent(ObjPtrHandle<NetComponent> comp);                            // +0x2C
    virtual void DetachComponent(ObjPtrHandle<NetComponent> comp);                            // +0x30
    virtual ObjPtrHandle<NetComponent> GetComponentConst(int32_t compType) const { return ObjPtrHandle<NetComponent>(); } // +0x34
    virtual ObjPtrHandle<NetComponent> GetComponent(int32_t compType);                        // +0x38

    __forceinline void SetIsLocalInline(bool8_t isLocal) {
        m_isLocal = isLocal;
        PoolNode<NetComponent *> *end = m_components.End();
        for (PoolNode<NetComponent *> *it = m_components.Begin(); it != end; it = it->next) {
            it->value->SetIsLocal(isLocal);
        }
    }
};

class TrafficEventNetObj : public NetReplicatedObject {
public:
    TrafficVehicleId m_trafficIds; // +0x44 (+0x44 lane_track_id, +0x48 vehicle_index)
    union {
        Vec4f pos;
        struct {
            const TrafficLaneMeta *lane_meta;
            float base_distance;
            float ref_pulse_time_sec;
            float mode;
        } spline;
    } m_positionOrSplineParams; // +0x4C
    uint32_t m_creationPulseMs; // +0x5C
    uint32_t m_updateToken;     // +0x60
    bool8_t  m_isNoMansLand;    // +0x64

    TrafficEventNetObj();
    TrafficEventNetObj(const TrafficEventNetObj &rhs);

    void SetTrafficIds(const TrafficVehicleId &ids, bool8_t isNoMansLand);
    void SetFixedPosition(const Vec4f &worldPos);
    void SetSplineMotion(const TrafficLaneMeta *laneMeta, float baseDistance, float refPulseTimeSec);
    void SetUpdateToken(uint32_t token);

    virtual bool8_t ShouldExcludeFromReplication(void *station, float distance) { return 0; }
    virtual bool8_t ShouldReplicateToStation(void *station, float distance) { return 1; }
    virtual int32_t PackUpdate(void *station, int32_t mode, NetBitStream *stream) { return 0; }
    virtual void UnpackUpdate(NetBitStream *stream) {}
    virtual void PackInitialState(void *station, int32_t mode, NetBitStream *stream) {}
    virtual Vec4f GetPosition() const;

    TrafficVehicleId GetTrafficIds() const;
};

class SNO : public NetReplicatedObject, public ScriptedBufferContainer {
public:
    uint8_t             m_snoType;         // +0x60
    bool8_t             m_isInitialised;   // +0x61

    SNO();

    void SetInitialised();
    void OnBeforeDestroy();
    virtual void SetIsLocal(bool8_t isLocal);
    virtual bool8_t ShouldExcludeFromReplication(void *station, float distance) { return 0; }
    virtual bool8_t ShouldReplicateToStation(void *station, float distance) { return 1; }
    virtual int32_t PackUpdate(void *station, int32_t mode, NetBitStream *stream);
    virtual void UnpackUpdate(NetBitStream *stream);
    virtual bool8_t ShouldSerializeMode(int32_t mode, void *context) { return 0; }
    virtual void PackInitialState(void *station, int32_t mode, NetBitStream *stream) {}
    virtual Vec4f GetPosition() const;
    SNO *ScalarDeletingDtor(uint8_t flags);
    int32_t MeasureInitialPacketSize(NetBitStream *stream) const;
    int32_t MeasureDeltaPacketSize(NetBitStream *stream, uint32_t unused) const;
};

// =========================================================================
// NetObjectMgrBase / NetworkEventMgr
// =========================================================================

class NetObjectMgrBase : public INetBase {
public:
    uint32_t m_syncPriority;         // +0x04
    uint32_t m_field08;              // +0x08
    float    m_field0C;              // +0x0C
    uint8_t  m_netObjectTypeTag;     // +0x10
    uint8_t  m_field11;              // +0x11
    bool8_t  m_policyMatrixA[3][3];  // +0x12
    bool8_t  m_policyMatrixB[3][3];  // +0x1B

    NetObjectMgrBase();
};

class NetworkEventMgr : public NetObjectMgrBase {
public:
    FixedPoolListTU20<TrafficEventNetObj, 80> m_eventPoolList;         // +0x24
    PoolNode<TrafficEventNetObj>             *m_pendingDespawnSplitIt; // +0x2338
    Pool20List40                              m_claimEntriesPool;      // +0x233C
    bool8_t                                   m_isClearing;            // +0x2670
    bool8_t                                   m_field2671;             // +0x2671

    NetworkEventMgr();
    __declspec(noinline) virtual ~NetworkEventMgr();

    ObjPtrHandle<const TrafficEventNetObj> FindByTrafficIdConst(TrafficVehicleId target, bool8_t includePending) const;
    ObjPtrHandle<TrafficEventNetObj> FindByTrafficId(TrafficVehicleId target, bool8_t includePending);
    ObjPtrHandle<TrafficClaimEntry> FindClaimEntry(TrafficVehicleId target);
    __declspec(noinline) void RemoveEventNode(const TrafficEventNetObj *eventObj);
    void RemoveClaimEntry(const TrafficClaimEntry &entry);
    void RemoveClaimEntryByIds(const TrafficVehicleId &ids);
    __declspec(noinline) void DestroyOnNetwork(ObjPtrHandle<TrafficEventNetObj> eventObj, int32_t destroyMode);
    ObjPtrHandle<TrafficClaimEntry> AddClaimEntry(const TrafficVehicleId &ids);
    void DeleteEvent(ObjPtrHandle<TrafficEventNetObj> eventObj, bool8_t isRemoteTrigger, int32_t forceLocalOnly);
    ObjPtrHandle<TrafficEventNetObj> CreateEvent(const TrafficVehicleId &ids, const Vec4f &worldPos, bool8_t isNoMansLand);
    void RecordClaimAndDespawnPending(TrafficVehicleId ids);
    NetworkEventMgr *ScalarDeletingDtor(uint8_t flags);

    // External methods in TU-20 not in this batch
    void ClearAll(bool8_t flag);
    ObjPtrHandle<TrafficEventNetObj> CreateEventInternal(
        const TrafficVehicleId &ids,
        const Vec4f &worldPos,
        uint32_t simTimeMs,
        int32_t unk0,
        bool8_t unk1,
        bool8_t isNoMansLand);
    void DespawnAndPromotePendingEvent(const TrafficVehicleId &ids);
};

#define DSF_NET_EVENT_SNO_STATIC_ASSERT(cond, name) typedef char dsf_net_event_sno_sa_##name[(cond) ? 1 : -1]
DSF_NET_EVENT_SNO_STATIC_ASSERT(sizeof(OnlinePlayerManagerBase) == 0x18, OnlinePlayerManagerBase_size);
DSF_NET_EVENT_SNO_STATIC_ASSERT(sizeof(LoopbackMsgEntry) == 0xA4, LoopbackMsgEntry_size);
DSF_NET_EVENT_SNO_STATIC_ASSERT(offsetof(LoopbackMsgEntry, payload) == 0, LoopbackMsgEntry_payload);
DSF_NET_EVENT_SNO_STATIC_ASSERT(offsetof(LoopbackMsgEntry, timestamp_ms) == 0xA0, LoopbackMsgEntry_timestamp_ms);
DSF_NET_EVENT_SNO_STATIC_ASSERT(sizeof(NetReplicatedObject) == 0x44, NetReplicatedObject_size);
DSF_NET_EVENT_SNO_STATIC_ASSERT(sizeof(TrafficEventNetObj) == 0x68, TrafficEventNetObj_size);
DSF_NET_EVENT_SNO_STATIC_ASSERT(sizeof(SNO) == 0x64, SNO_size);
DSF_NET_EVENT_SNO_STATIC_ASSERT(sizeof(NetObjectMgrBase) == 0x24, NetObjectMgrBase_size);
DSF_NET_EVENT_SNO_STATIC_ASSERT(offsetof(Engine, performance_manager) == 8, engine_perf);
DSF_NET_EVENT_SNO_STATIC_ASSERT(sizeof(FramePerformance) == 4, perf_size);
DSF_NET_EVENT_SNO_STATIC_ASSERT(offsetof(NetworkClock, m_pendingSlew) == 0x10, clock_pending);
DSF_NET_EVENT_SNO_STATIC_ASSERT(offsetof(NetworkClock, m_maxSlew) == 0x14, clock_max);
DSF_NET_EVENT_SNO_STATIC_ASSERT(offsetof(NetworkClock, m_syncMode) == 0x1C, clock_mode);
DSF_NET_EVENT_SNO_STATIC_ASSERT(offsetof(NetworkClock, m_simTimeSec) == 0xC, NetworkClock_m_simTimeSec);
DSF_NET_EVENT_SNO_STATIC_ASSERT(offsetof(NetworkClock, m_simTimeMs) == 0x18, NetworkClock_m_simTimeMs);
DSF_NET_EVENT_SNO_STATIC_ASSERT(offsetof(NetZSessionManager, m_bShuttingDown) == 0x179, NetZSessionManager_m_bShuttingDown);
DSF_NET_EVENT_SNO_STATIC_ASSERT(offsetof(OnlineSessionBaseManager, m_onlineSessionActive) == 0x3C, OnlineSessionBaseManager_m_onlineSessionActive);
DSF_NET_EVENT_SNO_STATIC_ASSERT(offsetof(Engine, m_netzSessionManager) == 0x57C, Engine_m_netzSessionManager);
DSF_NET_EVENT_SNO_STATIC_ASSERT(offsetof(Engine, m_networkClock) == 0x584, Engine_m_networkClock);
DSF_NET_EVENT_SNO_STATIC_ASSERT(offsetof(Engine, m_netzNetworkController) == 0x588, Engine_m_netzNetworkController);
DSF_NET_EVENT_SNO_STATIC_ASSERT(offsetof(Engine, m_onlineSessionBaseManager) == 0x630, Engine_m_onlineSessionBaseManager);
DSF_NET_EVENT_SNO_STATIC_ASSERT(offsetof(Engine, m_snvManager) == 0x658, Engine_m_snvManager);
DSF_NET_EVENT_SNO_STATIC_ASSERT(offsetof(TrafficLaneMeta, m_laneTrack) == 0, TrafficLaneMeta_m_laneTrack);
DSF_NET_EVENT_SNO_STATIC_ASSERT(offsetof(TrafficLaneMeta, m_speed) == 0x30, TrafficLaneMeta_m_speed);
DSF_NET_EVENT_SNO_STATIC_ASSERT(sizeof(TrafficPromotionArbiter) == 0x1200, TrafficPromotionArbiter_size);
DSF_NET_EVENT_SNO_STATIC_ASSERT(sizeof(NetworkEventMgr) == 0x2674, NetworkEventMgr_size);
#undef DSF_NET_EVENT_SNO_STATIC_ASSERT

#endif // DSF_SPIKE_TU20_NETWORK_EVENT_SNO_H
