#include "citylock/RadiusCallbackEntry.h"
#include "citylock/RouteArrowsTracking.h"

#pragma comment(linker, "/alternatename:?Insert@?$KeyedMap16@HH$0EA@@@QAE?AU?$KeyedMapIter@HH@@PAU?$KeyedMapNode@HH@@ABU?$KeyedMapPair@HH@@@Z=?Insert@?$FixedKeyedMap@HPBD$0L@@@QAE?AU?$KeyedMapIterator@U?$KeyedMapPair@HPBD@@@@U2@ABU?$KeyedMapPair@HPBD@@@Z")
#pragma comment(linker, "/alternatename:?Insert@KeyedMap16@@QAE?AUKeyedMap16Iter@@PAUKeyedMap16Node@@ABUKeyedMap16Entry@@@Z=?Insert@?$FixedKeyedMap@HPBD$0L@@@QAE?AU?$KeyedMapIterator@U?$KeyedMapPair@HPBD@@@@U2@ABU?$KeyedMapPair@HPBD@@@Z")
#pragma comment(linker, "/alternatename:?InsertBefore@CameraMap@@QAE?AUCameraMapIterator@@PAUCameraMapNode@@ABUCameraMapPair@@@Z=?Insert@?$FixedKeyedMap@HPBD$0L@@@QAE?AU?$KeyedMapIterator@U?$KeyedMapPair@HPBD@@@@U2@ABU?$KeyedMapPair@HPBD@@@Z")
#pragma comment(linker, "/alternatename:?InsertNode@?$FixedKeyedMap@HM$02@@QAE?AU?$KeyedMapIterator@HM@@U2@ABU?$KeyedMapPair@HM@@@Z=?Insert@?$FixedKeyedMap@HPBD$0L@@@QAE?AU?$KeyedMapIterator@U?$KeyedMapPair@HPBD@@@@U2@ABU?$KeyedMapPair@HPBD@@@Z")
#pragma comment(linker, "/alternatename:?InsertNode@CStrKeyedMap16@@QAEPAPAUCStrMapNode@@PAPAU2@PAU2@PBUCStrIntPair@@@Z=?Insert@?$FixedKeyedMap@HPBD$0L@@@QAE?AU?$KeyedMapIterator@U?$KeyedMapPair@HPBD@@@@U2@ABU?$KeyedMapPair@HPBD@@@Z")
#pragma comment(linker, "/alternatename:?InsertOut@KeyedMap16SceneExtern@@QAEPAUKeyedMapSceneIterPod@@PAU2@PAU?$KeyedMapNode@HU?$PtrHandle@VCutsceneScene@@@@@@ABUKeyedMapScenePairPod@@@Z=?Insert@?$FixedKeyedMap@HPBD$0L@@@QAE?AU?$KeyedMapIterator@U?$KeyedMapPair@HPBD@@@@U2@ABU?$KeyedMapPair@HPBD@@@Z")

// ============================================================================
// RouteArrowsManager & RouteArrowsPlayerSlot
// ============================================================================

// FUNCTION: DRIVER 0x007D4350
void RouteArrowsManager::SetTargetCheckpointTrackerId(int32_t playerIdx, int32_t trackerId) {
    m_slots[playerIdx].m_targetVehicle = 0;
    m_slots[playerIdx].m_targetTrackerId = trackerId;
}

// FUNCTION: DRIVER 0x007D4480
void RouteArrowsManager::SetTargetVehicle(int32_t playerIdx, GameVehicleHandle vehicle) {
    m_slots[playerIdx].m_targetVehicle = 0;
    int32_t raceId = vehicle.ptr->GetRaceId();
    RaceManager *rm = GetEngine()->m_raceManager;
    RaceHandle race = rm->FindRaceById(raceId);
    if (vehicle.ptr != 0 && race.m_ptr != 0 && race.m_ptr->HasRacer(vehicle.ptr)) {
        m_slots[playerIdx].m_targetVehicle = vehicle.ptr;
        float distSq = 0.0f;
        Mat44f worldMat = *vehicle.ptr->GetWorldMatrix();
        m_slots[playerIdx].m_currentRouteDistance = m_slots[playerIdx].m_route.ProjectPointGlobalOriented(
            &worldMat.row3, &worldMat.row2, &distSq, &m_slots[playerIdx].m_projectionHint);
    }
}

