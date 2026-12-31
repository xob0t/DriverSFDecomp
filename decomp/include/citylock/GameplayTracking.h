#ifndef DSF_CITYLOCK_GAMEPLAY_TRACKING_H
#define DSF_CITYLOCK_GAMEPLAY_TRACKING_H

#include "common/dsf_integer_types.h"
#include "citylock/GameplayZapTracker.h"
#include "common/DeletionListenerPtr.h"
#include <stddef.h>

class GameVehicle;
struct GameplayTrackingEventData;

#include "common/PoolListBase.h"

#include "common/KeyedMapPair.h"

template <typename T>
struct KeyedMapIterator {
    PoolListNode<T> *m_node;

    KeyedMapIterator() {}
    KeyedMapIterator(PoolListNode<T> *node) : m_node(node) {}
};

template <typename T>
struct KeyedMapIterPair {
    KeyedMapIterator<T> first;
    KeyedMapIterator<T> second;
};

template <typename K, typename V, int Capacity>
class FixedKeyedMap {
public:
    typedef KeyedMapPair<K, V> Pair;
    typedef PoolListNode<Pair> Node;
    typedef KeyedMapIterator<Pair> MapIterator;
    typedef KeyedMapIterPair<Pair> IterPair;

    void                      *m_freeHead;
    uint32_t                   m_freeCount;
    uint32_t                   m_count;
    Node                       m_nodes[Capacity];
    PoolListSentinelBase<Pair> m_sentinel;
    uint32_t                   m_pad;

    FixedKeyedMap() {
        m_freeHead = m_nodes;
        m_freeCount = 0;
        m_count = 0;
        Node *end = reinterpret_cast<Node *>(&m_sentinel);
        m_sentinel.next = end;
        m_sentinel.prev = end;
    }

    IterPair EqualRange(const K &key);
    MapIterator Insert(MapIterator pos, const Pair &val);

    V &operator[](const K &key) {
        IterPair range = EqualRange(key);
        if (range.first.m_node != range.second.m_node) {
            return range.first.m_node->value.value;
        }
        return Insert(range.first, Pair(key, V())).m_node->value.value;
    }
};

#include "common/IActiveLifeBehaviour.h"

class IGameplayObjectDeletionListener : public IActiveLifeBehaviour {
public:
    virtual void OnObjectDeleted(void *obj) = 0;
};

class GameplayDrivingTracker : public IGameplayObjectDeletionListener {
public:
    uint8_t m_pad_0004[0x22C];
    uint32_t m_modeNameWords[16];
    uint8_t m_pad_0270[0x58];
    int32_t m_quitReason;               // +0x02C8
    uint8_t m_pad_02CC[0x1A10];         // +0x02CC..+0x1CDB
    GameVehicle *m_lastCollidedVehicle;  // +0x1CDC
    uint8_t m_pad_1CE0[8];
    float m_seriousCollisionDeltaVThreshold;
    uint8_t m_pad_1CEC[0x98];

    GameplayDrivingTracker();
    void SetSeriousCollisionDeltaVThreshold(float threshold);
    virtual void OnObjectDeleted(void *obj);
    void Reset();
    void SetActiveVehicleModel(int32_t modelId);
    void FlushTerrainSegment();
    void UnregisterCollidedVehicleListener();
    void OnCollision(int32_t collisionType, const void *collisionInfo);
    void OnAbilityStarted(int32_t abilityIndex);
};

struct MissionVehicleHandle {
    GameVehicle *ptr;

    MissionVehicleHandle() {}
    MissionVehicleHandle(GameVehicle *p) : ptr(p) {}
    GameVehicle *operator->() const { return ptr; }
};

template <typename T, int Capacity>
struct TrackingFixedPoolList {
    typedef PoolListNode<T> Node;
    void                   *m_freeHead;
    uint32_t                m_freeCount;
    uint32_t                m_count;
    Node                    m_nodes[Capacity];
    PoolListSentinelBase<T> m_sentinel;

    void Clear() {
        m_freeHead = m_nodes;
        m_freeCount = 0;
        m_count = 0;
        Node *end = reinterpret_cast<Node *>(&m_sentinel);
        m_sentinel.next = end;
        m_sentinel.prev = end;
    }
};

struct GameplayPositionSample {
    uint8_t m_raw[0x14]; // 0x14 bytes per value -> 0x1C per PoolListNode (20 * 0x1C = 0x230)
};

class GameplayPositionTracker {
public:
    GameplayPositionTracker();
    ~GameplayPositionTracker();
    TrackingFixedPoolList<GameplayPositionSample, 20> m_samples;     // +0x000..+0x243
    float                                             m_elapsed;     // +0x244
    bool8_t                                           m_hasPosition; // +0x248
    uint8_t                                           m_pad_249[3];  // +0x249..+0x24B (total 0x24C)

    void Reset();
};

