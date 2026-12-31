#include "vehicle/PlayerAnalysisFelony.h"
#include <algorithm>

// ===========================================================================
// TrafficEventLocationSpawner
// ===========================================================================

// FUNCTION: DRIVER 0x007F20C0
TrafficEventLocationSpawner::TrafficEventLocationSpawner()
    : m_cooldownTimer(0.0f),
      m_cooldownDuration(20.0f) {
    LargeInteger pc;
    QueryPerformanceCounter(&pc.Ticks);
    m_rng.Seed(pc.LowPart);
}

static inline Vec4fOps GetTranslation(const Mat44f *m) {
    return Vec4fOps(m->row3.x, m->row3.y, m->row3.z, m->row3.w);
}

// FUNCTION: DRIVER 0x007F2140
void TrafficEventLocationSpawner::Update(const Mat44f *playerMatrix) {
    m_cooldownTimer -= (1.0f / 15.0f);
    TrafficEventsManager *mgr = GetEngine()->m_trafficEventsManager;
    if (m_cooldownTimer < 0.0f) {
        if (mgr->IsEventTypeEnabled(m_eventTypeId)) {
            Vec4fOps pos = GetTranslation(playerMatrix);
            float dist = fabsf(pos.z - m_locationPos.z) + fabsf(pos.x - m_locationPos.x);
            if (dist <= 450.0f && dist >= 350.0f) {
                float prob = GetSpawnProbability();
                if (m_rng.NextFloat01() < prob && m_activeEvent.m_ptr == 0) {
                    TriggerSpawn();
                    return;
                }
                m_cooldownTimer = m_cooldownDuration;
            }
        }
    }
}

// ===========================================================================
// SelfRightVehicleList
// ===========================================================================

// FUNCTION: DRIVER 0x007F2480
void SelfRightVehicleList::DetachPlayerSlot(int32_t slotIndex) {
    GameVehicle *veh = m_playerSlots[slotIndex].m_vehicle;
    if (veh != 0) {
        veh->UnregisterDeletionListener(DeletionListenerPtr(static_cast<IActiveLifeBehaviour *>(this)), 0);
        if (veh->GetHideFlagBit3() != 0) {
            veh->SetHideFlagBit3(0);
        }
    }
    m_playerSlots[slotIndex].m_vehicle = 0;
    m_playerSlots[slotIndex].m_state.Reset();
}

// FUNCTION: DRIVER 0x007F25B0
void SelfRightVehicleList::UnregisterAndClearLists() {
    PoolListNode<GameVehicle *> *endV = m_trackedVehicles.End();
    for (PoolListNode<GameVehicle *> *it = m_trackedVehicles.next; it != endV; it = it->next) {
        it->value->UnregisterDeletionListener(DeletionListenerPtr(static_cast<IActiveLifeBehaviour *>(this)), 0);
    }
    m_trackedVehicles.ClearPtrList();
    m_trackedStates.ClearValueList();
}

// FUNCTION: DRIVER 0x007F2640
void SelfRightVehicleList::RemoveVehicle(GameVehicle *veh) {
    PoolListNode<GameVehicle *> *itV = m_trackedVehicles.next;
    PoolListNode<SelfRightVehicleState> *itS = m_trackedStates.next;
    for (;; itV = itV->next, itS = itS->next) {
        if (itV == m_trackedVehicles.End()) {
            PoolListNode<SelfRightVehicleState> *endS = m_trackedStates.End();
            if (itS == endS) {
                return;
            }
        }
        GameVehicle *cur = itV->value;
        if (veh == cur) {
            cur->UnregisterDeletionListener(DeletionListenerPtr(static_cast<IActiveLifeBehaviour *>(this)), 0);
            m_trackedVehicles.Erase(itV);
            m_trackedStates.Erase(itS);
            return;
        }
    }
}

// FUNCTION: DRIVER 0x007F26E0
void SelfRightVehicleList::ClearLists() {
    m_trackedVehicles.ClearPtrList();
    m_trackedStates.ClearValueListResetLinksFirst();
    for (SelfRightPlayerSlot *it = m_playerSlots; it != m_playerSlots + 2; ++it) {
        it->m_vehicle = 0;
        it->m_state.Reset();
    }
}

