#include "network/SnoSnvManagers.h"
#include "network/MakeVec4f.h"

// FUNCTION: DRIVER 0x007A1060
void NetReplicatedObject::SetMigrationType(uint32_t migrationType) {
    m_migrationType = migrationType;
}

// FUNCTION: DRIVER 0x007A1190
void NetReplicatedObject::AttachComponent(ObjPtrHandle<NetComponent> component) {
    component.ptr->SetNetId(m_netId);
    component.ptr->m_owner = this;
    component.ptr->SetIsLocal(m_isLocal);
    m_components.PushBackInline(component.ptr);
}

// FUNCTION: DRIVER 0x007A2F20
Vec4f SNO::GetPosition() const {
    return MakeVec4f(0.0f, 0.0f, 0.0f, 1.0f);
}

// =========================================================================
// SNOMgr Lookup, State & SNO Reader API
// =========================================================================

// FUNCTION: DRIVER 0x007A3320
ObjPtrHandle<SNO> SNOMgr::FindById(int32_t snoId) {
    PoolNode<SNO> *end = m_snoPoolList.End();
    for (PoolNode<SNO> *it = m_snoPoolList.Begin(); it != end; it = it->next) {
        if (it->value.m_netId == snoId) {
            return ObjPtrHandle<SNO>(&it->value);
        }
    }
    return ObjPtrHandle<SNO>(0);
}

// FUNCTION: DRIVER 0x007A3360
bool8_t SNOMgr::IsLocal(int32_t snoId) {
    bool8_t result = 0;
    SNO *sno = FindRawById(snoId);
    if (sno != 0) {
        result = sno->m_isLocal;
    }
    return result;
}

// FUNCTION: DRIVER 0x007A33A0
void SNOMgr::SetMigrationType(int32_t snoId, uint32_t migrationType) {
    SNO *sno = FindRawById(snoId);
    if (sno != 0) {
        sno->SetMigrationType(migrationType);
    }
}

// FUNCTION: DRIVER 0x007A3450
void SNOMgr::StartReading(int32_t snoId, uint8_t bufferIdx) {
    SNO *sno = FindRawById(snoId);
    ScriptedBuffer *buf;
    sno->GetBuffer(buf, bufferIdx);
    buf->StartReading();
}

// FUNCTION: DRIVER 0x007A34A0
void SNOMgr::StopReading(int32_t snoId, uint8_t bufferIdx) {
    SNO *sno = FindRawById(snoId);
    ScriptedBuffer *buf;
    sno->GetBuffer(buf, bufferIdx);
    buf->StopReading();
}

// FUNCTION: DRIVER 0x007A34F0
void SNOMgr::PopString(int32_t snoId, uint8_t bufferIdx, char *outBuf, uint32_t maxLen) {
    SNO *sno = FindRawById(snoId);
    ScriptedBuffer *buf;
    sno->GetBuffer(buf, bufferIdx);
    buf->PopBytes(outBuf, maxLen);
}

// FUNCTION: DRIVER 0x007A3540
bool8_t SNOMgr::PopBoolean(int32_t snoId, uint8_t bufferIdx) {
    SNO *sno = FindRawById(snoId);
    ScriptedBuffer *buf;
    sno->GetBuffer(buf, bufferIdx);
    return buf->PopBoolean();
}

// FUNCTION: DRIVER 0x007A3590
float SNOMgr::PopFloat(int32_t snoId, uint8_t bufferIdx) {
    SNO *sno = FindRawById(snoId);
    ScriptedBuffer *buf;
    sno->GetBuffer(buf, bufferIdx);
    return buf->PopFloat();
}

// FUNCTION: DRIVER 0x007A35E0
int8_t SNOMgr::PopInteger8(int32_t snoId, uint8_t bufferIdx) {
    SNO *sno = FindRawById(snoId);
    ScriptedBuffer *buf;
    sno->GetBuffer(buf, bufferIdx);
    return buf->PopInt8();
}

