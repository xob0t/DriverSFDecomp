#ifndef DSF_SPIKE_000F07DF_SNV_MGR_LEAVES_H
#define DSF_SPIKE_000F07DF_SNV_MGR_LEAVES_H

#include "common/dsf_base.h"
#include "network/NetBitStream.h"
#include "network/ObjPtrHandle.h"
#include "network/IsTrivialDtor.h"
#include "network/NetReplicatedBase.h"
#include "network/INetBase.h"
#include "network/MakeVec4f.h"
#include <stddef.h>

inline void * __cdecl operator new(size_t, void *p) {
    return p;
}

inline void __cdecl operator delete(void *, void *) {
}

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

template <typename T, int Capacity>
struct FixedPoolListTU20 : public PoolStorageBase<T, Capacity>, public PoolListBase<T> {
    typedef PoolNode<T> Node;

    __forceinline FixedPoolListTU20() : PoolStorageBase<T, Capacity>() {
        this->next = End();
        this->prev = End();
    }

    // Matches 0x007A29E0 (network_event_sno.cpp)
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
};

class GameVehicle {
public:
    void *m_vftable; // +0x00

    // Matched in game_vehicle_ext.cpp (0x008D2CC0, 0x008D2D70)
    void SetFlashColour(int32_t playerIndex, const Vec4f *color);
    void ResetFlashColour(int32_t playerIndex);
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

    // Primary vtable 0x00E2D2F0 (mirrors SnoSnvManagers.h; existing unresolved/matched slots only)
    virtual void SetIsLocal(bool8_t isLocal);
    virtual void SetNetId(int32_t netId);
    virtual bool8_t ShouldExcludeFromReplication(void *station, float distance) { (void)station; (void)distance; return 0; }
    virtual bool8_t ShouldReplicateToStation(void *station, float distance) { (void)station; (void)distance; return 0; }
    virtual void SetMigrationType(uint32_t migrationType);
    virtual int32_t PackUpdate(void *station, int32_t mode, NetBitStream *stream) = 0;
    virtual void UnpackUpdate(NetBitStream *stream) = 0;
    virtual bool8_t ShouldSerializeMode(int32_t mode, void *context) { (void)mode; (void)context; return 0; }
    virtual void PackInitialState(void *station, int32_t mode, NetBitStream *stream) = 0;
    virtual Vec4f GetPosition() const = 0;
    virtual void AttachComponent(ObjPtrHandle<NetComponent> comp);
    virtual void DetachComponent(ObjPtrHandle<NetComponent> comp);
    virtual ObjPtrHandle<NetComponent> GetComponentConst(int32_t compType) const { (void)compType; return ObjPtrHandle<NetComponent>(); }
    virtual ObjPtrHandle<NetComponent> GetComponent(int32_t compType);
};

struct SNVPeerSyncEntry {
    uint32_t peerId; // +0x00
    bool8_t  flag;   // +0x04
    uint8_t  pad[3]; // +0x05..+0x07
    uint32_t value;  // +0x08
};

struct SNVPeerSyncArray {
    SNVPeerSyncEntry entries[7];
};

class SNV : public NetReplicatedObject, public ScriptedBufferContainer {
public:
    GameVehicle      *m_gameVehicle;           // +0x60
    Mat44f            m_cachedTransform;       // +0x64
    Vec4f             m_cachedVelocity;        // +0xA4
    uint32_t          m_creationPulseTimeMs;   // +0xB4
    bool8_t           m_isScriptedOrLocalInit; // +0xB8
    bool8_t           m_isInitialised;         // +0xB9
    uint8_t           m_padBA[2];              // +0xBA..+0xBB
    TrafficVehicleId  m_trafficIds;            // +0xBC
    bool8_t           m_isScripted;            // +0xC4
    uint8_t           m_padC5[3];              // +0xC5..+0xC7
    uint32_t          m_fieldC8;               // +0xC8
    Vec4f             m_flashColour;           // +0xCC
    bool8_t           m_fieldDC;               // +0xDC
    uint8_t           m_padDD[3];              // +0xDD..+0xDF
    SNVPeerSyncArray  m_peerSyncStates;        // +0xE0
    bool8_t           m_field134;              // +0x134
    uint8_t           m_pad135[3];             // +0x135..+0x137

    SNV(const SNV &rhs);

    // Matched in sno_snv_managers.cpp (0x007A4170) & snv_vehicle.cpp (0x007A4290)
    void SetInitialised();
    ObjPtrHandle<GameVehicle> GetGameVehicle();

    // Virtual overrides: SetIsLocal matched (0x007A5080); others inline stubs to avoid new unresolved externals.
    virtual void SetIsLocal(bool8_t isLocal);
    virtual bool8_t ShouldExcludeFromReplication(void *station, float distance) { (void)station; (void)distance; return 0; }
    virtual bool8_t ShouldReplicateToStation(void *station, float distance) { (void)station; (void)distance; return 0; }
    virtual void SetMigrationType(uint32_t migrationType) { m_migrationType = migrationType; }
    virtual int32_t PackUpdate(void *station, int32_t mode, NetBitStream *stream) { (void)station; (void)mode; (void)stream; return 0; }
    virtual void UnpackUpdate(NetBitStream *stream) { (void)stream; }
    virtual bool8_t ShouldSerializeMode(int32_t mode, void *context) { (void)mode; (void)context; return 0; }
    virtual void PackInitialState(void *station, int32_t mode, NetBitStream *stream) { (void)station; (void)mode; (void)stream; }
    virtual Vec4f GetPosition() const { return MakeVec4f(0.0f, 0.0f, 0.0f, 0.0f); }
};

