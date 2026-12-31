#ifndef DSF_SPIKE_PLAYER_ANALYSIS_FELONY_H
#define DSF_SPIKE_PLAYER_ANALYSIS_FELONY_H

#include "common/dsf_base.h"
#include "ai/AIManagerService.h"
#include "common/LaggedFibRng.h"
#include "common/VehicleDeletionListener.h"
#include "vehicle/TrafficEventSpawnerBase.h"
#include "common/PerformanceCounter.h"
#include <new>
#include <stddef.h>
#include <math.h>
#include <float.h>

#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

// Forward declarations
class GameVehicle;
class TrafficEvent;
class TrafficEventsManager;
class NetworkClock;
class VehicleSpecManager;
class GameVehicleManager;
class PlayerAnalysis;

// ---------------------------------------------------------------------------
// Engine directory
// ---------------------------------------------------------------------------
#include "common/ServiceSlotRef.h"

struct EngineDirectory {
    uint8_t                            m_pad_000[0x138];
    ServiceSlotRef<AIManager>          m_aiManager;            // +0x138
    uint8_t                            m_pad_13C[0x448];
    NetworkClock                      *m_networkClock;         // +0x584
    uint8_t                            m_pad_588[0x154];
    TrafficEventsManager              *m_trafficEventsManager; // +0x6DC
    uint8_t                            m_pad_6E0[0x98];
    VehicleSpecManager                *m_vehicleSpecManager;   // +0x778
    uint8_t                            m_pad_77C[0x18];
    ServiceSlotRef<GameVehicleManager> m_gameVehicleManager;   // +0x794
};

DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_aiManager) == 0x138, eng_ai);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_networkClock) == 0x584, eng_netclk);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_trafficEventsManager) == 0x6DC, eng_tem);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_vehicleSpecManager) == 0x778, eng_vsm);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_gameVehicleManager) == 0x794, eng_gvm);

extern EngineDirectory *g_Engine;
extern EngineDirectory * __cdecl Engine_GetSingleton();

static __forceinline EngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

extern void __cdecl GameAllocator_Free(void *ptr);

// ---------------------------------------------------------------------------
// Handle wrappers
// ---------------------------------------------------------------------------
template <typename T>
struct EntityHandle {
    T *m_ptr;
    EntityHandle() : m_ptr(0) {}
    explicit EntityHandle(T *p) : m_ptr(p) {}
    T *operator->() const { return m_ptr; }
};

typedef EntityHandle<GameVehicle>  VehicleHandle;

// ---------------------------------------------------------------------------
// NetworkClock, VehicleSpecManager, GameVehicleManager
// ---------------------------------------------------------------------------
class NetworkClock {
public:
    void    *m_overrunNext;
    void    *m_overrunPrev;
    void    *m_overrunCallback;
    float    m_simTimeSec; // +0x0C
};

DSF_STATIC_ASSERT(offsetof(NetworkClock, m_simTimeSec) == 0x0C, netclk_sim);

class VehicleSpecManager {
public:
    virtual void vslot0() = 0;
    virtual void vslot1() = 0;
    virtual void vslot2() = 0;
    virtual void vslot3() = 0;
    virtual void vslot4() = 0;
    virtual void vslot5() = 0;
    virtual uint32_t GetModelsForCategory(uint32_t *outModels, int32_t maxCount, uint32_t categoryId) = 0;// +0x18
};

class GameVehicleManager {
public:
    void *m_vtables[3]; // +0x00
    void RegisterRoleOwner(int32_t role, PointerArgHandle owner);
    void UnregisterRoleOwner(int32_t role);
};

// ---------------------------------------------------------------------------
// Pool containers & KeyedMap templates
// ---------------------------------------------------------------------------
#include "common/PoolListBase.h"

template <typename T, int Capacity>
struct PoolNodeStorage {
    void     *m_freeHead;
    uint32_t  m_freeCount;
    uint32_t  m_count;
    uint32_t  m_nodesStorage[(Capacity * sizeof(PoolListNode<T>)) / sizeof(uint32_t)];

