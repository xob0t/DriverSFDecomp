#include "network/NetworkEventSNO.h"
#include "network/TrafficNoMansLand.h"

// =========================================================================
// TrafficPromotionArbiter
// =========================================================================

// FUNCTION: DRIVER 0x007A0050
TrafficPromotionArbiter::TrafficPromotionArbiter()
    : OnlinePlayerManagerBase()
    , m_hostPendingPromotions()
    , m_clientCooldownRequests()
    , m_localLoopbackMsgPool() {
}

// FUNCTION: DRIVER 0x007A02A0
void TrafficPromotionArbiter::SendOrEnqueueLocal(NetPromotionMsg *msg, uint32_t targetPlayerId) {
    if (static_cast<uint8_t>(targetPlayerId) == m_localPlayerIds[0]) {
        LoopbackMsgEntry entry;
        uint32_t ts = Engine::Get()->m_networkClock->m_simTimeMs;
        NetPromotionMsg *m = *const_cast<NetPromotionMsg * volatile *>(&msg);
        entry.timestamp_ms = ts;
        m->Serialize(entry.payload);
        m_localLoopbackMsgPool.PushBack(entry);
        return;
    }
    Engine *eng = Engine::Get();
    void *m = msg;
    NetworkController *nc = eng->m_netzNetworkController;
    nc->DBGSendMSG(m, 1, targetPlayerId);
}

// FUNCTION: DRIVER 0x007A0CE0
template <>
void FixedPoolListTU20<LoopbackMsgEntry, 10>::PushBack(const LoopbackMsgEntry &val) {
    PushBackInline(val);
}

