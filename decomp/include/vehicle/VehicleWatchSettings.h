#ifndef DSF_VEHICLE_VEHICLEWATCHSETTINGS_H
#define DSF_VEHICLE_VEHICLEWATCHSETTINGS_H

#include "common/dsf_base.h"

#include "vehicle/VehicleHandle.h"

class GameVehicle;

// Known fields of the service at Engine +0x6D8.
class InterestingVehicleManager {
public:
    uint8_t pad0000[0x29A0];
    float minDistance;
    float maxDistance;
    int32_t slotCount;
    int32_t spooled_slot_count;
    bool8_t is_enabled;
    bool8_t debug_markers_enabled;

    bool8_t IsEnabled() const;
    void SetMinDistance(float distance);
    void SetMaxDistance(float distance);
    void SetSlotCount(int32_t count);
    int32_t GetDesiredSlotCount() const;
};

DSF_LAYOUT_ASSERT(offsetof(InterestingVehicleManager, minDistance) == 0x29A0, InterestingVehicleManager_minDistance);
DSF_LAYOUT_ASSERT(offsetof(InterestingVehicleManager, maxDistance) == 0x29A4, InterestingVehicleManager_maxDistance);
DSF_LAYOUT_ASSERT(offsetof(InterestingVehicleManager, slotCount) == 0x29A8, InterestingVehicleManager_slotCount);
DSF_LAYOUT_ASSERT(offsetof(InterestingVehicleManager, spooled_slot_count) == 0x29AC, InterestingVehicleManager_spooled_slot_count);
DSF_LAYOUT_ASSERT(offsetof(InterestingVehicleManager, is_enabled) == 0x29B0, InterestingVehicleManager_is_enabled);
DSF_LAYOUT_ASSERT(offsetof(InterestingVehicleManager, debug_markers_enabled) == 0x29B1, InterestingVehicleManager_debug_markers_enabled);

// Factory 0x00808550 allocates 0x70 bytes for the service at Engine +0x710.
class SuspiciousVehicleManager {
public:
    uint8_t pad00[4];
    bool8_t is_enabled;
    uint8_t pad05[3];
    uint32_t cop_model_uid;
    float damage_limit;
    GameVehicle *watched_vehicle;
    uint8_t pad14[0x5C];

    bool8_t IsEnabled() const;
    void SetCopModelUid(uint32_t uid);
    uint32_t GetCopModelUid() const;
    void SetDamageLimit(float limit);
    VehicleHandle GetVehicleBeingWatched() const;
    void SetWatchedVehicle(GameVehicle *vehicle);
};

DSF_LAYOUT_ASSERT(offsetof(SuspiciousVehicleManager, is_enabled) == 0x4, SuspiciousVehicleManager_is_enabled);
DSF_LAYOUT_ASSERT(offsetof(SuspiciousVehicleManager, cop_model_uid) == 0x8, SuspiciousVehicleManager_cop_model_uid);
DSF_LAYOUT_ASSERT(offsetof(SuspiciousVehicleManager, damage_limit) == 0xC, SuspiciousVehicleManager_damage_limit);
DSF_LAYOUT_ASSERT(offsetof(SuspiciousVehicleManager, watched_vehicle) == 0x10, SuspiciousVehicleManager_watched_vehicle);
DSF_LAYOUT_ASSERT(sizeof(SuspiciousVehicleManager) == 0x70, SuspiciousVehicleManager_size);

// Engine +0x70C tracks the watched vehicle. The patrol spawner is at +0x708.
class PatrollingVehicleTracker {
public:
    void *m_vftable;
    GameVehicle *m_trackedFelonVehicle;

    void SetVehicleToWatch(VehicleHandle vehicle);
    VehicleHandle GetVehicleBeingWatched() const;
};

DSF_LAYOUT_ASSERT(offsetof(PatrollingVehicleTracker, m_trackedFelonVehicle) == 0x4, PatrollingVehicleTracker_m_trackedFelonVehicle);

#endif