    PoolNodeStorage()
        : m_freeHead(m_nodesStorage), m_freeCount(0), m_count(0) {}

    PoolListNode<T> *AllocNodeOutOfLine(const T &val);
};

template <typename T>
struct PoolListInsertGuard {
    void             *m_pool;
    PoolListNode<T>  *m_sentinel;
    int32_t           m_insertedCount;

    __declspec(noinline) void TruncateTailNodes();
};

template <typename T, int Capacity>
class FixedPoolContainer : public PoolNodeStorage<T, Capacity>,
                           public PoolListSentinelBase<T> {
public:
    typedef PoolListNode<T> Node;

    Node *End() {
        return reinterpret_cast<Node *>(&this->prev);
    }
    const Node *End() const {
        return reinterpret_cast<const Node *>(&this->prev);
    }

    FixedPoolContainer() {
        Node *end = reinterpret_cast<Node *>(&this->prev);
        this->next = end;
        this->prev = end;
    }

    FixedPoolContainer(const FixedPoolContainer<T, Capacity> &rhs);

    void ClearPtrList() {
        this->m_freeHead = this->m_nodesStorage;
        Node *end = reinterpret_cast<Node *>(&this->prev);
        this->next = end;
        this->prev = end;
        this->m_freeCount = 0;
        this->m_count = 0;
    }

    void ClearValueList() {
        Node *end = reinterpret_cast<Node *>(&this->prev);
        for (Node *it = this->next; it != end; it = it->next) {
        }
        this->m_freeHead = this->m_nodesStorage;
        this->next = end;
        this->prev = end;
        this->m_freeCount = 0;
        this->m_count = 0;
    }

    void ClearValueListResetLinksFirst() {
        Node *end = reinterpret_cast<Node *>(&this->prev);
        for (Node *it = this->next; it != end; it = it->next) {
        }
        this->next = end;
        this->prev = end;
        this->m_freeHead = this->m_nodesStorage;
        this->m_freeCount = 0;
        this->m_count = 0;
    }

    Node *Erase(Node *node) {
        Node *prevNode = node->prev;
        Node *nextNode = node->next;
        prevNode->next = nextNode;
        nextNode->prev = prevNode;
        node->prev = static_cast<Node *>(this->m_freeHead);
        this->m_freeHead = node;
        ++this->m_freeCount;
        --this->m_count;
        return nextNode;
    }

    void PushBackInline(const T &val) {
        Node *node = static_cast<Node *>(this->m_freeHead);
        if (this->m_freeCount != 0) {
            void *nextFree = node->prev;
            new (&node->value) T(val);
            --this->m_freeCount;
            this->m_freeHead = nextFree;
        } else {
            new (&node->value) T(val);
            this->m_freeHead = static_cast<uint8_t *>(this->m_freeHead) + sizeof(Node);
        }
        ++this->m_count;
        Node *end = reinterpret_cast<Node *>(&this->prev);
        node->prev = this->prev;
        node->next = end;
        this->prev->next = node;
        this->prev = node;
    }

    void PushBackOutOfLine(const T &val) {
        Node *node = this->AllocNodeOutOfLine(val);
        Node *end = reinterpret_cast<Node *>(&this->prev);
        node->prev = this->prev;
        node->next = end;
        this->prev->next = node;
        this->prev = node;
    }

    void PushBack(const T &val);
};

#include "common/KeyedMapPair.h"

template <typename T>
struct KeyedMapLink {
    KeyedMapLink<T> *prev;
    KeyedMapLink<T> *next;
};

template <typename K, typename V>
struct PoolListNode< KeyedMapPair<K, V> > : public KeyedMapLink< KeyedMapPair<K, V> > {
    KeyedMapPair<K, V> value;
};

template <typename K, typename V>
struct PoolListSentinelBase< KeyedMapPair<K, V> > {
    KeyedMapLink< KeyedMapPair<K, V> > sentinel;
};

