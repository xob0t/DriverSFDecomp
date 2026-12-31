#ifndef DSF_MINIMAP_TRAFFIC_LANE_CONNECTOR_H
#define DSF_MINIMAP_TRAFFIC_LANE_CONNECTOR_H

#include <stddef.h>
#include "common/dsf_integer_types.h"
#include "minimap/RoadLinkFields.h"

struct Mat44fWords;
class RoadLane;

// RoadLane::GetConnector (0x0090D990) indexes 0x18-byte entries at g_TrafficLaneConnectorTable.
class TrafficLaneConnector : public JunctionLaneBezier {
public:
    float    m_length;                    // +0x10 chord length after fixup
    uint16_t m_srcLaneIndex;              // +0x14
    uint16_t m_dstLaneIndex;              // +0x16

    const RoadLane * GetDestLane() const;
    const RoadLane *GetSourceLane() const;
    Mat44fWords EvaluateMatrix(float dist) const;
    Vec4f EvaluatePosition(float distAlong) const;
    Vec4f EvaluateEndpointPosition(int32_t endSelector) const;
    float ProjectPointToDistance(const Vec4f *worldPos) const;
};

#define CONNECTOR_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
CONNECTOR_STATIC_ASSERT(offsetof(TrafficLaneConnector, words) == 0x00, assert_connector_ctrl1);
CONNECTOR_STATIC_ASSERT(offsetof(TrafficLaneConnector, delta_xyz) == 0x08, assert_connector_ctrl2);
CONNECTOR_STATIC_ASSERT(offsetof(TrafficLaneConnector, endpoint_flags) == 0x0E, assert_connector_flags);
CONNECTOR_STATIC_ASSERT(offsetof(TrafficLaneConnector, m_length) == 0x10, assert_connector_length);
CONNECTOR_STATIC_ASSERT(offsetof(TrafficLaneConnector, m_srcLaneIndex) == 0x14, assert_connector_src);
CONNECTOR_STATIC_ASSERT(offsetof(TrafficLaneConnector, m_dstLaneIndex) == 0x16, assert_connector_dst);
CONNECTOR_STATIC_ASSERT(sizeof(TrafficLaneConnector) == 0x18, assert_connector_size);
CONNECTOR_STATIC_ASSERT(__alignof(TrafficLaneConnector) == 4, assert_connector_alignment);
#undef CONNECTOR_STATIC_ASSERT

#endif
