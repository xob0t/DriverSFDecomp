#ifndef DSF_GAMEPLAYTRACKINGLEAVES_H
#define DSF_GAMEPLAYTRACKINGLEAVES_H

#include "common/dsf_integer_types.h"
#include "citylock/GameplayZapTracker.h"
#include "common/PoolListBase.h"
#include "common/KeyedMapPair.h"
#include "common/DeletionListenerPtr.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class GameVehicle {
public:
    void *m_vftable; // +0x00
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);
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

template <typename K, typename V, int Capacity>
class FixedKeyedMap {
public:
    typedef KeyedMapPair<K, V> Pair;
    typedef PoolListNode<Pair> Node;

    void                      *m_freeHead;
    uint32_t                   m_freeCount;
    uint32_t                   m_count;
    Node                       m_nodes[Capacity];
    PoolListSentinelBase<Pair> m_sentinel;
    uint32_t                   m_pad;
};

class IActiveLifeBehaviour {
public:
    virtual void OnObjectDeleted(void *obj) = 0;
    ~IActiveLifeBehaviour() {}
};

class GameplayDrivingTracker : public IActiveLifeBehaviour {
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

struct GameplayPositionSample {
    uint8_t m_raw[0x14]; // 0x14 bytes per value -> 0x1C per PoolListNode (20 * 0x1C = 0x230)
};

class GameplayPositionTracker {
public:
    GameplayPositionTracker();
    TrackingFixedPoolList<GameplayPositionSample, 20> m_samples;     // +0x000..+0x243
    float                                             m_elapsed;     // +0x244
    bool8_t                                           m_hasPosition; // +0x248
    uint8_t                                           m_pad_249[3];  // +0x249..+0x24B (total 0x24C)

    void Reset();
};

class GameplayMissionTracker : public IActiveLifeBehaviour {
public:
    uint8_t                                         m_pad_04[0x08];
    uint32_t                                        m_failCount;        // +0x0C
    bool8_t                                         m_hasActiveMission; // +0x10
    char                                            m_missionName[99];  // +0x11..+0x73
    TrackingFixedPoolList<MissionVehicleHandle, 20> m_missionVehicles;  // +0x74..+0x177 (total 0x178)

    virtual void OnObjectDeleted(void *obj);
    const char *GetCurrentMissionName() const;
    __forceinline void ClearMissionVehiclesBody() {
        m_hasActiveMission = 0;
        PoolListNode<MissionVehicleHandle> *end =
            reinterpret_cast<PoolListNode<MissionVehicleHandle> *>(&m_missionVehicles.m_sentinel);
        for (PoolListNode<MissionVehicleHandle> *it = m_missionVehicles.m_sentinel.next; it != end; it = it->next) {
            it->value->UnregisterDeletionListener(ActiveLifeListenerArg<DeletionListenerPtr>(this), 0);
        }
        m_missionVehicles.Clear();
    }
    void ClearMissionVehicles();
    void OnMissionFail();
};

class GameplaySubTrackers {
public:
    GameplayDrivingTracker  m_drivingTracker;  // +0x0000 (0x1D84)
    GameplayZapTracker      m_zapTracker;      // +0x1D84 (0x010C)
    GameplayPositionTracker m_positionTracker; // +0x1E90 (0x024C)
    GameplayMissionTracker  m_missionTracker;  // +0x20DC (0x0178)

    GameplayDrivingTracker *GetDrivingTracker();
    GameplayZapTracker *GetZapTracker();
    GameplayMissionTracker *GetMissionTracker();
};

class GameplayTracking {
public:
    GameplaySubTrackers                      m_subTrackers;         // +0x0000 (0x2254)
    FixedKeyedMap<int32_t, const char *, 11> m_eventNameMap;        // +0x2254 (0x00C8)
    bool8_t                                  m_isEnabled;           // +0x231C
    bool8_t                                  m_isOnlineMatchActive; // +0x231D
    uint8_t                                  m_tickDivider120Hz;    // +0x231E
    uint8_t                                  m_pad_231F;
    uint64_t                                 m_sessionSeedQpc;      // +0x2320