template <typename K, typename V>
struct PoolListInsertGuard< KeyedMapPair<K, V> > {
    void                               *m_pool;
    KeyedMapLink< KeyedMapPair<K, V> > *m_sentinel;
    int32_t                             m_insertedCount;

    __declspec(noinline) void TruncateTailNodes();
};

template <typename K, typename V>
struct KeyedMapIterator {
    KeyedMapLink< KeyedMapPair<K, V> > *m_node;

    KeyedMapIterator() {}
    explicit KeyedMapIterator(KeyedMapLink< KeyedMapPair<K, V> > *n) : m_node(n) {}

    KeyedMapPair<K, V> &operator*() const { return static_cast<PoolListNode< KeyedMapPair<K, V> > *>(m_node)->value; }
    KeyedMapIterator &operator++() { m_node = m_node->next; return *this; }
    bool operator!=(const KeyedMapIterator &rhs) const { return m_node != rhs.m_node; }
};

template <typename K, typename V, int Capacity>
class FixedKeyedMap : public PoolNodeStorage< KeyedMapPair<K, V>, Capacity >,
                      public PoolListSentinelBase< KeyedMapPair<K, V> > {
public:
    typedef KeyedMapPair<K, V> Pair;
    typedef KeyedMapLink<Pair> Link;
    typedef PoolListNode<Pair> Node;
    typedef KeyedMapIterator<K, V> Iterator;

    uint32_t m_pad;

    FixedKeyedMap() {
        Link *end = &this->sentinel;
        this->sentinel.next = end;
        this->sentinel.prev = end;
    }

    __declspec(noinline) FixedKeyedMap(const FixedKeyedMap<K, V, Capacity> &rhs);

    Iterator InsertNode(Iterator pos, const Pair &val);

    __declspec(noinline) V &operator[](const K &key);

    __declspec(noinline) void AssignRange(Node *pos, Iterator first, Iterator last);
};

// ---------------------------------------------------------------------------
// Interfaces & GameVehicle
// ---------------------------------------------------------------------------
#include "common/IActiveLifeBehaviour.h"

struct Vec4fOps : public Vec4f {
    Vec4fOps() {}
    Vec4fOps(float vx, float vy, float vz, float vw) {
        x = vx; y = vy; z = vz; w = vw;
    }
    Vec4fOps operator-(const Vec4fOps &rhs) const {
        return Vec4fOps(x - rhs.x, y - rhs.y, z - rhs.z, w - rhs.w);
    }
    float LengthSq4() const {
        return x * x + y * y + w * w + z * z;
    }
};

class GameVehicle {
public:
    virtual void vslot0() = 0;
    virtual Vec4fOps GetPosition() const = 0;                         // +0x04

    float GetLength() const;
    bool8_t GetHideFlagBit3() const;
    void SetHideFlagBit3(bool val);
    void RegisterDeletionListener(PointerArgHandle listener, int32_t priority);
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);
};

// ---------------------------------------------------------------------------
// Traffic events manager & spawners
// ---------------------------------------------------------------------------
#include "vehicle/TrafficEventsManager.h"

DSF_STATIC_ASSERT(offsetof(TrafficEventsManager, m_defaultCooldown) == 0x5AC, tem_cd);

class TrafficEventSpawner : public TrafficEventSpawnerBase {
public:
    FixedKeyedMap<int32_t, float, 6> m_eventWeightsMap; // +0x2C
    FixedPoolContainer<void *, 18>   m_listA4;          // +0xA4
    uint32_t                         m_pad_190;         // +0x190
    LaggedFibRng                     m_rng;             // +0x194

    TrafficEventSpawner();
    virtual ~TrafficEventSpawner();

    int32_t SelectWeightedEventType();
    void SpawnAndRegisterEvent(int32_t eventType, uint32_t spawnParam);
    void RegisterActiveEvent(TrafficEventHandle evt);