// FUNCTION: DRIVER 0x007A3630
int16_t SNOMgr::PopInteger16(int32_t snoId, uint8_t bufferIdx) {
    SNO *sno = FindRawById(snoId);
    ScriptedBuffer *buf;
    sno->GetBuffer(buf, bufferIdx);
    return buf->PopInt16();
}

// FUNCTION: DRIVER 0x007A3680
int32_t SNOMgr::PopInteger32(int32_t snoId, uint8_t bufferIdx) {
    SNO *sno = FindRawById(snoId);
    ScriptedBuffer *buf;
    sno->GetBuffer(buf, bufferIdx);
    return buf->PopInt32();
}

// FUNCTION: DRIVER 0x007A3720
uint8_t SNOMgr::PopUInteger8(int32_t snoId, uint8_t bufferIdx) {
    SNO *sno = FindRawById(snoId);
    ScriptedBuffer *buf;
    sno->GetBuffer(buf, bufferIdx);
    return buf->PopUInt8();
}

// FUNCTION: DRIVER 0x007A3770
uint16_t SNOMgr::PopUInteger16(int32_t snoId, uint8_t bufferIdx) {
    SNO *sno = FindRawById(snoId);
    ScriptedBuffer *buf;
    sno->GetBuffer(buf, bufferIdx);
    return buf->PopUInt16();
}

// FUNCTION: DRIVER 0x007A37C0
uint32_t SNOMgr::PopUInteger32(int32_t snoId, uint8_t bufferIdx) {
    SNO *sno = FindRawById(snoId);
    ScriptedBuffer *buf;
    sno->GetBuffer(buf, bufferIdx);
    return buf->PopUInt32();
}

// FUNCTION: DRIVER 0x007A3860
void SNOMgr::SetSNOInitialised(int32_t snoId) {
    FindRawById(snoId)->SetInitialised();
}

// =========================================================================
// SNOMgr Lifecycle & Object Management
// =========================================================================

// FUNCTION: DRIVER 0x007A38A0
void SNOMgr::RemoveAndFreeNode(SNO *sno) {
    int32_t targetId = sno->m_netId;
    sno->OnBeforeDestroy();
    PoolNode<SNO> *end = m_snoPoolList.End();
    for (PoolNode<SNO> *it = m_snoPoolList.Begin(); it != end; it = it->next) {
        if (it->value.m_netId == targetId) {
            m_snoPoolList.FreeNode(it);
            return;
        }
    }
}

// FUNCTION: DRIVER 0x007A3900
SNOMgr::SNOMgr()
    : NetObjectMgrBase()
    , m_snoPoolList() {
    static_cast<NetObjectMgrBase *>(this)->RegisterWithSyncMgr();
}

// FUNCTION: DRIVER 0x007A3940 SIZE 0x60
SNOMgr::~SNOMgr() {
    Engine::Get()->m_netzNetworkController->UnregisterObjectManager(4);
}

static __forceinline void DestroySNOOnNetworkInline(ObjPtrHandle<SNO> sno, int32_t destroyMode) {
    if (destroyMode == 1) {
        Engine::GetNetworkController().ptr->UnregisterObjectByPointer(sno.ptr);
        return;
    }
    Engine::GetNetworkController().ptr->DestroyObjectQueued(sno.ptr);
}

// FUNCTION: DRIVER 0x007A3A70
void SNOMgr::DestroyOnNetwork(ObjPtrHandle<SNO> sno, int32_t destroyMode) {
    if (destroyMode == 1) {
        Engine::GetNetworkController().ptr->UnregisterObjectByPointer(sno.ptr);
        return;
    }
    Engine::GetNetworkController().ptr->DestroyObjectQueued(sno.ptr);
}

// FUNCTION: DRIVER 0x007A3AC0
void SNOMgr::MigrateToLocal(int32_t snoId) {
    if (Engine::GetOnlineSession().ptr->m_onlineSessionActive != 0) {
        Engine::GetNetworkController().ptr->MigrateSNOToLocal(snoId);
    }
}