// FUNCTION: DRIVER 0x007D4860
void RouteArrowsManager::HideArrows(int32_t playerIdx) {
    for (int32_t i = 0; i < 10; ++i) {
        if (m_slots[playerIdx].m_markerSlots[i].m_visible != 0) {
            MinimapMarkerManager *mm = GetEngine()->m_minimapMarkerManager;
            mm->SetWorldMarkerVisible(
                *reinterpret_cast<const volatile int32_t *>(&m_slots[playerIdx].m_markerSlots[i].m_markerHandle), 0);
            m_slots[playerIdx].m_markerSlots[i].m_visible = 0;
        }
    }
}

// FUNCTION: DRIVER 0x007D48D0
void RouteArrowsManager::ClearArrows(int32_t playerIdx) {
    m_slots[playerIdx].m_route.Clear();
    m_slots[playerIdx].m_arrowCount = 0;
    m_slots[playerIdx].m_targetVehicle = 0;
    *reinterpret_cast<volatile int32_t *>(&m_slots[playerIdx].m_targetTrackerId) = -1;
    m_slots[playerIdx].m_updateThrottleTicks = 0;
    HideArrows(playerIdx);
    for (int32_t i = 0; i < 10; ++i) {
        if (m_slots[playerIdx].m_markerSlots[i].m_markerHandle != -1) {
            int32_t *p = &m_slots[playerIdx].m_markerSlots[i].m_markerHandle;
            Engine *eng = GetEngine();
            int32_t h = *p;
            MinimapMarkerManager *mm = eng->m_minimapMarkerManager;
            mm->DeleteWorldMarker(h, 0);
            *p = -1;
        }
    }
}

// FUNCTION: DRIVER 0x007D4960
void RouteArrowsManager::SetHidden(int32_t playerIdx, bool8_t hidden) {
    m_slots[playerIdx].m_isHidden = hidden;
    if (hidden != 0) {
        HideArrows(playerIdx);
    }
}

// 0x007D5290 RouteArrowsManager::RouteArrowsManager() is in wip.cpp (89.26% fuzzy)

// FUNCTION: DRIVER 0x007D5360 SIZE 0x56
RouteArrowsManager::~RouteArrowsManager() {
    for (int32_t i = 0; i < 2; ++i) {
        m_slots[i].m_targetVehicle = 0;
        ClearArrows(i);
    }
}

// FUNCTION: DRIVER 0x007D53C0
void RouteArrowsManager::Update() {
    for (int32_t i = 0; i < LocalPlayerCountService::FromSlot(GetEngine()->m_localPlayerCount)->m_count; ++i) {
        RouteArrowsPlayerSlot &slot = m_slots[i];
        if (!slot.m_route.IsEmpty() && slot.m_arrowCount != 0) {
            if (slot.m_targetVehicle != 0) {
                if (slot.m_updateThrottleTicks == 0) {
                    GameVehicle *v = *reinterpret_cast<GameVehicle * volatile *>(&slot.m_targetVehicle);
                    UpdateForVehicle(i, v);
                    slot.m_updateThrottleTicks = 15;
                }
                --slot.m_updateThrottleTicks;
            } else if (slot.m_targetTrackerId != -1) {
                if (slot.m_updateThrottleTicks == 0) {
                    UpdateForCheckpointTracker(i, slot.m_targetTrackerId);
                    slot.m_updateThrottleTicks = 15;
                }
                --slot.m_updateThrottleTicks;
            }
        }
    }
}

// FUNCTION: DRIVER 0x007D5CE0
RouteArrowsPlayerSlot::RouteArrowsPlayerSlot()
    : m_arrowCount(0) {
}

// ============================================================================
// RouteArrowArray VC9 STL heap & copy_backward COMDATs
// ============================================================================