    virtual void AddEntry(int32_t key, uint32_t value);
    virtual uint32_t GetEntryCount(TrafficEvent *event);
    virtual uint32_t GetEntry(int32_t i, TrafficEvent *event);
    virtual void Update(const Mat44f *playerMatrix);
};

class TrafficEventLocationSpawner : public TrafficEventSpawnerBase {
public:
    uint8_t      m_pad_2C[0x30];     // +0x2C..+0x5B
    Vec4f        m_locationPos;      // +0x5C
    int32_t      m_eventTypeId;      // +0x6C
    LaggedFibRng m_rng;              // +0x70
    uint32_t     m_pad_B8;           // +0xB8
    float        m_cooldownTimer;    // +0xBC
    float        m_cooldownDuration; // +0xC0

    TrafficEventLocationSpawner();
    virtual ~TrafficEventLocationSpawner();
    virtual void Update(const Mat44f *playerMatrix);
    virtual void TriggerSpawn();                                      // +0x18, specific to location spawners
};

DSF_STATIC_ASSERT(offsetof(TrafficEventLocationSpawner, m_locationPos) == 0x5C, loc_pos);
DSF_STATIC_ASSERT(offsetof(TrafficEventLocationSpawner, m_eventTypeId) == 0x6C, loc_type);
DSF_STATIC_ASSERT(offsetof(TrafficEventLocationSpawner, m_rng) == 0x70, loc_rng);
DSF_STATIC_ASSERT(offsetof(TrafficEventLocationSpawner, m_cooldownTimer) == 0xBC, loc_cd);
DSF_STATIC_ASSERT(offsetof(TrafficEventLocationSpawner, m_cooldownDuration) == 0xC0, loc_cddur);

// ---------------------------------------------------------------------------
// SelfRightVehicleList
// ---------------------------------------------------------------------------
struct SelfRightVehicleState {
    float   m_timer;   // +0x00
    int32_t m_state;   // +0x04
    bool8_t m_flag;    // +0x08
    uint8_t m_pad[3];  // +0x09..+0x0B

    SelfRightVehicleState()
        : m_timer(FLT_MAX), m_state(0), m_flag(0) {}
    SelfRightVehicleState(float timer, int32_t state, bool8_t flag)
        : m_timer(timer), m_state(state), m_flag(flag) {}

    void Reset() {
        m_timer = FLT_MAX;
        m_state = 0;
    }
};

DSF_STATIC_ASSERT(sizeof(SelfRightVehicleState) == 0x0C, sr_state_sz);

struct SelfRightPlayerSlot {
    GameVehicle           *m_vehicle; // +0x00
    SelfRightVehicleState  m_state;   // +0x04

    SelfRightPlayerSlot() {}
};

DSF_STATIC_ASSERT(sizeof(SelfRightPlayerSlot) == 0x10, sr_slot_sz);

class SelfRightVehicleList : public IActiveLifeBehaviour {
public:
    float                                         m_timeoutSliding;  // +0x04
    float                                         m_timeoutStopped;  // +0x08
    float                                         m_preFlashTime;    // +0x0C
    float                                         m_preFlashPeriod;  // +0x10
    float                                         m_postFlashTime;   // +0x14
    float                                         m_postFlashPeriod; // +0x18
    float                                         m_retryDelay;      // +0x1C
    bool8_t                                       m_enabled;         // +0x20
    uint8_t                                       m_pad_21[3];       // +0x21
    float                                         m_tickAccum;       // +0x24
    FixedPoolContainer<GameVehicle *, 24>         m_trackedVehicles; // +0x28
    FixedPoolContainer<SelfRightVehicleState, 24> m_trackedStates;   // +0x15C
    SelfRightPlayerSlot                           m_playerSlots[2];  // +0x350

    SelfRightVehicleList();
    virtual ~SelfRightVehicleList() {
        UnregisterAndClearLists();
    }