// FUNCTION: DRIVER 0x007A3B50
void SNOMgr::RegisterWithSyncMgr() {
    m_netObjectTypeTag = 4;
    m_syncPriority = 2;
    m_field08 = 0;
    m_field0C = 0.0f;
    Engine::Get()->m_netzNetworkController->RegisterObjectManager(ObjPtrHandle<NetObjectMgrBase>(this));
    m_field11 = 1;
    m_policyMatrixB[0][1] = 1;
    m_policyMatrixA[0][1] = 0;
}

// FUNCTION: DRIVER 0x007A3E00
void SNOMgr::ClearAll(bool8_t) {
    while (m_snoPoolList.active_count != 0) {
        SNO *sno = &m_snoPoolList.Begin()->value;
        DestroySNOOnNetworkInline(ObjPtrHandle<SNO>(sno), 1);
        RemoveAndFreeNode(sno);
    }
}

// FUNCTION: DRIVER 0x007A3E50
void SNOMgr::DeleteSNO(int32_t snoId) {
    SNO *sno = FindRawById(snoId);
    Engine *eng = Engine::Get();
    eng = Engine::Get();
    NetZSessionManager *sessionMgr = eng->m_netzSessionManager;
    if (sno->m_isLocal != 0) {
        if (sessionMgr->m_bShuttingDown != 0) {
            DestroyOnNetwork(ObjPtrHandle<SNO>(sno), 1);
        } else {
            DestroyOnNetwork(ObjPtrHandle<SNO>(sno), 0);
        }
    }
    RemoveAndFreeNode(sno);
}

static __forceinline void RegisterLocalSNOOnNetwork(ObjPtrHandle<SNO> sno, bool8_t flag) {
    Engine::GetNetworkController().ptr->CreateLocalObject(4, sno.ptr, flag);
}

// FUNCTION: DRIVER 0x007A3ED0
ObjPtrHandle<SNO> SNOMgr::CreateSNO(uint8_t snoType, NetBitStream *stream, int32_t isRemote, bool8_t flag) {
    SNO tmp;
    tmp.m_snoType = snoType;
    m_snoPoolList.PushBack(tmp);
    ObjPtrHandle<SNO> result(&m_snoPoolList.prev->value);
    if (stream != 0) {
        result.ptr->DeserializeAllSlots(stream);
    }
    if (isRemote == 0) {
        RegisterLocalSNOOnNetwork(result, flag);
    }
    return result;
}

// FUNCTION: DRIVER 0x007A3F60
ObjPtrHandle<SNO> SNOMgr::CreateRemoteSNOFromStream(NetBitStream *stream, uint32_t) {
    uint8_t snoType = stream->ReadUInt8();
    SNOMgr *mgr = Engine::Get()->m_snoManager;
    SNO *inserted;
    {
        SNO tmp;
        tmp.m_snoType = snoType;
        mgr->m_snoPoolList.PushBack(tmp);
        inserted = &mgr->m_snoPoolList.prev->value;
        if (stream != 0) {
            inserted->DeserializeAllSlots(stream);
        }
    }
    return ObjPtrHandle<SNO>(inserted);
}

// FUNCTION: DRIVER 0x007A3FE0
SNOMgr * __cdecl SNOMgr::CreateInstance() {
    return new SNOMgr();
}

