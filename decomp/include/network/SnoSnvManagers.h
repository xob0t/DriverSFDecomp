#ifndef DSF_SPIKE_TU20_SNO_SNV_MANAGERS_H
#define DSF_SPIKE_TU20_SNO_SNV_MANAGERS_H

#include "common/dsf_base.h"
#include "network/NetBitStream.h"
#include "network/ObjPtrHandle.h"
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

struct TrafficVehicleId {
    int32_t lane_track_id;
    int32_t vehicle_index;

    TrafficVehicleId() {}
    TrafficVehicleId(int32_t lane, int32_t veh) : lane_track_id(lane), vehicle_index(veh) {}

    __forceinline TrafficVehicleId &operator=(const TrafficVehicleId &rhs) {
        lane_track_id = rhs.lane_track_id;
        vehicle_index = rhs.vehicle_index;
        return *this;
    }

    __forceinline bool operator==(const TrafficVehicleId &other) const {
        return lane_track_id == other.lane_track_id && vehicle_index == other.vehicle_index;
    }
};

#include "common/ServiceSlotRef.h"

// =========================================================================
// Intrusive Fixed-Pool Doubly-Linked List
// =========================================================================

#include "network/NetReplicatedBase.h"

template <typename T> struct SnoPoolIter;

template <typename T, int Capacity>
struct FixedPoolListTU20 : public PoolStorageBase<T, Capacity>, public PoolListBase<T> {
    typedef PoolNode<T> Node;
    typedef SnoPoolIter<T> Iter;

    __forceinline FixedPoolListTU20() : PoolStorageBase<T, Capacity>() {
        this->next = End();
        this->prev = End();
    }

    FixedPoolListTU20(PoolNoInitTag tag);
    void InitEmpty();

    // External non-inline copy ctor (matches NetComponentList_CopyConstruct 0x007A29E0)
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
    __declspec(noinline) void PushBack(const T &val);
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

    void PushBackWithTail(Node *&tail, Node *end, const T &val);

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

// =========================================================================
// External Engine / Network / Vehicle / ScriptedBuffer Services
// =========================================================================

class ScriptedBuffer {
public:
    uint8_t m_pad_00[0xE8];

    ~ScriptedBuffer();
    void StartReading();
    void StopReading();
    void PopBytes(char *outBuf, uint32_t maxLen);
    bool8_t PopBoolean();
    float PopFloat();
    int8_t PopInt8();
    int16_t PopInt16();
    int32_t PopInt32();
    uint8_t PopUInt8();
    uint16_t PopUInt16();
    uint32_t PopUInt32();
};

// ScriptedBufferContainer provided by network/NetReplicatedBase.h

class PhysicsVehicle;

class GameVehicle {
public:
    void *m_vftable; // +0x00
    bool IsActive() const;
    ObjPtrHandle<const PhysicsVehicle> GetPhysicsVehicleConst() const;
};

class IOrphanage {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void vslot0C() = 0;
    virtual void vslot10() = 0;
    virtual void vslot14() = 0;
    virtual void vslot18() = 0;
    virtual void vslot1C() = 0;
    virtual void vslot20() = 0;
    virtual void vslot24() = 0;
    virtual void vslot28() = 0;
    virtual void vslot2C() = 0;
    virtual void vslot30() = 0;
    virtual void OnVehicleLocalityChanged(GameVehicle *vehicle, bool8_t isLocal) = 0; // +0x34
};

struct OrphanageService {
    IOrphanage *m_impl; // +0x00
};

#include "network/NetZSessionManager.h"

class OnlineSessionBaseManager {
public:
    uint8_t m_pad_00[0x3C];
    int32_t m_onlineSessionActive; // +0x3C
};

class NetObjectMgrBase;
class NetReplicatedObject;
class SNOMgr;
class SNVMgr;
class SNVPhysicsSyncComponent;
class SNVEventSyncComponent;

class SNVPhysicsSyncComponentMgr {
public:
    ~SNVPhysicsSyncComponentMgr();
    void UnregisterComponent(SNVPhysicsSyncComponent *comp);
};

class SNVEventSyncComponentMgr {
public:
    ~SNVEventSyncComponentMgr();
    void ReleaseComponent(SNVEventSyncComponent *comp);
};

class NetMsgBase;

class NetworkController {
public:
    void RegisterObjectManager(ObjPtrHandle<NetObjectMgrBase> mgr);
    void UnregisterObjectManager(uint8_t typeTag);
    void UnregisterObjectByPointer(NetReplicatedObject *obj);
    void DestroyObjectImmediate(NetReplicatedObject *obj);
    void DestroyObjectQueued(NetReplicatedObject *obj);
    void MigrateSNOToLocal(int32_t snoId);
    void CreateLocalObject(uint8_t typeTag, NetReplicatedObject *obj, bool8_t flag);
    void DBGSendMSG(void *packet, uint32_t reliability, uint32_t targetPlayerId);
    void DBGSendMSG(NetMsgBase *msg, int32_t flags, uint8_t targetPlayerId);
    void DBGSendMSG(const void *msg, bool reliable, uint8_t targetPlayer);
};

class Engine {
public:
    uint8_t                       m_pad_000[0x148];
    OrphanageService             *m_orphanageManager;            // +0x148
    uint8_t                       m_pad_14C[0x430];
    NetZSessionManager           *m_netzSessionManager;          // +0x57C
    uint8_t                       m_pad_580[0x08];
    NetworkController            *m_netzNetworkController;       // +0x588
    uint8_t                       m_pad_58C[0xA4];
    OnlineSessionBaseManager     *m_onlineSessionBaseManager;    // +0x630
    uint8_t                       m_pad_634[0x24];
    SNVMgr                       *m_snvManager;                  // +0x658
    SNOMgr                       *m_snoManager;                  // +0x65C
    uint8_t                       m_pad_660[0x164];
    SNVPhysicsSyncComponentMgr   *m_snvPhysicsSyncComponentMgr;  // +0x7C4
    SNVEventSyncComponentMgr     *m_snvEventSyncComponentMgr;    // +0x7C8

