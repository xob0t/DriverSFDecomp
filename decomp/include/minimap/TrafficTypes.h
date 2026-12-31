#ifndef DSF_MINIMAP_TRAFFIC_TYPES_H
#define DSF_MINIMAP_TRAFFIC_TYPES_H

#include "dsf_decomp.h"
#include "minimap/TrafficRoadOverlay.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class RoadSegment;
class TrafficRoad;
class TrafficLaneTrack;
__if_not_exists(TrafficVehicle) { class TrafficVehicle; }

// Shared global-namespace civilian traffic slot, candidate list, pair, and iterator types.
struct TrafficSlot {
    int32_t         m_slotType;       // +0x00
    int32_t         m_vehicleId;      // +0x04
    float           m_sPos;           // +0x08
    float           m_baseSPos;       // +0x0C
    float           m_speed;          // +0x10
    TrafficVehicle *m_trafficVehicle; // +0x14
    uint32_t        m_reservationId;  // +0x18

    TrafficSlot();
    void SetKinematics(float baseS, float sPos, float speed);
    void SetType(int32_t type);
};

struct TrafficSlotHandle {
    TrafficSlot      *m_slot;       // +0x00
    TrafficLaneTrack *m_laneTrack;  // +0x04
    bool8_t           m_isReserved; // +0x08
    uint8_t           m_pad_09[3];  // +0x09
    float             m_timestamp;  // +0x0C

    TrafficSlotHandle() : m_slot(0), m_laneTrack(0), m_isReserved(0), m_timestamp(-1.0f) {}
    bool IsValid() const;
};

struct TrafficSpawnCandidateList {
    void    *m_cur;            // +0x000
    uint8_t  m_pad_004[0x308]; // +0x004..+0x30B
    uint32_t m_endSentinel;    // +0x30C

    bool IsFull() const {
        return m_cur == &m_endSentinel;
    }
};

struct RoadDirPair {
    RoadSegment *first;  // +0x00
    uint32_t     second; // +0x04

    RoadDirPair() {}
    RoadDirPair(RoadSegment *s, uint32_t d) : first(s), second(d) {}

    void swap(RoadDirPair &rhs);
};

struct TrafficRoadIter {
    IntrusiveNode<TrafficRoad> *m_node;

    TrafficRoadIter() {}
    TrafficRoadIter(IntrusiveNode<TrafficRoad> *n) : m_node(n) {}
    TrafficRoad *operator->() const;
    bool operator!=(const TrafficRoadIter &o) const { return m_node != o.m_node; }
    bool operator==(const TrafficRoadIter &o) const { return m_node == o.m_node; }
    TrafficRoadIter &operator++();
};

DSF_LAYOUT_ASSERT(sizeof(TrafficSlot) == 0x1C, TrafficSlot_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficSlot, m_slotType) == 0x00, TrafficSlot_m_slotType);
DSF_LAYOUT_ASSERT(offsetof(TrafficSlot, m_trafficVehicle) == 0x14, TrafficSlot_m_trafficVehicle);
DSF_LAYOUT_ASSERT(offsetof(TrafficSlot, m_reservationId) == 0x18, TrafficSlot_m_reservationId);
DSF_LAYOUT_ASSERT(sizeof(TrafficSlotHandle) == 0x10, TrafficSlotHandle_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficSlotHandle, m_slot) == 0x00, TrafficSlotHandle_m_slot);
DSF_LAYOUT_ASSERT(offsetof(TrafficSlotHandle, m_timestamp) == 0x0C, TrafficSlotHandle_m_timestamp);
DSF_LAYOUT_ASSERT(sizeof(TrafficSpawnCandidateList) == 0x310, TrafficSpawnCandidateList_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficSpawnCandidateList, m_cur) == 0x00, TrafficSpawnCandidateList_m_cur);
DSF_LAYOUT_ASSERT(offsetof(TrafficSpawnCandidateList, m_endSentinel) == 0x30C, TrafficSpawnCandidateList_m_endSentinel);
DSF_LAYOUT_ASSERT(sizeof(RoadDirPair) == 0x08, RoadDirPair_size);
DSF_LAYOUT_ASSERT(offsetof(RoadDirPair, first) == 0x00, RoadDirPair_first);
DSF_LAYOUT_ASSERT(offsetof(RoadDirPair, second) == 0x04, RoadDirPair_second);
DSF_LAYOUT_ASSERT(sizeof(TrafficRoadIter) == 0x04, TrafficRoadIter_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficRoadIter, m_node) == 0x00, TrafficRoadIter_m_node);

#endif // DSF_MINIMAP_TRAFFIC_TYPES_H
