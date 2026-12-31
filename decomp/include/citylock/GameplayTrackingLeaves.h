#ifndef DSF_GAMEPLAYTRACKINGLEAVES_H
#define DSF_GAMEPLAYTRACKINGLEAVES_H

#include "common/dsf_integer_types.h"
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

#include "citylock/GameplayTracking.h"

__forceinline void GameplayMissionTracker::ClearMissionVehiclesBody() {
    m_hasActiveMission = 0;
    PoolListNode<MissionVehicleHandle> *end =
        reinterpret_cast<PoolListNode<MissionVehicleHandle> *>(&m_missionVehicles.m_sentinel);
    for (PoolListNode<MissionVehicleHandle> *it = m_missionVehicles.m_sentinel.next; it != end; it = it->next) {
        it->value->UnregisterDeletionListener(ActiveLifeListenerArg<DeletionListenerPtr>(this), 0);
    }
    m_missionVehicles.Clear();
}

DSF_LAYOUT_ASSERT(sizeof(GameVehicle) == 4, gtl_gamevehicle_size);
DSF_LAYOUT_ASSERT(sizeof(GameplayDrivingTracker) == 0x1D84, Driving_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(GameplayDrivingTracker, m_quitReason) == 0x2C8, Driving_quitReason);
DSF_LAYOUT_ASSERT(offsetof(GameplayDrivingTracker, m_lastCollidedVehicle) == 0x1CDC, Driving_lastVehicle);
DSF_LAYOUT_ASSERT(offsetof(GameplayDrivingTracker, m_seriousCollisionDeltaVThreshold) == 0x1CE8, driving_collision_threshold);
#endif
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
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(GameplayMissionTracker, m_failCount) == 0x0C, Mission_fail);
DSF_LAYOUT_ASSERT(offsetof(GameplayMissionTracker, m_hasActiveMission) == 0x10, Mission_active);
DSF_LAYOUT_ASSERT(offsetof(GameplayMissionTracker, m_missionName) == 0x11, Mission_name);
DSF_LAYOUT_ASSERT(offsetof(GameplayMissionTracker, m_missionVehicles) == 0x74, Mission_vehicles);
#endif
DSF_LAYOUT_ASSERT(sizeof(GameplaySubTrackers) == 0x2254, Sub_size);
DSF_LAYOUT_ASSERT(offsetof(GameplaySubTrackers, m_zapTracker) == 0x1D84, Sub_zap);
DSF_LAYOUT_ASSERT(offsetof(GameplaySubTrackers, m_positionTracker) == 0x1E90, Sub_pos);
DSF_LAYOUT_ASSERT(offsetof(GameplaySubTrackers, m_missionTracker) == 0x20DC, Sub_mission);
DSF_LAYOUT_ASSERT(offsetof(GameplayTracking, m_eventNameMap) == 0x2254, Track_map);
DSF_LAYOUT_ASSERT(offsetof(GameplayTracking, m_isEnabled) == 0x231C, Track_enabled);
DSF_LAYOUT_ASSERT(offsetof(GameplayTracking, m_sessionSeedQpc) == 0x2320, Track_seed);
DSF_LAYOUT_ASSERT(sizeof(GameplayTracking) == 0x2328, Track_size);

#endif // DSF_GAMEPLAYTRACKINGLEAVES_H
