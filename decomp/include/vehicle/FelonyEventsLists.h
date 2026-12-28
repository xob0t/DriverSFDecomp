#ifndef DSF_DECOMP_FELONY_EVENTS_LISTS_H
#define DSF_DECOMP_FELONY_EVENTS_LISTS_H

#include "dsf_decomp.h"
#include "common/LaggedFibRng.h"
#include "vehicle/TrafficEventSpawnerBase.h"
#include <new>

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

extern int32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(int32_t classId, void *obj);

class FelonyChaseManager {
public:
    bool IsAChaseActive();
};

class FelonyGetawayManager {
public:
    bool IsAGetawayActive();
};

class FelonyVehicleSpawnManager {
public:
    uint32_t PickRandomModelUID();
};

// Keep GetEngine ahead of the interface destructors in VC9 COMDAT order.
#include "vehicle/TrafficEvent.h"

template <typename K, typename V>
struct KeyedMapPair {
    K key;
    V value;
};

template <typename K, typename V, int Capacity>
struct FixedKeyedMap {
    typedef PoolListNode< KeyedMapPair<K, V> > Node;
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

struct UncheckedIteratorTag {
    uint8_t m_dummy;
};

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
    const Mat44f *GetWorldMatrix();
    float GetDamage() const;
    void RegisterDeletionListener(PointerArgHandle listener, int32_t priority);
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

class TrafficEventsManager {
public:
    uint8_t m_pad_000[0x5AC];
    float   m_defaultCooldown; // +0x5AC

    bool IsEventTypeEnabled(int32_t eventType);
    void AddActiveEvent(TrafficEventHandle evt);
};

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
struct RaceCheckpointEntry {
    uint8_t  m_pad_00[0x28];
    uint32_t m_routeHint;  // +0x28
    float    m_routeSMin;  // +0x2C
    float    m_routeSMax;  // +0x30
    uint8_t  m_pad_34[0x28]; // total 0x5C

    static float __stdcall GetRouteEndDistance(const RaceCheckpointEntry *entry);
};

struct RaceCheckpointDebugDrawParams {
    RaceCheckpointEntry m_entry; // 0x5C
    Vec4f               m_color; // 0x10
    float               m_arg6C;
    float               m_arg70;
    float              *m_arg74;
    float              *m_arg78;
    int32_t             m_arg7C;
};

class RaceCheckpointList {
public:
    RaceCheckpointEntry m_entries[32];    // +0x000 (0xB80)
    int32_t             m_checkpointCount; // +0xB80
    void               *m_routePtr;        // +0xB84

    RaceCheckpointList();
    ~RaceCheckpointList();
    void DebugDrawCheckpoint(RaceCheckpointDebugDrawParams params);
    int32_t GetCount() const;
    RaceCheckpointEntry *GetEntry(int32_t index);
    void Clear();
};

#endif // DSF_DECOMP_FELONY_EVENTS_LISTS_H
