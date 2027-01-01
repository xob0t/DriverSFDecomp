#include "common/RoadSegment.h"
#include "common/RoadLane.h"

// Geometry records have 0x40-byte table stride.
struct RoadJunctionGeometry { uint8_t m_data[0x40]; };
RoadJunctionGeometry *g_RoadJunctionGeomTable; // 0x016DA81C
extern RoadSegment *g_RoadOffsetCurveRoadTable;

// FUNCTION: DRIVER 0x00906FD0
RoadJunctionGeometry *RoadSegment::GetJunctionGeometry(int32_t endIndex) const {
    uint16_t idx = m_junctionGeomIdx[endIndex];
    RoadJunctionGeometry *result = 0;
    if (idx != 0xFFFFu) {
        result = &g_RoadJunctionGeomTable[idx];
    }
    return result;
}

// FUNCTION: DRIVER 0x009080E0
int32_t RoadSegment::FindSplineSectionAtDistanceInPlace(float distAlong, RoadQueryCache *inoutCache) const {
    return FindSplineSectionAtDistance(distAlong, inoutCache, inoutCache);
}

// FUNCTION: DRIVER 0x00909670
float RoadSegment::GetTotalWidthAtDistance(float distAlong, RoadQueryCache *inoutCache) const {
    return GetTotalWidthAtDistanceEx(distAlong, inoutCache, inoutCache);
}

// FUNCTION: DRIVER 0x00909750
float RoadSegment::GetOuterEdgeOffsetAtDistance(uint8_t side, float distAlong, RoadQueryCache *inoutCache) const {
    return GetOuterEdgeOffsetAtDistanceEx(side, distAlong, inoutCache, inoutCache);
}

// FUNCTION: DRIVER 0x00909840
void RoadSegment::GetLeftRightEdgeOffsetsAtDistance(
    float distAlong,
    float *outRightEdge,
    float *outLeftEdge,
    RoadQueryCache *inoutCache) const
{
    GetLeftRightEdgeOffsetsAtDistanceEx(distAlong, outRightEdge, outLeftEdge, inoutCache, inoutCache);
}

// FUNCTION: DRIVER 0x00909920
float RoadSegment::GetCarriagewayEdgeAtDistance(uint8_t side, float distAlong, RoadQueryCache *inoutCache) const {
    return GetCarriagewayEdgeAtDistanceEx(side, distAlong, inoutCache, inoutCache);
}

// FUNCTION: DRIVER 0x00909AF0
float RoadSegment::GetEdgeOffsetForLateralSide(
    float distAlong,
    float lateralOffset,
    RoadQueryCache *inoutCache) const
{
    return GetEdgeOffsetForLateralSideEx(distAlong, lateralOffset, inoutCache, inoutCache);
}

// FUNCTION: DRIVER 0x0090B7E0
float RoadOffsetCurve::ProjectPointToDistance(const Vec4f *worldPos, RoadQueryCache *inoutCache) const {
    return g_RoadOffsetCurveRoadTable[m_roadSegmentIndex].ProjectPoint3D(worldPos, inoutCache);
}

// FUNCTION: DRIVER 0x00907090
int32_t RoadSegment::GetClosestEndpointSectionIndex(float distAlong) const {
    int32_t result = 0;
    if (m_splineSectionCount > 1) {
        result = (distAlong > m_totalLength * 0.5f)
            ? (static_cast<int32_t>(m_splineSectionCount) - 1) : 0;
    }
    return result;
}
