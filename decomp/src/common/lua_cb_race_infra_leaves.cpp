#include "common/LuaCbRaceInfraLeaves.h"
#include "vehicle/GameVehicleLeaves.h"

#pragma comment(linker, "/alternatename:?UnregisterHandle@CallbackTrackerList@@QAEXPAUOnlineDialogCallbackHandle@@@Z=?UnregisterHandle@CallbackTrackerList@@QAEXPAUCallbackHandle@@@Z")
#pragma comment(linker, "/alternatename:?UnregisterHandle@CallbackTrackerList@@QAEXPAX@Z=?UnregisterHandle@CallbackTrackerList@@QAEXPAUCallbackHandle@@@Z")
#pragma comment(linker, "/alternatename:?AllocNode@OneShotSoundPool13@@QAEPAU?$IntrusiveNode@UOneShotSoundEntry@@@@ABUOneShotSoundEntry@@@Z=?AllocNode@BlockedLanePool144@@QAEPAU?$IntrusiveNode@UBlockedLaneEntry@@@@ABUBlockedLaneEntry@@@Z")
#pragma comment(linker, "/alternatename:?AllocNodeExt@Pool20List40@@QAEPAU?$PoolNode@UTrafficClaimEntry@@@@ABUTrafficClaimEntry@@@Z=?AllocNode@BlockedLanePool144@@QAEPAU?$IntrusiveNode@UBlockedLaneEntry@@@@ABUBlockedLaneEntry@@@Z")
#pragma comment(linker, "/alternatename:?AllocNodeOutOfLine@?$PoolNodeStorage@USelfRightVehicleState@@$0BI@@@QAEPAU?$PoolListNode@USelfRightVehicleState@@@@ABUSelfRightVehicleState@@@Z=?AllocNode@BlockedLanePool144@@QAEPAU?$IntrusiveNode@UBlockedLaneEntry@@@@ABUBlockedLaneEntry@@@Z")
#pragma comment(linker, "/alternatename:?GetPositionRaw@SpoolCentreManager@@QAEXPAULuaVec4f@@H@Z=?GetPosition@SpoolCentreManager@@QAE?AULuaVec4f@@H@Z")


// =========================================================================
// 1. LuaScriptBindingManager
// =========================================================================

// FUNCTION: DRIVER 0x0063EA50
void LuaScriptBindingManager::AddModule(ILuaReflectionModule *mod) {
    ILuaReflectionModule **slot = m_modules + m_count;
    if (slot != 0) {
        *slot = mod;
    }
    ++m_count;
}

// FUNCTION: DRIVER 0x0063EA70
void LuaScriptBindingManager::RemoveModule(ILuaReflectionModule *mod) {
    ILuaReflectionModule **end = m_modules + m_count;
    ILuaReflectionModule **it = m_modules;
    for (; it != end; ++it) {
        if (*it == mod) {
            break;
        }
    }
    ILuaReflectionModule **dst = it;
    for (ILuaReflectionModule **src = it + 1; src != end; ++src, ++dst) {
        *dst = *src;
    }
    --m_count;
}

// =========================================================================
// 2. CallbackTrackerList
// =========================================================================

struct CallbackNodeIter {
    CallbackTrackerList::Node *m_node;

    __forceinline CallbackNodeIter() {}
    __forceinline CallbackNodeIter(CallbackTrackerList::Node *n) : m_node(n) {}
    __forceinline CallbackNodeIter(const CallbackNodeIter &other) : m_node(other.m_node) {}

    __forceinline void *&operator*() const { return m_node->value; }
    __forceinline CallbackNodeIter &operator++() { m_node = m_node->next; return *this; }
    __forceinline bool operator==(const CallbackNodeIter &rhs) const { return m_node == rhs.m_node; }
    __forceinline bool operator!=(const CallbackNodeIter &rhs) const { return m_node != rhs.m_node; }
};

static __forceinline CallbackNodeIter FindCallbackNode(
    CallbackTrackerList *list, const void *val) {
    CallbackNodeIter it(list->m_sentinel.next);
    CallbackNodeIter end(reinterpret_cast<CallbackTrackerList::Node *>(&list->m_sentinel));
    for (; it != end && *it != val; ++it) {
    }
    return it;
}