// VC9 <algorithm> predicate overload specialized for RouteArrowIter below.
namespace std {
    template<class Iter, class Diff, class Value, class Pred>
    inline void __cdecl _Adjust_heap(Iter, Diff, Diff, Value, Pred);
}

// FUNCTION: DRIVER 0x007D5A70 SIZE 0xB4
template <>
void __cdecl std::_Adjust_heap(
    RouteArrowIter first,
    ptrdiff_t hole,
    ptrdiff_t bottom,
    RouteArrowEntry val,
    RouteArrowCmpFn pred)
{
    ptrdiff_t top = hole;
    ptrdiff_t idx = 2 * hole + 2;

    for (; idx < bottom; idx = 2 * idx + 2) {
        if (pred(*(first + idx), *(first + (idx - 1)))) {
            --idx;
        }
        *(first + hole) = *(first + idx);
        hole = idx;
    }

    if (idx == bottom) {
        *(first + hole) = *(first + (bottom - 1));
        hole = bottom - 1;
    }
    RouteArrowArray_PushHeap(first, hole, top, val, pred);
}

// FUNCTION: DRIVER 0x007D5B30
RouteArrowIter __cdecl RouteArrowArray_CopyBackwardWrapper(
    RouteArrowIter first,
    RouteArrowIter last,
    RouteArrowIter dest,
    std::random_access_iterator_tag,
    std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag)
{
    RouteArrowIter result = dest - (last - first);
    RouteArrowArray_CopyBackward(
        first, last, dest,
        std::forward_iterator_tag(),
        std::_Nonscalar_ptr_iterator_tag(),
        std::_Range_checked_iterator_tag());
    return result;
}

// FUNCTION: DRIVER 0x007D61D0
void __cdecl RouteArrowArray_SortHeap(
    RouteArrowIter first,
    RouteArrowIter last,
    RouteArrowCmpFn pred)
{
    for (; 1 < last - first; --last) {
        std::pop_heap(first, last, pred);
    }
}

// ============================================================================
// GameplayTracking Event Formatters
// ============================================================================

// FUNCTION: DRIVER 0x007D6400
void __cdecl GameplayTracking_FormatEmptyEvent(char *dst) {
    Str_CopySafe(dst, 0x100, "");
}

// FUNCTION: DRIVER 0x007D6420
void __cdecl GameplayTracking_FormatPlayerCollisionEvent(char *dst, const GameplayTrackingEventData *data) {
    Game_Snprintf(
        dst, 0x100,
        "LVLNAME=%s&MISSIONNAME=%s&MATCHID=%s&PLAYERID=%s&SERIOUSPLAYERCOLLISIONS=%s&X=%.2f&Y=%.2f&Z=%.2f",
        data->m_lvlName,
        data->m_missionName,
        data->m_matchId,
        data->m_playerId,
        data->m_seriousPlayerCollisions,
        data->m_pos.x,
        data->m_pos.y,
        data->m_pos.z);
}

// FUNCTION: DRIVER 0x007D6470
void __cdecl GameplayTracking_FormatTerrainSwitchEvent(char *dst, const GameplayTrackingEventData *data) {
    Game_Snprintf(
        dst, 0x100,
        "LVLNAME=%s&MISSIONNAME=%s&MATCHID=%s&PLAYERID=%s&TERRAIN=%s&TIMESPENT=%f",
        data->m_lvlName,
        data->m_missionName,
        data->m_matchId,
        data->m_playerId,
        data->m_terrain,
        data->m_terrainTimeSpent);
}

// FUNCTION: DRIVER 0x007D64B0
void __cdecl GameplayTracking_FormatVehicleZapEvent(char *dst, const GameplayTrackingEventData *data) {
    Game_Snprintf(
        dst, 0x100,
        "MATCHID=%s&PLAYERID=%s&LVLNAME=%s&MISSIONNAME=%s&ZAPTYPE=%s&TIMESPENT=%f",
        data->m_matchId,
        data->m_playerId,
        data->m_lvlName,
        data->m_missionName,
        data->m_zapType,
        data->m_zapTimeSpent);
}