    __declspec(noinline) void DetachPlayerSlot(int32_t slotIndex);
    void UnregisterAndClearLists();
    __declspec(noinline) void RemoveVehicle(GameVehicle *veh);
    void ClearLists();
    void AttachPlayerSlot(VehicleHandle veh, int32_t slotIndex);
    void AddVehicle(VehicleHandle veh, bool8_t flag);
};

DSF_STATIC_ASSERT(offsetof(SelfRightVehicleList, m_trackedVehicles) == 0x28, sr_veh);
DSF_STATIC_ASSERT(offsetof(SelfRightVehicleList, m_trackedStates) == 0x15C, sr_states);
DSF_STATIC_ASSERT(offsetof(SelfRightVehicleList, m_playerSlots) == 0x350, sr_slots);
DSF_STATIC_ASSERT(sizeof(SelfRightVehicleList) == 0x370, sr_sz);

// ---------------------------------------------------------------------------
// DamageFakerVehicleList
// ---------------------------------------------------------------------------
class DamageFakerVehicleList : public IActiveLifeBehaviour {
public:
    void SetDamageFactor(float value);
    float GetDamageFactor() const;

    FixedPoolContainer<GameVehicle *, 25> m_victimVehicles;   // +0x004
    FixedPoolContainer<float, 25>         m_victimTimers;     // +0x144
    FixedPoolContainer<GameVehicle *, 25> m_attackerVehicles; // +0x284
    FixedPoolContainer<float, 25>         m_attackerTimers;   // +0x3C4
    float                                 m_tickAccum;        // +0x504
    float                                 m_damageFactor;     // +0x508

    DamageFakerVehicleList();
    virtual ~DamageFakerVehicleList();
    bool AreVehiclesInRange(VehicleHandle v1, VehicleHandle v2);
    void RegisterAllDeletionListeners();
    void ClearInternal();
    void Tick();

    void ApplyFakeDamageForVictim(VehicleHandle victim, float *timer, float simTime);
    void PruneWreckedVehicles();
};

DSF_STATIC_ASSERT(offsetof(DamageFakerVehicleList, m_victimVehicles) == 0x004, df_vv);
DSF_STATIC_ASSERT(offsetof(DamageFakerVehicleList, m_victimTimers) == 0x144, df_vt);
DSF_STATIC_ASSERT(offsetof(DamageFakerVehicleList, m_attackerVehicles) == 0x284, df_av);
DSF_STATIC_ASSERT(offsetof(DamageFakerVehicleList, m_attackerTimers) == 0x3C4, df_at);
DSF_STATIC_ASSERT(offsetof(DamageFakerVehicleList, m_tickAccum) == 0x504, df_acc);
DSF_STATIC_ASSERT(offsetof(DamageFakerVehicleList, m_damageFactor) == 0x508, df_fac);

// ---------------------------------------------------------------------------
// AIRole4Handler & AbandonedVehicles
// ---------------------------------------------------------------------------
class AIRole4Handler {
public:
    AIRole4Handler();
    virtual ~AIRole4Handler() {}
};

struct RuntimePropRef {
    uint32_t m_ptr;
    uint32_t m_handle;
};

class AbandonedVehicles : public IActiveLifeBehaviour,
                          public IVehicleDeletionListener {
public:
    FixedPoolContainer<GameVehicle *, 50> m_vehicles;          // +0x008
    RuntimePropRef                        m_runtimeProps[70];  // +0x274
    int32_t                               m_runtimePropCount;  // +0x4A4
    LaggedFibRng                          m_rng;               // +0x4A8

    AbandonedVehicles();
    virtual ~AbandonedVehicles();

    bool OnVehicleDeleted(GameVehicle *veh);
    uint32_t PickRandomModelId(uint32_t categoryId);
    void Clear();
    AbandonedVehicles *ScalarDeletingDtor(uint32_t flags);
};