class NetObjectMgrBase : public INetBase {
public:
    uint32_t m_syncPriority;        // +0x04
    uint32_t m_field08;             // +0x08
    float    m_field0C;             // +0x0C
    uint8_t  m_netObjectTypeTag;    // +0x10
    uint8_t  m_field11;             // +0x11
    bool8_t  m_policyMatrixA[3][3]; // +0x12
    bool8_t  m_policyMatrixB[3][3]; // +0x1B

    virtual void RegisterWithSyncMgr() {}
};

class SNVMgr : public NetObjectMgrBase {
public:
    FixedPoolListTU20<SNV, 64> m_snvPoolList;              // +0x24 .. +0x5037
    bool8_t                    m_distanceMigrationEnabled; // +0x5038

    __forceinline SNV *FindRawById(int32_t snvId) {
        PoolNode<SNV> *it = m_snvPoolList.Begin();
        PoolNode<SNV> *end = m_snvPoolList.End();
        for (; it != end; it = it->next) {
            if (it->value.m_netId == snvId) {
                return &it->value;
            }
        }
        return 0;
    }

    __forceinline const SNV *FindRawByIdConst(int32_t snvId) const {
        const PoolNode<SNV> *it = m_snvPoolList.Begin();
        const PoolNode<SNV> *end = m_snvPoolList.End();
        for (; it != end; it = it->next) {
            if (it->value.m_netId == snvId) {
                return &it->value;
            }
        }
        return 0;
    }

    ObjPtrHandle<SNV> ResolveTrafficPromotionConflict(
        int32_t laneTrackId,
        int32_t vehicleIndex,
        bool8_t incomingIsScripted,
        uint32_t incomingSnvId,
        uint32_t incomingPulseMs,
        uint32_t *outResolution);
    bool8_t IsLocal(int32_t snvId) const;
    void SetFlashColour(uint32_t flashModeOrIdx, int32_t snvId, const Vec4f *rgbaColour);
    void ResetFlashColour(int32_t playerIndex, int32_t snvId);
    void SetSNVInitialised(int32_t snvId);
};

DSF_LAYOUT_ASSERT(sizeof(NetReplicatedObject) == 0x44, snv_leaves_nro_size);
DSF_LAYOUT_ASSERT(sizeof(SNVPeerSyncEntry) == 12, snv_leaves_peer_entry_size);
DSF_LAYOUT_ASSERT(sizeof(SNVPeerSyncArray) == 84, snv_leaves_peer_arr_size);
DSF_LAYOUT_ASSERT(sizeof(SNV) == 0x138, snv_leaves_snv_size);
DSF_LAYOUT_ASSERT(offsetof(SNV, m_gameVehicle) == 0x60, snv_leaves_game_vehicle);
DSF_LAYOUT_ASSERT(offsetof(SNV, m_cachedTransform) == 0x64, snv_leaves_transform);
DSF_LAYOUT_ASSERT(offsetof(SNV, m_cachedVelocity) == 0xA4, snv_leaves_velocity);
DSF_LAYOUT_ASSERT(offsetof(SNV, m_creationPulseTimeMs) == 0xB4, snv_leaves_pulse_ms);
DSF_LAYOUT_ASSERT(offsetof(SNV, m_isScriptedOrLocalInit) == 0xB8, snv_leaves_scripted_init);
DSF_LAYOUT_ASSERT(offsetof(SNV, m_isInitialised) == 0xB9, snv_leaves_init);
DSF_LAYOUT_ASSERT(offsetof(SNV, m_trafficIds) == 0xBC, snv_leaves_traffic_ids);
DSF_LAYOUT_ASSERT(offsetof(SNV, m_isScripted) == 0xC4, snv_leaves_scripted);
DSF_LAYOUT_ASSERT(offsetof(SNV, m_fieldC8) == 0xC8, snv_leaves_field_c8);
DSF_LAYOUT_ASSERT(offsetof(SNV, m_flashColour) == 0xCC, snv_leaves_flash_colour);
DSF_LAYOUT_ASSERT(offsetof(SNV, m_fieldDC) == 0xDC, snv_leaves_field_dc);
DSF_LAYOUT_ASSERT(offsetof(SNV, m_peerSyncStates) == 0xE0, snv_leaves_peer_sync);
DSF_LAYOUT_ASSERT(offsetof(SNV, m_field134) == 0x134, snv_leaves_field_134);
DSF_LAYOUT_ASSERT(sizeof(NetObjectMgrBase) == 0x24, snv_leaves_mgr_base_size);
DSF_LAYOUT_ASSERT(sizeof(SNVMgr) == 0x503C, snv_leaves_snvmgr_size);
DSF_LAYOUT_ASSERT(offsetof(SNVMgr, m_distanceMigrationEnabled) == 0x5038, snv_leaves_dist_mig);

#include "network/SNVEventSyncComponentMgr.h"

class SNVTransformSyncComponent {
public:
    uint8_t  m_pad_00[0x88];
    uint32_t m_lastRxTimestampMs;
    uint8_t  m_pad_8C[0x308];
    void    *m_kinematicState;

    dsf::ObjectHandle<void> GetKinematicState() const;
    uint32_t ClampPacketTimestamp(uint32_t incoming_time_ms) const;
};
DSF_LAYOUT_ASSERT(offsetof(SNVTransformSyncComponent, m_lastRxTimestampMs) == 0x88, SNVTransformSync_ts);
DSF_LAYOUT_ASSERT(offsetof(SNVTransformSyncComponent, m_kinematicState) == 0x394, SNVTransformSync_kin);

bool __cdecl SNVQuantizedDelta_ExceedsDeadzone(uint16_t qx, uint16_t qz);

#endif // DSF_SPIKE_000F07DF_SNV_MGR_LEAVES_H