// FUNCTION: DRIVER 0x007D64F0
void __cdecl GameplayTracking_FormatVehicleSwitchEvent(char *dst, const GameplayTrackingEventData *data) {
    Game_Snprintf(
        dst, 0x100,
        "MATCHID=%s&PLAYERID=%s&LVLNAME=%s&MISSIONNAME=%s&CLASS=%i&TIMESPENT=%f",
        data->m_matchId,
        data->m_playerId,
        data->m_lvlName,
        data->m_missionName,
        data->m_vehicleClass,
        data->m_vehicleSwitchTimeSpent);
}

// FUNCTION: DRIVER 0x007D6530
void __cdecl GameplayTracking_FormatLevelEvent(char *dst, const GameplayTrackingEventData *data) {
    Game_Snprintf(
        dst, 0x100,
        "LVLNAME=%s&PLAYERID=%s",
        data->m_lvlName,
        data->m_playerId);
}

// FUNCTION: DRIVER 0x007D6560
void __cdecl GameplayTracking_FormatMatchMapEvent(char *dst, const GameplayTrackingEventData *data) {
    Game_Snprintf(
        dst, 0x100,
        "MATCHID=%s&MAP=%i&MPMODE=%s&PLAYERID=%s",
        data->m_matchId,
        data->m_mapId,
        data->m_mpMode,
        data->m_playerId);
}

// FUNCTION: DRIVER 0x007D6590
void __cdecl GameplayTracking_FormatPlayerPosEvent(char *dst, const GameplayTrackingEventData *data) {
    const char *inShiftStr = data->m_inShift != 0 ? "Yes" : "No";
    Game_Snprintf(
        dst, 0x100,
        "MATCHID=%s&LVLNAME=%s&MAP=%i&MPMODE=%s&PLAYERID=%s&MISSIONNAME=%s&X=%.2f&Y=%.2f&Z=%.2f&SPEED=%.2f&INSHIFT=%s",
        data->m_matchId,
        data->m_lvlName,
        data->m_mapId,
        data->m_mpMode,
        data->m_playerId,
        data->m_missionName,
        data->m_pos.x,
        data->m_pos.y,
        data->m_pos.z,
        data->m_speed,
        inShiftStr);
}

// ============================================================================
// GameplayTracking Lifecycle & Event Forwarding
// ============================================================================

// FUNCTION: DRIVER 0x007D6640
void GameplayTracking::OnMissionComplete() {
    if (m_isEnabled != 0) {
        m_subTrackers.GetDrivingTracker()->FlushTerrainSegment();
        m_subTrackers.GetDrivingTracker()->SetActiveVehicleModel(-1);
        m_subTrackers.GetMissionTracker()->OnMissionComplete();
    }
}

// FUNCTION: DRIVER 0x007D66A0
void GameplayTracking::OnMissionFail() {
    if (m_isEnabled != 0) {
        m_subTrackers.GetDrivingTracker()->SetActiveVehicleModel(-1);
        m_subTrackers.GetDrivingTracker()->FlushTerrainSegment();
        m_subTrackers.GetMissionTracker()->OnMissionFail();
    }
}

// FUNCTION: DRIVER 0x007D66E0
void GameplayTracking::Tick120Hz() {
    if (m_isEnabled != 0) {
        ++m_tickDivider120Hz;
        if (m_tickDivider120Hz >= 8) {
            m_tickDivider120Hz = 0;
            Update15Hz(1);
        }
    }
}

// FUNCTION: DRIVER 0x007D6710
void GameplayTracking::OnVehicleCollision(int32_t collisionType, const void *collisionInfo) {
    if (m_isEnabled != 0) {
        m_subTrackers.OnDrivingCollisionThunk(collisionType, collisionInfo);
    }
}

// FUNCTION: DRIVER 0x007D6730
void GameplayTracking::OnAbilityStarted(int32_t abilityIndex) {
    if (m_isEnabled != 0) {
        m_subTrackers.OnAbilityStartedThunk(abilityIndex);
    }
}

// FUNCTION: DRIVER 0x007D67D0
void GameplayTracking::OnCarSwap() {
    if (m_isEnabled != 0) {
        m_subTrackers.GetZapTracker()->OnSwapVehicle();
    }
}

