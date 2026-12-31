#ifndef DSF_DECOMP_FELONY_EVENTS_LISTS_H
#define DSF_DECOMP_FELONY_EVENTS_LISTS_H

#include "dsf_decomp.h"
#include "ai/AIDrivingParams.h"
#include "common/CoreMathLeaves.h"
#include "common/LaggedFibRng.h"
#include "vehicle/TrafficEventSpawnerBase.h"
#include <new>
#include <stddef.h>
#include <string.h>

class TrafficEventsManager;
class FelonyChaseManager;
class FelonyGetawayManager;
class FelonyVehicleSpawnManager;

struct EngineDirectory {
    uint8_t                    m_pad_000[0x6DC];
    TrafficEventsManager      *m_trafficEventsManager;    // +0x6DC
    uint8_t                    m_pad_6E0[0x20];
    FelonyGetawayManager      *m_getawayManager;          // +0x700
    FelonyChaseManager        *m_chaseManager;            // +0x704
    uint8_t                    m_pad_708[0x0C];
    FelonyVehicleSpawnManager *m_felonyVehicleSpawnManager; // +0x714
};

extern EngineDirectory *g_Engine;
extern EngineDirectory * __cdecl Engine_GetSingleton();

static __forceinline EngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

extern uint32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(uint32_t classId, void *obj);

class GameVehicle;
struct FelonyChaseSettings;
template <typename T, int Capacity> struct FixedArray;

class FelonyChaseManager {
public:
    void AddChaser(GameVehicle *evader, const FixedArray<GameVehicle *, 10> &chasers);
    const FelonyChaseSettings *GetSettings(GameVehicle *target);
    void SetSettings(GameVehicle *target, const FelonyChaseSettings *settings);
    bool IsAChaseActive();
};

class FelonyGetawayManager {
public:
    uint8_t m_pad_00[0x10];
    int32_t m_activeGetawayCount;

    bool IsAGetawayActive() const;
};

struct FelonySpawnModelEntry;

class FelonyVehicleSpawnManager {
public:
    ~FelonyVehicleSpawnManager();
    FelonySpawnModelEntry *AddModelType(uint32_t modelId, float weight);
    uint32_t PickRandomModelUID();
};

struct FelonySpawnModelPair {
    uint32_t m_key;
    uint32_t m_value;
};

struct FelonySpawnModelNode {
    FelonySpawnModelNode *m_bucketNext; // +0x00
    FelonySpawnModelNode *m_listNext;   // +0x04
    FelonySpawnModelPair  m_pair;       // +0x08
};

struct FelonySpawnBucketTable {
    FelonySpawnModelNode *m_items[67];
};

struct FelonySpawnModelHashTable {
    FelonySpawnModelNode  *m_poolFreeHead; // +0x000
    uint32_t               m_poolFreeCount;// +0x004
    uint32_t               m_activeCount;  // +0x008
    FelonySpawnModelNode   m_nodes[64];    // +0x00C .. +0x40C
    FelonySpawnBucketTable m_buckets;      // +0x40C .. +0x518
    FelonySpawnModelNode  *m_listHead;     // +0x518
    uint32_t               m_reserved;     // +0x51C

    void CopyFrom(const FelonySpawnModelHashTable &src);
};

// Keep GetEngine ahead of the interface destructors in VC9 COMDAT order.
#include "vehicle/TrafficEvent.h"

#include "common/KeyedMapPair.h"

template <typename K, typename V, int Capacity>
struct FixedKeyedMap {
    typedef KeyedMapPair<K, V> Pair;
    typedef PoolListNode<Pair> Node;
    void            *m_freeHead;
    uint32_t         m_freeCount;
    uint32_t         m_count;
    Node             m_nodes[Capacity];
    PoolListSentinelBase< KeyedMapPair<K, V> > m_sentinel;
    uint32_t         m_pad;

    FixedKeyedMap() {
        m_freeHead = m_nodes;
        m_freeCount = 0;
        m_count = 0;
        Node *end = reinterpret_cast<Node *>(&m_sentinel);
        m_sentinel.next = end;
        m_sentinel.prev = end;
    }
};

// ---------------------------------------------------------------------------
// Intrusive list iterator & algorithms (0x007F1BC0, 0x007F1C00)
// ---------------------------------------------------------------------------
template <typename T>
struct IntrusiveListIterator {
    PoolListNode<T> *m_node;

