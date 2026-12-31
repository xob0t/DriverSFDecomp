#ifndef DSF_TRAFFIC_AVOIDANCE_MANAGER_H
#define DSF_TRAFFIC_AVOIDANCE_MANAGER_H

#include "vehicle/TrafficAvoidanceMaps.h"

struct TrafficAvoidanceTrackHandle;
struct VehicleHandle;
class LaneTrackData;

// Known prefix through the online map. The full allocation extends beyond this view.
class TrafficAvoidanceManager {
public:
    TrafficAvoidanceVehicleMap m_vehicleMap; // +0x000
    uint8_t m_unknownC4[4];                    // +0x0C4
    TrafficAvoidanceOnlineMap m_onlineMap;   // +0x0C8

    TrafficAvoidanceTrackHandle FindVehicleTrackData(VehicleHandle veh);
    int32_t CollectValidOnlineTrackData(int32_t frame, LaneTrackData **out, int32_t capacity) const;
    int32_t CollectValidSinglePlayerTrackData(LaneTrackData **out, int32_t capacity) const;
    bool RegisterVehicle(VehicleHandle veh);
    bool UnregisterVehicle(VehicleHandle veh);
    bool SwapCompletedTrackData(LaneTrackData *targetData, LaneTrackData *stagingData);
};
DSF_LAYOUT_ASSERT(offsetof(TrafficAvoidanceManager, m_vehicleMap) == 0x00, ta_mgr_vehicle_map);
DSF_LAYOUT_ASSERT(offsetof(TrafficAvoidanceManager, m_onlineMap) == 0xC8, ta_mgr_online_map);
DSF_LAYOUT_ASSERT(sizeof(TrafficAvoidanceManager) == 0x17C, ta_mgr_view_size);

#endif
