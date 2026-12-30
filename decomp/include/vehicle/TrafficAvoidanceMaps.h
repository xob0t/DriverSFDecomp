#ifndef DSF_TRAFFIC_AVOIDANCE_MAPS_H
#define DSF_TRAFFIC_AVOIDANCE_MAPS_H

#include "common/dsf_base.h"

class GameVehicle;
class LaneTrackData;
struct LaneTrackDataEntry;

struct TrafficAvoidanceOnlineMapEntry {
    int32_t        m_playerId;     // +0x00
    LaneTrackData *m_trackData[2]; // +0x04
};

struct TrafficAvoidanceOnlineMapLink {
    TrafficAvoidanceOnlineMapLink *m_prev;
    TrafficAvoidanceOnlineMapLink *m_next;
};

struct TrafficAvoidanceOnlineMapNode : TrafficAvoidanceOnlineMapLink {
    TrafficAvoidanceOnlineMapEntry m_entry; // +0x08
};

typedef TrafficAvoidanceOnlineMapLink TrafficAvoidanceOnlineMapSentinel;

struct TrafficAvoidanceOnlineMapRange {
    TrafficAvoidanceOnlineMapLink *first;
    TrafficAvoidanceOnlineMapLink *second;
};

struct TrafficAvoidanceOnlineMap {
    TrafficAvoidanceOnlineMapNode    *m_poolFreeHead;  // +0x00
    uint32_t                          m_poolFreeCount; // +0x04
    uint32_t                          m_activeCount;   // +0x08
    TrafficAvoidanceOnlineMapNode     m_nodes[8];      // +0x0C..+0xAB
    TrafficAvoidanceOnlineMapSentinel m_sentinel;      // +0xAC..+0xB3

    // 0x008FAD10 (SIZE 0x49)
    TrafficAvoidanceOnlineMapRange *EqualRange(
        TrafficAvoidanceOnlineMapRange *out,
        const int32_t &playerId) const;
};

DSF_LAYOUT_ASSERT(sizeof(TrafficAvoidanceOnlineMapEntry) == 0x0C, ta_online_entry_size);
DSF_LAYOUT_ASSERT(sizeof(TrafficAvoidanceOnlineMapNode) == 0x14, ta_online_node_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficAvoidanceOnlineMapNode, m_entry) == 0x08, ta_online_node_entry);
DSF_LAYOUT_ASSERT(offsetof(TrafficAvoidanceOnlineMap, m_nodes) == 0x0C, ta_online_map_nodes);
DSF_LAYOUT_ASSERT(offsetof(TrafficAvoidanceOnlineMap, m_sentinel) == 0xAC, ta_online_map_sentinel);
DSF_LAYOUT_ASSERT(sizeof(TrafficAvoidanceOnlineMap) == 0xB4, ta_online_map_size);

struct TrafficAvoidanceVehicleMapEntry {
    GameVehicle   *m_vehicle;   // +0x00
    LaneTrackData *m_trackData; // +0x04
};

// The sentinel contains links only. Only non-sentinel links may be cast to nodes.
struct TrafficAvoidanceVehicleMapLink {
    TrafficAvoidanceVehicleMapLink *m_prev;
    TrafficAvoidanceVehicleMapLink *m_next;
};

struct TrafficAvoidanceVehicleMapNode : TrafficAvoidanceVehicleMapLink {
    TrafficAvoidanceVehicleMapEntry m_entry; // +0x08
};

typedef TrafficAvoidanceVehicleMapLink TrafficAvoidanceVehicleMapSentinel;

struct TrafficAvoidanceVehicleMapRange {
    TrafficAvoidanceVehicleMapLink *first;
    TrafficAvoidanceVehicleMapLink *second;
};

struct TrafficAvoidanceVehicleMap {
    TrafficAvoidanceVehicleMapNode    *m_poolFreeHead;  // +0x00
    uint32_t                           m_poolFreeCount; // +0x04
    uint32_t                           m_activeCount;   // +0x08
    TrafficAvoidanceVehicleMapNode     m_nodes[11];     // +0x0C..+0xBB
    TrafficAvoidanceVehicleMapSentinel m_sentinel;      // +0xBC..+0xC3

    __forceinline TrafficAvoidanceVehicleMapLink *Find(GameVehicle *const &vehicle) {
        TrafficAvoidanceVehicleMapRange range;
        EqualRange(&range, vehicle);
        return range.first == range.second ? &m_sentinel : range.first;
    }

    // 0x008FAE80 (SIZE 0x49)
    TrafficAvoidanceVehicleMapRange *EqualRange(
        TrafficAvoidanceVehicleMapRange *out,
        GameVehicle * const &vehicle) const;
};

DSF_LAYOUT_ASSERT(sizeof(TrafficAvoidanceVehicleMapEntry) == 0x08, ta_veh_entry_size);
DSF_LAYOUT_ASSERT(sizeof(TrafficAvoidanceVehicleMapNode) == 0x10, ta_veh_node_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficAvoidanceVehicleMapNode, m_entry) == 0x08, ta_veh_node_entry);
DSF_LAYOUT_ASSERT(offsetof(TrafficAvoidanceVehicleMap, m_nodes) == 0x0C, ta_veh_map_nodes);
DSF_LAYOUT_ASSERT(offsetof(TrafficAvoidanceVehicleMap, m_sentinel) == 0xBC, ta_veh_map_sentinel);
DSF_LAYOUT_ASSERT(sizeof(TrafficAvoidanceVehicleMap) == 0xC4, ta_veh_map_size);

#endif