    T &operator*() const { return m_node->value; }
    IntrusiveListIterator &operator++() {
        m_node = m_node->next;
        return *this;
    }
    IntrusiveListIterator operator++(int) {
        IntrusiveListIterator tmp = *this;
        m_node = m_node->next;
        return tmp;
    }
    bool operator==(const IntrusiveListIterator &rhs) const { return m_node == rhs.m_node; }
    bool operator!=(const IntrusiveListIterator &rhs) const { return m_node != rhs.m_node; }
};

#include "common/UncheckedIteratorTag.h"

// ---------------------------------------------------------------------------
// Traffic event interfaces
// ---------------------------------------------------------------------------
class TrafficEventInterfaceBundle : public IActiveLifeSlot0,
                                    public IActiveLifeSlot1,
                                    public IActiveLifeSlot2 {
public:
    TrafficEventInterfaceBundle *ScalarDeletingDtor(uint32_t flags);
};

class GameVehicle {
public:
    void *m_vftable; // +0x00
    const Mat44f *GetWorldMatrix();
    float GetDamage() const;
    float GetLength() const;
    void RegisterDeletionListener(PointerArgHandle listener, int32_t priority);
    const Mat44f *GetWorldMatrixWithMaxAge(float maxAge);
};

// ---------------------------------------------------------------------------
// TrafficEventPool helper (0x007F1C50)
// ---------------------------------------------------------------------------
class TrafficEventVehicleSource {
public:
    uint8_t                               m_pad_00[0x24];
    PoolListSentinelBase<GameVehicle *>   m_vehicleListSentinel; // +0x24

    void CopyVehiclesToPoolList(FixedPoolContainer<GameVehicle *, 10> *dst) const;
};

// ---------------------------------------------------------------------------
// TrafficEventsManager & Spawners
// ---------------------------------------------------------------------------
extern TrafficEventHandle __cdecl TrafficEvent_CreateByType(int32_t eventType, TrafficEventSpawnerBase *spawner);

#include "vehicle/TrafficEventsManager.h"

class TrafficEventSpawner : public TrafficEventSpawnerBase {
public:
    FixedKeyedMap<int32_t, float, 6>   m_eventWeightsMap; // +0x2C (0x78 -> +0xA4)
    FixedPoolContainer<void *, 18>     m_listA4;          // +0xA4 (0xEC -> +0x190)
    uint32_t                           m_pad_190;         // +0x190
    LaggedFibRng                       m_rng;             // +0x194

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
    LaggedFibRng m_rng;              // +0x70 (0x48 -> +0xB8)
    uint32_t     m_pad_B8;           // +0xB8
    float        m_cooldownTimer;    // +0xBC
    float        m_cooldownDuration; // +0xC0

    TrafficEventLocationSpawner();
    virtual ~TrafficEventLocationSpawner();
    virtual void Update(const Mat44f *playerMatrix);
    virtual void TriggerSpawn();                                      // +0x18, specific to location spawners
};

// ---------------------------------------------------------------------------
// SelfRightVehicleList & DamageFakerVehicleList
// ---------------------------------------------------------------------------
class SelfRightVehicleList : public IActiveLifeBehaviour {
public:
    float                                  m_timeoutSliding;  // +0x04
    float                                  m_timeoutStopped;  // +0x08
    float                                  m_preFlashTime;    // +0x0C
    float                                  m_preFlashPeriod;  // +0x10
    float                                  m_postFlashTime;   // +0x14
    float                                  m_postFlashPeriod; // +0x18
    float                                  m_retryDelay;      // +0x1C
    bool8_t                                m_enabled;         // +0x20
    uint8_t                                m_pad_21[3];       // +0x21
    float                                  m_tickAccum;       // +0x24
    FixedPoolContainer<GameVehicle *, 24>  m_trackedVehicles; // +0x28 (sentinel at +0x154)
    uint8_t                                m_pad_15C[0x214];  // +0x15C..+0x36F (PC 1.04 0x007F2E30: new(0x370))

    void RegisterAllDeletionListeners();
    void ClearLists();
    void Reset();
    void Tick30Hz();
    void Update();
    void UnregisterAndClearLists();

