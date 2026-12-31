#ifndef DSF_GAMEPLAY_ZAP_TRACKER_H
#define DSF_GAMEPLAY_ZAP_TRACKER_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

// Counter names and signedness are provisional where not established by usage.
struct ZapCounterBlock {
    void SubtractSnapshot(const ZapCounterBlock *s);

    uint32_t m_zapCount;
    uint32_t m_zapAttackHitCount;
    uint32_t m_zapAttackMissCount;
    uint32_t m_swapCount;
    uint32_t m_impulseCount;
    uint32_t m_spawnCount;
    uint32_t m_slot1Hits;
    uint32_t m_slot2Hits;
    uint32_t m_cancelledLevel1;
    uint32_t m_cancelledLevel2;
    uint32_t m_cancelledLevel3;
    uint32_t m_cancelledLevel4;
    uint32_t m_cancelledLevel5;
    uint32_t m_activeSlotSwitchCount;
    float m_totalZapTime;
    float m_currentZapTime;
    float m_level1Time;
    float m_level2Time;
    float m_level3Time;
    float m_level4Time;
    float m_avgZapInDuration;
    float m_avgCameraSpeed;
    float m_avgZapDistance;
    uint32_t m_succeededLevel1;
    uint32_t m_succeededLevel2;
    uint32_t m_succeededLevel3;
    uint32_t m_succeededLevel4;
    uint32_t m_succeededLevel5;
    uint32_t m_unknown74;
    uint32_t m_zapAttackLockOnMissCount;
};

class GameplayZapTracker {
public:
    int32_t m_state;
    ZapCounterBlock m_counters;
    ZapCounterBlock m_cumulativeCounters;
    float m_zapInStartTime;
    float m_accumZapInDuration[2];
    float m_accumZapDistance[2];
    bool8_t m_isOnlineSession;
    uint8_t m_pad109[3];

    void Reset();
    ZapCounterBlock *ComputeMissionDelta(ZapCounterBlock *out) const;
    void ResetMissionCounters();
    void SnapshotMissionStart();
    void OnSwapVehicle();
    void OnSpawnVehicle();
    void IncrementImpulseCount();
    void IncrementZapAttackHitCount();
    void IncrementZapAttackMissCount();
    void IncrementActiveSlotSwitchCount();
    void IncrementZapAttackLockOnMissCount();
};

#define DSF_ZAP_STATIC_ASSERT(cond, name) typedef char zap_layout_assert_##name[(cond) ? 1 : -1]
DSF_ZAP_STATIC_ASSERT(sizeof(ZapCounterBlock) == 0x78, block_size);
DSF_ZAP_STATIC_ASSERT(offsetof(GameplayZapTracker, m_counters) == 0x04, counters);
DSF_ZAP_STATIC_ASSERT(offsetof(GameplayZapTracker, m_cumulativeCounters) == 0x7C, cumulative);
DSF_ZAP_STATIC_ASSERT(offsetof(GameplayZapTracker, m_zapInStartTime) == 0xF4, start_time);
DSF_ZAP_STATIC_ASSERT(offsetof(GameplayZapTracker, m_accumZapInDuration) == 0xF8, duration);
DSF_ZAP_STATIC_ASSERT(offsetof(GameplayZapTracker, m_accumZapDistance) == 0x100, distance);
DSF_ZAP_STATIC_ASSERT(offsetof(GameplayZapTracker, m_isOnlineSession) == 0x108, online);
DSF_ZAP_STATIC_ASSERT(sizeof(GameplayZapTracker) == 0x10C, tracker_size);
#undef DSF_ZAP_STATIC_ASSERT

#endif
