#ifndef DSF_COMMON_ROAD_LANE_H
#define DSF_COMMON_ROAD_LANE_H

#include "common/dsf_base.h"
#include "common/RoadSegment.h"
#include "minimap/TrafficLaneConnector.h"

// A curve is the 12-byte prefix of a lane. Lane tables use the full stride.
class RoadOffsetCurve {
public:
    int16_t m_startLateralCm;
    int16_t m_startHeightCm;
    uint16_t m_roadSegmentIndex;
    uint16_t m_offsetSampleStartIndex;
    uint8_t m_offsetSampleCount;
    uint8_t m_pad09[3];

    float ProjectPointToDistance(const Vec4f *position, RoadQueryCache *cache) const;
    RoadSegment *GetRoadSegment() const;
    float GetRoadLength() const;
    Mat44f EvaluateEndpointMatrix(uint32_t endIndex, int32_t direction) const;
    Vec4f EvaluateEndpointPosition(uint32_t endIndex, int32_t direction) const;
};

struct RoadLaneLink;

class RoadLane {
public:
    RoadOffsetCurve m_offsetCurve;              // +0x00
    uint16_t        m_outgoingLinkStartIndex;   // +0x0C
    uint16_t        m_connectorStartIndex;      // +0x0E
    uint8_t         m_outgoingLinkCountAndFlags;// +0x10
    uint8_t         m_connectorCount;           // +0x11
    uint8_t         m_pad_12[2];
    int32_t         m_speedLimitProfileOffset;
    float           m_camberSin;
    float           m_camberCos;
    uint8_t         m_pad_20[3];
    uint8_t         m_packedDirAndLaneIndex;

    uint8_t GetOutgoingLinkCount() const;
    RoadLaneLink * GetOutgoingLinks() const;
    RoadLaneLink * GetOutgoingLink(uint8_t index) const;
    TrafficLaneConnector * GetConnectors() const;
    TrafficLaneConnector *GetConnector(uint8_t index) const;
    Mat44fWords EvaluateMatrixAtDistance(float dist, uint32_t dir, RoadSplineSpanCache *cache) const;
    float GetSpeedLimitForZone(uint32_t zoneHash) const;
};

DSF_LAYOUT_ASSERT(sizeof(RoadOffsetCurve) == 0x0C, curve_size);
DSF_LAYOUT_ASSERT(offsetof(RoadOffsetCurve, m_roadSegmentIndex) == 4, curve_road_index);
DSF_LAYOUT_ASSERT(offsetof(RoadOffsetCurve, m_offsetSampleStartIndex) == 6, curve_sample_start);
DSF_LAYOUT_ASSERT(offsetof(RoadOffsetCurve, m_offsetSampleCount) == 8, curve_sample_count);
DSF_LAYOUT_ASSERT(sizeof(RoadLane) == 0x24, road_lane_stride);
DSF_LAYOUT_ASSERT(offsetof(RoadLane, m_offsetCurve) == 0, road_lane_curve);
DSF_LAYOUT_ASSERT(offsetof(RoadLane, m_connectorStartIndex) == 0x0E, road_lane_connectors);
DSF_LAYOUT_ASSERT(offsetof(RoadLane, m_speedLimitProfileOffset) == 0x14, road_lane_speed);
DSF_LAYOUT_ASSERT(offsetof(RoadLane, m_camberSin) == 0x18, road_lane_sine);
DSF_LAYOUT_ASSERT(offsetof(RoadLane, m_camberCos) == 0x1C, road_lane_cosine);
DSF_LAYOUT_ASSERT(offsetof(RoadLane, m_packedDirAndLaneIndex) == 0x23, road_lane_dir);

DSF_LAYOUT_ASSERT(offsetof(RoadLane, m_outgoingLinkStartIndex) == 0xC, RoadLane_m_outgoingLinkStartIndex);

#endif