    static Engine *s_instance;
    static Engine * __cdecl GetSingleton();

    static __forceinline Engine *Get() {
        if (s_instance == 0) {
            s_instance = GetSingleton();
        }
        return s_instance;
    }

    static inline ServiceSlotRef<OnlineSessionBaseManager> GetOnlineSession() {
        ServiceSlotRef<OnlineSessionBaseManager> ref;
        ref.ptr = Get()->m_onlineSessionBaseManager;
        return ref;
    }

    static inline ServiceSlotRef<NetworkController> GetNetworkController() {
        ServiceSlotRef<NetworkController> ref;
        ref.ptr = Get()->m_netzNetworkController;
        return ref;
    }

    static inline ServiceSlotRef<SNVPhysicsSyncComponentMgr> GetPhysicsSyncComponentMgr() {
        ServiceSlotRef<SNVPhysicsSyncComponentMgr> ref;
        ref.ptr = Get()->m_snvPhysicsSyncComponentMgr;
        return ref;
    }

    static inline ServiceSlotRef<SNVEventSyncComponentMgr> GetEventSyncComponentMgr() {
        ServiceSlotRef<SNVEventSyncComponentMgr> ref;
        ref.ptr = Get()->m_snvEventSyncComponentMgr;
        return ref;
    }
};

extern void __cdecl CallLuaFunction(const char *funcName, const char *fmt, ...);

// =========================================================================
// Shared Virtual Base (ICF-folded base vtable 0x00EA5C30)
// =========================================================================

#include "network/INetBase.h"

// =========================================================================
// NetComponent / NetReplicatedObject / SNO / SNV
// =========================================================================

// NetComponent provided by network/NetReplicatedBase.h

class SNVPhysicsSyncComponent : public NetComponent {
public:
    void SwitchToRemoteKinematic();
};

class SNVEventSyncComponent : public NetComponent {
};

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

    NetReplicatedObject();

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

    // Primary table 0x00E2D2F0. NetComponent has a separate setter layout.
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
    virtual ObjPtrHandle<NetComponent> GetComponent(int32_t compType);                 // +0x38

    __forceinline void SetIsLocalInline(bool8_t isLocal) {
        m_isLocal = isLocal;
        PoolNode<NetComponent *> *end = m_components.End();
        for (PoolNode<NetComponent *> *it = m_components.Begin(); it != end; it = it->next) {
            it->value->SetIsLocal(isLocal);
        }
    }
};

class SNO : public NetReplicatedObject, public ScriptedBufferContainer {
public:
    uint8_t m_snoType;       // +0x60
    bool8_t m_isInitialised; // +0x61
    uint8_t m_pad62[2];

    SNO();
    __declspec(noinline) SNO(const SNO &rhs);

    // Primary table 0x00E2D488 inherits SetNetId and SetMigrationType.
    virtual void SetIsLocal(bool8_t isLocal);
    virtual bool8_t ShouldExcludeFromReplication(void *station, float distance) { return 0; }
    virtual bool8_t ShouldReplicateToStation(void *station, float distance) { return 1; }
    virtual int32_t PackUpdate(void *station, int32_t mode, NetBitStream *stream);
    virtual void UnpackUpdate(NetBitStream *stream);
    virtual bool8_t ShouldSerializeMode(int32_t mode, void *context) { return 0; }
    virtual void PackInitialState(void *station, int32_t mode, NetBitStream *stream) {}
    virtual Vec4f GetPosition() const;

    void SetInitialised();
    void OnBeforeDestroy();
};