// FUNCTION: DRIVER 0x00835A50
void CallbackTrackerList::UnregisterHandle(CallbackHandle *handle) {
    CallbackNodeIter end(reinterpret_cast<Node *>(&m_sentinel));
    CallbackNodeIter it = FindCallbackNode(this, handle);
    if (it != end) {
        Node *node = it.m_node;
        Node *prev = node->prev;
        Node *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->prev = m_poolFreeHead;
        ++m_freeCount;
        --m_activeCount;
        m_poolFreeHead = node;
    }
}

// FUNCTION: DRIVER 0x00835B40
void CallbackTrackerList::ClearAndInvalidateAll() {
    Node *end = reinterpret_cast<Node *>(&m_sentinel);
    for (Node *it = m_sentinel.next; it != end; it = it->next) {
        CallbackHandle *handle = static_cast<CallbackHandle *>(it->value);
        if (handle->m_tracker == this) {
            handle->Clear();
        }
    }
    m_poolFreeHead = reinterpret_cast<Node *>(m_storage);
    m_freeCount = 0;
    m_activeCount = 0;
    m_sentinel.next = end;
    m_sentinel.prev = end;
}

// =========================================================================
// 3. RaceInstance
// =========================================================================

static const float kSimFrameDt = 1.0f / 120.0f;
static const float kRaceUpdateThrottleDivisor = 15.0f;

static __forceinline float SecondsToSimFrames(float seconds) {
    return seconds / kSimFrameDt;
}

// FUNCTION: DRIVER 0x007E6C10
void RaceInstance::SetWrongWayTimer(float seconds) {
    float frames = SecondsToSimFrames(seconds);
    m_wrongWayTimerThresholdTicks = static_cast<uint8_t>(static_cast<int32_t>(frames / kRaceUpdateThrottleDivisor));
}

// FUNCTION: DRIVER 0x007E6C40
void RaceInstance::SetOffRouteTimer(float seconds) {
    float frames = SecondsToSimFrames(seconds);
    m_offRouteTimerThresholdTicks = static_cast<uint8_t>(static_cast<int32_t>(frames / kRaceUpdateThrottleDivisor));
}

// FUNCTION: DRIVER 0x007E6CB0
void RaceInstance::SetMaxSpeedReductionAfterLeading(float reduction) {
    m_maxSpeedReductionAfterLeading = reduction;
}

// FUNCTION: DRIVER 0x007E6CD0
void RaceInstance::EnableWrongWay(bool enable) {
    m_wrongWayEnabled = enable;
}

// FUNCTION: DRIVER 0x007E6CE0
void RaceInstance::EnableOffRoute(bool enable) {
    m_offRouteEnabled = enable;
}

// FUNCTION: DRIVER 0x007E6D00
void RaceInstance::SetProgressPerformanceBoostThreshold(float threshold) {
    if (threshold > 1.0f) {
        threshold = 1.0f;
    } else if (threshold < 0.0f) {
        m_progressPerformanceBoostThreshold = 0.0f;
        return;
    }
    m_progressPerformanceBoostThreshold = threshold;
}

// =========================================================================
// 4. BlockedLanePool144
// =========================================================================

// FUNCTION: DRIVER 0x0083B170
IntrusiveNode<BlockedLaneEntry> *BlockedLanePool144::AllocNode(const BlockedLaneEntry &entry) {
    IntrusiveNode<BlockedLaneEntry> *node = m_poolFreeHead;
    if (m_freeCount != 0) {
        IntrusiveNode<BlockedLaneEntry> *nextFree = node->prev;
        new (&node->value) BlockedLaneEntry(entry);
        --m_freeCount;
        ++m_activeCount;
        m_poolFreeHead = nextFree;
    } else {
        new (&node->value) BlockedLaneEntry(entry);
        ++m_poolFreeHead;
        ++m_activeCount;
    }
    return node;
}

// =========================================================================
// 5. UidTable
// =========================================================================