// FUNCTION: DRIVER 0x007F2770
void SelfRightVehicleList::AttachPlayerSlot(VehicleHandle veh, int32_t slotIndex) {
    DetachPlayerSlot(slotIndex);
    veh.m_ptr->RegisterDeletionListener(PointerArgHandle(this), 0);
    m_playerSlots[slotIndex].m_vehicle = veh.m_ptr;
    m_playerSlots[slotIndex].m_state.Reset();
}

// FUNCTION: DRIVER 0x007F27F0
void SelfRightVehicleList::AddVehicle(VehicleHandle veh, bool8_t flag) {
    RemoveVehicle(veh.m_ptr);
    m_trackedVehicles.PushBackInline(veh.m_ptr);
    veh.m_ptr->RegisterDeletionListener(PointerArgHandle(this), 0);
    SelfRightVehicleState state(FLT_MAX, 0, flag);
    m_trackedStates.PushBackOutOfLine(state);
}

// ===========================================================================
// DamageFakerVehicleList
// ===========================================================================

// FUNCTION: DRIVER 0x007F2F80 SIZE 0x5A
void DamageFakerVehicleList::RegisterAllDeletionListeners() {
    PoolListNode<GameVehicle *> *endV = m_victimVehicles.End();
    for (PoolListNode<GameVehicle *> *it = m_victimVehicles.next; it != endV; it = it->next) {
        it->value->RegisterDeletionListener(PointerArgHandle(this), 0);
    }
    PoolListNode<GameVehicle *> *endA = m_attackerVehicles.End();
    for (PoolListNode<GameVehicle *> *it = m_attackerVehicles.next; it != endA; it = it->next) {
        it->value->RegisterDeletionListener(PointerArgHandle(this), 0);
    }
}

// FUNCTION: DRIVER 0x007F3200
void DamageFakerVehicleList::ClearInternal() {
    m_victimVehicles.ClearPtrList();
    m_victimTimers.ClearValueList();
    m_attackerVehicles.ClearPtrList();
    m_attackerTimers.ClearValueList();
}

// FUNCTION: DRIVER 0x007F3900
DamageFakerVehicleList::DamageFakerVehicleList()
    : m_tickAccum(0.0f),
      m_damageFactor(0.25f) {
}

// ===========================================================================
// AIRole4Handler & AbandonedVehicles
// ===========================================================================

// FUNCTION: DRIVER 0x007F4770
AIRole4Handler::AIRole4Handler() {
    GetEngine()->m_aiManager->RegisterEvictionHandler(4, PointerArgHandle(this));
}

