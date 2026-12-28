#ifndef DSF_SPIKE_TU20_NETWORK_EVENT_SNO_H
#define DSF_SPIKE_TU20_NETWORK_EVENT_SNO_H

#include "dsf_decomp.h"
#include "network/MakeVec4f.h"
#include "minimap/TrafficSplineEvalCache.h"
#include <stddef.h>
#include <string.h>

inline void * __cdecl operator new(size_t, void *p) {
    return p;
}

inline void __cdecl operator delete(void *, void *) {
}

template <typename T>
struct IsTrivialDtor {
    static const bool value = __has_trivial_destructor(T);
};

template <typename T>
struct IsTrivialDtor<T *> {
    static const bool value = true;
};

// =========================================================================
// Helper Value Types
// =========================================================================

struct TrafficVehicleId {
    int32_t lane_track_id;
    int32_t vehicle_index;

    TrafficVehicleId() {}
    TrafficVehicleId(int32_t lane, int32_t veh) : lane_track_id(lane), vehicle_index(veh) {}

    __forceinline bool operator==(const TrafficVehicleId &other) const {
        return lane_track_id == other.lane_track_id && vehicle_index == other.vehicle_index;
    }
};

struct TrafficClaimEntry {
    TrafficVehicleId m_ids;        // +0x00
    uint32_t         timestamp_ms; // +0x08

    TrafficClaimEntry();
    void SetIds(const TrafficVehicleId &ids);

    __forceinline TrafficVehicleId GetIds() const {
        return m_ids;
    }
};

template <typename T>
struct ObjPtrHandle {
    T *ptr;

    ObjPtrHandle() : ptr(0) {}
    ObjPtrHandle(T *p) : ptr(p) {}
    ObjPtrHandle(const ObjPtrHandle &other) : ptr(other.ptr) {}
};

// =========================================================================
// Intrusive Fixed-Pool Doubly-Linked List
// =========================================================================

template <typename T>
struct PoolNode {
    PoolNode<T> *prev;  // +0x00 (also next-free when on free list)
    PoolNode<T> *next;  // +0x04
    T            value; // +0x08
};

template <typename T>
struct PoolIter {
    PoolNode<T> *node;

    PoolIter() : node(0) {}
    PoolIter(PoolNode<T> *n) : node(n) {}
};

template <typename T>
struct PoolListBase {
    PoolNode<T> *prev; // +0x00
    PoolNode<T> *next; // +0x04
};

struct NoInitTag {};

template <typename T, int Capacity>
struct PoolStorageBase {
    PoolNode<T> *pool_free_head;  // +0x00
    uint32_t     free_count;      // +0x04
    uint32_t     active_count;    // +0x08
    uint8_t      storage[Capacity * sizeof(PoolNode<T>)]; // +0x0C

    PoolStorageBase()
        : pool_free_head(reinterpret_cast<PoolNode<T> *>(storage))
        , free_count(0)
        , active_count(0) {}

    PoolStorageBase(const NoInitTag *) {}
};

template <typename T, int Capacity>
struct FixedPoolListTU20 : public PoolStorageBase<T, Capacity>, public PoolListBase<T> {
    typedef PoolNode<T> Node;
    typedef PoolIter<T> Iter;

    __forceinline FixedPoolListTU20() : PoolStorageBase<T, Capacity>() {
        this->next = End();
        this->prev = End();
    }

    __forceinline FixedPoolListTU20(const NoInitTag *tag) : PoolStorageBase<T, Capacity>(tag) {}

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
    uint8_t  m_pad_10[0x08];
    uint32_t m_simTimeMs;  // +0x18
};

class NetZSessionManager {
public:
    uint8_t m_pad_00[0x179];
    bool8_t m_bShuttingDown; // +0x179
};

class OnlineSessionBaseManager {
public:
    uint8_t m_pad_00[0x3C];
    int32_t m_onlineSessionActive; // +0x3C
};

class NetObjectMgrBase;
class NetReplicatedObject;
class TrafficEventNetObj;

class NetworkController {
public:
    void RegisterObjectManager(ObjPtrHandle<NetObjectMgrBase> mgr);
    void UnregisterObjectManager(uint8_t typeTag);
    void UnregisterObjectByPointer(NetReplicatedObject *obj);
    void DestroyObjectImmediate(NetReplicatedObject *obj);
    void DestroyObjectQueued(NetReplicatedObject *obj);
    void DBGSendMSG(void *packet, uint32_t reliability, uint32_t targetPlayerId);
};