DSF_STATIC_ASSERT(offsetof(AbandonedVehicles, m_vehicles) == 0x008, av_veh);
DSF_STATIC_ASSERT(offsetof(AbandonedVehicles, m_runtimeProps) == 0x274, av_props);
DSF_STATIC_ASSERT(offsetof(AbandonedVehicles, m_runtimePropCount) == 0x4A4, av_cnt);
DSF_STATIC_ASSERT(offsetof(AbandonedVehicles, m_rng) == 0x4A8, av_rng);

// ---------------------------------------------------------------------------
// PlayerAnalysisChannel & PlayerAnalysis
// ---------------------------------------------------------------------------
template <typename T, int Capacity>
struct FixedVector {
    T       m_data[Capacity];
    int32_t m_count;

    FixedVector() : m_count(0) {}

    T *begin() { return m_data; }
    T *end() { return m_data + m_count; }

    void push_back(const T &val) {
        T *dst = end();
        if (dst != 0) {
            new (dst) T(val);
        }
        ++m_count;
    }

    void erase(T *pos) {
        T *src = pos + 1;
        T *last = end();
        T *dst = pos;
        for (; src != last; ++src, ++dst) {
            *dst = *src;
        }
        --m_count;
    }
};

enum PlayerAnalysisContinuousType {
    PA_CONT_0 = 0
};

enum PlayerAnalysisDiscreteType {
    PA_DISC_0 = 0
};

enum PlayerAnalysisChannelId {
    PA_CHAN_0 = 0
};

class PlayerAnalysisChannel {
public:
    void SetDecayRate(float value);
    void SetNoScoreDecayRate(float value);
    void SetAboveSoftCapDecay(float value);

    FixedKeyedMap<int32_t, float, 3> m_continuousWeights;  // +0x00
    FixedKeyedMap<int32_t, float, 6> m_discreteWeights;    // +0x48
    float                            m_decayRate;          // +0xC0
    float                            m_noScoreDecayRate;   // +0xC4
    float                            m_score;              // +0xC8
    float                            m_timeSinceScore;     // +0xCC
    bool8_t                          m_scoredThisTick;     // +0xD0
    uint8_t                          m_pad_D1[3];          // +0xD1
    float                            m_noScoreDelay;       // +0xD4
    bool8_t                          m_enabled;            // +0xD8
    uint8_t                          m_pad_D9[3];          // +0xD9
    float                            m_aboveSoftCapDecay;  // +0xDC
    FixedVector<int32_t, 3>          m_ignoredVehicleRoles;// +0xE0
    float                            m_positiveGainScale;  // +0xF0

    PlayerAnalysisChannel();
    PlayerAnalysisChannel(const PlayerAnalysisChannel &rhs);
    PlayerAnalysisChannel &operator=(const PlayerAnalysisChannel &rhs);

    __declspec(noinline) void Reset();
    __declspec(noinline) void SetEnable(bool8_t enabled);
    __declspec(noinline) void SetPositiveGainScale(float scale);
    void TickDecay();
    __declspec(noinline) void AddIgnoredVehicleRole(int32_t role);
    __declspec(noinline) void RemoveIgnoredVehicleRole(int32_t role);
    bool8_t IsVehicleRoleIgnored(int32_t role);
    __declspec(noinline) void AddDiscreteScore(int32_t eventId, float amount);
    __declspec(noinline) void AddContinuousScore(int32_t eventId, float amount);
    __declspec(noinline) void InitDefaultWeights();
};

DSF_STATIC_ASSERT(offsetof(PlayerAnalysisChannel, m_continuousWeights) == 0x00, pac_cw);
DSF_STATIC_ASSERT(offsetof(PlayerAnalysisChannel, m_discreteWeights) == 0x48, pac_dw);
DSF_STATIC_ASSERT(offsetof(PlayerAnalysisChannel, m_decayRate) == 0xC0, pac_dr);
DSF_STATIC_ASSERT(offsetof(PlayerAnalysisChannel, m_score) == 0xC8, pac_sc);
DSF_STATIC_ASSERT(offsetof(PlayerAnalysisChannel, m_scoredThisTick) == 0xD0, pac_st);
DSF_STATIC_ASSERT(offsetof(PlayerAnalysisChannel, m_noScoreDelay) == 0xD4, pac_nsd);
DSF_STATIC_ASSERT(offsetof(PlayerAnalysisChannel, m_enabled) == 0xD8, pac_en);
DSF_STATIC_ASSERT(offsetof(PlayerAnalysisChannel, m_ignoredVehicleRoles) == 0xE0, pac_ivr);
DSF_STATIC_ASSERT(offsetof(PlayerAnalysisChannel, m_positiveGainScale) == 0xF0, pac_pgs);
DSF_STATIC_ASSERT(sizeof(PlayerAnalysisChannel) == 0xF4, pac_sz);