struct SNVPeerSyncEntry {
    uint32_t peerId;     // +0x00
    bool8_t  flag;       // +0x04
    uint8_t  pad[3];
    uint32_t value;      // +0x08
};

class SNV : public NetReplicatedObject, public ScriptedBufferContainer {
public:
    GameVehicle      *m_gameVehicle;            // +0x60
    Mat44f            m_cachedTransform;        // +0x64
    Vec4f             m_cachedVelocity;         // +0xA4
    uint32_t          m_creationPulseTimeMs;    // +0xB4
    bool8_t           m_isScriptedOrLocalInit;  // +0xB8
    bool8_t           m_isInitialised;          // +0xB9
    uint8_t           m_padBA[2];
    TrafficVehicleId  m_trafficIds;             // +0xBC
    bool8_t           m_isScripted;             // +0xC4
    uint8_t           m_padC5[7];
    Vec4f             m_flashColour;            // +0xCC
    uint32_t          m_fieldDC;                // +0xDC
    SNVPeerSyncEntry  m_peerSyncStates[7];      // +0xE0
    uint32_t          m_field134;               // +0x134

    __forceinline TrafficVehicleId GetTrafficIds() const {
        return m_trafficIds;
    }

    __forceinline void SetTrafficIds(TrafficVehicleId ids) {
        m_trafficIds = ids;
    }

    void SetInitialised();
    void SetScriptedState(bool8_t isScripted);
    void ResetPeerSyncStates();
    void RecordPeerSyncState(uint32_t peerId, bool8_t flag, uint32_t value);
    bool8_t HasPeerSyncStateChanged(uint32_t peerId, bool8_t flag, uint32_t value) const;

    ObjPtrHandle<GameVehicle> GetGameVehicle();

    ObjPtrHandle<const GameVehicle> GetGameVehicleConst() const;
    ObjPtrHandle<SNVPhysicsSyncComponent> GetPhysicsSyncComponent();
    ObjPtrHandle<SNVEventSyncComponent> GetEventSyncComponent();
    __declspec(noinline) void DetachAndReleaseComponents();
    virtual void SetIsLocal(bool8_t isLocal);
    virtual bool8_t ShouldExcludeFromReplication(void *station, float distance);
    virtual bool8_t ShouldReplicateToStation(void *station, float distance);
    virtual void SetMigrationType(uint32_t migrationType);
    virtual int32_t PackUpdate(void *station, int32_t mode, NetBitStream *stream);
    virtual void UnpackUpdate(NetBitStream *stream);
    virtual bool8_t ShouldSerializeMode(int32_t mode, void *context);
    virtual void PackInitialState(void *station, int32_t mode, NetBitStream *stream);
    virtual Vec4f GetPosition() const;
};

// =========================================================================
// NetObjectMgrBase / SNOMgr / SNVMgr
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
    virtual void RegisterWithSyncMgr() {} // +0x04
};

class SNOMgr : public NetObjectMgrBase {
public:
    FixedPoolListTU20<SNO, 100> m_snoPoolList; // +0x24 .. +0x2A68

    SNOMgr();
    __declspec(noinline) virtual ~SNOMgr();

    __declspec(noinline) virtual void RegisterWithSyncMgr();

    ObjPtrHandle<SNO> FindById(int32_t snoId);
    bool8_t IsLocal(int32_t snoId);
    void SetMigrationType(int32_t snoId, uint32_t migrationType);

    void StartReading(int32_t snoId, uint8_t bufferIdx);
    void StopReading(int32_t snoId, uint8_t bufferIdx);
    void PopString(int32_t snoId, uint8_t bufferIdx, char *outBuf, uint32_t maxLen);
    bool8_t PopBoolean(int32_t snoId, uint8_t bufferIdx);
    float PopFloat(int32_t snoId, uint8_t bufferIdx);
    int8_t PopInteger8(int32_t snoId, uint8_t bufferIdx);
    int16_t PopInteger16(int32_t snoId, uint8_t bufferIdx);
    int32_t PopInteger32(int32_t snoId, uint8_t bufferIdx);
    uint8_t PopUInteger8(int32_t snoId, uint8_t bufferIdx);
    uint16_t PopUInteger16(int32_t snoId, uint8_t bufferIdx);
    uint32_t PopUInteger32(int32_t snoId, uint8_t bufferIdx);

    void SetSNOInitialised(int32_t snoId);
    __declspec(noinline) void RemoveAndFreeNode(SNO *sno);
    __declspec(noinline) void DestroyOnNetwork(ObjPtrHandle<SNO> sno, int32_t destroyMode);
    void MigrateToLocal(int32_t snoId);
    void ClearAll(bool8_t unused);
    void DeleteSNO(int32_t snoId);
    ObjPtrHandle<SNO> CreateSNO(uint8_t snoType, NetBitStream *stream, int32_t isRemote, bool8_t flag);
    ObjPtrHandle<SNO> CreateRemoteSNOFromStream(NetBitStream *stream, uint32_t unused);
    static SNOMgr * __cdecl CreateInstance();
    SNOMgr *ScalarDeletingDtor(uint8_t flags);

