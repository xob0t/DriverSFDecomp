#include "world/OrphanageAssist.h"

// ============================================================================
// 1. OnlineOrphanage
// ============================================================================

// FUNCTION: DRIVER 0x00482090
bool OnlineOrphanage::RemoveVehicle(VehicleHandle veh) {
    IntrusiveNode<OnlineOrphanEntry> *end = m_orphanPool.End();
    IntrusiveNode<OnlineOrphanEntry> *it = m_orphanPool.m_sentinel.next;
    while (it != end) {
        if (it->value.m_vehicle == veh.ptr) {
            if (it != end) {
                OnlineOrphanEntry *entry = &it->value;
                entry->m_vehicle->SetLights(3, 0x10, false);
                entry->m_vehicle->SetLights(3, 8, false);
                DetachAIAndReleaseSlot(entry);
                if (entry->m_state != 5) {
                    veh.ptr->SetControlMode(0);
                }
                m_orphanPool.UnlinkAndFree(it);
                return true;
            }
            return false;
        }
        it = it->next;
    }
    return false;
}

// FUNCTION: DRIVER 0x00482130
void OnlineOrphanage::OnVehicleLocalityOrControlChanged(VehicleHandle veh, bool isLocal) {
    OnlineOrphanEntry *entry = FindEntryByVehicle(veh.ptr);
    if (isLocal) {
        entry->m_state = 2;
        return;
    }
    DetachAIAndReleaseSlot(entry);
    entry->m_state = 5;
    veh.ptr->EnsureSpatialProxy();
}

// FUNCTION: DRIVER 0x00482E20
OnlineOrphanage::~OnlineOrphanage() {
    IOrphanage::PurgeAllOnlineEntries(false, true);
    GetEngine()->m_gameVehicleManager->UnregisterRoleOwner(3);
}

// FUNCTION: DRIVER 0x00483CA0
template <>
void PoolList<OnlineOrphanEntry, 32>::PushFront(const OnlineOrphanEntry &val) {
    IntrusiveNode<OnlineOrphanEntry> *node = AllocNode(val);
    IntrusiveNode<OnlineOrphanEntry> *end = End();
    node->prev = end;
    node->next = m_sentinel.next;
    m_sentinel.next->prev = node;
    m_sentinel.next = node;
}

// FUNCTION: DRIVER 0x00483D10
AIRouteGoalData &AIRouteGoalData::operator=(const AIRouteGoalData &other) {
    m_dataSize = other.m_dataSize;
    memcpy_s(m_buffer, m_dataSize, other.m_buffer, m_dataSize);
    m_fields[0] = other.m_fields[0];
    m_fields[1] = other.m_fields[1];
    m_fields[2] = other.m_fields[2];
    m_fields[3] = other.m_fields[3];
    m_fields[4] = other.m_fields[4];
    m_fields[5] = other.m_fields[5];
    m_float80 = other.m_float80;
    m_float84 = other.m_float84;
    m_field88 = other.m_field88;
    m_field8C = other.m_field8C;
    m_isValidFlag = other.m_isValidFlag;
    return *this;
}

// FUNCTION: DRIVER 0x00483E00
AIRouteGoal::AIRouteGoal(const AIRouteGoal &other) {
    m_data = other.m_data;
    m_goalType = other.m_goalType;
}