// FUNCTION: DRIVER 0x007A0D40
TrafficPromotionArbiter *TrafficPromotionArbiter::ScalarDeletingDtor(uint8_t flags) {
    this->TrafficPromotionArbiter::~TrafficPromotionArbiter();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// =========================================================================
// TrafficEventNetObj / NetReplicatedObject
// =========================================================================

// FUNCTION: DRIVER 0x007A0D90
void TrafficEventNetObj::SetTrafficIds(const TrafficVehicleId &ids, bool8_t isNoMansLand) {
    m_trafficIds.lane_track_id = ids.lane_track_id;
    m_trafficIds.vehicle_index = ids.vehicle_index;
    m_isNoMansLand = isNoMansLand;
}

// FUNCTION: DRIVER 0x007A0E10
void TrafficEventNetObj::SetFixedPosition(const Vec4f &worldPos) {
    m_positionOrSplineParams.pos = worldPos;
}

// FUNCTION: DRIVER 0x007A0E30
void TrafficEventNetObj::SetSplineMotion(const TrafficLaneMeta *laneMeta, float baseDistance, float refPulseTimeSec) {
    m_positionOrSplineParams.spline.base_distance = baseDistance;
    m_positionOrSplineParams.spline.ref_pulse_time_sec = refPulseTimeSec;
    m_positionOrSplineParams.spline.lane_meta = laneMeta;
    m_positionOrSplineParams.spline.mode = 2.0f;
}

// FUNCTION: DRIVER 0x007A0E60
void TrafficEventNetObj::SetUpdateToken(uint32_t token) {
    m_updateToken = token;
}

// FUNCTION: DRIVER 0x007A0ED0
TrafficEventNetObj::TrafficEventNetObj()
    : NetReplicatedObject() {
    memset(&m_trafficIds, 0xFF, sizeof(m_trafficIds));
    m_creationPulseMs = 0;
    m_positionOrSplineParams.pos = MakeVec4f(0.0f, 0.0f, 0.0f, 1.0f);
    m_updateToken = 0;
    m_isNoMansLand = 0;
}

// FUNCTION: DRIVER 0x007A0F70
Vec4f TrafficEventNetObj::GetPosition() const {
    if (m_positionOrSplineParams.spline.mode == 2.0f) {
        Engine *eng = Engine::Get();
        NetworkClock *clock = *const_cast<NetworkClock * volatile *>(&eng->m_networkClock);
        const TrafficLaneMeta *meta = m_positionOrSplineParams.spline.lane_meta;
        float simTime = clock->m_simTimeSec;
        TrafficLaneTrack *track = meta->m_laneTrack;
        float dist = track->WrapDistance(
            (simTime - m_positionOrSplineParams.spline.ref_pulse_time_sec) * meta->m_speed +
            m_positionOrSplineParams.spline.base_distance);
        TrafficSplineEvalCache cursor = { 0, { 0, 0, 0, 2 }, { 0, 0, 0, 0 } };
        return track->EvaluatePositionInPlace(dist, &cursor);
    }
    return m_positionOrSplineParams.pos;
}

// FUNCTION: DRIVER 0x007A1070
void NetReplicatedObject::SetIsLocal(bool8_t isLocal) {
    SetIsLocalInline(isLocal);
}

// FUNCTION: DRIVER 0x007A10A0
void NetReplicatedObject::SetNetId(int32_t netId) {
    m_netId = netId;
    PoolNode<NetComponent *> *end = m_components.End();
    for (PoolNode<NetComponent *> *it = m_components.Begin(); it != end; it = it->next) {
        it->value->SetNetId(netId);
    }
}

// =========================================================================
// NetObjectMgrBase / NetworkEventMgr
// =========================================================================

// FUNCTION: DRIVER 0x007A1320 SIZE 0x49
NetObjectMgrBase::NetObjectMgrBase()
    : m_syncPriority(0)
    , m_field08(0)
    , m_field0C(0.0f)
    , m_netObjectTypeTag(0)
    , m_field11(0) {
    for (int32_t i = 0; i < 3; ++i) {
        for (int32_t j = 0; j < 3; ++j) {
            m_policyMatrixB[i][j] = 0;
            m_policyMatrixA[i][j] = 1;
        }
    }
}

// FUNCTION: DRIVER 0x007A1430
ObjPtrHandle<const TrafficEventNetObj> NetworkEventMgr::FindByTrafficIdConst(
    TrafficVehicleId target, bool8_t includePending) const {
    const PoolNode<TrafficEventNetObj> *it = m_eventPoolList.Begin();
    if (includePending) {
        const PoolNode<TrafficEventNetObj> *end = m_eventPoolList.End();
        for (; it != end; it = it->next) {
            if (it->value.GetTrafficIds() == target) {
                return ObjPtrHandle<const TrafficEventNetObj>(&it->value);
            }
        }
    } else {
        const PoolNode<TrafficEventNetObj> *split = m_pendingDespawnSplitIt;
        for (; it != split; it = it->next) {
            if (it->value.GetTrafficIds() == target) {
                return ObjPtrHandle<const TrafficEventNetObj>(&it->value);
            }
        }
    }
    return ObjPtrHandle<const TrafficEventNetObj>(0);
}

// FUNCTION: DRIVER 0x007A14E0
ObjPtrHandle<TrafficEventNetObj> NetworkEventMgr::FindByTrafficId(
    TrafficVehicleId target, bool8_t includePending) {
    PoolNode<TrafficEventNetObj> *it = m_eventPoolList.Begin();
    if (includePending) {
        PoolNode<TrafficEventNetObj> *end = m_eventPoolList.End();
        for (; it != end; it = it->next) {
            if (it->value.GetTrafficIds() == target) {
                return ObjPtrHandle<TrafficEventNetObj>(&it->value);
            }
        }
    } else {
        PoolNode<TrafficEventNetObj> *split = m_pendingDespawnSplitIt;
        for (; it != split; it = it->next) {
            if (it->value.GetTrafficIds() == target) {
                return ObjPtrHandle<TrafficEventNetObj>(&it->value);
            }
        }
    }
    return ObjPtrHandle<TrafficEventNetObj>(0);
}

// FUNCTION: DRIVER 0x007A15F0 SIZE 0x54
ObjPtrHandle<TrafficClaimEntry> NetworkEventMgr::FindClaimEntry(TrafficVehicleId target) {
    PoolNode<TrafficClaimEntry> *end = m_claimEntriesPool.End();
    for (PoolNode<TrafficClaimEntry> *it = m_claimEntriesPool.Begin(); it != end; it = it->next) {
        if (it->value.GetIds() == target) {
            return ObjPtrHandle<TrafficClaimEntry>(&it->value);
        }
    }
    return ObjPtrHandle<TrafficClaimEntry>(0);
}

// FUNCTION: DRIVER 0x007A1650
void NetworkEventMgr::RemoveEventNode(const TrafficEventNetObj *eventObj) {
    TrafficVehicleId targetIds = eventObj->GetTrafficIds();
    PoolNode<TrafficEventNetObj> *end = m_eventPoolList.End();
    for (PoolNode<TrafficEventNetObj> *it = m_eventPoolList.Begin(); it != end; it = it->next) {
        if (it->value.GetTrafficIds() == targetIds) {
            if (m_pendingDespawnSplitIt == it) {
                m_pendingDespawnSplitIt = (*const_cast<PoolNode<TrafficEventNetObj> * volatile *>(&m_pendingDespawnSplitIt))->next;
            }
            m_eventPoolList.FreeNode(it);
            return;
        }
    }
}

// FUNCTION: DRIVER 0x007A16F0
void NetworkEventMgr::RemoveClaimEntry(const TrafficClaimEntry &entry) {
    TrafficVehicleId targetIds = entry.GetIds();
    PoolNode<TrafficClaimEntry> *end = m_claimEntriesPool.End();
    for (PoolNode<TrafficClaimEntry> *it = m_claimEntriesPool.Begin(); it != end; it = it->next) {
        if (it->value.GetIds() == targetIds) {
            m_claimEntriesPool.FreeNode(it);
            return;
        }
    }
}

// FUNCTION: DRIVER 0x007A1760 SIZE 0x68
void NetworkEventMgr::RemoveClaimEntryByIds(const TrafficVehicleId &ids) {
    PoolNode<TrafficClaimEntry> *end = m_claimEntriesPool.End();
    for (PoolNode<TrafficClaimEntry> *it = m_claimEntriesPool.Begin(); it != end; it = it->next) {
        if (it->value.GetIds() == ids) {
            m_claimEntriesPool.FreeNode(it);
            return;
        }
    }
}

// FUNCTION: DRIVER 0x007A1800
void NetworkEventMgr::DestroyOnNetwork(ObjPtrHandle<TrafficEventNetObj> eventObj, int32_t destroyMode) {
    NetworkController *nc = Engine::Get()->m_netzNetworkController;
    if (destroyMode == 1) {
        nc->UnregisterObjectByPointer(eventObj.ptr);
        return;
    }
    if (destroyMode == 2) {
        nc->DestroyObjectImmediate(eventObj.ptr);
        return;
    }
    nc->DestroyObjectQueued(eventObj.ptr);
}

// FUNCTION: DRIVER 0x007A1900
ObjPtrHandle<TrafficClaimEntry> NetworkEventMgr::AddClaimEntry(const TrafficVehicleId &ids) {
    uint32_t simTimeMs = Engine::GetNetworkClock().ptr->m_simTimeMs;
    TrafficClaimEntry entry;
    entry.SetIds(ids);
    entry.timestamp_ms = simTimeMs;
    m_claimEntriesPool.PushBackExt(entry);
    return ObjPtrHandle<TrafficClaimEntry>(&m_claimEntriesPool.prev->value);
}

// FUNCTION: DRIVER 0x007A1980
NetworkEventMgr::NetworkEventMgr()
    : NetObjectMgrBase()
    , m_eventPoolList()
    , m_claimEntriesPool() {
    m_netObjectTypeTag = 1;
    m_syncPriority = 1;
    m_pendingDespawnSplitIt = m_eventPoolList.End();
    m_isClearing = 0;
    m_field2671 = 0;
    m_field08 = 0;
    m_field0C = 0.0f;
    Engine::Get()->m_netzNetworkController->RegisterObjectManager(ObjPtrHandle<NetObjectMgrBase>(this));
}

// FUNCTION: DRIVER 0x007A1A30
void NetworkEventMgr::DeleteEvent(ObjPtrHandle<TrafficEventNetObj> eventObj, bool8_t isRemoteTrigger, int32_t forceLocalOnly) {
    Engine *eng = Engine::Get();
    eng = Engine::Get();
    NetZSessionManager *sessionMgr = eng->m_netzSessionManager;
    SNVMgr *snvMgr = eng->m_snvManager;
    snvMgr->OnTrafficEventRemoved(eventObj.ptr->GetTrafficIds());
    if (forceLocalOnly == 1) {
        DestroyOnNetwork(eventObj, 1);
    } else if (isRemoteTrigger) {
        if (eventObj.ptr->m_isLocal) {
            DestroyOnNetwork(eventObj, 0);
        } else {
            DestroyOnNetwork(eventObj, 2);
        }
    } else if (sessionMgr->m_bShuttingDown) {
        DestroyOnNetwork(eventObj, 1);
    } else {
        DestroyOnNetwork(eventObj, 0);
    }
    RemoveEventNode(eventObj.ptr);
}

// FUNCTION: DRIVER 0x007A20B0
NetworkEventMgr::~NetworkEventMgr() {
    ClearAll(0);
    Engine::Get()->m_netzNetworkController->UnregisterObjectManager(1);
}

// FUNCTION: DRIVER 0x007A2470
ObjPtrHandle<TrafficEventNetObj> NetworkEventMgr::CreateEvent(
    const TrafficVehicleId &ids, const Vec4f &worldPos, bool8_t isNoMansLand) {
    if (Engine::GetOnlineSession().ptr->m_onlineSessionActive != 0) {
        return CreateEventInternal(
            ids,
            worldPos,
            Engine::GetNetworkClock().ptr->m_simTimeMs,
            0,
            1,
            isNoMansLand);
    }
    return ObjPtrHandle<TrafficEventNetObj>(0);
}

// FUNCTION: DRIVER 0x007A25E0
void NetworkEventMgr::RecordClaimAndDespawnPending(TrafficVehicleId ids) {
    if (ids.lane_track_id != -1 && ids.vehicle_index != -1) {
        if (FindClaimEntry(ids).ptr == 0) {
            AddClaimEntry(ids);
        }
        DespawnAndPromotePendingEvent(ids);
    }
}

// =========================================================================
// Pool List & Copy Constructors
// =========================================================================

// FUNCTION: DRIVER 0x007A29E0
template <>
FixedPoolListTU20<NetComponent *, 2>::FixedPoolListTU20(const FixedPoolListTU20<NetComponent *, 2> &src)
    : PoolStorageBase<NetComponent *, 2>()
    , PoolListBase<NetComponent *>(src) {
    Node *end = End();
    this->next = end;
    this->prev = end;
    Node *tail = end;
    for (const Node *it = src.Begin(); it != src.End(); it = it->next) {
        PushBackWithTail(tail, end, it->value);
    }
}

// FUNCTION: DRIVER 0x007A2A80
TrafficEventNetObj::TrafficEventNetObj(const TrafficEventNetObj &rhs)
    : NetReplicatedObject(rhs)
    , m_trafficIds(rhs.m_trafficIds)
    , m_positionOrSplineParams(rhs.m_positionOrSplineParams)
    , m_creationPulseMs(rhs.m_creationPulseMs)
    , m_updateToken(rhs.m_updateToken)
    , m_isNoMansLand(rhs.m_isNoMansLand) {
}

// FUNCTION: DRIVER 0x007A2B40
template <>
PoolNode<TrafficEventNetObj> *FixedPoolListTU20<TrafficEventNetObj, 80>::AllocNode(const TrafficEventNetObj &val) {
    Node *node = this->pool_free_head;
    if (this->free_count != 0) {
        Node *nextFree = node->prev;
        new (&node->value) TrafficEventNetObj(val);
        --this->free_count;
        ++this->active_count;
        this->pool_free_head = nextFree;
        return node;
    }
    new (&node->value) TrafficEventNetObj(val);
    ++this->pool_free_head;
    ++this->active_count;
    return node;
}

// FUNCTION: DRIVER 0x007A2B90
NetworkEventMgr *NetworkEventMgr::ScalarDeletingDtor(uint8_t flags) {
    this->NetworkEventMgr::~NetworkEventMgr();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007A2BB0
template <>
FixedPoolListTU20<TrafficEventNetObj, 80>::FixedPoolListTU20(const FixedPoolListTU20<TrafficEventNetObj, 80> &src)
    : PoolStorageBase<TrafficEventNetObj, 80>()
    , PoolListBase<TrafficEventNetObj>(src) {
    Node *end = End();
    this->next = end;
    this->prev = end;
    Node *tail = end;
    for (const Node *it = src.Begin(); it != src.End(); it = it->next) {
        PushBackWithTail(tail, end, it->value);
    }
}

// FUNCTION: DRIVER 0x007A2C70
template <>
void FixedPoolListTU20<TrafficEventNetObj, 80>::PushBack(const TrafficEventNetObj &val) {
    PushBackInline(val);
}

// FUNCTION: DRIVER 0x007A2CD0
template <>
void FixedPoolListTU20<TrafficEventNetObj, 80>::PushFront(const TrafficEventNetObj &val) {
    Node *node = this->pool_free_head;
    if (this->free_count != 0) {
        Node *nextFree = node->prev;
        new (&node->value) TrafficEventNetObj(val);
        --this->free_count;
        this->pool_free_head = nextFree;
    } else {
        new (&node->value) TrafficEventNetObj(val);
        ++this->pool_free_head;
    }
    ++this->active_count;
    Node *end = End();
    node->prev = end;
    node->next = this->next;
    this->next->prev = node;
    this->next = node;
}

// FUNCTION: DRIVER 0x007A2D30
template <>
void FixedPoolListTU20<TrafficEventNetObj, 80>::SpliceNode(
    Iter insertBefore, FixedPoolListTU20<TrafficEventNetObj, 80> &srcList, Iter node) {
    if (insertBefore.node != node.node) {
        Node *next = node.node->next;
        if (insertBefore.node != next) {
            Node *beforePrev = insertBefore.node->prev;
            Node *prev = node.node->prev;
            if (&srcList == this) {
                prev->next = next;
                next->prev = prev;
                node.node->next = insertBefore.node;
                node.node->prev = beforePrev;
                beforePrev->next = node.node;
                insertBefore.node->prev = node.node;
                return;
            }
            Node *newNode = AllocNode(node.node->value);
            prev->next = next;
            next->prev = prev;
            newNode->next = insertBefore.node;
            newNode->prev = beforePrev;
            beforePrev->next = newNode;
            insertBefore.node->prev = newNode;
            node.node->value.TrafficEventNetObj::~TrafficEventNetObj();
            Node *freed = node.node;
            Node *oldHead = srcList.pool_free_head;
            freed->prev = oldHead;
            ++srcList.free_count;
            --srcList.active_count;
            srcList.pool_free_head = freed;
        }
    }
}

// =========================================================================
// SNO
// =========================================================================

// FUNCTION: DRIVER 0x007A2DD0
void SNO::SetInitialised() {
    m_isInitialised = 1;
}

// FUNCTION: DRIVER 0x007A2DE0
void SNO::OnBeforeDestroy() {
}

// FUNCTION: DRIVER 0x007A2E30
void SNO::UnpackUpdate(NetBitStream *stream) {
    if (stream != 0) {
        stream->ReadUInt8();
        DeserializeAllSlots(stream);
    }
}

// FUNCTION: DRIVER 0x007A2EC0
void SNO::SetIsLocal(bool8_t isLocal) {
    SetIsLocalInline(isLocal);
    if (m_isInitialised != 0) {
        CallLuaFunction("SNOSetIsLocal", "iii", m_netId, m_snoType, isLocal);
    }
}

// FUNCTION: DRIVER 0x007A2F70
SNO::SNO()
    : NetReplicatedObject(kSNOInit)
    , ScriptedBufferContainer()
    , m_isInitialised(0) {
}

// FUNCTION: DRIVER 0x007A3200
SNO *SNO::ScalarDeletingDtor(uint8_t flags) {
    this->SNO::~SNO();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007A3250
int32_t SNO::MeasureInitialPacketSize(NetBitStream *stream) const {
    stream->RewindRead();
    stream->SkipReadBits(8);
    int32_t sz = ScriptedBufferContainer::MeasureSerializedSize(stream) + 1;
    stream->RewindRead();
    return sz;
}

// FUNCTION: DRIVER 0x007A3280
int32_t SNO::MeasureDeltaPacketSize(NetBitStream *stream, uint32_t) const {
    stream->RewindRead();
    int32_t sz = ScriptedBufferContainer::MeasureSerializedSize(stream);
    stream->RewindRead();
    return sz;
}

// FUNCTION: DRIVER 0x007EA8E0
void NetworkTrafficNoMansLand::DeleteZone(int32_t id) {
    m_noMansLandZones.Remove(id, m_nextZoneId);
}

// FUNCTION: DRIVER 0x007EA930
void NetworkTrafficNoMansLand::DeleteTrigger(int32_t id) {
    m_triggers.Remove(id, m_nextTriggerId);
}

// FUNCTION: DRIVER 0x007EA990
void NetworkTrafficNoMansLand::DeleteExclusionZone(int32_t id) {
    m_exclusionZones.Remove(id, m_nextExclusionZoneId);
}

// FUNCTION: DRIVER 0x007EA9F0
void NetworkTrafficNoMansLand::DeactivateTrigger(int32_t id) {
    typedef FixedPoolList10_Trigger::Link Link;
    Link *end = &m_triggers.sentinel;
    for (Link *it = end->next; it != end; it = it->next) {
        TrafficNoMansLandTrigger &trigger = static_cast<FixedPoolList10_Trigger::Node *>(it)->value;
        if (trigger.id == id) {
            trigger.active = 0;
            return;
        }
    }
}

// FUNCTION: DRIVER 0x007EB240
template <>
void TrafficAreaList<TrafficNoMansLandZone>::PushBack(const TrafficNoMansLandZone *value) {
    Append(value);
}

// FUNCTION: DRIVER 0x007EB2A0
template <>
void TrafficAreaList<TrafficNoMansLandTrigger>::PushBack(const TrafficNoMansLandTrigger *value) {
    Append(value);
}

// FUNCTION: DRIVER 0x007EB300
template <>
void TrafficAreaList<TrafficNoMansLandExclusionZone>::PushBack(const TrafficNoMansLandExclusionZone *value) {
    Append(value);
}

// FUNCTION: DRIVER 0x007EAB20
NetworkTrafficNoMansLand::NetworkTrafficNoMansLand()
    : m_nextZoneId(0), m_nextTriggerId(0), m_nextExclusionZoneId(0),
      m_flag8B8(0), m_flag8B9(0) {
}

// FUNCTION: DRIVER 0x004E5130
void NetworkController::UnregisterPlayerListener(void *listener) {
    PlayerListenerLink *end = &player_listener_list_head;
    for (PlayerListenerLink *it = end->next; it != end; it = it->next) {
        PlayerListenerNode *node = static_cast<PlayerListenerNode *>(it);
        if (listener == node->listener) {
            PlayerListenerLink *prev = it->prev;
            PlayerListenerLink *next = it->next;
            prev->next = next;
            next->prev = prev;
            it->prev = player_listener_pool_free;
            ++listener_free_count;
            --listener_count;
            player_listener_pool_free = node;
            return;
        }
    }
}

// FUNCTION: DRIVER 0x004E5440
void NetworkController::RegisterPlayerListener(void *listener) {
    PlayerListenerNode *node = player_listener_pool_free;
    if (listener_free_count != 0) {
        PlayerListenerNode *next = static_cast<PlayerListenerNode *>(node->prev);
        new (&node->listener) void *(listener);
        --listener_free_count;
        player_listener_pool_free = next;
    } else {
        new (&node->listener) void *(listener);
        ++player_listener_pool_free;
    }
    ++listener_count;
    PlayerListenerLink *end = &player_listener_list_head;
    node->prev = end->prev;
    node->next = end;
    end->prev->next = node;
    end->prev = node;
}

// FUNCTION: DRIVER 0x004E4C20
ObjPtrHandle<NetObjectMgrBase> NetworkController::FindObjectManagerByType(uint8_t tag) {
    const NetObjMgrListLink *end = &object_mgr_list_head;
    for (const NetObjMgrListLink *it = end->m_next; it != end; it = it->m_next) {
        NetObjectMgrBase *mgr = static_cast<const NetObjMgrListNode *>(it)->m_value.ptr;
        if (mgr->m_netObjectTypeTag == tag) return mgr;
    }
    return ObjPtrHandle<NetObjectMgrBase>();
}

// FUNCTION: DRIVER 0x004E4C60
ObjPtrHandle<NetObjectMgrBase> NetworkController::FindObjectManagerByType(uint8_t tag) const {
    const NetObjMgrListLink *end = &object_mgr_list_head;
    for (const NetObjMgrListLink *it = end->m_next; it != end; it = it->m_next) {
        NetObjectMgrBase *mgr = static_cast<const NetObjMgrListNode *>(it)->m_value.ptr;
        if (mgr->m_netObjectTypeTag == tag) return mgr;
    }
    return ObjPtrHandle<NetObjectMgrBase>();
}

// FUNCTION: DRIVER 0x004E4CA0
NetworkObjectRecord *NetworkController::FindObjectRecordByHandle(int32_t handle) {
    for (ObjectRecordLink *it = object_record_list_head.next; it != &object_record_list_head; it = it->next) {
        NetworkObjectRecord *record = &static_cast<ObjectRecordNode *>(it)->record;
        if (record->network_handle == handle) return record;
    }
    return 0;
}

// FUNCTION: DRIVER 0x004E4E80
int32_t *NetworkController::FindPendingSyncCmd(int32_t handle) {
    PendingSyncLink *end = &sync_cmd_list_head;
    for (PendingSyncLink *it = end->next; it != end; it = it->next) {
        PendingSyncNode *node = static_cast<PendingSyncNode *>(it);
        if (node->handle == handle && node->command != 3) return &node->command;
    }
    return 0;
}

// FUNCTION: DRIVER 0x004E4EC0
void NetworkController::ResetObjectSeqOnWrap(int32_t handle, uint32_t) {
    NetworkObjectRecord *record = FindObjectRecordByHandle(handle);
    if (record) record->net_object->m_unk05 = 0;
}

// FUNCTION: DRIVER 0x004F1F30
bool NetZStationDO::IsActiveAndConnected() {
    return connection_state == 9 && !is_disconnected;
}

// FUNCTION: DRIVER 0x004EF790
void NetZMessageChannelDO::SetPeerMetrics(int32_t first, int32_t second) {
    clockSyncField0 = first;
    clockSyncField1 = second;
}

// FUNCTION: DRIVER 0x004EE420
void NetworkClock::ApplyFrameOverrunSlew(const float *overrun) {
    if (m_syncMode == 1) {
        m_pendingSlew += *overrun;
        if (!g_Engine) g_Engine = Engine_GetSingleton();
        if (g_Engine->performance_manager->GetFrameRate() > 30.0f)
            m_maxSlew = m_pendingSlew * 0.5f;
        else
            m_maxSlew = m_pendingSlew * 0.25f;
    }
}

// FUNCTION: DRIVER 0x004EE5E0
void NetworkClock::OnFrameOverrunCallback(const float *overrun) {
    if (m_syncMode == 1) {
        m_pendingSlew += *overrun;
        if (!g_Engine) g_Engine = Engine_GetSingleton();
        if (g_Engine->performance_manager->GetFrameRate() > 30.0f)
            m_maxSlew = m_pendingSlew * 0.5f;
        else
            m_maxSlew = m_pendingSlew * 0.25f;
    }
}