    virtual ~SelfRightVehicleList() {
        UnregisterAndClearLists();
    }
    SelfRightVehicleList *ScalarDeletingDtor(uint32_t flags);
};

class DamageFakerVehicleList : public IActiveLifeBehaviour {
public:
    uint8_t m_pad_04[0x500];
    float   m_tickAccum;     // +0x504
    float   m_damageFactor;  // +0x508

    void ClearInternal();
    void ClearThunk();
    void Tick();
    void Update();
    void UnregisterAndClear();

    virtual ~DamageFakerVehicleList() {
        UnregisterAndClear();
    }
    DamageFakerVehicleList *ScalarDeletingDtor(uint32_t flags);
};

// ---------------------------------------------------------------------------
// RaceCheckpointEntry & RaceCheckpointList
// ---------------------------------------------------------------------------
#include "common/RaceCheckpointList.h"

// ---------------------------------------------------------------------------
// FelonyGetaway & VehicleFrontBumperQuery (TU-23 p2)
// ---------------------------------------------------------------------------
struct GroupTakedownParams {
    float    m_cooldown;      // +0x00
    float    m_followDist;    // +0x04
    float    m_aggression;    // +0x08
    int32_t  m_maxSlots[3];   // +0x0C .. +0x14
    uint32_t m_mask;          // +0x18
    int32_t  m_profile;       // +0x1C
    uint32_t m_extra[3];      // +0x20 .. +0x28
};

struct FelonyGetawayChaser {
    GameVehicle *m_gameVehicle;
    uint8_t m_pad04[0x34];
};

class PatrollingVehicleManager {
public:
    void EnableSpawning(bool8_t enabled);
    bool8_t IsSpawningEnabled() const;
    void SetRequiredVehicleCount(int32_t count);

    bool8_t IsEnabled() const;
    uint8_t m_pad00[0x7D];
    bool8_t m_enabled;
    uint8_t m_pad7E[2];
    int32_t m_requiredVehicleCount;
    bool8_t m_spawningEnabled;
};

class FelonyGetaway {
public:
    int32_t GetChasersShownOnHud() const;
    AIDrivingParams *GetSettings();
    FelonyGetawayChaser *GetChasers();
    int32_t GetChaserCount() const;
    uint32_t HasRoomForChaser() const;

    GameVehicle *m_evaderVehicle;
    AIDrivingParams m_baseChaserDrivingParams;
    uint32_t m_groupTakedownParams[11];  // +0x0D8 .. +0x104
    uint8_t  m_pad_104[0x03C];
    int32_t  m_disableBustingFlag;       // +0x140
    uint8_t  m_pad_144[0x98];
    FelonyGetawayChaser m_chasers[10];   // +0x1DC
    int32_t m_chaserCount;                // +0x40C
    uint8_t  m_pad_410[0x10C];
    int32_t  m_groupTakedownBoostTicks;  // +0x51C

    uint8_t  m_pad_520[8];
    int32_t  m_chasersOnHudCount;        // +0x528

    GroupTakedownParams BuildGroupTakedownParams() const;
};

struct VehicleFrontBumperQuery {
    uint8_t      m_pad_00[0x14];
    GameVehicle *m_vehicle; // +0x14

    Vec4Ex GetFrontBumperWorldPos();
};