// FUNCTION: DRIVER 0x007D67F0
void GameplayTracking::OnImpulse() {
    if (m_isEnabled != 0) {
        m_subTrackers.GetZapTracker()->IncrementImpulseCount();
    }
}

// FUNCTION: DRIVER 0x007D6810
void GameplayTracking::OnZapAttackHit() {
    if (m_isEnabled != 0) {
        m_subTrackers.GetZapTracker()->IncrementZapAttackHitCount();
    }
}

// FUNCTION: DRIVER 0x007D6830
void GameplayTracking::OnVehicleSpawn() {
    if (m_isEnabled != 0) {
        m_subTrackers.GetZapTracker()->OnSpawnVehicle();
    }
}

// FUNCTION: DRIVER 0x007D6850
void GameplayTracking::OnZapAttackMiss() {
    if (m_isEnabled != 0) {
        m_subTrackers.GetZapTracker()->IncrementZapAttackMissCount();
    }
}

// FUNCTION: DRIVER 0x007D68E0
void GameplayTracking::OnActiveVehicleSlotChanged() {
    m_subTrackers.GetZapTracker()->IncrementActiveSlotSwitchCount();
}

// FUNCTION: DRIVER 0x007D68F0
void GameplayTracking::OnZapAttackLockOnMiss() {
    m_subTrackers.GetZapTracker()->IncrementZapAttackLockOnMissCount();
}

// FUNCTION: DRIVER 0x007D6900
void GameplayTracking::SeedTimestamp() {
    uint64_t qpc;
    QueryPerformanceCounter(&qpc);
    m_sessionSeedQpc = reinterpret_cast<uint32_t>(this) + qpc;
}

// FUNCTION: DRIVER 0x007D6930
GameplayTracking::~GameplayTracking() {
    m_subTrackers.UnregisterDrivingVehicleListenerThunk();
}

// FUNCTION: DRIVER 0x007D69D0
void GameplayTracking::OnMatchEnd() {
    if (m_isOnlineMatchActive == 1) {
        m_subTrackers.GetDrivingTracker()->FlushTerrainSegment();
        m_subTrackers.GetDrivingTracker()->SetActiveVehicleModel(-1);
        GameplayTrackingEventData data;
        data.m_mpMode = m_subTrackers.GetMissionTracker()->GetCurrentMissionName();
        m_isOnlineMatchActive = 0;
        if (m_isEnabled != 0) {
            m_subTrackers.GetMissionTracker()->ClearMissionVehicles();
        }
    }
}

// FUNCTION: DRIVER 0x007D6A40
void GameplayTracking::OnSessionExit() {
    OnMatchEnd();
    m_subTrackers.GetMissionTracker()->OnSessionExit();
}

// FUNCTION: DRIVER 0x007D6DB0
void GameplayTracking::OnMatchStart(const char *mpMode) {
    m_isOnlineMatchActive = 1;
    GameplayTrackingEventData data;
    data.m_mpMode = mpMode;
    FixedPoolList20<GameVehicle *, 20> vehicles;
    if (m_isEnabled != 0) {
        m_subTrackers.GetMissionTracker()->StartMission(mpMode, &vehicles);
    }
}

// ============================================================================
// FixedKeyedMap<int32_t, const char *, 11> & GameplayTracking helpers
// ============================================================================

// FUNCTION: DRIVER 0x007D6E30
const char *GameplayTracking::LookupEventName(int32_t eventId) {
    return m_eventNameMap[eventId];
}

// FUNCTION: DRIVER 0x007D71C0
void GameplayTracking::DispatchEvent(int32_t eventId, const GameplayTrackingEventData *data) {
    (void)data;
    LookupEventName(eventId);
}

// FUNCTION: DRIVER 0x007D71D0
GameplayTracking::GameplayTracking() {
    InitEventNameMap();
    m_isOnlineMatchActive = 0;
    m_tickDivider120Hz = 0;
    m_isEnabled = 1;
}

