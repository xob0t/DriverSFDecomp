#ifndef DSF_COMMON_RACE_INSTANCE_H
#define DSF_COMMON_RACE_INSTANCE_H

#include "common/dsf_integer_types.h"
#include "common/RaceCheckpointList.h"
#include <stddef.h>

class GameVehicle;

// The sentinel contains links only; it is not a RaceRacerNode.
struct RaceRacerLink {
    RaceRacerLink *prev; // +0x00
    RaceRacerLink *next; // +0x04
};

struct RaceRacerState {
    GameVehicle *vehicle;              // +0x00
    float routeDistance;               // +0x04
    uint32_t routeProjectionHint[5];   // +0x08
    int32_t racePosition;              // +0x1C
    uint32_t currentCheckpointIndex;   // +0x20
    uint32_t startCheckpointIndex;     // +0x24
    bool8_t isFrozen;                  // +0x28
    bool8_t hasCrossedFinishLine;      // +0x29
    uint8_t pad_2A[2];
};

struct RaceRacerNode : RaceRacerLink {
    GameVehicle *key;                  // +0x08
    RaceRacerState state;              // +0x0C
};

struct RaceRacerRange {
    RaceRacerLink *first;
    RaceRacerLink *last;
};

struct RaceRacerMap {
    RaceRacerNode *freeHead;           // +0x000
    int32_t freeCount;                // +0x004
    int32_t count;                    // +0x008
    RaceRacerNode nodes[8];            // +0x00C
    RaceRacerLink sentinel;            // +0x1CC

    __forceinline const RaceRacerLink *Find(GameVehicle *const &vehicle) const;
    __forceinline RaceRacerLink *Find(GameVehicle *const &vehicle);
    __declspec(noinline) RaceRacerRange *EqualRange(RaceRacerRange *range, GameVehicle *const *key) const;
};

class RaceInstance {
public:
    uint8_t m_pad_0000[0x1C0C];
    RaceCheckpointList m_checkpointList;
    RaceRacerMap m_racers;                            // +0x2794
    uint8_t m_pad_2968[4];
    int32_t m_raceId;                                 // +0x296C
    uint32_t m_totalLaps;                             // +0x2970
    float m_progressPerformanceBoostThreshold;        // +0x2974
    float m_maxSpeedReductionAfterLeading;            // +0x2978
    bool8_t m_playerLeadingSecondPart;                 // +0x297C
    uint8_t m_updateThrottleCountdown;                // +0x297D
    uint8_t m_offRouteTimerThresholdTicks;            // +0x297E
    uint8_t m_offRouteTickCounter;                    // +0x297F
    bool8_t m_isOffRouteActive;                       // +0x2980
    bool8_t m_offRouteEnabled;                            // +0x2981
    uint8_t m_wrongWayTimerThresholdTicks;            // +0x2982
    uint8_t m_wrongWayTickCounter;                     // +0x2983
    bool8_t m_isWrongWayActive;                       // +0x2984
    bool8_t m_wrongWayEnabled;                            // +0x2985
    uint8_t m_pad_2986[2];

    void SetTotalLaps(uint32_t laps);
    RaceCheckpointList *GetCheckpointList();
    float GetBoostThreshold();
    bool8_t IsLeading();
    void SetLeading(bool8_t value);
    float GetMaxSpeedReduction();
    bool HasRacer(GameVehicle *vehicle) const;
    void SetProgressPerformanceBoostThreshold(float threshold);
    void SetMaxSpeedReductionAfterLeading(float reduction);
    void AddRacer(GameVehicle *vehicle);
    void RemoveRacer(GameVehicle *vehicle);
    void SwapRacer(GameVehicle *oldVehicle, GameVehicle *newVehicle);
    void FreezeRacer(GameVehicle *vehicle, bool freeze);
    uint32_t GetStartCheckpointIndex();
    int32_t GetRacerPosition(GameVehicle *vehicle);
    void SetWrongWayTimer(float seconds);
    void SetOffRouteTimer(float seconds);
    void EnableWrongWay(bool enable);
    void EnableOffRoute(bool enable);
    void RacerCrossedFinishLine(GameVehicle *vehicle);
};