// FUNCTION: DRIVER 0x00494390 SIZE 0xBD
int32_t UidTable::Insert(uint64_t uid) {
    uint32_t bucket = (static_cast<uint32_t>(uid >> 32) ^ static_cast<uint32_t>(uid)) % kCapacity;
    uint32_t idx = m_buckets[bucket];
    if (idx == kInvalidIndex) {
        idx = m_freeHead;
        m_freeHead = m_next[idx];
        m_buckets[bucket] = idx;
        m_next[idx] = kInvalidIndex;
        m_entries[idx] = uid;
        ++m_count;
        return static_cast<int32_t>(idx);
    }
    while (idx != kInvalidIndex && m_entries[idx] != uid) {
        idx = m_next[idx];
    }
    if (idx == kInvalidIndex) {
        idx = m_freeHead;
        m_freeHead = m_next[idx];
        m_next[idx] = m_buckets[bucket];
        m_buckets[bucket] = idx;
        m_entries[idx] = uid;
        ++m_count;
    }
    return static_cast<int32_t>(idx);
}

// FUNCTION: DRIVER 0x00494450
void UidTable::Remove(uint64_t uid) {
    if (uid == 0xFFFFFFFFFFFFFFFFULL) {
        return;
    }
    uint32_t bucket = (static_cast<uint32_t>(uid >> 32) ^ static_cast<uint32_t>(uid)) % kCapacity;
    uint32_t prev = kInvalidIndex;
    uint32_t idx = m_buckets[bucket];
    while (idx != kInvalidIndex && m_entries[idx] != uid) {
        prev = idx;
        idx = m_next[idx];
    }
    if (idx != kInvalidIndex) {
        if (prev == kInvalidIndex) {
            m_buckets[bucket] = m_next[idx];
            m_values[idx] = 0;
            m_next[idx] = m_freeHead;
            --m_count;
            m_freeHead = idx;
        } else {
            m_next[prev] = m_next[idx];
            m_values[idx] = 0;
            m_next[idx] = m_freeHead;
            --m_count;
            m_freeHead = idx;
        }
    }
}

// =========================================================================
// 6. SpoolCentreManager
// =========================================================================

// FUNCTION: DRIVER 0x0059F1E0
void SpoolCentreManager::UpdateSpoolCentre(float x, float y, float z, int32_t slot) {
    SpoolCentreSlot &s = m_slots[slot];
    LuaVec4f pos(x, y, z, 1.0f);
    s.m_position = pos;
    SpoolCentrePos xz;
    xz.x = x;
    xz.z = z;
    s.m_centre->m_targetXz = xz;
}

// FUNCTION: DRIVER 0x0059F270
LuaVec4f SpoolCentreManager::GetPosition(int32_t slot) {
    return m_slots[slot].m_position;
}

// FUNCTION: DRIVER 0x0059F360
void SpoolCentreManager::SetNonSimSpoolCentre(int32_t slot, bool nonSim) {
    m_slots[slot].m_centre->m_isNonSim = nonSim;
}

// FUNCTION: DRIVER 0x007E8510 SIZE 0x49
RaceRacerRange *RaceRacerMap::EqualRange(RaceRacerRange *range, GameVehicle *const *key) const {
    RaceRacerLink *first = sentinel.next;
    const RaceRacerLink *end = &sentinel;
    while (first != end &&
           reinterpret_cast<uintptr_t>(static_cast<RaceRacerNode *>(first)->key) < reinterpret_cast<uintptr_t>(*key)) {
        first = first->next;
    }
    RaceRacerLink *last = first;
    while (last != end &&
           !(reinterpret_cast<uintptr_t>(*key) < reinterpret_cast<uintptr_t>(static_cast<RaceRacerNode *>(last)->key)))
        last = last->next;
    range->first = first;
    range->last = last;
    return range;
}

__forceinline const RaceRacerLink *RaceRacerMap::Find(GameVehicle *const &vehicle) const {
    RaceRacerRange range;
    EqualRange(&range, &vehicle);
    return range.first == range.last ? &sentinel : range.first;
}

__forceinline RaceRacerLink *RaceRacerMap::Find(GameVehicle *const &vehicle) {
    RaceRacerRange range;
    EqualRange(&range, &vehicle);
    return range.first == range.last ? &sentinel : range.first;
}