// FUNCTION: DRIVER 0x00483E70
OnlineOrphanage *OnlineOrphanage::ScalarDeletingDtor(uint8_t flags) {
    this->OnlineOrphanage::~OnlineOrphanage();
    if (flags & 1) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00483E90
void OBB::SetOriginAndAxes(Vec4f origin, Vec4f axisX, Vec4f axisY, Vec4f axisZ) {
    m_origin = origin;
    m_axisX = axisX;
    m_axisY = axisY;
    m_axisZ = axisZ;
}

// ============================================================================
// 2. OrphanEntry & Orphanage
// ============================================================================

// FUNCTION: DRIVER 0x00483F10
OrphanEntry::OrphanEntry(GameVehicle *veh, OrphanSplineSlotInfo splineInfo, int32_t role)
    : m_splineInfo(splineInfo)
    , m_vehicle(veh)
    , m_distSqToFocus(-1.0f)
    , m_aiState(-1)
    , m_vehicleRole(role)
    , m_reentryTimerSec(0.0f)
    , m_aiAgeSec(0.0f)
    , m_offscreenTimerSec(0.0f)
    , m_hasBeenEvaluated(0)
    , m_hasAI(0)
    , m_usingCrowdedParams(0)
    , m_pendingParamRelax(1)
{
}

// FUNCTION: DRIVER 0x00484250
void Orphanage::ResetEntryToAmbientDrive(OrphanEntry *entry, AIVehicleController *ctrl) {
    if (entry->m_aiState != 1) {
        entry->m_aiState = 1;
        entry->m_splineInfo = OrphanSplineSlotInfo();
        AIVehicleController *c = *static_cast<AIVehicleController * volatile *>(&ctrl);
        c->SetBehaviourAndGoal(1, AIRouteGoal());
        entry->m_reentryTimerSec = 0.0f;
    }
}

// FUNCTION: DRIVER 0x00484C60
bool Orphanage::CanDespawnEntry(OrphanEntry *entry, const CameraFrustum *frustum) {
    bool tooClose;
    if (!m_crowdedMode) {
        int32_t role = entry->m_vehicleRole;
        if (role == 2 || role == 0x0E || role == 0x0C || role == 5) {
            tooClose = !(entry->m_distSqToFocus > 10000.0f);
        } else {
            tooClose = !(entry->m_distSqToFocus > 2500.0f);
        }
    } else {
        tooClose = !(entry->m_distSqToFocus > 3600.0f);
    }
    if (tooClose || IsVehicleOrTrailerInFrustum(entry, frustum)) {
        entry->m_offscreenTimerSec = 0.0f;
    } else {
        float minTime = m_crowdedMode ? 1.0f : 3.0f;
        if (entry->m_offscreenTimerSec >= minTime) {
            return true;
        }
        if (entry->m_hasBeenEvaluated != 0) {
            return false;
        }
        if (entry->m_distSqToFocus > 62500.0f) {
            return true;
        }
    }
    entry->m_hasBeenEvaluated = 1;
    return false;
}

// FUNCTION: DRIVER 0x00484E80
Vec4fInit Orphanage::GetReferencePosition() {
    Vec4fInit tmp(0.0f, 0.0f, 0.0f, 0.0f);
    Vec4fInit result = tmp;
    if (!m_useZapCameraPos) {
        PlayerVehicleMgr *pvm = GetEngine()->m_playerVehicleMgr;
        result = *pvm->GetPlayerPosition(&tmp, 0);
        return result;
    }
    // VC9 uses one 16-byte slot for both the player output and the camera return.
    new (&tmp) Vec4f(GetEngine()->m_zapController->GetZapCameraTargetPos());
    memcpy(&result, &tmp, sizeof(result));
    return result;
}

// FUNCTION: DRIVER 0x00484F50
void Orphanage::UpdateActivePoolDistances() {
    Vec4fInit refPos = GetReferencePosition();
    IntrusiveNode<OrphanEntry> *end = m_activePool.End();
    for (IntrusiveNode<OrphanEntry> *it = m_activePool.m_sentinel.next; it != end; it = it->next) {
        UpdateEntryDistanceToTarget(&refPos, &it->value);
    }
}

// FUNCTION: DRIVER 0x00484F90
void Orphanage::UpdateWreckedPoolDistances() {
    Vec4fInit refPos = GetReferencePosition();
    IntrusiveNode<OrphanEntry> *end = m_wreckedPool.End();
    for (IntrusiveNode<OrphanEntry> *it = m_wreckedPool.m_sentinel.next; it != end; it = it->next) {
        UpdateEntryDistanceToTarget(&refPos, &it->value);
    }
}

// FUNCTION: DRIVER 0x00485520
void Orphanage::DetachSNVAndMarkTowed(OrphanEntry *entry) {
    SNVMgr *snvMgr = GetEngine()->m_snvManager;
    ObjPtrHandle<SNV> snv = snvMgr->FindByGameVehicle(entry->m_vehicle);
    if (snv.ptr != 0) {
        snvMgr->SetMigrationType(snv.ptr->m_snvId, 0);
        snvMgr->DeleteSNVById(snv.ptr->m_snvId, 0);
    }
    entry->m_vehicle->SetVehicleRole(0x0F);
}

// FUNCTION: DRIVER 0x004866A0
bool Orphanage::EvictOneDespawnableActiveEntry() {
    IntrusiveNode<OrphanEntry> *it = m_activePool.m_sentinel.next;
    IntrusiveNode<OrphanEntry> *end = m_activePool.End();
    CameraFrustum frustum;
    BuildCameraFrustum(&frustum);
    while (it != end) {
        if (CanDespawnEntry(&it->value, &frustum)) {
            OrphanEntry entry = it->value;
            m_activePool.UnlinkAndFree(it);
            DestroyOrphanVehicle(&entry);
            return true;
        }
        it = it->next;
    }
    return false;
}

// FUNCTION: DRIVER 0x00486740
bool Orphanage::EvictFarthestActiveEntry() {
    if (m_activePool.m_activeCount == 0) {
        return false;
    }
    float maxDist = -1.0f;
    IntrusiveNode<OrphanEntry> *end = m_activePool.End();
    IntrusiveNode<OrphanEntry> *best = end;
    for (IntrusiveNode<OrphanEntry> *it = m_activePool.m_sentinel.next; it != end; it = it->next) {
        if (it->value.m_distSqToFocus > maxDist) {
            maxDist = it->value.m_distSqToFocus;
            best = it;
        }
    }
    OrphanEntry entry = best->value;
    m_activePool.UnlinkAndFree(best);
    if (!DemoteEntryToWreckedPool(&entry)) {
        DestroyOrphanVehicle(&entry);
    }
    return true;
}

// FUNCTION: DRIVER 0x004867E0
Orphanage::~Orphanage() {
    IOrphanage::PurgeAllSPEntries(false, false);
    GetEngine()->m_gameVehicleManager->UnregisterRoleOwner(3);
}

// FUNCTION: DRIVER 0x00486A30
bool Orphanage::AddActiveEntry(OrphanEntry *entry) {
    PoolList<OrphanEntry, 5> *pool = &m_activePool;
    if (pool->IsFull()) {
        if (!EvictActiveEntryForNew(entry)) {
            return false;
        }
    }
    entry->m_vehicle->SetRoleOverride(0x11);
    pool->PushBack(*entry);
    return true;
}

// FUNCTION: DRIVER 0x00486ED0
template <>
void PoolList<OrphanEntry, 5>::PushBack(const OrphanEntry &val) {
    IntrusiveNode<OrphanEntry> *node = AllocNode(val);
    IntrusiveNode<OrphanEntry> *end = End();
    node->prev = end->prev;
    node->next = end;
    end->prev->next = node;
    end->prev = node;
}

// FUNCTION: DRIVER 0x00486F30
template <>
void PoolList<OrphanEntry, 16>::PushBack(const OrphanEntry &val) {
    IntrusiveNode<OrphanEntry> *node = AllocNode(val);
    IntrusiveNode<OrphanEntry> *end = End();
    node->prev = end->prev;
    node->next = end;
    end->prev->next = node;
    end->prev = node;
}

// FUNCTION: DRIVER 0x00487010
IOrphanageHandle __cdecl Orphanage_Create() {
    Orphanage *mem = static_cast<Orphanage *>(GameAllocator_Allocate(sizeof(Orphanage)));
    Orphanage *obj = 0;
    if (mem != 0) {
        obj = new (mem) Orphanage();
    }
    return IOrphanageHandle(static_cast<IOrphanage *>(obj));
}

// FUNCTION: DRIVER 0x00487040
Orphanage *Orphanage::ScalarDeletingDtor(uint8_t flags) {
    this->Orphanage::~Orphanage();
    if (flags & 1) {
        GameAllocator_Free(this);
    }
    return this;
}

// ============================================================================
// 3. TrafficSpawnPattern
// ============================================================================

// FUNCTION: DRIVER 0x004870A0
void TrafficSpawnPattern::Reset() {
    m_slotListPool.Clear();
    m_patternPeriodM = 0.0f;
    m_laneMetaId = 0.0f;
    m_baseSlotSpacingM = 0.0f;
}

// FUNCTION: DRIVER 0x004870E0
TrafficSpawnSlotPool::TrafficSpawnSlotPool() {
    m_freeHead = &m_nodes[0];
    m_freeCount = 0;
    m_activeCount = 0;
    IntrusiveNode<TrafficSpawnSlot> *end = End();
    m_next = end;
    m_prev = end;
}

// FUNCTION: DRIVER 0x00487540 SIZE 0xCE
void TrafficSpawnListSentinel::MergeSortByFloatKey() {
    Link *end = this;
    int32_t runSize = 1;
    for (;;) {
        Link *p = end->next;
        int32_t mergeCount = 0;
        Link *q = p;
        for (;;) {
            ++mergeCount;
            int32_t i = runSize;
            for (; i != 0; --i) {
                if (q == end) {
                    goto done_pass;
                }
                q = q->next;
            }
            if (q == end) {
                break;
            }
            int32_t qSize = runSize;
            while (p != q) {
                if (q == end) {
                    goto next_pair;
                }
                if (qSize == 0) {
                    break;
                }
                if (static_cast<const Node *>(p)->value.m_offsetM >
                    static_cast<const Node *>(q)->value.m_offsetM) {
                    Link *node = q;
                    q = q->next;
                    node->prev->next = node->next;
                    node->next->prev = node->prev;
                    node->prev = p->prev;
                    node->next = p;
                    node->prev->next = node;
                    p->prev = node;
                    --qSize;
                } else {
                    p = p->next;
                }
            }
            while (q != end && qSize-- != 0) {
                q = q->next;
            }
        next_pair:
            p = q;
        }
    done_pass:
        runSize += runSize;
        if (mergeCount == 1) {
            return;
        }
    }
}

// FUNCTION: DRIVER 0x00487610
TrafficSpawnSlotPool::TrafficSpawnSlotPool(const TrafficSpawnSlotPool &other)
    : FixedNodePool<TrafficSpawnSlot, 100>()
    , IntrusiveListHead<TrafficSpawnSlot>(other)
{
    IntrusiveNode<TrafficSpawnSlot> *end = End();
    m_next = end;
    m_prev = end;

    IntrusiveNode<TrafficSpawnSlot> *tail = end;
    for (const IntrusiveNode<TrafficSpawnSlot> *it = other.m_next; it != other.End(); it = it->next) {
        IntrusiveNode<TrafficSpawnSlot> *node = AllocNode(it->value);
        node->prev = tail;
        node->next = end;
        tail->next = node;
        end->prev = node;
        tail = node;
    }
}

// ============================================================================
// 4. AssistManager & AssistSettings
// ============================================================================

// FUNCTION: DRIVER 0x004876C0
void AssistManager::Update(float dt) {
    (void)dt;
    if (m_isEnabled != 0) {
        UpdateTrackedVehicles();
    }
}

// FUNCTION: DRIVER 0x00487750
void AssistManager::OnZapLeaveVehicle(GameVehicle *veh) {
    if (m_isEnabled != 0 && veh != 0) {
        m_prevZappedVehicle = veh;
    }
}

// FUNCTION: DRIVER 0x00487790
AssistManager::~AssistManager() {
    m_prevZappedVehicle = 0;
}

// FUNCTION: DRIVER 0x004877B0
void AssistManager::Init() {
    m_prevZappedVehicle = 0;
    m_isEnabled = 1;
}

// FUNCTION: DRIVER 0x004877D0
void AssistManager::TriggerForOrphanedVehicle(VehicleHandle veh) {
    if (m_isEnabled != 0) {
        AIVehicleControllerHandle ctrl = GetAIManager()->FindControllerByVehicle(veh);
        ctrl.ptr->SetTacticalAction(m_settings.m_orphanAssistDurationSec);
    }
}

// FUNCTION: DRIVER 0x00487B70
AssistSettings::AssistSettings()
    : m_maxRangeM(75.0f)
    , m_fovAngleDeg(30.0f)
    , m_headingAlignDeg(30.0f)
    , m_orphanAssistDurationSec(5.0f)
    , m_collisionAssistDurationSec(2.0f)
    , m_zapArriveAssistDurationSec(5.0f)
    , m_minCollisionImpulse(4000.0f)
    , m_minBehaviourPriority(2)
{
}

// FUNCTION: DRIVER 0x00487BD0
int32_t AssistManager::IsEligibleHeavyVehicle(VehicleHandle veh) {
    if (veh->m_modelId == 0x12A ||
        (veh->m_vehicleSpec->GetVehicleClass() == 0x0C && veh->GetChildVehicle().ptr == 0)) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00487ED0
bool AssistManager::TryBoostVehicle(VehicleHandle veh) {
    if (veh->GetWheelsInContactCount() <= 1) {
        if (veh->GetVehicleDynamicsConst().ptr != 0) {
            if (veh->GetVehicleDynamicsConst().ptr->m_flag1344 != 0) {
                if (veh->m_dynamicActor != 0 && veh->m_controlMode == 2) {
                    veh->m_dynamicActor->ForceOffTrackState(2.5f);
                    return true;
                }
            }
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x004880D0
template <>
void PoolList<GameVehicle *, 20>::PushBack(GameVehicle * const &val) {
    IntrusiveNode<GameVehicle *> *node = AllocNode(val);
    IntrusiveNode<GameVehicle *> *end = End();
    node->prev = end->prev;
    node->next = end;
    end->prev->next = node;
    end->prev = node;
}

// ============================================================================
// 5. DynamicAtrdSpatialGrid & Vtable Stubs
// ============================================================================

// FUNCTION: DRIVER 0x00488150
void DynamicAtrdSpatialGrid::Clear() {
    for (int32_t i = 0; i < 19; ++i) {
        m_typeHandlers[i]->Clear();
    }
    m_recordPool.Clear();
    IntrusiveNode<AtrdDynamicRecord> *end = m_recordPool.End();
    for (int32_t i = 0; i < 257; ++i) {
        m_cellBuckets[i] = end;
    }
}

// FUNCTION: DRIVER 0x00488990 SIZE 0x98
uint32_t __cdecl AtrdRecord_GetByteSizeForType(uint32_t type) {
    switch (type) {
    case 0:  return 8;
    case 1:  return 0x0C;
    case 2:  return 0x14;
    case 3:  return 0x14;
    case 4:  return 0x14;
    case 5:  return 0x20;
    case 6:  return 0x10;
    case 7:  return 8;
    case 8:  return 0x0C;
    case 9:  return 0x20;
    case 10: return 0x14;
    case 11: return 0x1C;
    case 12: return 0x20;
    case 13: return 0x12;
    case 14: return 0x0C;
    case 15: return 0x1C;
    case 16: return 0x10;
    case 17: return 0x28;
    case 18: return 0x0E;
    default: return 0;
    }
}

// FUNCTION: DRIVER 0x00488A30
uint32_t IcfVtableStub::ReturnZero(uint32_t) {
    return 0;
}

// FUNCTION: DRIVER 0x00488A40
void IcfVtableStub::RemoveNoOp(void *) {
}

// FUNCTION: DRIVER 0x00488A50
StubAssignSelf &StubAssignSelf::operator=(const StubAssignSelf &) {
    return *this;
}

// FUNCTION: DRIVER 0x00488A60
AtrdRecordIter __cdecl DynamicAtrdSpatialGrid_LowerBoundByType(
    AtrdRecordIter first,
    AtrdRecordIter last,
    const uint32_t &targetType)
{
    int32_t count = 0;
    for (AtrdRecordIter it = first; it != last; ++it) {
        ++count;
    }
    while (count > 0) {
        int32_t step = count / 2;
        AtrdRecordIter mid = first;
        std::advance(mid, step);
        if (mid.m_node->value.m_recordType < targetType) {
            first = ++mid;
            count -= step + 1;
        } else {
            count = step;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x00484020 SIZE 0x5
bool Orphanage::IsVehicleWrecked(GameVehicle *) {
    return false;
}

// FUNCTION: DRIVER 0x00487770 SIZE 27
void AssistManager::Enable(bool8_t enabled) {
    m_isEnabled = enabled;
    if (!enabled) m_prevZappedVehicle = 0;
}

// FUNCTION: DRIVER 0x004876E0 SIZE 0x7
bool8_t AssistManager::IsEnabled() const {
    return m_isEnabled;
}

// FUNCTION: DRIVER 0x00487710 SIZE 0x7
const AssistSettings *AssistManager::GetSettings() const {
    return &m_settings;
}

// FUNCTION: DRIVER 0x00487720 SIZE 0x7
AssistSettings *AssistManager::ChangeSettings() {
    return &m_settings;
}

// FUNCTION: DRIVER 0x0047FF10 SIZE 0x23
bool OnlineOrphanage::IsVehicleWrecked(GameVehicle *veh) {
    OnlineOrphanEntry *entry = FindEntryByVehicle(veh);
    return entry != 0 && entry->m_state == 6;
}

// FUNCTION: DRIVER 0x0047FFC0 SIZE 0x2B
OnlineOrphanEntry *OnlineOrphanage::FindEntryByVehicle(GameVehicle *veh) {
    IntrusiveNode<OnlineOrphanEntry> *it = m_orphanPool.m_sentinel.next;
    IntrusiveNode<OnlineOrphanEntry> *end = m_orphanPool.End();
    while (it != end) {
        if (it->value.m_vehicle == veh) return &it->value;
        it = it->next;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00482280 SIZE 0xAC
void OnlineOrphanage::OnVehicleSlotIdChanged(int32_t idA, int32_t idB) {
    if (idA == -1 || idB == -1) return;
    IntrusiveNode<OnlineOrphanEntry> *end = m_orphanPool.End();
    for (IntrusiveNode<OnlineOrphanEntry> *it = m_orphanPool.m_sentinel.next; it != end; it = it->next) {
        OnlineOrphanEntry *entry = &it->value;
        if (entry->m_snv != 0) {
            TrafficVehicleId slot = entry->m_snv->m_trafficIds;
            if (slot.lane_track_id == idA && slot.vehicle_index == idB) {
                entry->m_vehicle->SetLights(3, 0x10, false);
                entry->m_vehicle->SetLights(3, 8, false);
                DetachAIAndReleaseSlot(entry);
                m_orphanPool.UnlinkAndFree(it);
                return;
            }
        }
    }
}

// FUNCTION: DRIVER 0x00482000 SIZE 0x81
void OnlineOrphanage::ReleaseTrafficSlot(uint32_t slotId, int32_t keyA, int32_t keyB) {
    IntrusiveNode<OnlineOrphanEntry> *end = m_orphanPool.End();
    IntrusiveNode<OnlineOrphanEntry> *it = m_orphanPool.m_sentinel.next;
    while (it != end) {
        OnlineOrphanEntry *entry = &it->value;
        if ((entry->m_splineInfo.m_slotReservation != 0 && entry->m_splineInfo.m_slotReservation == slotId) ||
            (entry->m_splineInfo.m_slotReservation == 0 &&
             entry->m_splineInfo.m_laneTrackId != -1 &&
             entry->m_splineInfo.m_trafficVehicleIdx != -1 &&
             entry->m_splineInfo.m_laneTrackId == keyA &&
             entry->m_splineInfo.m_trafficVehicleIdx == keyB)) {
            entry->m_splineInfo.m_slotReservation = 0;
            entry->m_splineInfo.m_laneTrackId = -1;
            entry->m_splineInfo.m_trafficVehicleIdx = -1;
            if (entry->m_splineInfo.m_splineTarget != 0) {
                entry->m_state = 1;
                memset(&entry->m_splineInfo.m_splineTarget, 0, sizeof(entry->m_splineInfo.m_splineTarget));
                DetachAIAndReleaseSlot(entry);
            }
            break;
        }
        it = it->next;
    }
}
