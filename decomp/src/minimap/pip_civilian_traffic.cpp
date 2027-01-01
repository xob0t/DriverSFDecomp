#include <string.h>
#include "minimap/PipCivilianTraffic.h"
#include "minimap/ZapLevel.h"

// =========================================================================
// MoviePlayer
// =========================================================================

// FUNCTION: DRIVER 0x0076CB60
void MoviePlayer::DrawWithIdentity(void *param1, float x, float y, float w, float h, uint32_t param7, uint32_t param8) {
    Mat44Ex identity;
    identity.SetIdentity();
    MovieDraw(param1, x, y, w, h, &identity, param7, param8);
}

// FUNCTION: DRIVER 0x0076CBC0
void MoviePlayer::DrawCenteredUnitQuad(void *param1, const Mat44f *mat, uint32_t param4, uint32_t param5) {
    MovieDraw(param1, -0.5f, -0.5f, 1.0f, 1.0f, mat, param4, param5);
}

// FUNCTION: DRIVER 0x0076CC00
void *MoviePlayer::ScalarDeletingDtor(uint8_t flags) {
    this->MoviePlayer::~MoviePlayer();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// =========================================================================
// PIPManager & PIPMirror
// =========================================================================

// FUNCTION: DRIVER 0x0076CCB0
bool8_t PIPManager::IsActive() const {
    return m_isActive;
}

// FUNCTION: DRIVER 0x0076CCC0
int32_t PIPManager::GetMode() const {
    return m_pipMode;
}

// FUNCTION: DRIVER 0x0076CCD0
int32_t PIPManager::ParseActivateCommand(const char *cmd) {
    if (_strnicmp(cmd, "playfmv ", 8) == 0) {
        Str_CopySafe(m_activePayloadStr, 0x400, cmd + 8);
        return 2;
    }
    if (_strnicmp(cmd, "preview ", 8) == 0) {
        Str_CopySafe(m_activePayloadStr, 0x400, cmd + 8);
        return 3;
    }
    return 1;
}

// FUNCTION: DRIVER 0x0076CD50
uint64_t PIPManager::GetRenderTargetTexture() {
    RenderTarget *rt = m_renderTarget;
    if (rt != 0) {
        return rt->GetTexture(0, 0);
    }
    return 0xFFFFFFFFFFFFFFFFULL;
}

// FUNCTION: DRIVER 0x0076CD70
bool PIPManager::CheckOccupantAnimEvent(GameVehicle *vehicle, const PipAnimEventRequest *req) {
    char buf[1024];
    Str_CopySafe(buf, 0x400, req->m_name);
    int32_t len = static_cast<int32_t>(strlen(buf));
    if (len > 4) {
        buf[len - 4] = '\0';
        bool found = false;
        for (uint32_t i = 0; i < 4; ++i) {
            OccupantActorRef ref = ReadVolatile(vehicle)->GetOccupantActor(i);
            if (ref.m_ptr != 0) {
                found = found || ref.m_ptr->m_animControl.HasTransitionForEvent(buf);
            }
        }
        if (found) {
            Str_CopySafe(m_activePayloadStr, 0x400, buf);
        }
        return found;
    }
    return false;
}

// FUNCTION: DRIVER 0x0076D860
void PIPManager::SetCamera(const char *name) {
    int32_t slotId = ResolveCameraName(name);
    AttachCameraToPlayerVehicle(slotId);
}

// FUNCTION: DRIVER 0x0076D880
bool8_t PIPManager::IsReadyToDisplay() {
    if (m_isActive != 0 && m_isVideoPlaying != 0) {
        if (Engine::Get()->m_moviePlayer->GetCurrentFrame() < 0) {
            return 0;
        }
    }
    return m_isActive;
}

// FUNCTION: DRIVER 0x0076E040
PIPManager::~PIPManager() {
    if (m_isVideoPlaying != 0) {
        Engine::Get()->m_moviePlayer->StopAndClose();
    }
    if (m_renderView != 0) {
        Engine::GetShiftRenderOwner()->DestroyViewportAndRenderTarget(&m_renderView);
    }
    if (m_renderTarget != 0) {
        Engine::GetGraphicsManager()->DestroyRenderTarget(&m_renderTarget);
    }
}

// FUNCTION: DRIVER 0x0076E3F0
void *PIPManager::ScalarDeletingDtor(uint8_t flags) {
    this->PIPManager::~PIPManager();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x0076EAC0
PIPMirror::~PIPMirror() {
    if (m_renderView != 0) {
        Engine::Get()->m_shiftRenderOwner->DestroyViewportAndRenderTarget(&m_renderView);
    }
    if (m_renderTarget != 0) {
        Engine::Get()->m_graphicsManager->DestroyRenderTarget(&m_renderTarget);
    }
}

// FUNCTION: DRIVER 0x0076EE50
void *PIPMirror::ScalarDeletingDtor(uint8_t flags) {
    this->PIPMirror::~PIPMirror();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// =========================================================================
// TrafficRoadOverlay & TrafficRoad
// =========================================================================

// FUNCTION: DRIVER 0x0076EEA0
uint32_t CivilianTrafficManager::GetRoadOverlayStateForDirection(const RoadSegment *seg, int32_t dir) {
    return TrafficRoadOverlay_GetEntry(seg)->m_overlayState[dir];
}

// FUNCTION: DRIVER 0x0076EEC0
bool CivilianTrafficManager::RoadUpdateInProgress() const {
    return m_roadUpdateInProgress != 0 || m_lastUpdateTime < m_roadUpdateSettleTime;
}

static __forceinline void ClearPrevLaneLink(TrafficLaneTrack *lane) {
    TrafficRoad *prev = lane->m_prevRoad;
    if (prev != 0) {
        TrafficLaneTrack *other = &prev->m_lanes[lane->m_prevLaneIndex];
        other->m_nextRoad = 0;
        other->m_nextLaneIndex = 0;
        lane->m_prevRoad = 0;
        lane->m_prevLaneIndex = 0;
    }
}

static __forceinline void ClearNextLaneLink(TrafficLaneTrack *lane) {
    TrafficRoad *next = lane->m_nextRoad;
    if (next != 0) {
        TrafficLaneTrack *other = &next->m_lanes[lane->m_nextLaneIndex];
        other->m_prevRoad = 0;
        other->m_prevLaneIndex = 0;
        lane->m_nextRoad = 0;
        lane->m_nextLaneIndex = 0;
    }
}

// FUNCTION: DRIVER 0x0076EF00
void CivilianTrafficManager::UnlinkAdjacentRoadLanes(TrafficRoad *road) {
    uint8_t count = road->m_laneCount;
    for (uint8_t i = 0; i < count; ++i) {
        ClearPrevLaneLink(&road->m_lanes[i]);
        ClearNextLaneLink(&road->m_lanes[i]);
    }
}

// =========================================================================
// CivilianTrafficManager
// =========================================================================

// FUNCTION: DRIVER 0x0076EF80
void CivilianTrafficManager::HardcodeSimulationArea(const void *roadList) {
    m_roadSelector.HardcodeSimulationArea(static_cast<const HardcodeRoadList *>(roadList));
}

// FUNCTION: DRIVER 0x0076EF90
void CivilianTrafficManager::DeharcodeSimulationArea() {
    m_roadSelector.DeharcodeSimulationArea();
}

// FUNCTION: DRIVER 0x0076EFA0
void CivilianTrafficManager::NotifyOfZapLevelChange(ZapLevelArg level) {
    m_roadSelector.NotifyOfZapLevelChange(ZapLevel(level.m_level));
}

// FUNCTION: DRIVER 0x0076F490
TrafficSlotHandle CivilianTrafficManager::GetCivilianTrafficVehicleForGivenLaneTrackAndVehicleIndices(int32_t laneTrackId, int32_t vehicleIdx) {
    TrafficSlotHandle result;
    if (laneTrackId == -1 || vehicleIdx == -1) {
        __debugbreak();
    }
    TrafficRoadIter end(reinterpret_cast<IntrusiveNode<TrafficRoad> *>(&m_activeRoadPool.sentinel));
    for (TrafficRoadIter it(m_activeRoadPool.sentinel.next); it != end; ++it) {
        result = it->FindSlotByLaneAndVehicleId(laneTrackId, vehicleIdx);
        if (result.m_slot != 0) {
            return result;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x0076F520
void CivilianTrafficManager::CollectSpawnCandidates(TrafficSpawnCandidateList *outList, float param3) {
    IntrusiveNode<TrafficRoad> *end = reinterpret_cast<IntrusiveNode<TrafficRoad> *>(&m_activeRoadPool.sentinel);
    for (IntrusiveNode<TrafficRoad> *it = m_activeRoadPool.sentinel.next; it != end; it = it->next) {
        if (outList->IsFull()) {
            return;
        }
        it->value.CollectSpawnCandidates(outList, param3);
    }
}

// FUNCTION: DRIVER 0x0076F770
bool CivilianTrafficManager::HasRoadSetChanged() const {
    const IntrusiveNode<TrafficRoad> *activeIt = m_activeRoadPool.sentinel.next;
    const RoadDirPair *wantedIt = m_roadSelector.m_wantedRoads;
    const IntrusiveNode<TrafficRoad> *activeEnd = reinterpret_cast<const IntrusiveNode<TrafficRoad> *>(&m_activeRoadPool.sentinel);
    const RoadDirPair *wantedEnd = wantedIt + m_roadSelector.m_wantedRoadCount;
    while (activeIt != activeEnd && wantedIt != wantedEnd) {
        RoadDirPair cur(activeIt->value.m_roadSegment, activeIt->value.m_direction);
        if (TrafficRoadKey_Encode(&cur) != TrafficRoadKey_Encode(wantedIt)) {
            return true;
        }
        activeIt = activeIt->next;
        ++wantedIt;
    }
    if (activeIt != activeEnd || wantedIt != wantedEnd) {
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0076F800
TrafficSlotHandle CivilianTrafficManager::FindSlotByTrafficVehicle(TrafficVehicle *veh) {
    TrafficSlotHandle result;
    TrafficRoadIter it(m_activeRoadPool.sentinel.next);
    TrafficRoadIter end(reinterpret_cast<IntrusiveNode<TrafficRoad> *>(&m_activeRoadPool.sentinel));
    for (; it != end; ++it) {
        result = it->FindSlotByTrafficVehicle(veh);
        if (result.m_slot != 0) {
            break;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x0076F890
void CivilianTrafficManager::PinRoadForSimulation(RoadSegment *roadSeg, uint32_t dir) {
    RoadDirPair pair;
    pair.first = roadSeg;
    pair.second = dir;
    m_roadSelector.PinRoad(&pair);
}

// FUNCTION: DRIVER 0x0076F920
bool CivilianTrafficManager::ReleaseSlotReservation(uint32_t resId) {
    TrafficReservationNode *node = m_reservationMap.FindInline(resId);
    if (node != 0) {
        node->m_pair.m_value.m_slot->m_reservationId = 0;
        m_reservationMap.Erase(TrafficReservationIter(node));
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0076F990
void CivilianTrafficManager::RemoveActiveRoad(IntrusiveNode<TrafficRoad> **it) {
    m_totalActiveLanes -= (*it)->value.m_laneCount;
    UnlinkAdjacentRoadLanes(&(*it)->value);
    (*it)->value.TeardownLanes(&m_slotPool, &m_vehiclePool, &m_carrierCallbackMap, &m_reservationMap);
    IntrusiveNode<TrafficRoad> *node = *it;
    *it = node->next;
    IntrusiveNode<TrafficRoad> *prev = node->prev;
    IntrusiveNode<TrafficRoad> *next = node->next;
    prev->next = next;
    next->prev = prev;
    node->prev = reinterpret_cast<IntrusiveNode<TrafficRoad> *>(m_activeRoadPool.pool_free_head);
    m_activeRoadPool.free_count++;
    m_activeRoadPool.active_count--;
    m_activeRoadPool.pool_free_head = node;
}

static __forceinline IntrusiveNode<TrafficVehicle> *FindVehNodeByGameVehicle(
    IntrusiveNode<TrafficVehicle> *end,
    IntrusiveNode<TrafficVehicle> *it,
    GameVehicle *gameVeh) {
    while (it != end && it->value.m_gameVehicle != gameVeh) {
        it = it->next;
    }
    return it;
}

// FUNCTION: DRIVER 0x0076FA30
TrafficVehicle *CivilianTrafficManager::GetLaneTrackAndVehicleIDs(GameVehicle *gameVeh) {
    IntrusiveNode<TrafficVehicle> *end = reinterpret_cast<IntrusiveNode<TrafficVehicle> *>(&m_vehiclePool.m_activeSentinel);
    IntrusiveNode<TrafficVehicle> *it = FindVehNodeByGameVehicle(
        end,
        m_vehiclePool.m_activeSentinel.next,
        gameVeh);
    if (it != reinterpret_cast<IntrusiveNode<TrafficVehicle> *>(&m_vehiclePool.m_activeSentinel)) {
        return &it->value;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0076FA60
bool CivilianTrafficManager::DespawnTrafficVehicle(TrafficVehicle *veh) {
    if (veh != 0) {
        TrafficSlotHandle handle = ResolveSlotHandle(veh);
        handle.m_laneTrack->UnlinkVehicleFromActiveList(handle.m_slot);
        return m_vehiclePool.DestroyVehicle(veh);
    }
    return false;
}

// FUNCTION: DRIVER 0x0076FB60
void CivilianTrafficManager::SetTrafficOnOff(bool8_t enabled) {
    if (m_trafficEnabled != enabled) {
        m_trafficEnabled = enabled;
        m_forceFullRebuild = enabled;
        m_roadUpdateInProgress = 0;
        m_roadRemovalPassActive = 0;
        if (enabled == 0) {
            while (m_activeRoadPool.active_count != 0) {
                IntrusiveNode<TrafficRoad> *it = m_activeRoadPool.sentinel.next;
                RemoveActiveRoad(&it);
            }
            m_roadUpdateSettleTime = -1.0f;
        }
    }
}

// FUNCTION: DRIVER 0x0076FBD0
TrafficSlotHandle CivilianTrafficManager::FindSlotHandleByGameVehicle(GameVehicle *gameVeh) {
    TrafficVehicle *tv = GetLaneTrackAndVehicleIDs(gameVeh);
    if (tv != 0) {
        return ResolveSlotHandle(tv);
    }
    return TrafficSlotHandle();
}

// FUNCTION: DRIVER 0x0076FC50
void CivilianTrafficManager::ResetTrafficSystem() {
    if (m_trafficEnabled != 0) {
        SetTrafficOnOff(0);
        SetTrafficOnOff(1);
    }
}

// FUNCTION: DRIVER 0x0076FC90
void CivilianTrafficManager::Shutdown() {
    SetTrafficOnOff(0);
    m_slotPool.ResetOnShutdown();
    m_vehiclePool.Reset();
    Engine::GetGameVehicleManager()->UnregisterRoleOwner(1);
}

// FUNCTION: DRIVER 0x0076FD30
void CivilianTrafficManager::SetTrafficStoppedOnOff(bool8_t stopped, float stopTime) {
    if (m_trafficStopped != stopped) {
        m_trafficStopped = stopped;
        if (stopped != 0) {
            if (-1.0f == stopTime) {
                stopTime = Engine::Get()->m_networkClock->m_simTimeSec;
            }
            m_trafficStopTime = stopTime;
        }
        ResetTrafficSystem();
    }
}

// FUNCTION: DRIVER 0x0076FDD0
void CivilianTrafficManager::SetTrafficAbandonedOnOff(bool8_t abandoned) {
    m_trafficAbandoned = abandoned;
    SetTrafficStoppedOnOff(abandoned, -1.0f);
}

// FUNCTION: DRIVER 0x0076FDF0 SIZE 0xC6
bool CivilianTrafficManager::SetTrafficSet(uint32_t setHash, uint32_t variant) {
    RoadAtlasTrafficSetEntry *entry = g_TrafficSettingsTable->FindTrafficSet(setHash);
    if (entry != 0) {
        SetTrafficOnOff(0);
        m_trafficSetHash = setHash;
        m_trafficSetVariant = variant;
        TrafficLaneTrack_RefreshAllSpeedLimits();
        uint32_t models[40];
        int32_t count = entry->m_counts[m_trafficSetVariant];
        int32_t start = entry->m_starts[m_trafficSetVariant];
        for (int32_t i = 0; i < count; ++i) {
            models[i] = g_TrafficSettingsTable->m_trafficModelIds[start + i];
        }
        Engine::Get()->m_trafficSpooler->RequestTrafficVehicles(models, count);
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0076FFE0 SIZE 0xE9
Mat44fWords CivilianTrafficManager::EvaluateSlotTransform(const TrafficSlotHandle *handle) {
    if (handle->IsValid()) {
        RoadLane *lane = handle->m_laneTrack->m_roadLane;
        float roadLen = lane->m_offsetCurve.GetRoadLength();
        float sPos = handle->m_slot->m_sPos;
        if (!(roadLen > sPos) && lane->m_connectorCount != 0) {
            return lane->GetConnector(0)->EvaluateMatrix(sPos - roadLen);
        }
        RoadSplineSpanCache cache = { 0, 0, 0, 0 };
        return lane->EvaluateMatrixAtDistance(sPos, handle->m_laneTrack->m_direction, &cache);
    } else {
        __debugbreak();
        return Mat44fWords();
    }
}

// FUNCTION: DRIVER 0x007700D0
uint32_t CivilianTrafficManager::ReserveSlot(const TrafficSlotHandle *handle) {
    if (handle->IsValid() && !m_reservationMap.IsFull()) {
        ++g_TrafficReservationNextId;
        *m_reservationMap.FindOrInsert(&g_TrafficReservationNextId) = *handle;
        handle->m_slot->m_reservationId = g_TrafficReservationNextId;
        return g_TrafficReservationNextId;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00770170
TrafficSlotHandle CivilianTrafficManager::LookupReservedSlot(uint32_t resId) {
    TrafficSlotHandle result;
    TrafficReservationNode *node = m_reservationMap.FindInline(resId);
    if (node != 0) {
        result = node->m_pair.m_value;
        result.m_timestamp = Engine::Get()->m_networkClock->m_simTimeSec;
    }
    return result;
}

// FUNCTION: DRIVER 0x007704F0
bool CivilianTrafficManager::RemoveVehicleFromSlot(const TrafficSlotHandle *handle) {
    if (handle->IsValid()) {
        TrafficVehicle *tv = handle->m_slot->m_trafficVehicle;
        if (tv != 0) {
            uint32_t resId = handle->m_slot->m_reservationId;
            if (resId != 0) {
                TrafficSlotHandle reserved = LookupReservedSlot(resId);
                if (reserved.m_isReserved != 0) {
                    ReleaseSlotReservation(resId);
                }
            }
            ReadVolatile(handle->m_laneTrack)->UnlinkVehicleFromActiveList(handle->m_slot);
            m_vehiclePool.ReleaseVehicleKeepGameVehicle(tv);
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x00770580
void CivilianTrafficManager::RegisterCarrierCallback(int32_t roleId, void *callback) {
    if (m_carrierCallbackMap.m_activeCount != 16) {
        m_carrierCallbackMap.OperatorIndex(roleId).m_ptr = callback;
    }
}

// FUNCTION: DRIVER 0x007705B0
void CivilianTrafficManager::UnregisterCarrierCallback(int32_t roleId) {
    KeyedMap16Node *node = m_carrierCallbackMap.FindNode(roleId);
    if (node != m_carrierCallbackMap.End()) {
        m_carrierCallbackMap.EraseNode(node);
    }
}

// FUNCTION: DRIVER 0x00770780
void CivilianTrafficManager::Init() {
    m_roadSelector.Init();
    m_wantedRoadCursor = m_roadSelector.WantedEnd();
    m_activeRoadCursor = reinterpret_cast<IntrusiveNode<TrafficRoad> *>(&m_activeRoadPool.sentinel);
    m_slotPool.ResetOnInit();
    m_vehiclePool.InitDirtDamageTable();
    EngineGameVehicleManagerProxy()->RegisterRoleOwner(1, RoleOwnerArg(this));
    const char *name = "Chapter 1";
    uint32_t hash = Hash_ComputeCrc32(reinterpret_cast<const uint8_t *>(name), static_cast<uint32_t>(strlen(name)), 0xFFFFFFFFu);
    SetTrafficSet(hash, 0);
}

// FUNCTION: DRIVER 0x00770820
Vec4fWords CivilianTrafficManager::GetSlotPosition(const TrafficSlotHandle *handle) {
    return EvaluateSlotTransform(handle).GetRow3();
}

// =========================================================================
// TrafficReservationMap & KeyedMap16
// =========================================================================

// FUNCTION: DRIVER 0x00770F10
TrafficReservationIter TrafficReservationMap::Erase(TrafficReservationIter it) {
    uint32_t key = it.m_node->m_pair.m_key;
    uint32_t bucket = key - (key / 37u) * 37u;
    TrafficReservationNode *cur = m_buckets[bucket];
    if (it.m_node == cur) {
        TrafficReservationNode *prev = m_listHead;
        if (it.m_node != prev) {
            for (cur = prev->m_listNext; cur != it.m_node; cur = cur->m_listNext) {
                prev = cur;
            }
            prev->m_listNext = cur->m_listNext;
        } else {
            m_listHead = cur->m_listNext;
        }
        m_buckets[bucket] = cur->m_bucketNext;
    } else {
        TrafficReservationNode *prev = cur;
        for (cur = cur->m_bucketNext; cur != it.m_node; cur = cur->m_bucketNext) {
            prev = cur;
        }
        prev->m_bucketNext = cur->m_bucketNext;
        prev->m_listNext = cur->m_listNext;
    }
    ++it;
    cur->m_bucketNext = reinterpret_cast<TrafficReservationNode *>(m_poolFreeHead);
    m_poolFreeCount++;
    m_activeCount--;
    m_poolFreeHead = cur;
    return it;
}

// FUNCTION: DRIVER 0x00770FD0 SIZE 0x45
TrafficReservationIter TrafficReservationMap::Find(const uint32_t &key) {
    uint32_t k = key;
    uint32_t bucket = k - (k / 37u) * 37u;
    TrafficReservationNode *cur = m_buckets[bucket];
    while (cur != 0 && cur->m_pair.m_key != k) {
        cur = cur->m_bucketNext;
    }
    return TrafficReservationIter(cur);
}

// FUNCTION: DRIVER 0x00771020 SIZE 0xD5
TrafficSlotHandle *TrafficReservationMap::FindOrInsert(const uint32_t *key) {
    uint32_t k = *key;
    uint32_t bucket = k - (k / 37u) * 37u;
    TrafficReservationNode **slot = &m_buckets[bucket];
    for (TrafficReservationNode *cur = *slot; cur != 0; cur = cur->m_bucketNext) {
        if (cur->m_pair.m_key == k) {
            return &cur->m_pair.m_value;
        }
    }
    TrafficSlotHandle defaultVal;
    TrafficReservationPair pair(k, defaultVal);
    TrafficReservationNode *node = AllocAndCopy20(&pair);
    if (*slot != 0) {
        node->m_listNext = (*slot)->m_listNext;
        node->m_bucketNext = (*slot)->m_bucketNext;
        (*slot)->m_listNext = node;
        (*slot)->m_bucketNext = node;
        return &node->m_pair.m_value;
    }
    node->m_listNext = m_listHead;
    node->m_bucketNext = 0;
    *slot = node;
    m_listHead = node;
    return &node->m_pair.m_value;
}

// FUNCTION: DRIVER 0x00771100 SIZE 0x49
KeyedMap16Range *KeyedMap16::EqualRange(KeyedMap16Range *out, const int32_t &key) {
    KeyedMap16Node *first = m_sentinelNext;
    KeyedMap16Node *end = reinterpret_cast<KeyedMap16Node *>(&m_sentinelPrev);
    while (first != end && first->entry.m_key < key) {
        first = first->next;
    }
    KeyedMap16Node *second = first;
    while (second != end && !(key < second->entry.m_key)) {
        second = second->next;
    }
    out->first = first;
    out->second = second;
    return out;
}

// FUNCTION: DRIVER 0x0077A200
void TrafficVehiclePool::InitDirtDamageTable() {
    m_dirtDamageTable[0]  = TrafficDirtDamageRange(0.5f,  0.5f);
    m_dirtDamageTable[1]  = TrafficDirtDamageRange(0.4f,  0.0f);
    m_dirtDamageTable[2]  = TrafficDirtDamageRange(0.4f,  0.0f);
    m_dirtDamageTable[3]  = TrafficDirtDamageRange(0.4f,  0.0f);
    m_dirtDamageTable[4]  = TrafficDirtDamageRange(0.5f,  0.25f);
    m_dirtDamageTable[5]  = TrafficDirtDamageRange(0.75f, 0.5f);
    m_dirtDamageTable[6]  = TrafficDirtDamageRange(0.75f, 0.5f);
    m_dirtDamageTable[7]  = TrafficDirtDamageRange(0.75f, 0.5f);
    m_dirtDamageTable[8]  = TrafficDirtDamageRange(0.75f, 0.5f);
    m_dirtDamageTable[9]  = TrafficDirtDamageRange(0.0f,  0.0f);
    m_dirtDamageTable[10] = TrafficDirtDamageRange(0.75f, 0.5f);
    m_dirtDamageTable[11] = TrafficDirtDamageRange(0.75f, 0.5f);
    m_dirtDamageTable[12] = TrafficDirtDamageRange(0.15f, 0.15f);
    m_dirtDamageTable[13] = TrafficDirtDamageRange(0.15f, 0.15f);
    m_dirtDamageTable[14] = TrafficDirtDamageRange(0.75f, 0.75f);
    m_dirtDamageTable[15] = TrafficDirtDamageRange(0.2f,  0.3f);
    m_dirtDamageTable[16] = TrafficDirtDamageRange(0.2f,  0.3f);
    m_dirtDamageTable[17] = TrafficDirtDamageRange(0.2f,  0.3f);
    m_dirtDamageTable[18] = TrafficDirtDamageRange(0.0f,  0.0f);
    m_dirtDamageTable[19] = TrafficDirtDamageRange(0.0f,  0.0f);
    m_dirtDamageTable[20] = TrafficDirtDamageRange(0.0f,  0.0f);
    m_dirtDamageTable[21] = TrafficDirtDamageRange(0.5f,  0.25f);
    m_dirtDamageTable[22] = TrafficDirtDamageRange(0.0f,  0.15f);
    m_dirtDamageTable[23] = TrafficDirtDamageRange(0.75f, 0.25f);
    m_dirtDamageTable[24] = TrafficDirtDamageRange(0.0f,  0.0f);
}

// FUNCTION: DRIVER 0x0085E110
void AnimControlInstance::ClearActiveHeaders() {
    state_00 = 0;
    memset(block_a, 0, 4);
    memset(block_b, 0, 4);
}

// FUNCTION: DRIVER 0x0090D930
uint8_t RoadLane::GetOutgoingLinkCount() const {
    return m_outgoingLinkCountAndFlags & 0x7F;
}

// Zero-filled .data in PC 1.04.
uint32_t g_TrafficReservationNextId = 0; // 0x013C1FB8

// FUNCTION: DRIVER 0x0077B380
bool8_t __cdecl Float_IsStrictlyInCyclicRange(float start, float value, float end) {
    int a = value >= start;
    int b = end >= value;
    int c = end >= start;
    return c ^ b ^ a;
}