    __forceinline SNO *FindRawById(int32_t snoId) {
        PoolNode<SNO> *end = m_snoPoolList.End();
        for (PoolNode<SNO> *it = m_snoPoolList.Begin(); it != end; it = it->next) {
            if (it->value.m_netId == snoId) {
                return &it->value;
            }
        }
        return 0;
    }
};

class SNVMgr : public NetObjectMgrBase {
public:
    FixedPoolListTU20<SNV, 64> m_snvPoolList;              // +0x24 .. +0x5038
    bool8_t                    m_distanceMigrationEnabled; // +0x5038

    void PreRenderInterpolate(float dt);
    void DetachAllComponents();
    void SetTrafficSourceIds(ObjPtrHandle<SNV> snv, TrafficVehicleId ids);
    ObjPtrHandle<SNV> FindById(int32_t snvId);
    ObjPtrHandle<SNV> FindByGameVehicle(ObjPtrHandle<GameVehicle> gameVehicle);
    ObjPtrHandle<SNV> FindByPhysicsVehicle(ObjPtrHandle<const PhysicsVehicle> physicsVehicle);
    ObjPtrHandle<SNV> FindByTrafficId(TrafficVehicleId ids);
};

class QuazalStreamStub {
public:
    bool8_t ReturnFalseStub(void *a, void *b);
};

// Compile-time layout assertions
typedef char assert_sizeof_SNO[(sizeof(SNO) == 0x64) ? 1 : -1];
typedef char assert_sizeof_SNOMgr[(sizeof(SNOMgr) == 0x2A68) ? 1 : -1];
typedef char assert_sizeof_SNV[(sizeof(SNV) == 0x138) ? 1 : -1];
typedef char assert_offsetof_SNV_sentinel[(offsetof(SNVMgr, m_distanceMigrationEnabled) == 0x5038) ? 1 : -1];

#define DSF_SNO_SNV_MGRS_STATIC_ASSERT(cond, name) typedef char dsf_sno_snv_mgrs_sa_##name[(cond) ? 1 : -1]
DSF_SNO_SNV_MGRS_STATIC_ASSERT(sizeof(NetReplicatedObject) == 0x44, NetReplicatedObject_size);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(sizeof(SNO) == 0x64, SNO_size);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(sizeof(SNVPeerSyncEntry) == 12, SNVPeerSyncEntry_size);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(offsetof(SNVPeerSyncEntry, peerId) == 0, SNVPeerSyncEntry_peerId);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(offsetof(SNVPeerSyncEntry, flag) == 4, SNVPeerSyncEntry_flag);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(offsetof(SNVPeerSyncEntry, value) == 8, SNVPeerSyncEntry_value);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(sizeof(SNV) == 0x138, SNV_size);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(sizeof(NetObjectMgrBase) == 0x24, NetObjectMgrBase_size);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(sizeof(SNOMgr) == 0x2A68, SNOMgr_size);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(offsetof(NetZSessionManager, m_bShuttingDown) == 0x179, NetZSessionManager_m_bShuttingDown);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(offsetof(OnlineSessionBaseManager, m_onlineSessionActive) == 0x3C, OnlineSessionBaseManager_m_onlineSessionActive);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(offsetof(Engine, m_orphanageManager) == 0x148, Engine_m_orphanageManager);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(offsetof(Engine, m_netzSessionManager) == 0x57C, Engine_m_netzSessionManager);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(offsetof(Engine, m_netzNetworkController) == 0x588, Engine_m_netzNetworkController);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(offsetof(Engine, m_onlineSessionBaseManager) == 0x630, Engine_m_onlineSessionBaseManager);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(offsetof(Engine, m_snvManager) == 0x658, Engine_m_snvManager);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(offsetof(Engine, m_snoManager) == 0x65C, Engine_m_snoManager);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(offsetof(Engine, m_snvPhysicsSyncComponentMgr) == 0x7C4, Engine_m_snvPhysicsSyncComponentMgr);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(offsetof(Engine, m_snvEventSyncComponentMgr) == 0x7C8, Engine_m_snvEventSyncComponentMgr);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(sizeof(SNVMgr) == 0x503C, SNVMgr_size);
DSF_SNO_SNV_MGRS_STATIC_ASSERT(sizeof(ScriptedBuffer) == 0xE8, ScriptedBuffer_size);
#undef DSF_SNO_SNV_MGRS_STATIC_ASSERT

#endif // DSF_SPIKE_TU20_SNO_SNV_MANAGERS_H