    void MarkQuitReasonDisconnect();
};

// Layout assertions matching decomp/include/citylock/GameplayTracking.h
DSF_LAYOUT_ASSERT(sizeof(GameplayDrivingTracker) == 0x1D84, Driving_size);
DSF_LAYOUT_ASSERT(offsetof(GameplayDrivingTracker, m_quitReason) == 0x2C8, Driving_quitReason);
DSF_LAYOUT_ASSERT(offsetof(GameplayDrivingTracker, m_lastCollidedVehicle) == 0x1CDC, Driving_lastVehicle);
DSF_LAYOUT_ASSERT(offsetof(GameplayDrivingTracker, m_seriousCollisionDeltaVThreshold) == 0x1CE8, driving_collision_threshold);
DSF_LAYOUT_ASSERT(sizeof(ZapCounterBlock) == 0x78, Zap_block_size);
DSF_LAYOUT_ASSERT(offsetof(GameplayZapTracker, m_counters) == 4, Zap_block);
DSF_LAYOUT_ASSERT(offsetof(GameplayZapTracker, m_zapInStartTime) == 0xF4, Zap_tail);
DSF_LAYOUT_ASSERT(sizeof(GameplayZapTracker) == 0x10C, Zap_size);
DSF_LAYOUT_ASSERT((offsetof(GameplayZapTracker, m_counters) + offsetof(ZapCounterBlock, m_zapAttackHitCount)) == 0x08, Zap_hit);
DSF_LAYOUT_ASSERT((offsetof(GameplayZapTracker, m_counters) + offsetof(ZapCounterBlock, m_zapAttackMissCount)) == 0x0C, Zap_miss);
DSF_LAYOUT_ASSERT((offsetof(GameplayZapTracker, m_counters) + offsetof(ZapCounterBlock, m_impulseCount)) == 0x14, Zap_impulse);
DSF_LAYOUT_ASSERT((offsetof(GameplayZapTracker, m_counters) + offsetof(ZapCounterBlock, m_activeSlotSwitchCount)) == 0x38, Zap_slot);
DSF_LAYOUT_ASSERT((offsetof(GameplayZapTracker, m_counters) + offsetof(ZapCounterBlock, m_zapAttackLockOnMissCount)) == 0x78, Zap_lockMiss);
DSF_LAYOUT_ASSERT(sizeof(GameplayPositionTracker) == 0x24C, Pos_size);
DSF_LAYOUT_ASSERT(offsetof(GameplayPositionTracker, m_hasPosition) == 0x248, Pos_hasPos);
DSF_LAYOUT_ASSERT(sizeof(GameplayMissionTracker) == 0x178, Mission_size);
DSF_LAYOUT_ASSERT(offsetof(GameplayMissionTracker, m_failCount) == 0x0C, Mission_fail);
DSF_LAYOUT_ASSERT(offsetof(GameplayMissionTracker, m_hasActiveMission) == 0x10, Mission_active);
DSF_LAYOUT_ASSERT(offsetof(GameplayMissionTracker, m_missionName) == 0x11, Mission_name);
DSF_LAYOUT_ASSERT(offsetof(GameplayMissionTracker, m_missionVehicles) == 0x74, Mission_vehicles);
DSF_LAYOUT_ASSERT(sizeof(GameplaySubTrackers) == 0x2254, SubTrackers_size);
DSF_LAYOUT_ASSERT(offsetof(GameplaySubTrackers, m_zapTracker) == 0x1D84, Sub_zap);
DSF_LAYOUT_ASSERT(offsetof(GameplaySubTrackers, m_positionTracker) == 0x1E90, Sub_pos);
DSF_LAYOUT_ASSERT(offsetof(GameplaySubTrackers, m_missionTracker) == 0x20DC, Sub_mission);
DSF_LAYOUT_ASSERT(sizeof(GameplayTracking) == 0x2328, Tracking_size);
DSF_LAYOUT_ASSERT(offsetof(GameplayTracking, m_eventNameMap) == 0x2254, Tracking_map);
DSF_LAYOUT_ASSERT(offsetof(GameplayTracking, m_isEnabled) == 0x231C, Tracking_enabled);
DSF_LAYOUT_ASSERT(offsetof(GameplayTracking, m_sessionSeedQpc) == 0x2320, Tracking_seed);

DSF_LAYOUT_ASSERT(offsetof(GameplayPositionTracker, m_elapsed) == 0x244, GameplayPositionTracker_m_elapsed);

#endif // DSF_GAMEPLAYTRACKINGLEAVES_H
