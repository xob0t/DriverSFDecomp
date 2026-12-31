#ifndef DSF_NETWORK_SNV_EVENT_SYNC_COMPONENT_MGR_H
#define DSF_NETWORK_SNV_EVENT_SYNC_COMPONENT_MGR_H

#include "common/dsf_base.h"
#include "network/NetReplicatedBase.h"

class GameVehicle;
class SNVEventSyncComponent;

class INetSyncComponent {
public:
    virtual void VSlot00() = 0;
    ~INetSyncComponent() {}
};

class SNVSyncComponentBase : public INetSyncComponent {
public:
    void    *m_ownerStation;
    int32_t  m_snvId;
    uint32_t m_componentType;
    uint32_t m_isEnabled;
    bool8_t  m_isLocal;

    __forceinline SNVSyncComponentBase()
        : m_ownerStation(0)
        , m_snvId(0)
        , m_componentType(0)
        , m_isEnabled(0)
        , m_isLocal(1) {}
};

class SNVDamageEventComponent : public SNVSyncComponentBase {
public:
    uint32_t     m_lastSendTimeMs;
    float        m_pendingDamageDelta;
    uint32_t     m_lastAttackerSnvId;
    GameVehicle *m_gameVehicle;

    SNVDamageEventComponent();
    virtual void VSlot00() {}

    void AccumulateDamage(float damage_delta, uint32_t attacker_snv_id);
    static int32_t __cdecl GetPacketByteSize(const void *bitstream, int32_t snapshot_kind);
};
DSF_LAYOUT_ASSERT(sizeof(SNVDamageEventComponent) == 0x28, SNVDamageEventComponent_size);

template <typename T>
struct SnvPoolListDestructorBase {
    PoolNode<T> *prev;
    PoolNode<T> *next;

    __forceinline ~SnvPoolListDestructorBase() {
        const void *end = this;
        for (PoolNode<T> *it = next; it != end; it = it->next) {
            it->value.T::~T();
        }
    }
};

class SNVEventSyncComponentMgr : public PoolStorageBase<SNVDamageEventComponent, 64>,
                                 public SnvPoolListDestructorBase<SNVDamageEventComponent> {
public:
    ~SNVEventSyncComponentMgr();
    void ReleaseComponent(SNVEventSyncComponent *comp);
    dsf::ObjectHandle<SNVDamageEventComponent> FindByGameVehicle(const GameVehicle *gv);
};
DSF_LAYOUT_ASSERT(sizeof(SNVEventSyncComponentMgr) == 0xC14, SNVEventSyncComponentMgr_size);

#endif // DSF_NETWORK_SNV_EVENT_SYNC_COMPONENT_MGR_H
