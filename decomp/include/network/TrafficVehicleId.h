#ifndef DSF_TRAFFIC_VEHICLE_ID_H
#define DSF_TRAFFIC_VEHICLE_ID_H
#include "common/dsf_base.h"
#include <stddef.h>

struct TrafficVehicleId {
    int32_t lane_track_id;
    int32_t vehicle_index;

    TrafficVehicleId() {}
    TrafficVehicleId(int32_t lane, int32_t veh) : lane_track_id(lane), vehicle_index(veh) {}

    __forceinline TrafficVehicleId &operator=(const TrafficVehicleId &rhs) {
        lane_track_id = rhs.lane_track_id;
        vehicle_index = rhs.vehicle_index;
        return *this;
    }

    __forceinline bool operator==(const TrafficVehicleId &other) const {
        return lane_track_id == other.lane_track_id && vehicle_index == other.vehicle_index;
    }
};
DSF_LAYOUT_ASSERT(sizeof(TrafficVehicleId) == 8, traffic_id_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficVehicleId, vehicle_index) == 4, traffic_id_index);
#endif