// FUNCTION: DRIVER 0x007A4040
SNOMgr *SNOMgr::ScalarDeletingDtor(uint8_t flags) {
    this->SNOMgr::~SNOMgr();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007A4060
SNO::SNO(const SNO &rhs)
    : NetReplicatedObject(rhs)
    , ScriptedBufferContainer(rhs)
    , m_snoType(rhs.m_snoType)
    , m_isInitialised(rhs.m_isInitialised) {
}

// FUNCTION: DRIVER 0x007A4110
template <>
void FixedPoolListTU20<SNO, 100>::PushBack(const SNO &val) {
    PushBackInline(val);
}

// =========================================================================
// SNV Methods
// =========================================================================

// FUNCTION: DRIVER 0x007A4170
void SNV::SetInitialised() {
    m_isInitialised = 1;
}

// FUNCTION: DRIVER 0x007A4180
void SNV::SetScriptedState(bool8_t isScripted) {
    m_isScripted = isScripted;
}

// FUNCTION: DRIVER 0x007A4190
void SNV::ResetPeerSyncStates() {
    for (int32_t i = 0; i < 7; ++i) {
        m_peerSyncStates[i].peerId = 0xFFFFFFFFu;
        m_peerSyncStates[i].flag = 0;
        m_peerSyncStates[i].value = 0xFFFFFFFFu;
    }
}

// FUNCTION: DRIVER 0x007A41C0
void SNV::RecordPeerSyncState(uint32_t peerId, bool8_t flag, uint32_t value) {
    for (uint32_t i = 0; i < 7; ++i) {
        if (m_peerSyncStates[i].peerId == peerId) {
            m_peerSyncStates[i].flag = flag;
            m_peerSyncStates[i].value = value;
            return;
        }
    }
    for (uint32_t i = 0; i < 7; ++i) {
        if (m_peerSyncStates[i].peerId == 0xFFFFFFFFu) {
            m_peerSyncStates[i].flag = flag;
            m_peerSyncStates[i].peerId = peerId;
            m_peerSyncStates[i].value = value;
            return;
        }
    }
}

// FUNCTION: DRIVER 0x007A4240
bool8_t SNV::HasPeerSyncStateChanged(uint32_t peerId, bool8_t flag, uint32_t value) const {
    bool8_t changed = 0;
    for (uint32_t i = 0; i < 7; ++i) {
        if (m_peerSyncStates[i].peerId == peerId) {
            if (m_peerSyncStates[i].flag != flag || m_peerSyncStates[i].value != value) {
                changed = 1;
            }
            return changed;
        }
    }
    return 1;
}

// FUNCTION: DRIVER 0x007A4300
ObjPtrHandle<const GameVehicle> SNV::GetGameVehicleConst() const {
    return ObjPtrHandle<const GameVehicle>(m_gameVehicle);
}

// FUNCTION: DRIVER 0x007A4310
ObjPtrHandle<SNVPhysicsSyncComponent> SNV::GetPhysicsSyncComponent() {
    return ObjPtrHandle<SNVPhysicsSyncComponent>(static_cast<SNVPhysicsSyncComponent *>(GetComponent(1).ptr));
}

// FUNCTION: DRIVER 0x007A4350
ObjPtrHandle<SNVEventSyncComponent> SNV::GetEventSyncComponent() {
    return ObjPtrHandle<SNVEventSyncComponent>(static_cast<SNVEventSyncComponent *>(GetComponent(2).ptr));
}

// FUNCTION: DRIVER 0x007A4670
void SNV::DetachAndReleaseComponents() {
    SNVPhysicsSyncComponent *phys = static_cast<SNVPhysicsSyncComponent *>(GetComponent(1).ptr);
    if (phys != 0) {
        DetachComponent(ObjPtrHandle<NetComponent>(phys));
        Engine::GetPhysicsSyncComponentMgr().ptr->UnregisterComponent(phys);
    }
    SNVEventSyncComponent *evt = static_cast<SNVEventSyncComponent *>(GetComponent(2).ptr);
    if (evt != 0) {
        DetachComponent(ObjPtrHandle<NetComponent>(evt));
        Engine::GetEventSyncComponentMgr().ptr->ReleaseComponent(evt);
    }
}

// FUNCTION: DRIVER 0x007A5080
void SNV::SetIsLocal(bool8_t isLocal) {
    SetIsLocalInline(isLocal);
    if (m_isInitialised != 0) {
        if (m_isScripted != 0) {
            CallLuaFunction("setIsLocal", g_LuaFmt_RegisterRemotePlayer, m_netId, isLocal);
        } else {
            IOrphanage *orph = Engine::Get()->m_orphanageManager->m_impl;
            GameVehicle *gv = *const_cast<GameVehicle * volatile *>(&m_gameVehicle);
            orph->OnVehicleLocalityChanged(gv, isLocal);
        }
    }
    if (m_gameVehicle != 0 && isLocal == 0) {
        static_cast<SNVPhysicsSyncComponent *>(GetComponent(1).ptr)->SwitchToRemoteKinematic();
    }
    ResetPeerSyncStates();
}

// FUNCTION: DRIVER 0x007A5170
bool8_t QuazalStreamStub::ReturnFalseStub(void *, void *) {
    return 0;
}

// =========================================================================
// SNVMgr Methods
// =========================================================================

// FUNCTION: DRIVER 0x007A52D0
void SNVMgr::PreRenderInterpolate(float) {
}

// FUNCTION: DRIVER 0x007A52E0
void SNVMgr::DetachAllComponents() {
    PoolNode<SNV> *end = m_snvPoolList.End();
    for (PoolNode<SNV> *it = m_snvPoolList.Begin(); it != end; it = it->next) {
        it->value.DetachAndReleaseComponents();
    }
}

// FUNCTION: DRIVER 0x007A5310
void SNVMgr::SetTrafficSourceIds(ObjPtrHandle<SNV> snv, TrafficVehicleId ids) {
    snv.ptr->SetTrafficIds(ids);
}

// FUNCTION: DRIVER 0x007A54D0
ObjPtrHandle<SNV> SNVMgr::FindById(int32_t snvId) {
    PoolNode<SNV> *it = m_snvPoolList.Begin();
    PoolNode<SNV> *end = m_snvPoolList.End();
    for (; it != end; it = it->next) {
        if (it->value.m_netId == snvId) {
            return ObjPtrHandle<SNV>(&it->value);
        }
    }
    return ObjPtrHandle<SNV>(0);
}

// FUNCTION: DRIVER 0x007A5560
ObjPtrHandle<SNV> SNVMgr::FindByGameVehicle(ObjPtrHandle<GameVehicle> gameVehicle) {
    PoolNode<SNV> *end = m_snvPoolList.End();
    for (PoolNode<SNV> *it = m_snvPoolList.Begin(); it != end; it = it->next) {
        if (it->value.GetGameVehicle().ptr == gameVehicle.ptr) {
            return ObjPtrHandle<SNV>(&it->value);
        }
    }
    return ObjPtrHandle<SNV>(0);
}

// FUNCTION: DRIVER 0x007A55B0
ObjPtrHandle<SNV> SNVMgr::FindByPhysicsVehicle(ObjPtrHandle<const PhysicsVehicle> physicsVehicle) {
    PoolNode<SNV> *end = m_snvPoolList.End();
    for (PoolNode<SNV> *it = m_snvPoolList.Begin(); it != end; it = it->next) {
        GameVehicle *gv = it->value.GetGameVehicle().ptr;
        if (gv != 0 && gv->IsActive() != 0) {
            ObjPtrHandle<const PhysicsVehicle> pv = gv->GetPhysicsVehicleConst();
            if (pv.ptr != 0 && pv.ptr == physicsVehicle.ptr) {
                return ObjPtrHandle<SNV>(&it->value);
            }
        }
    }
    return ObjPtrHandle<SNV>(0);
}

// FUNCTION: DRIVER 0x007A5630 SIZE 0x5A
ObjPtrHandle<SNV> SNVMgr::FindByTrafficId(TrafficVehicleId ids) {
    PoolNode<SNV> *end = m_snvPoolList.End();
    for (PoolNode<SNV> *it = m_snvPoolList.Begin(); it != end; it = it->next) {
        if (ids == it->value.GetTrafficIds()) {
            return ObjPtrHandle<SNV>(&it->value);
        }
    }
    return ObjPtrHandle<SNV>(0);
}