// FUNCTION: DRIVER 0x007F4800
bool AbandonedVehicles::OnVehicleDeleted(GameVehicle *veh) {
    PoolListNode<GameVehicle *> *end = m_vehicles.End();
    for (PoolListNode<GameVehicle *> *it = m_vehicles.next; it != end; it = it->next) {
        if (it->value == veh) {
            it->value->UnregisterDeletionListener(DeletionListenerPtr(this), 0);
            m_vehicles.Erase(it);
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x007F48B0
AbandonedVehicles::AbandonedVehicles()
    : m_runtimePropCount(0) {
    LargeInteger pc;
    QueryPerformanceCounter(&pc.Ticks);
    m_rng.Seed(pc.LowPart);
    GetEngine()->m_gameVehicleManager->RegisterRoleOwner(11, PointerArgHandle(this));
}

// FUNCTION: DRIVER 0x007F4A70
uint32_t AbandonedVehicles::PickRandomModelId(uint32_t categoryId) {
    uint32_t models[45];
    uint32_t count = GetEngine()->m_vehicleSpecManager->GetModelsForCategory(models, 5, categoryId);
    if (count > 0) {
        return models[m_rng.NextUInt32() % count];
    }
    return 0xFFFFFFFF;
}

// FUNCTION: DRIVER 0x007F4C20
AbandonedVehicles::~AbandonedVehicles() {
    GetEngine()->m_gameVehicleManager->UnregisterRoleOwner(11);
    Clear();
}

// FUNCTION: DRIVER 0x007F4F20
AbandonedVehicles *AbandonedVehicles::ScalarDeletingDtor(uint32_t flags) {
    this->AbandonedVehicles::~AbandonedVehicles();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// ===========================================================================
// PlayerAnalysisChannel
// ===========================================================================

// FUNCTION: DRIVER 0x007F4F80
void PlayerAnalysisChannel::Reset() {
    m_score = 0.0f;
    m_timeSinceScore = 0.0f;
    m_scoredThisTick = 0;
    m_positiveGainScale = 1.0f;
}

// FUNCTION: DRIVER 0x007F4FB0
void PlayerAnalysisChannel::SetEnable(bool8_t enabled) {
    m_enabled = enabled;
}

// FUNCTION: DRIVER 0x007F5020
void PlayerAnalysisChannel::SetPositiveGainScale(float scale) {
    m_positiveGainScale = scale;
}

// FUNCTION: DRIVER 0x007F50A0
void PlayerAnalysisChannel::TickDecay() {
    if (m_scoredThisTick == 0) {
        m_timeSinceScore += (1.0f / 120.0f);
    } else {
        m_timeSinceScore = 0.0f;
    }
    if (m_timeSinceScore < m_noScoreDelay) {
        m_score -= m_decayRate;
    } else {
        m_score -= m_noScoreDecayRate;
    }
    float score = 0.0f;
    if (m_score > 1.0f) {
        score = 1.0f;
    } else {
        float value = m_score;
        if (value < score) {
            value = score;
        }
        score = value;
    }
    m_score = score;
    m_scoredThisTick = 0;
}

// FUNCTION: DRIVER 0x007F5140
void PlayerAnalysisChannel::AddIgnoredVehicleRole(int32_t role) {
    int32_t *it = std::find(m_ignoredVehicleRoles.begin(), m_ignoredVehicleRoles.end(), role);
    if (it == m_ignoredVehicleRoles.end()) {
        m_ignoredVehicleRoles.push_back(role);
    }
}

// FUNCTION: DRIVER 0x007F5190
void PlayerAnalysisChannel::RemoveIgnoredVehicleRole(int32_t role) {
    int32_t *it = std::find(m_ignoredVehicleRoles.begin(), m_ignoredVehicleRoles.end(), role);
    if (it != m_ignoredVehicleRoles.end()) {
        m_ignoredVehicleRoles.erase(it);
    }
}

// FUNCTION: DRIVER 0x007F51F0
bool8_t PlayerAnalysisChannel::IsVehicleRoleIgnored(int32_t role) {
    int32_t *it = std::find(m_ignoredVehicleRoles.begin(), m_ignoredVehicleRoles.end(), role);
    return static_cast<bool8_t>(it != m_ignoredVehicleRoles.end());
}

// FUNCTION: DRIVER 0x007F5230
void PlayerAnalysisChannel::AddDiscreteScore(int32_t eventId, float amount) {
    if (amount > 0.0f) {
        amount *= m_positiveGainScale;
    }
    m_score += m_discreteWeights[eventId] * amount;
    m_scoredThisTick = 1;
}

// FUNCTION: DRIVER 0x007F5290
void PlayerAnalysisChannel::AddContinuousScore(int32_t eventId, float amount) {
    if (amount > 0.0f) {
        amount *= m_positiveGainScale;
    }
    m_score += m_continuousWeights[eventId] * amount;
    m_scoredThisTick = 1;
}

// FUNCTION: DRIVER 0x007F5330 SIZE 0x5B
void PlayerAnalysisChannel::InitDefaultWeights() {
    for (int32_t i = 0; i < 6; ++i) {
        m_discreteWeights[static_cast<int32_t>(static_cast<PlayerAnalysisDiscreteType>(i))] = 1.0f;
    }
    for (int32_t i = 0; i < 3; ++i) {
        m_continuousWeights[static_cast<int32_t>(static_cast<PlayerAnalysisContinuousType>(i))] = 1.0f;
    }
}

// FUNCTION: DRIVER 0x007F5390
PlayerAnalysisChannel::PlayerAnalysisChannel()
    : m_decayRate(0.0003f),
      m_noScoreDecayRate(0.0006f),
      m_score(0.0f),
      m_timeSinceScore(0.0f),
      m_scoredThisTick(0),
      m_noScoreDelay(5.0f),
      m_enabled(0),
      m_aboveSoftCapDecay(0.0003f),
      m_ignoredVehicleRoles(),
      m_positiveGainScale(1.0f) {
    InitDefaultWeights();
}

// FUNCTION: DRIVER 0x007F5440
template <>
float &FixedKeyedMap<int32_t, float, 3>::operator[](const int32_t &key) {
    Link *end = &this->sentinel;
    Link *lb = this->sentinel.next;
    while (lb != end && static_cast<Node *>(lb)->value.key < key) {
        lb = lb->next;
    }
    Link *ub = lb;
    while (ub != end && !(key < static_cast<Node *>(ub)->value.key)) {
        ub = ub->next;
    }
    if (lb != ub) {
        return static_cast<Node *>(lb)->value.value;
    }
    Pair p(key, 0.0f);
    return (*InsertNode(Iterator(lb), p)).value;
}

// ===========================================================================
// PlayerAnalysis
// ===========================================================================

// FUNCTION: DRIVER 0x007F54D0
void PlayerAnalysis::SetZapPaused(bool8_t paused) {
    m_isZappingPaused = paused;
    if (paused != 0) {
        m_safeDrivingTracker.ResetAll();
    }
}

// FUNCTION: DRIVER 0x007F5540
void PlayerAnalysis::BroadcastDiscreteScore(int32_t eventId, float amount) {
    typedef FixedKeyedMap<int32_t, PlayerAnalysisChannel, 4>::Link Link;
    typedef FixedKeyedMap<int32_t, PlayerAnalysisChannel, 4>::Node Node;
    Link *end = &m_channelsMap.sentinel;
    for (Link *it = m_channelsMap.sentinel.next; it != end; it = it->next) {
        if (static_cast<Node *>(it)->value.value.m_enabled != 0) {
            static_cast<Node *>(it)->value.value.AddDiscreteScore(eventId, amount);
        }
    }
}

// FUNCTION: DRIVER 0x007F56E0
void PlayerAnalysis::InitDefaultChannels() {
    for (int32_t i = 0; i < 4; ++i) {
        m_channelsMap[static_cast<int32_t>(static_cast<PlayerAnalysisChannelId>(i))] = PlayerAnalysisChannel();
    }
}

// FUNCTION: DRIVER 0x007F5720
void PlayerAnalysis::AddChannelDiscreteScore(int32_t channelId, int32_t eventId, float amount) {
    if (m_channelsMap[channelId].m_enabled != 0) {
        m_channelsMap[channelId].AddDiscreteScore(eventId, amount);
    }
}

// FUNCTION: DRIVER 0x007F59C0
void PlayerAnalysis::SetEnable(int32_t channelId, bool8_t enabled) {
    m_channelsMap[channelId].SetEnable(enabled);
}

// FUNCTION: DRIVER 0x007F59E0
float PlayerAnalysis::GetScore(int32_t channelId) {
    return m_channelsMap[channelId].m_score;
}

// FUNCTION: DRIVER 0x007F5A00
void PlayerAnalysis::ResetChannel(int32_t channelId) {
    m_channelsMap[channelId].Reset();
}

// FUNCTION: DRIVER 0x007F5A50
void PlayerAnalysis::AddIgnoredVehicleRole(int32_t channelId, int32_t role) {
    m_channelsMap[channelId].AddIgnoredVehicleRole(role);
}

// FUNCTION: DRIVER 0x007F5A70
void PlayerAnalysis::RemoveIgnoredVehicleRole(int32_t channelId, int32_t role) {
    m_channelsMap[channelId].RemoveIgnoredVehicleRole(role);
}

// FUNCTION: DRIVER 0x007F5A90
void PlayerAnalysis::SetPositiveGainScale(int32_t channelId, float scale) {
    m_channelsMap[channelId].SetPositiveGainScale(scale);
}

// FUNCTION: DRIVER 0x007F5AC0
PlayerAnalysis::PlayerAnalysis()
    : m_debugGraphicsEnabled(0),
      m_isZappingPaused(1),
      m_safeDrivingTracker(),
      m_highSpeedTracker(),
      m_alleyDrivingTracker(),
      m_channelsMap() {
    m_selfPtr = this;
    InitDefaultChannels();
}

// ===========================================================================
// PoolList & KeyedMap helpers + PlayerAnalysisChannel copy ctor
// ===========================================================================

// FUNCTION: DRIVER 0x007F5B30
template <>
void PoolListInsertGuard< KeyedMapPair<int32_t, float> >::TruncateTailNodes() {
    typedef KeyedMapLink< KeyedMapPair<int32_t, float> > Link;
    typedef PoolNodeStorage< KeyedMapPair<int32_t, float>, 1 > Pool;
    Link *cur = m_sentinel->prev;
    for (int32_t count = m_insertedCount; count != 0; --count) {
        Pool *pool = static_cast<Pool *>(m_pool);
        Link *node = cur;
        cur = cur->prev;
        node->prev = static_cast<Link *>(pool->m_freeHead);
        ++pool->m_freeCount;
        --pool->m_count;
        pool->m_freeHead = node;
    }
    cur->next = m_sentinel;
    m_sentinel->prev = cur;
}

// FUNCTION: DRIVER 0x007F5B70
template <>
FixedKeyedMap<int32_t, float, 3>::FixedKeyedMap(const FixedKeyedMap<int32_t, float, 3> &rhs)
    : PoolListSentinelBase< KeyedMapPair<int32_t, float> >(rhs) {
    Link *end = &this->sentinel;
    this->sentinel.next = end;
    this->sentinel.prev = end;
    Link *tail = end;
    for (const Link *it = rhs.sentinel.next; it != &rhs.sentinel; it = it->next) {
        Node *node = static_cast<Node *>(this->m_freeHead);
        if (this->m_freeCount != 0) {
            void *nextFree = node->prev;
            new (&node->value) Pair(static_cast<const Node *>(it)->value);
            --this->m_freeCount;
            this->m_freeHead = nextFree;
        } else {
            new (&node->value) Pair(static_cast<const Node *>(it)->value);
            this->m_freeHead = static_cast<uint8_t *>(this->m_freeHead) + sizeof(Node);
        }
        ++this->m_count;
        node->prev = tail;
        node->next = end;
        tail->next = node;
        end->prev = node;
        tail = node;
    }
}

// FUNCTION: DRIVER 0x007F5C20
template <>
FixedKeyedMap<int32_t, float, 6>::FixedKeyedMap(const FixedKeyedMap<int32_t, float, 6> &rhs)
    : PoolListSentinelBase< KeyedMapPair<int32_t, float> >(rhs) {
    Link *end = &this->sentinel;
    this->sentinel.next = end;
    this->sentinel.prev = end;
    Link *tail = end;
    for (const Link *it = rhs.sentinel.next; it != &rhs.sentinel; it = it->next) {
        Node *node = static_cast<Node *>(this->m_freeHead);
        if (this->m_freeCount != 0) {
            void *nextFree = node->prev;
            new (&node->value) Pair(static_cast<const Node *>(it)->value);
            --this->m_freeCount;
            this->m_freeHead = nextFree;
        } else {
            new (&node->value) Pair(static_cast<const Node *>(it)->value);
            this->m_freeHead = static_cast<uint8_t *>(this->m_freeHead) + sizeof(Node);
        }
        ++this->m_count;
        node->prev = tail;
        node->next = end;
        tail->next = node;
        end->prev = node;
        tail = node;
    }
}

// FUNCTION: DRIVER 0x007F5CD0
template <>
void FixedKeyedMap<int32_t, float, 3>::AssignRange(Node *pos, Iterator first, Iterator last) {
    PoolListInsertGuard< KeyedMapPair<int32_t, float> > guard;
    guard.m_pool = this;
    guard.m_sentinel = pos;
    for (; first != last; ++first) {
        const Pair &src = *first;
        Node *node = static_cast<Node *>(this->m_freeHead);
        if (this->m_freeCount != 0) {
            void *nextFree = node->prev;
            new (&node->value) Pair(src);
            --this->m_freeCount;
            this->m_freeHead = nextFree;
        } else {
            new (&node->value) Pair(src);
            this->m_freeHead = static_cast<uint8_t *>(this->m_freeHead) + sizeof(Node);
        }
        ++this->m_count;
        Link *prev = pos->prev;
        node->next = pos;
        node->prev = prev;
        prev->next = node;
        pos->prev = node;
    }
    guard.m_insertedCount = 0;
    guard.TruncateTailNodes();
}

// FUNCTION: DRIVER 0x007F5E70
PlayerAnalysisChannel::PlayerAnalysisChannel(const PlayerAnalysisChannel &rhs)
    : m_continuousWeights(rhs.m_continuousWeights),
      m_discreteWeights(rhs.m_discreteWeights),
      m_decayRate(rhs.m_decayRate),
      m_noScoreDecayRate(rhs.m_noScoreDecayRate),
      m_score(rhs.m_score),
      m_timeSinceScore(rhs.m_timeSinceScore),
      m_scoredThisTick(rhs.m_scoredThisTick),
      m_noScoreDelay(rhs.m_noScoreDelay),
      m_enabled(rhs.m_enabled),
      m_aboveSoftCapDecay(rhs.m_aboveSoftCapDecay),
      m_ignoredVehicleRoles(rhs.m_ignoredVehicleRoles),
      m_positiveGainScale(rhs.m_positiveGainScale) {
}

// ===========================================================================
// Consolidated from 000F07F0/resume30 (0x007F2B90, 0x007F5F30)
// ===========================================================================

// FUNCTION: DRIVER 0x007F2B90
SelfRightVehicleList::SelfRightVehicleList()
    : m_timeoutSliding(1.5f),
      m_timeoutStopped(1.0f),
      m_preFlashTime(2.0f),
      m_preFlashPeriod(0.2f),
      m_postFlashTime(2.0f),
      m_postFlashPeriod(0.1f),
      m_retryDelay(2.0f),
      m_enabled(1),
      m_tickAccum(0.0f) {
    SelfRightPlayerSlot *end = m_playerSlots + 2;
    for (SelfRightPlayerSlot *it = m_playerSlots; it != end; ++it) {
        it->m_vehicle = 0;
        it->m_state.Reset();
    }
}

// FUNCTION: DRIVER 0x007F5F30
template <>
PoolListNode< KeyedMapPair<int32_t, PlayerAnalysisChannel> > *
PoolNodeStorage< KeyedMapPair<int32_t, PlayerAnalysisChannel>, 4 >::AllocNodeOutOfLine(
    const KeyedMapPair<int32_t, PlayerAnalysisChannel> &val) {
    typedef KeyedMapPair<int32_t, PlayerAnalysisChannel> Pair;
    typedef PoolListNode<Pair> Node;
    Node *node = static_cast<Node *>(m_freeHead);
    if (m_freeCount != 0) {
        void *nextFree = node->prev;
        new (&node->value) Pair(val);
        --m_freeCount;
        ++m_count;
        m_freeHead = nextFree;
        return node;
    }
    new (&node->value) Pair(val);
    m_freeHead = static_cast<uint8_t *>(m_freeHead) + sizeof(Node);
    ++m_count;
    return node;
}

// FUNCTION: DRIVER 0x007F6060
int32_t DrivingInAnAlleyTracker::GetMetricId() const {
    return 2;
}

// FUNCTION: DRIVER 0x007F60F0
int32_t SafeDrivingTracker::GetMetricId() const {
    return 1;
}

// FUNCTION: DRIVER 0x007F2E60 SIZE 17
void DamageFakerVehicleList::SetDamageFactor(float value) {
    m_damageFactor = value;
}

// FUNCTION: DRIVER 0x007F2E80 SIZE 7
float DamageFakerVehicleList::GetDamageFactor() const {
    return m_damageFactor;
}

// FUNCTION: DRIVER 0x007F54C0 SIZE 9
void PlayerAnalysis::ToggleDebugGraphics() {
    m_debugGraphicsEnabled = !m_debugGraphicsEnabled;
}

// FUNCTION: DRIVER 0x007F4FC0 SIZE 17
void PlayerAnalysisChannel::SetDecayRate(float value) {
    m_decayRate = value;
}

// FUNCTION: DRIVER 0x007F4FE0 SIZE 17
void PlayerAnalysisChannel::SetNoScoreDecayRate(float value) {
    m_noScoreDecayRate = value;
}

// FUNCTION: DRIVER 0x007F5000 SIZE 17
void PlayerAnalysisChannel::SetAboveSoftCapDecay(float value) {
    m_aboveSoftCapDecay = value;
}