#define DSF_RACE_INSTANCE_STATIC_ASSERT(c, n) typedef char dsf_race_instance_assert_##n[(c) ? 1 : -1]
DSF_RACE_INSTANCE_STATIC_ASSERT(sizeof(RaceRacerLink) == 0x08, link_size);
DSF_RACE_INSTANCE_STATIC_ASSERT(offsetof(RaceRacerLink, next) == 0x04, link_next);
DSF_RACE_INSTANCE_STATIC_ASSERT(sizeof(RaceRacerState) == 0x2C, state_size);
DSF_RACE_INSTANCE_STATIC_ASSERT(offsetof(RaceRacerState, racePosition) == 0x1C, state_position);
DSF_RACE_INSTANCE_STATIC_ASSERT(offsetof(RaceRacerState, isFrozen) == 0x28, state_frozen);
DSF_RACE_INSTANCE_STATIC_ASSERT(offsetof(RaceRacerState, hasCrossedFinishLine) == 0x29, state_finished);
DSF_RACE_INSTANCE_STATIC_ASSERT(sizeof(RaceRacerNode) == 0x38, node_size);
DSF_RACE_INSTANCE_STATIC_ASSERT(offsetof(RaceRacerNode, key) == 0x08, node_key);
DSF_RACE_INSTANCE_STATIC_ASSERT(offsetof(RaceRacerNode, state) == 0x0C, node_state);
DSF_RACE_INSTANCE_STATIC_ASSERT(sizeof(RaceRacerRange) == 0x08, range_size);
DSF_RACE_INSTANCE_STATIC_ASSERT(offsetof(RaceRacerMap, nodes) == 0x0C, map_nodes);
DSF_RACE_INSTANCE_STATIC_ASSERT(offsetof(RaceRacerMap, sentinel) == 0x1CC, map_sentinel);
DSF_RACE_INSTANCE_STATIC_ASSERT(sizeof(RaceRacerMap) == 0x1D4, map_size);
DSF_RACE_INSTANCE_STATIC_ASSERT(offsetof(RaceInstance, m_racers) == 0x2794, racers);
DSF_RACE_INSTANCE_STATIC_ASSERT(offsetof(RaceInstance, m_raceId) == 0x296C, race_id);
DSF_LAYOUT_ASSERT(offsetof(RaceInstance, m_checkpointList) == 0x1C0C, RaceInstance_m_checkpointList);
DSF_RACE_INSTANCE_STATIC_ASSERT(offsetof(RaceInstance, m_totalLaps) == 0x2970, total_laps);
DSF_RACE_INSTANCE_STATIC_ASSERT(offsetof(RaceInstance, m_progressPerformanceBoostThreshold) == 0x2974, boost);
DSF_RACE_INSTANCE_STATIC_ASSERT(offsetof(RaceInstance, m_maxSpeedReductionAfterLeading) == 0x2978, reduction);
DSF_RACE_INSTANCE_STATIC_ASSERT(offsetof(RaceInstance, m_offRouteTimerThresholdTicks) == 0x297E, off_route_ticks);
DSF_RACE_INSTANCE_STATIC_ASSERT(offsetof(RaceInstance, m_offRouteEnabled) == 0x2981, off_route_enabled);
DSF_RACE_INSTANCE_STATIC_ASSERT(offsetof(RaceInstance, m_wrongWayTimerThresholdTicks) == 0x2982, wrong_way_ticks);
DSF_RACE_INSTANCE_STATIC_ASSERT(offsetof(RaceInstance, m_wrongWayEnabled) == 0x2985, wrong_way_enabled);
DSF_RACE_INSTANCE_STATIC_ASSERT(sizeof(RaceInstance) == 0x2988, instance_size);
#undef DSF_RACE_INSTANCE_STATIC_ASSERT

#endif