// FUNCTION: DRIVER 0x007D7220 SIZE 0x49
template <>
FixedKeyedMap<int32_t, const char *, 11>::IterPair
FixedKeyedMap<int32_t, const char *, 11>::EqualRange(const int32_t &key) {
    Node *first = m_sentinel.next;
    Node *end = reinterpret_cast<Node *>(&m_sentinel);
    while (first != end && first->value.key < key) {
        first = first->next;
    }
    Node *second = first;
    while (second != end && !(key < second->value.key)) {
        second = second->next;
    }
    IterPair res;
    res.first.m_node = first;
    res.second.m_node = second;
    return res;
}

// FUNCTION: DRIVER 0x007D7270
template <>
FixedKeyedMap<int32_t, const char *, 11>::MapIterator
FixedKeyedMap<int32_t, const char *, 11>::Insert(MapIterator pos, const Pair &val) {
    Node *node = static_cast<Node *>(m_freeHead);
    if (m_freeCount != 0) {
        void *nextFree = node->prev;
        new (&node->value) Pair(val);
        --m_freeCount;
        m_freeHead = nextFree;
    } else {
        new (&node->value) Pair(val);
        m_freeHead = static_cast<uint8_t *>(m_freeHead) + sizeof(Node);
    }
    ++m_count;
    Node *prev = pos.m_node->prev;
    node->prev = prev;
    node->next = pos.m_node;
    pos.m_node->prev = node;
    prev->next = node;
    return MapIterator(node);
}

// FUNCTION: DRIVER 0x007D6A60
void GameplayTracking::InitEventNameMap() {
    m_eventNameMap[0]  = "GAME_START";
    m_eventNameMap[1]  = "GAME_STOP";
    m_eventNameMap[2]  = "PLAYER_COLLISION";
    m_eventNameMap[3]  = "TERRAIN_SWITCH";
    m_eventNameMap[4]  = "VEHICLE_ZAP";
    m_eventNameMap[5]  = "VEHICLE_SWITCH";
    m_eventNameMap[6]  = "PLAYER_POS";
    m_eventNameMap[7]  = "LEVEL_START";
    m_eventNameMap[8]  = "LEVEL_STOP";
    m_eventNameMap[9]  = "FPSCLIENT_START";
    m_eventNameMap[10] = "FPSCLIENT_STOP";
}

// FUNCTION: DRIVER 0x007D72E0
GameplayTrackingEventData::GameplayTrackingEventData() {
    m_pos = Vec4fVal(0.0f, 0.0f, 0.0f, 1.0f);
    m_terrainTimeSpent = 0.0f;
    m_zapTimeSpent = 0.0f;
    m_vehicleSwitchTimeSpent = 0.0f;
    m_speed = 0.0f;
    m_unk20 = 0;
    strcpy_s(m_matchId, sizeof(m_matchId), "");
    m_unk64 = 0;
    m_lvlName = 0;
    m_missionName = 0;
    m_playerId = 0;
    m_terrain = 0;
    m_zapType = 0;
    m_seriousPlayerCollisions = 0;
    m_mapId = 0;
    m_inShift = 0;
    m_mpMode = "SINGLE";
    m_vehicleClass = -1;
}

// FUNCTION: DRIVER 0x007D7390
void __cdecl GameplayTracking_FormatGameStartEvent(char *dst) {
    Game_Snprintf(
        dst, 0x100, "VERSION=%s&LANGUAGE=%s",
        debugOptions_versionString(),
        GetEngine()->m_onlineLocale->GetCurrentCultureCode());
}

// FUNCTION: DRIVER 0x007D7400
void GameplayTracking::ResetSubTrackers() {
    m_subTrackers.m_drivingTracker.Reset();
    m_subTrackers.m_zapTracker.Reset();
    m_subTrackers.m_positionTracker.Reset();
    m_subTrackers.m_missionTracker.Reset();
}

// FUNCTION: DRIVER 0x007D7430
__declspec(noinline) void GameplaySubTrackers::UnregisterDrivingVehicleListenerThunk() {
    m_drivingTracker.UnregisterCollidedVehicleListener();
}

