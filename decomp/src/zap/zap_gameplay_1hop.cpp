#include "zap/ZapGameplay1Hop.h"

static __forceinline Vec4Ex MakeVec4Ex(float x, float y, float z, float w) {
    Vec4Ex v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

static __forceinline void AssignVec4FromEx(Vec4 &dst, const Vec4Ex &src) {
    memcpy(&dst, &src, sizeof(dst));
}

// FUNCTION: DRIVER 0x007AF1A0
void ZapAutoPilot::UpdateFollowedVehicleLookAhead() {
    if (m_followedVehicle != 0) {
        memcpy(&m_lookaheadNear, m_followedVehicle->GetWorldMatrix(), sizeof(m_lookaheadNear));
        AssignVec4FromEx(
            m_lookaheadNear.row3,
            m_lookaheadNear.TransformVec4(MakeVec4Ex(0.0f, 0.0f, 3.0f, 1.0f)));

        m_lookaheadFar = m_lookaheadNear;
        AssignVec4FromEx(
            m_lookaheadFar.row3,
            m_lookaheadNear.TransformVec4(MakeVec4Ex(0.0f, 0.0f, 4.0f, 1.0f)));
    }
}

// FUNCTION: DRIVER 0x007AF3A0
void ZapAutoPilot::Reset() {
    m_destinationRoadSegment = 0;
    m_currentRoadSegment = 0;
    m_activeJunctionTurn = 0;
    m_junctionState[0] = 0;
    m_junctionState[1] = 0;
    m_junctionState[2] = 0;
    m_junctionState[3] = 0;
    m_distanceAlongRoad = 0.0f;
    m_plannedRoute.m_count = 0;
    m_autopilotMode = 0;
    m_lateralOffset = 0.0f;
    m_targetLateralOffset = 0.0f;
    *static_cast<volatile float *>(&m_lateralSmoother[1]) = 0.0f;
    *static_cast<volatile uint32_t *>(&m_roadDirection) = 2;
    m_lateralSmoother[0] = *static_cast<const volatile float *>(&m_lateralSmoother[1]);
    *static_cast<volatile int32_t *>(&m_vehicleFollowTimerTicks) = 0x4B0;
    m_followedVehicle.m_ptr = 0;
    m_targetVehicle.m_ptr = 0;
    *static_cast<volatile float *>(&m_followedVehicleZapTimer) = 0.0f;

    AIMat44 id;
    id.SetIdentity();
    static_cast<AIMat44 &>(m_lookaheadNear) = id;
    id.SetIdentity();
    static_cast<AIMat44 &>(m_lookaheadFar) = id;

    m_destinationPos = Vec4fInit(0.0f, 0.0f, 0.0f, 1.0f);
    m_filterModelId = 0xFFFFFFFFu;
    m_currentPos = Vec4fInit(0.0f, 0.0f, 0.0f, 1.0f);
}

// FUNCTION: DRIVER 0x007AF910
void ZapAutoPilot::SyncDestinationFromTargetVehicle() {
    if (m_destinationRoadSegment == 0 ||
        m_currentRoadSegment == m_destinationRoadSegment ||
        m_plannedRoute.m_count == 0) {
        if (m_targetVehicle != 0 && m_targetVehicle->IsActive()) {
            if (m_targetVehicle->GetSpatialRoadProxy() != 0) {
                m_destinationRoadSegment = m_targetVehicle->GetSpatialRoadProxy()->m_currentRoadSegment;
                m_plannedRoute.m_count = 0;
            }
        }
    }
}

// FUNCTION: DRIVER 0x007DF340
OnlineRaceManager::~OnlineRaceManager() {
    m_isActive = 0;
    m_route.Clear();
    m_checkpoints.Clear();
    m_players.Clear();
}

// FUNCTION: DRIVER 0x007D7690
void GameplayMissionTracker::Reset() {
    m_elapsedTime = 0.0f;
    m_field08 = 0.0f;
    m_field0C = 0;
    m_isActive = 0;
    Str_CopySafe(m_missionName, 0x40, "");

    IntrusiveNode<GameVehicle *> *end =
        reinterpret_cast<IntrusiveNode<GameVehicle *> *>(&m_vehicles.sentinel);
    for (IntrusiveNode<GameVehicle *> *it = m_vehicles.sentinel.next; it != end; it = it->next) {
        it->value->RegisterDeletionListener(PointerArgHandle(this), 0);
    }
    m_vehicles.Clear();
}

// FUNCTION: DRIVER 0x007DF510 SIZE 0x49
__declspec(noinline) OnlineRacePlayerRange *OnlineRacePlayerList::EqualRange(OnlineRacePlayerRange *out, const uint32_t &key) {
    OnlineRacePlayerLink *first = sentinel.next;
    OnlineRacePlayerLink *end = &sentinel;
    while (first != end && static_cast<OnlineRacePlayerNode *>(first)->key < key) first = first->next;
    OnlineRacePlayerLink *second = first;
    while (second != end && !(key < static_cast<OnlineRacePlayerNode *>(second)->key)) second = second->next;
    out->first = first;
    out->second = second;
    return out;
}

// FUNCTION: DRIVER 0x007DE8B0
void OnlineRaceManager::RemovePlayer(uint32_t id) {
    OnlineRacePlayerRange range;
    OnlineRacePlayerList *map = &m_players;
    map->EqualRange(&range, id);
    OnlineRacePlayerLink *it = range.first;
    if (it == range.second) it = &map->sentinel;
    if (it != &m_players.sentinel) {
        OnlineRacePlayerLink *prev = it->prev;
        OnlineRacePlayerLink *next = it->next;
        prev->next = next;
        next->prev = prev;
        it->prev = map->pool_free_head;
        ++map->free_count;
        --map->active_count;
        map->pool_free_head = it;
    }
}

// FUNCTION: DRIVER 0x007DE860
void OnlineRaceManager::Clear() {
    m_isActive = 0;
    m_route.Clear();
    m_checkpoints.Clear();
    m_players.Clear();
}

// FUNCTION: DRIVER 0x007DE910 SIZE 69
bool OnlineRaceManager::HasPlayer(uint32_t id) {
    OnlineRacePlayerRange range;
    OnlineRacePlayerList *players = &m_players;
    players->EqualRange(&range, id);
    OnlineRacePlayerLink *it = range.first;
    if (it == range.second)
        it = &players->sentinel;
    return it != &m_players.sentinel;
}

// FUNCTION: DRIVER 0x007DF3A0
void OnlineRaceManager::Init() {
    m_isActive = 0;
    m_route.Clear();
    m_checkpoints.Clear();
    m_players.Clear();
}

// FUNCTION: DRIVER 0x007DE220
RaceCheckpointList *OnlineRaceManager::GetCheckpointList() {
    return &m_checkpoints;
}