// FUNCTION: DRIVER 0x007E8110
bool RaceInstance::HasRacer(GameVehicle *vehicle) const {
    if (m_racers.Find(vehicle) != &m_racers.sentinel) {
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x007E7E10
int32_t RaceInstance::GetRacerPosition(GameVehicle *vehicle) {
    RaceRacerLink *found = m_racers.Find(vehicle);
    if (found != &m_racers.sentinel) {
        return static_cast<RaceRacerNode *>(found)->state.racePosition;
    }
    return 0;
}

// FUNCTION: DRIVER 0x007E77D0
void RaceInstance::FreezeRacer(GameVehicle *vehicle, bool freeze) {
    RaceRacerLink *found = m_racers.Find(vehicle);
    if (found != &m_racers.sentinel) {
        static_cast<RaceRacerNode *>(found)->state.isFrozen = freeze;
    }
}

// FUNCTION: DRIVER 0x007E8380
void RaceInstance::RacerCrossedFinishLine(GameVehicle *vehicle) {
    RaceRacerLink *found = m_racers.Find(vehicle);
    if (found != &m_racers.sentinel) {
        static_cast<RaceRacerNode *>(found)->state.hasCrossedFinishLine = true;
    }
}

static __forceinline void EraseRacerNode(RaceRacerMap *map, RaceRacerLink *found) {
    RaceRacerLink *prev = found->prev;
    RaceRacerLink *next = found->next;
    prev->next = next;
    next->prev = prev;
    RaceRacerNode *node = static_cast<RaceRacerNode *>(found);
    node->prev = map->freeHead;
    ++map->freeCount;
    --map->count;
    map->freeHead = node;
}

// FUNCTION: DRIVER 0x007E7640
void RaceInstance::RemoveRacer(GameVehicle *vehicle) {
    RaceRacerLink *found = m_racers.Find(vehicle);
    if (found != &m_racers.sentinel) {
        vehicle->SetRaceId(-1);
        EraseRacerNode(&m_racers, found);
    }
}

// FUNCTION: DRIVER 0x007E6C70
float RaceInstance::GetBoostThreshold() { return m_progressPerformanceBoostThreshold; }

// FUNCTION: DRIVER 0x007E6C80
bool8_t RaceInstance::IsLeading() { return m_playerLeadingSecondPart; }

// FUNCTION: DRIVER 0x007E6C90
void RaceInstance::SetLeading(bool8_t value) { m_playerLeadingSecondPart = value; }

// FUNCTION: DRIVER 0x007E6CA0
float RaceInstance::GetMaxSpeedReduction() { return m_maxSpeedReductionAfterLeading; }

// FUNCTION: DRIVER 0x0059F1C0
bool SpoolCentreManager::IsSlotActive(int32_t slot) const {
    return m_slots[slot].m_centre != 0;
}

// FUNCTION: DRIVER 0x0059F2A0
void SpoolCentreManager::SetRadiusScale(float scale, int32_t slot) {
    m_slots[slot].m_centre->m_radiusScale = scale;
}

// FUNCTION: DRIVER 0x0059F2C0
float SpoolCentreManager::GetRadiusScale(int32_t slot) const {
    return m_slots[slot].m_centre->m_radiusScale;
}

// FUNCTION: DRIVER 0x0059F2E0
void SpoolCentreManager::SetSpoolCentreAttachment(GameVehicle *vehicle, int32_t slot) {
    m_slots[slot].m_attachment = vehicle;
    m_slots[slot].m_cameraTracking = 0;
}

// FUNCTION: DRIVER 0x0059F320
void SpoolCentreManager::SetCameraTracking(uint8_t enabled, int32_t slot) {
    m_slots[slot].m_cameraTracking = enabled;
}

// FUNCTION: DRIVER 0x0059F340
uint8_t SpoolCentreManager::IsCameraTrackingEnabled(int32_t slot) const {
    return m_slots[slot].m_cameraTracking;
}

// FUNCTION: DRIVER 0x007E6BC0 SIZE 0xD
void RaceInstance::SetTotalLaps(uint32_t laps) {
    m_totalLaps = laps;
}

// FUNCTION: DRIVER 0x007E6C00
RaceCheckpointList *RaceInstance::GetCheckpointList() {
    return &m_checkpointList;
}
