#include "minimap/TrafficLaneMovie.h"
#include "common/RoadSplineSpan.h"

uint32_t g_TrafficLaneMetaCount = 0;

// FUNCTION: DRIVER 0x00769220
void __cdecl TrafficLaneTrack_ResetAll() {
    g_TrafficLaneMetaCount = 0;
    TrafficLaneTrackPool_Get()->m_count = 0;
}

// The segment, curve and connector loaders each bind their own table pointers.
RoadSplineSpan *g_RoadSplineSectionTable = 0;                // 0x016DA804
RoadEndpointLink *g_RoadAdjacentLinkTable = 0;               // 0x016DA808
RoadJunctionLink *g_RoadJunctionLinkTable = 0;               // 0x016DA80C
RoadLane *g_RoadSegmentLaneTable = 0;                        // 0x016DA810
RoadJunction *g_RoadJunctionTable = 0;                       // 0x016DA818
TrafficLaneConnector *g_TrafficLaneConnectorTable = 0;       // 0x016DA850
RoadLane *g_TrafficLaneConnectorLaneTable = 0;               // 0x016DA85C
RoadCrossSectionStrip *g_RoadCrossSectionStripTable = 0;     // 0x016DA888

// FUNCTION: DRIVER 0x00906E10
const RoadSplineSpan *RoadSegment::GetSplineSection(uint32_t index) const {
    return &g_RoadSplineSectionTable[m_firstSplineSectionIdx + index];
}

// FUNCTION: DRIVER 0x00906E60
uint32_t RoadSegment::GetIndex() const {
    return this - g_RoadSegmentTable;
}

// FUNCTION: DRIVER 0x00906EF0
RoadEndpointLink *RoadSegment::GetAdjacentLink(int32_t end, uint8_t index) const {
    return &g_RoadAdjacentLinkTable[m_adjLinkStart[end] + index];
}

// FUNCTION: DRIVER 0x00906F80
RoadJunctionLink *RoadSegment::GetJunctionLink(int32_t end, uint8_t index) const {
    return &g_RoadJunctionLinkTable[m_juncLinkStart[end] + index];
}

// FUNCTION: DRIVER 0x00906FA0
void *RoadSegment::GetJunction(int32_t end) {
    uint16_t index = m_junctionIdx[end];
    RoadJunction *junction = 0;
    if (index != 0xFFFF) junction = &g_RoadJunctionTable[index];
    return junction;
}

// FUNCTION: DRIVER 0x00907180
uint8_t RoadSegment::FindLaneIndexInDirection(const RoadLane *lane, int32_t direction) const {
    uint8_t count = m_laneCount[direction];
    const RoadLane *current = &g_RoadSegmentLaneTable[m_laneStart[direction]];
    for (uint8_t i = 0; i < count; ++i, ++current) {
        if (current == lane) return i;
    }
    return 0xFF;
}

// FUNCTION: DRIVER 0x009071D0
bool RoadSegment::IsDirectionDrivable(int32_t direction) const {
    uint32_t mask = m_drivabilityDirMask;
    switch (direction) {
    case 0: return mask == 1 || mask == 3;
    case 1: return mask == 2 || mask == 3;
    default: return false;
    }
}

// FUNCTION: DRIVER 0x00907280
uint8_t RoadSegment::FindLaneAndDirection(const RoadLane *lane, uint32_t *direction) const {
    RoadLane *table = g_RoadSegmentLaneTable;
    for (uint32_t dir = 0; dir < 2; ++dir) {
        RoadLane *current = table + m_laneStart[dir];
        for (uint8_t i = 0; i < m_laneCount[dir]; ++i, ++current) {
            if (current == lane) {
                *direction = dir;
                return i;
            }
        }
    }
    *direction = 0;
    return 0xFF;
}

// FUNCTION: DRIVER 0x0090D990
TrafficLaneConnector *RoadLane::GetConnector(uint8_t index) const {
    return &g_TrafficLaneConnectorTable[m_connectorStartIndex + index];
}

// FUNCTION: DRIVER 0x0090E330
const RoadLane *TrafficLaneConnector::GetSourceLane() const {
    return &g_TrafficLaneConnectorLaneTable[m_srcLaneIndex];
}

// FUNCTION: DRIVER 0x0090FFD0
const RoadCrossSectionStrip *RoadSplineSpan::GetCrossSectionStrip(uint32_t strip, uint32_t profile) const {
    return &g_RoadCrossSectionStripTable[g_RoadCrossSectionTable[m_crossSectionProfileIds[profile]].m_stripStartIndex + strip];
}

// FUNCTION: DRIVER 0x0084EAA0
void BinkPlayer::RequestSeek(int32_t frame, bool8_t keyframe) {
    int32_t target = frame + 1;
    if (m_currentFrame1Based != target) {
        m_seekTargetFrame1Based = target;
        m_seekKeyframeFlag = keyframe;
        if (m_isPlaying && m_playbackState == 5) m_playbackState = 6;
    }
}