class SafeDrivingTracker {
public:
    uint8_t m_data[0xB0];
    SafeDrivingTracker();
    int32_t GetMetricId() const;
    void ResetAll();
};

#include "vehicle/DrivingTrackers.h"

class PlayerAnalysis {
public:
    void ToggleDebugGraphics();

    bool8_t                                          m_debugGraphicsEnabled; // +0x00
    bool8_t                                          m_isZappingPaused;      // +0x01
    uint8_t                                          m_pad_02[2];            // +0x02
    PlayerAnalysis                                  *m_selfPtr;              // +0x04
    SafeDrivingTracker                               m_safeDrivingTracker;   // +0x08
    HighSpeedDrivingTracker                          m_highSpeedTracker;     // +0xB8
    DrivingInAnAlleyTracker                          m_alleyDrivingTracker;  // +0xBC
    FixedKeyedMap<int32_t, PlayerAnalysisChannel, 4> m_channelsMap;          // +0xC0

    PlayerAnalysis();

    void SetZapPaused(bool8_t paused);
    void BroadcastDiscreteScore(int32_t eventId, float amount);
    __declspec(noinline) void InitDefaultChannels();
    void AddChannelDiscreteScore(int32_t channelId, int32_t eventId, float amount);
    void SetEnable(int32_t channelId, bool8_t enabled);
    float GetScore(int32_t channelId);
    void ResetChannel(int32_t channelId);
    void AddIgnoredVehicleRole(int32_t channelId, int32_t role);
    void RemoveIgnoredVehicleRole(int32_t channelId, int32_t role);
    void SetPositiveGainScale(int32_t channelId, float scale);
};

DSF_STATIC_ASSERT(offsetof(PlayerAnalysis, m_selfPtr) == 0x04, pa_self);
DSF_STATIC_ASSERT(offsetof(PlayerAnalysis, m_safeDrivingTracker) == 0x08, pa_sdt);
DSF_STATIC_ASSERT(offsetof(PlayerAnalysis, m_highSpeedTracker) == 0xB8, pa_hst);
DSF_STATIC_ASSERT(offsetof(PlayerAnalysis, m_alleyDrivingTracker) == 0xBC, pa_adt);
DSF_STATIC_ASSERT(offsetof(PlayerAnalysis, m_channelsMap) == 0xC0, pa_cm);

#define DSF_PLAYER_ANALYSIS_FELONY_STATIC_ASSERT(cond, name) typedef char dsf_player_analysis_felony_sa_##name[(cond) ? 1 : -1]
DSF_PLAYER_ANALYSIS_FELONY_STATIC_ASSERT(sizeof(TrafficEventSpawner) == 0x1DC, TrafficEventSpawner_size);
#undef DSF_PLAYER_ANALYSIS_FELONY_STATIC_ASSERT

DSF_STATIC_ASSERT(offsetof(PlayerAnalysisChannel, m_noScoreDecayRate) == 0xC4, PlayerAnalysisChannel_m_noScoreDecayRate);
DSF_STATIC_ASSERT(offsetof(PlayerAnalysisChannel, m_aboveSoftCapDecay) == 0xDC, PlayerAnalysisChannel_m_aboveSoftCapDecay);

#endif // DSF_SPIKE_PLAYER_ANALYSIS_FELONY_H