class GameplayMissionTracker : public IGameplayObjectDeletionListener {
public:
    uint8_t                                         m_pad_04[0x08];
    uint32_t                                        m_failCount;        // +0x0C
    bool8_t                                         m_hasActiveMission; // +0x10
    char                                            m_missionName[99];  // +0x11..+0x73
    TrackingFixedPoolList<MissionVehicleHandle, 20> m_missionVehicles;  // +0x74..+0x177 (total 0x178)

    virtual void OnObjectDeleted(void *obj);
    void Reset();
    const char *GetCurrentMissionName() const;
    __forceinline void ClearMissionVehiclesBody();
    void ClearMissionVehicles();
    void StartMission(const char *missionName, const void *vehicleListSrc);
    void OnMissionComplete();
    void OnMissionFail();
    void OnSessionExit();
};

class GameplaySubTrackers {
public:
    GameplayDrivingTracker  m_drivingTracker;  // +0x0000 (0x1D84)
    GameplayZapTracker      m_zapTracker;      // +0x1D84 (0x010C)
    GameplayPositionTracker m_positionTracker; // +0x1E90 (0x024C)
    GameplayMissionTracker  m_missionTracker;  // +0x20DC (0x0178)

    GameplaySubTrackers();
    GameplayDrivingTracker *GetDrivingTracker();
    GameplayZapTracker *GetZapTracker();
    GameplayMissionTracker *GetMissionTracker();
    void OnDrivingCollisionThunk(int32_t collisionType, const void *collisionInfo);
    void OnAbilityStartedThunk(int32_t abilityIndex);
    void UnregisterDrivingVehicleListenerThunk();
};

class GameplayTracking {
public:
    GameplaySubTrackers                    m_subTrackers;          // +0x0000 (0x2254)
    FixedKeyedMap<int32_t, const char *, 11> m_eventNameMap;       // +0x2254 (0x00C8)
    bool8_t                                m_isEnabled;            // +0x231C
    bool8_t                                m_isOnlineMatchActive;  // +0x231D
    uint8_t                                m_tickDivider120Hz;     // +0x231E
    uint8_t                                m_pad_231F;
    uint64_t                               m_sessionSeedQpc;       // +0x2320

    GameplayTracking();
    void ClearModeNameBuffers();
    ~GameplayTracking();

    void InitEventNameMap();
    const char *LookupEventName(int32_t eventId);
    void OnMissionComplete();
    void OnMissionFail();
    void Tick120Hz();
    void Update15Hz(int32_t flag);
    void OnVehicleCollision(int32_t collisionType, const void *collisionInfo);
    void OnAbilityStarted(int32_t abilityIndex);
    void OnCarSwap();
    void OnImpulse();
    void OnZapAttackHit();
    void OnVehicleSpawn();
    void OnZapAttackMiss();
    void OnActiveVehicleSlotChanged();
    void OnZapAttackLockOnMiss();
    void SeedTimestamp();
    void OnMatchEnd();
    void OnSessionExit();
    void OnMatchStart(const char *mpMode);
    void DispatchEvent(int32_t eventId, const GameplayTrackingEventData *data);
    void ResetSubTrackers();
    void MarkQuitReasonDisconnect();
    void StopLobbyTimer(bool flag);
};

typedef char ModeNamePosition[offsetof(GameplayDrivingTracker, m_modeNameWords) == 0x230 ? 1 : -1];

#define GAMEPLAY_TRACKING_STATIC_ASSERT(cond, name) typedef char assert_gameplay_tracking_##name[(cond) ? 1 : -1]
GAMEPLAY_TRACKING_STATIC_ASSERT(sizeof(GameplayDrivingTracker) == 0x1D84, driving_size);
GAMEPLAY_TRACKING_STATIC_ASSERT(offsetof(GameplayDrivingTracker, m_quitReason) == 0x2C8, driving_quit_reason);
GAMEPLAY_TRACKING_STATIC_ASSERT(offsetof(GameplayDrivingTracker, m_lastCollidedVehicle) == 0x1CDC, driving_last_vehicle);
GAMEPLAY_TRACKING_STATIC_ASSERT(offsetof(GameplayDrivingTracker, m_seriousCollisionDeltaVThreshold) == 0x1CE8, driving_collision_threshold);
GAMEPLAY_TRACKING_STATIC_ASSERT(sizeof(GameplaySubTrackers) == 0x2254, trackers);
GAMEPLAY_TRACKING_STATIC_ASSERT(sizeof(GameplayTracking) == 0x2328, size);
#if defined(_MSC_VER) && !defined(__clang__)
GAMEPLAY_TRACKING_STATIC_ASSERT(offsetof(GameplayTracking, m_eventNameMap) == 0x2254, map);
GAMEPLAY_TRACKING_STATIC_ASSERT(offsetof(GameplayTracking, m_isEnabled) == 0x231C, enabled);
GAMEPLAY_TRACKING_STATIC_ASSERT(offsetof(GameplayTracking, m_sessionSeedQpc) == 0x2320, seed);
#endif
#undef GAMEPLAY_TRACKING_STATIC_ASSERT

#endif // DSF_CITYLOCK_GAMEPLAY_TRACKING_H