class SNVMgr {
public:
    void OnTrafficEventRemoved(TrafficVehicleId ids);
};

template <typename T>
struct ServiceSlotRef {
    T *ptr;
};

class Engine {
public:
    uint8_t                       m_pad_000[0x57C];
    NetZSessionManager           *m_netzSessionManager;      // +0x57C
    uint8_t                       m_pad_580[0x04];
    NetworkClock                 *m_networkClock;            // +0x584
    NetworkController * volatile  m_netzNetworkController;   // +0x588
    uint8_t                       m_pad_58C[0xA4];
    OnlineSessionBaseManager     *m_onlineSessionBaseManager;// +0x630
    uint8_t                       m_pad_634[0x24];
    SNVMgr                       *m_snvManager;              // +0x658

    static Engine *s_instance;
    static Engine * __cdecl GetSingleton();

    static __forceinline Engine *Get() {
        if (s_instance == 0) {
            s_instance = GetSingleton();
        }
        return s_instance;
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

class TrafficLaneTrack {
public:
    float WrapDistance(float distance);
    Vec4f EvaluatePositionInPlace(float distance, TrafficSplineEvalCache *cursor) const;
};

struct TrafficLaneMeta {
    TrafficLaneTrack *m_laneTrack; // +0x00
    uint8_t           m_pad_04[0x2C];
    float             m_speed;     // +0x30
};

class NetBitStream {
public:
    void RewindRead();
    void SkipReadBits(uint32_t bitCount);
    uint8_t ReadUInt8();
};

class ScriptedBufferContainer {
public:
    ScriptedBufferContainer();
    virtual ~ScriptedBufferContainer();

    void DeserializeAllSlots(NetBitStream *stream);
    static int32_t __cdecl MeasureSerializedSize(NetBitStream *stream);

    int8_t m_bufferPoolIndices[24]; // +0x04
};

extern void __cdecl CallLuaFunction(const char *funcName, const char *fmt, ...);
extern const char g_LuaFmt_RegisterLocalPlayer[];

// =========================================================================
// TrafficPromotionArbiter (0x007A0050 .. 0x007A0D40)
// =========================================================================

class OnlinePlayerManagerBase {
public:
    OnlinePlayerManagerBase();
    virtual ~OnlinePlayerManagerBase();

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
    virtual ~TrafficPromotionArbiter();

    void SendOrEnqueueLocal(NetPromotionMsg *msg, uint32_t targetPlayerId);
    TrafficPromotionArbiter *ScalarDeletingDtor(uint8_t flags);
};

// =========================================================================
// Shared Virtual Base (models ICF-folded pure/base vtable 0x00EA5C30)
// =========================================================================

class INetBase {
public:
    virtual ~INetBase() {}
};

// =========================================================================
// NetReplicatedObject / TrafficEventNetObj / SNO
// =========================================================================

class NetComponent {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void vslot0C() = 0;
    virtual void SetNetId(int32_t netId) = 0;          // +0x10
    virtual void vslot14() = 0;
    virtual void SetIsLocal(bool8_t isLocal) = 0;      // +0x18

    NetReplicatedObject *m_owner; // +0x04
};

struct SNOInitTag {};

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
        , m_components(static_cast<const NoInitTag *>(0)) {
        m_isLocal = 1;
        m_migrationType = 1;
        m_netReplicaHandle = 0;
        m_components.InitEmpty();
    }

    __forceinline NetReplicatedObject(const SNOInitTag *)
        : INetBase()
        , m_components(static_cast<const NoInitTag *>(0)) {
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
    virtual void SetIsLocal(bool8_t isLocal); // +0x04
    virtual void SetNetId(int32_t netId);     // +0x08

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

    TrafficVehicleId GetTrafficIds() const;
    Vec4f GetPosition() const;
};

class SNO : public NetReplicatedObject, public ScriptedBufferContainer {
public:
    uint8_t             m_snoType;         // +0x60
    bool8_t             m_isInitialised;   // +0x61

    SNO();

    void SetInitialised();
    void OnBeforeDestroy();
    void UnpackUpdate(NetBitStream *stream);
    virtual void SetIsLocal(bool8_t isLocal);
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

#endif // DSF_SPIKE_TU20_NETWORK_EVENT_SNO_H