#define DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(cond, name) typedef char dsf_felony_events_lists_sa_##name[(cond) ? 1 : -1]
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(FelonyGetawayManager, m_activeGetawayCount) == 0x10, getaway_active_count);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(sizeof(FelonySpawnModelPair) == 0x08, FelonySpawnModelPair_size);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(sizeof(FelonySpawnModelNode) == 0x10, FelonySpawnModelNode_size);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(FelonySpawnModelNode, m_pair) == 0x08, FelonySpawnModelNode_pair);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(sizeof(FelonySpawnBucketTable) == 0x10C, FelonySpawnBucketTable_size);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(sizeof(FelonySpawnModelHashTable) == 0x520, FelonySpawnModelHashTable_size);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(FelonySpawnModelHashTable, m_nodes) == 0x00C, FelonySpawnModelHashTable_nodes);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(FelonySpawnModelHashTable, m_buckets) == 0x40C, FelonySpawnModelHashTable_buckets);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(FelonySpawnModelHashTable, m_listHead) == 0x518, FelonySpawnModelHashTable_head);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(sizeof(GroupTakedownParams) == 0x2C, GroupTakedownParams_size);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(GroupTakedownParams, m_profile) == 0x1C, GroupTakedownParams_profile);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(FelonyGetaway, m_groupTakedownParams) == 0x0D8, FelonyGetaway_gtp);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(FelonyGetaway, m_disableBustingFlag) == 0x140, FelonyGetaway_disbust);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(FelonyGetaway, m_groupTakedownBoostTicks) == 0x51C, FelonyGetaway_boost);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(VehicleFrontBumperQuery, m_vehicle) == 0x14, VehicleFrontBumperQuery_veh);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(EngineDirectory, m_trafficEventsManager) == 0x6DC, EngineDirectory_m_trafficEventsManager);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(EngineDirectory, m_getawayManager) == 0x700, EngineDirectory_m_getawayManager);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(EngineDirectory, m_chaseManager) == 0x704, EngineDirectory_m_chaseManager);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(EngineDirectory, m_felonyVehicleSpawnManager) == 0x714, EngineDirectory_m_felonyVehicleSpawnManager);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(TrafficEventVehicleSource, m_vehicleListSentinel) == 0x24, TrafficEventVehicleSource_m_vehicleListSentinel);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(TrafficEventsManager, m_defaultCooldown) == 0x5AC, TrafficEventsManager_m_defaultCooldown);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(sizeof(TrafficEventSpawner) == 0x1DC, TrafficEventSpawner_size);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(sizeof(TrafficEventLocationSpawner) == 0xC4, TrafficEventLocationSpawner_size);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(sizeof(DamageFakerVehicleList) == 0x50C, DamageFakerVehicleList_size);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(sizeof(RaceCheckpointEntry) == 0x5C, RaceCheckpointEntry_size);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(RaceCheckpointEntry, m_routeHint) == 0x28, RaceCheckpointEntry_m_routeHint);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(RaceCheckpointEntry, m_routeSMin) == 0x2C, RaceCheckpointEntry_m_routeSMin);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(RaceCheckpointEntry, m_routeSMax) == 0x30, RaceCheckpointEntry_m_routeSMax);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(sizeof(RaceCheckpointDebugDrawParams) == 0x80, RaceCheckpointDebugDrawParams_size);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(RaceCheckpointDebugDrawParams, m_entry) == 0, RaceCheckpointDebugDrawParams_m_entry);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(RaceCheckpointDebugDrawParams, m_color) == 0x5C, RaceCheckpointDebugDrawParams_m_color);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(RaceCheckpointDebugDrawParams, m_arg7C) == 0x7C, RaceCheckpointDebugDrawParams_m_arg7C);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(sizeof(RaceCheckpointList) == 0xB88, RaceCheckpointList_size);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(RaceCheckpointList, m_entries) == 0, RaceCheckpointList_m_entries);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(RaceCheckpointList, m_checkpointCount) == 0xB80, RaceCheckpointList_m_checkpointCount);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(RaceCheckpointList, m_routePtr) == 0xB84, RaceCheckpointList_m_routePtr);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(sizeof(SelfRightVehicleList) == 0x370, SelfRightVehicleList_size);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(FelonyGetawayChaser, m_gameVehicle) == 0, chaser_vehicle);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(sizeof(FelonyGetawayChaser) == 0x38, chaser_size);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(FelonyGetaway, m_chaserCount) == 0x40C, chasers_count);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(FelonyGetaway, m_chasers) == 0x1DC, getaway_chasers);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(FelonyGetaway, m_chasersOnHudCount) == 0x528, getaway_hud);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(FelonyGetaway, m_baseChaserDrivingParams) == 4, getaway_base_params);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(PatrollingVehicleManager, m_enabled) == 0x7D, patrol_is_enabled);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(PatrollingVehicleManager, m_requiredVehicleCount) == 0x80, patrol_count);
DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT(offsetof(PatrollingVehicleManager, m_spawningEnabled) == 0x84, patrol_enabled);
#undef DSF_FELONY_EVENTS_LISTS_STATIC_ASSERT

#endif // DSF_DECOMP_FELONY_EVENTS_LISTS_H
