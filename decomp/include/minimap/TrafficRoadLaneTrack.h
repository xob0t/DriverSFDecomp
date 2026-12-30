#ifndef DSF_MINIMAP_TRAFFIC_ROAD_LANE_TRACK_H
#define DSF_MINIMAP_TRAFFIC_ROAD_LANE_TRACK_H

#include <stddef.h>
#include "dsf_decomp.h"

class RoadLane;
class TrafficRoad;
class TrafficSlotPool;
class TrafficVehiclePool;
class KeyedMap16;
class TrafficReservationMap;
struct TrafficLanePopulateDesc;
struct TrafficSlot;
struct TrafficSlotHandle;
struct TrafficSlotSearchFilter;
struct TrafficSpawnCandidateList;

// As in TrafficVehiclePool.h, keep the selector's class declaration for VC9.
#ifndef DSF_SPIKE_TRAFFIC_ROAD_SELECTOR_H
struct TrafficVehicle;
#endif

// TrafficRoad embeds five lanes before m_roadSegment at +0x27EC.
// The separate TrafficLaneTrackPool uses a shorter stride.
class TrafficLaneTrack {
public:
    uint8_t      m_pad_000[0x14C];
    float        m_totalLength;   // +0x14C
    float        m_invTotalLength; // +0x150
    float        m_halfLength;    // +0x154
    uint8_t      m_pad_158[0x5E8];
    RoadLane    *m_roadLane;      // +0x740
    uint32_t     m_direction;     // +0x744
    uint8_t      m_pad_748[0x0C];
    float        m_baseFlowSpeed; // +0x754
    uint8_t      m_pad_758[0x10];
    TrafficRoad *m_prevRoad;      // +0x768
    TrafficRoad *m_nextRoad;      // +0x76C
    uint8_t      m_prevLaneIndex; // +0x770
    uint8_t      m_nextLaneIndex; // +0x771
    uint8_t      m_pad_772[0x8A];

    TrafficLaneTrack();
    TrafficLaneTrack(const TrafficLaneTrack &other);

    void PopulateSlots(const TrafficLanePopulateDesc *desc, void *slotPool);
    void InitFlowWaveToTime(float simTime, bool8_t stopped, float stopTime);
    void SpawnInitialVehicles(void *p1, void *p2, void *p3);
    void UpdateLane(
        float p1, bool8_t p2, float p3, int32_t p4, void *p5, int32_t p6,
        void *p7, void *p8, float p9, void *p10,
        float maxLaneSpeed, float oppMaxSpeed, bool8_t isOneWayOrDivided,
        void *p12, void *p13, void *p14);
    void Teardown(TrafficSlotPool *slotPool, TrafficVehiclePool *vehPool, KeyedMap16 *cbMap, TrafficReservationMap *resMap);
    TrafficSlotHandle FindNearestSlot(float sPos, const TrafficSlotSearchFilter *filter, void *extra, float *outDist);
    TrafficSlotHandle FindSlotByLaneAndVehicleId(int32_t laneTrackId, int32_t vehicleIdx);
    TrafficSlotHandle FindSlotByTrafficVehicle(TrafficVehicle *veh);
    void CollectSpawnCandidates(TrafficSpawnCandidateList *outList, float param3);
    float WrapDistance(float d) const;
    float SignedWrapDelta(float a, float b) const;
    bool UnlinkVehicleFromActiveList(TrafficSlot *slot);
};

#define ROAD_TRACK_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
ROAD_TRACK_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_totalLength) == 0x14C, assert_road_track_totalLength);
ROAD_TRACK_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_invTotalLength) == 0x150, assert_road_track_invTotalLength);
ROAD_TRACK_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_halfLength) == 0x154, assert_road_track_halfLength);
ROAD_TRACK_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_roadLane) == 0x740, assert_road_track_roadLane);
ROAD_TRACK_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_direction) == 0x744, assert_road_track_direction);
ROAD_TRACK_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_baseFlowSpeed) == 0x754, assert_road_track_baseFlowSpeed);
ROAD_TRACK_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_prevRoad) == 0x768, assert_road_track_prevRoad);
ROAD_TRACK_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_nextRoad) == 0x76C, assert_road_track_nextRoad);
ROAD_TRACK_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_prevLaneIndex) == 0x770, assert_road_track_prevLaneIndex);
ROAD_TRACK_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_nextLaneIndex) == 0x771, assert_road_track_nextLaneIndex);
ROAD_TRACK_STATIC_ASSERT(sizeof(TrafficLaneTrack) == 0x7FC, assert_road_track_size);
ROAD_TRACK_STATIC_ASSERT(__alignof(TrafficLaneTrack) == 4, assert_road_track_alignment);
#undef ROAD_TRACK_STATIC_ASSERT

#endif