// FUNCTION: DRIVER 0x007DAD30
void GameplayTracking::ClearModeNameBuffers() {
    uint32_t *words = m_subTrackers.m_drivingTracker.m_modeNameWords;
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
    words[4] = 0;
    words[5] = 0;
    words[6] = 0;
    words[7] = 0;
    words[8] = 0;
    words[9] = 0;
    words[10] = 0;
    words[11] = 0;
    words[12] = 0;
    words[13] = 0;
    words[14] = 0;
    words[15] = 0;
}

static __forceinline void SwapRouteEntries(RouteArrowEntry &a, RouteArrowEntry &b) {
    if (&a != &b) {
        RouteArrowEntry temp = a;
        a = b;
        b = temp;
    }
}

// FUNCTION: DRIVER 0x007D5990 SIZE 221
void __cdecl RouteArrowArray_OrderThree(RouteArrowIter first, RouteArrowIter middle, RouteArrowIter last, RouteArrowCmpFn pred) {
    if (pred(*middle, *first))
        SwapRouteEntries(*middle, *first);
    if (pred(*last, *middle))
        SwapRouteEntries(*last, *middle);
    if (pred(*middle, *first))
        SwapRouteEntries(*middle, *first);
}

// FUNCTION: DRIVER 0x007D5BA0 SIZE 177
void __cdecl RouteArrowArray_GuessMedian(RouteArrowIter first, RouteArrowIter middle, RouteArrowIter last, RouteArrowCmpFn pred) {
    ptrdiff_t count = last - first;
    if (count > 40) {
        ptrdiff_t step = (count + 1) / 8;
        RouteArrowArray_OrderThree(first, first + step, first + 2 * step, pred);
        RouteArrowArray_OrderThree(middle - step, middle, middle + step, pred);
        RouteArrowArray_OrderThree(last - 2 * step, last - step, last, pred);
        RouteArrowArray_OrderThree(first + step, middle, last - step, pred);
    } else {
        RouteArrowArray_OrderThree(first, middle, last, pred);
    }
}

// FUNCTION: DRIVER 0x007E1970
GameVehicle **RadiusCallbackEntry::GetAttachedVehicle(GameVehicle **out) const {
    *out = center_vehicle;
    return out;
}

// FUNCTION: DRIVER 0x007E1980
RadiusCallbackSpec RadiusCallbackEntry::GetCallbackSpec() const {
    RadiusCallbackSpec spec = { callback_type, callback_handle };
    return spec;
}

// FUNCTION: DRIVER 0x007E19A0
void RadiusCallbackEntry::SetRadius(float radius) {
    radius_sq = radius * radius;
}

// FUNCTION: DRIVER 0x007E19F0
bool8_t RadiusCallbackEntry::IsAlive() const {
    return is_alive;
}

// FUNCTION: DRIVER 0x007E1B20
void RadiusCallbackEntry::SetTargetInsideState(GameVehicle *vehicle, bool8_t inside) {
    targetArray.SetInside(vehicle, inside);
}

// FUNCTION: DRIVER 0x007E1F80
RadiusTargetIter RadiusTargetArray::Erase(RadiusTargetIter position) {
    RadiusTargetVehicle *src = position.ptr + 1;
    RadiusTargetVehicle *end = targets + target_count;
    RadiusTargetVehicle *out = position.ptr;
    while (src != end) *out++ = *src++;
    --target_count;
    return position;
}

// FUNCTION: DRIVER 0x007E19C0 SIZE 35
void RadiusCallbackEntry::SetOutsideTimer(float seconds) {
    seconds *= 120.0f;
    outside_timer_ticks = static_cast<int32_t>(seconds * (1.0f / 30.0f));
}

// FUNCTION: DRIVER 0x007E1EF0
void RadiusCallbackEntry::ForceEvaluate() {
    EvaluateTargets(1);
}

// FUNCTION: DRIVER 0x007E1F00
void RadiusCallbackEntry::SetAlive(bool8_t alive) {
    if (!alive)
        Release();
    is_alive = alive;
}

// FUNCTION: DRIVER 0x007E1F60
void RadiusCallbackEntry::Tick() {
    if (update_countdown == 0)
        EvaluateTargets(0);
    else
        --update_countdown;
}
