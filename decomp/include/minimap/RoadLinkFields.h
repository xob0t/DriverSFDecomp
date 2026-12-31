#ifndef DSF_ROAD_LINK_FIELDS_H
#define DSF_ROAD_LINK_FIELDS_H

#include "common/dsf_base.h"

struct RoadPavement;
class RoadLane;
class RoadSegment;

struct RoadPavementCorner {
    uint16_t pavement_a_ref;
    uint16_t pavement_b_ref;

    void SetPavementTable(uint32_t baseOffset, RoadPavement *pavements);
    RoadPavement * GetPavementA() const;
    RoadPavement * GetPavementB() const;
    uint16_t GetEndA() const;
    uint16_t GetEndB() const;
};

struct RoadPavementLink {
    uint16_t pavement_ref;
    uint16_t reserved02;

    RoadPavement * GetPavement() const;
    uint16_t GetEnd() const;
};

struct RoadLaneLink {
    uint16_t lane_ref;
    uint16_t reserved02;

    RoadLane * GetLane() const;
    uint16_t GetDirection() const;
};

struct RoadOverlapLink {
    uint8_t reserved00[4];
    uint16_t target_road_id;
    uint8_t reserved06[2];

    void SetSegmentTable(uint32_t baseOffset, RoadSegment *roads);
    uint16_t GetTargetRoadId() const;
};

struct JunctionLaneBezier {
    union {
        uint8_t bytes[8];
        uint32_t words[2];
    };
    int16_t delta_xyz[3];
    uint16_t endpoint_flags;

    void UnpackControlPoint1(Vec4f *out) const;
    void SetEndpointFlags(uint32_t baseOffset, int32_t sourceEnd, int32_t destinationEnd);
    Vec4f EvaluateEndpointPosition(int32_t endSelector, const RoadLane *srcLane, int32_t srcEnd, const RoadLane *dstLane, int32_t dstEnd) const;
    Vec4f EvaluatePosition(float distAlong, float totalLen, const RoadLane *srcLane, int32_t srcEnd, const RoadLane *dstLane, int32_t dstEnd) const;
    float ProjectPointToDistance(const Vec4f *worldPos, float totalLen, const RoadLane *srcLane, int32_t srcEnd, const RoadLane *dstLane, int32_t dstEnd) const;
};

DSF_LAYOUT_ASSERT(sizeof(RoadPavementCorner) == 4, pavement_corner_size);
DSF_LAYOUT_ASSERT(offsetof(RoadPavementCorner, pavement_a_ref) == 0, pavement_corner_a);
DSF_LAYOUT_ASSERT(offsetof(RoadPavementCorner, pavement_b_ref) == 2, pavement_corner_b);
DSF_LAYOUT_ASSERT(sizeof(RoadPavementLink) == 4, pavement_link_size);
DSF_LAYOUT_ASSERT(offsetof(RoadPavementLink, pavement_ref) == 0, pavement_link_ref);
DSF_LAYOUT_ASSERT(sizeof(RoadLaneLink) == 4, road_lane_link_size);
DSF_LAYOUT_ASSERT(offsetof(RoadLaneLink, lane_ref) == 0, road_lane_link_ref);
DSF_LAYOUT_ASSERT(sizeof(RoadOverlapLink) == 8, road_overlap_size);
DSF_LAYOUT_ASSERT(offsetof(RoadOverlapLink, target_road_id) == 4, road_overlap_target);
DSF_LAYOUT_ASSERT(offsetof(JunctionLaneBezier, endpoint_flags) == 0x0E, junction_endpoint_flags);

#endif
