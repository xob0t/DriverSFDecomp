#ifndef DSF_MINIMAP_TRAFFIC_LANE_CONNECTOR_H
#define DSF_MINIMAP_TRAFFIC_LANE_CONNECTOR_H

#include <stddef.h>
#include "common/dsf_integer_types.h"

struct Mat44fWords;
class RoadOffsetCurve;

// RoadLane::GetConnector (0x0090D990) indexes 0x18-byte entries at g_TrafficLaneConnectorTable.
class TrafficLaneConnector {
public:
    uint32_t m_packedBezierCtrl1[2];      // +0x00
    int16_t  m_packedBezierCtrl2Delta[3]; // +0x08
    uint16_t m_endpointFlags;             // +0x0E
    float    m_length;                    // +0x10 chord length after fixup
    uint16_t m_srcLaneIndex;              // +0x14
    uint16_t m_dstLaneIndex;              // +0x16

    const RoadOffsetCurve *GetSourceLane() const;
    Mat44fWords EvaluateMatrix(float dist) const;
};

#define CONNECTOR_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
CONNECTOR_STATIC_ASSERT(offsetof(TrafficLaneConnector, m_packedBezierCtrl1) == 0x00, assert_connector_ctrl1);
CONNECTOR_STATIC_ASSERT(offsetof(TrafficLaneConnector, m_packedBezierCtrl2Delta) == 0x08, assert_connector_ctrl2);
CONNECTOR_STATIC_ASSERT(offsetof(TrafficLaneConnector, m_endpointFlags) == 0x0E, assert_connector_flags);
CONNECTOR_STATIC_ASSERT(offsetof(TrafficLaneConnector, m_length) == 0x10, assert_connector_length);
CONNECTOR_STATIC_ASSERT(offsetof(TrafficLaneConnector, m_srcLaneIndex) == 0x14, assert_connector_src);
CONNECTOR_STATIC_ASSERT(offsetof(TrafficLaneConnector, m_dstLaneIndex) == 0x16, assert_connector_dst);
CONNECTOR_STATIC_ASSERT(sizeof(TrafficLaneConnector) == 0x18, assert_connector_size);
CONNECTOR_STATIC_ASSERT(__alignof(TrafficLaneConnector) == 4, assert_connector_alignment);
#undef CONNECTOR_STATIC_ASSERT

#endif
