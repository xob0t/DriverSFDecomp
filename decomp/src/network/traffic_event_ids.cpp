#include "network/NetworkEventSNO.h"

// FUNCTION: DRIVER 0x007A0E70
TrafficVehicleId TrafficEventNetObj::GetTrafficIds() const {
    return TrafficVehicleId(m_trafficIds.lane_track_id, m_trafficIds.vehicle_index);
}

// FUNCTION: DRIVER 0x007A0E90
TrafficClaimEntry::TrafficClaimEntry()
    : m_ids(-1, -1)
    , timestamp_ms(0) {
}

// FUNCTION: DRIVER 0x007A0EB0
void TrafficClaimEntry::SetIds(const TrafficVehicleId &ids) {
    m_ids.lane_track_id = ids.lane_track_id;
    m_ids.vehicle_index = ids.vehicle_index;
    timestamp_ms = 0;
}
