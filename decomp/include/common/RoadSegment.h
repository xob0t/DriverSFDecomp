#ifndef DSF_DECOMP_COMMON_ROAD_SEGMENT_H
#define DSF_DECOMP_COMMON_ROAD_SEGMENT_H

#include "dsf_decomp.h"
#include <stddef.h>

struct ZeroVec4;
struct RoadEndpointLink;
struct RoadJunctionLink;
class RoadLane;
struct RoadSampleHint;
struct RoadSplineSpan;
struct RoadSplineSpanCache;

// The atlas and traffic tables index contiguous 0x34-byte road segments.
class RoadSegment {
public:
    float    m_totalLength;           // +0x00
    uint16_t m_adjLinkStart[2];       // +0x04
    uint16_t m_juncLinkStart[2];      // +0x08
    uint16_t m_laneStart[2];          // +0x0C
    uint16_t m_junctionIdx[2];        // +0x10
    uint16_t m_junctionGeomIdx[2];    // +0x14
    uint16_t m_firstSplineSectionIdx; // +0x18
    uint16_t m_firstSidewalkLaneIdx;  // +0x1A
    uint16_t m_nameOffset;            // +0x1C
    uint8_t  m_adjLinkCount[2];       // +0x1E
    uint8_t  m_juncLinkCount[2];      // +0x20
    uint8_t  m_laneCount[2];          // +0x22 forward, +0x23 reverse
    uint8_t  m_pad_24[2];             // +0x24
    uint8_t  m_splineSectionCount;    // +0x26
    uint8_t  m_laneStripCount;        // +0x27
    uint8_t  m_pad_28;                // +0x28
    uint8_t  m_drivabilityDirMask;    // +0x29
    uint16_t m_flags;                 // +0x2A
    uint16_t m_firstRampIdx;          // +0x2C
    uint16_t m_pad_2E;                // +0x2E
    uint16_t m_firstOverlapLinkIdx;   // +0x30
    uint16_t m_overlapLinkCount;      // +0x32

    __forceinline bool8_t IsTunnel() const {
        return static_cast<bool8_t>((m_flags >> 1) & 1);
    }
    uint8_t GetAdjacentLinkCount(int32_t endIdx) const;
    RoadEndpointLink *GetAdjacentLink(int32_t endIdx, uint8_t idx) const;
    uint8_t GetJunctionLinkCount(int32_t endIdx) const;
    RoadJunctionLink *GetJunctionLink(int32_t endIdx, uint8_t idx) const;
    void GetFrameAtDistanceInPlace(Mat44f *outMat, float distance, const ZeroVec4 *inPos);
    void *GetJunction(int32_t endIndex);
    uint32_t GetIndex() const;
    uint8_t FindLaneIndexInDirection(const RoadLane *lane, int32_t direction) const;
    bool IsDirectionDrivable(int32_t direction) const;
    uint8_t FindLaneAndDirection(const RoadLane *lane, uint32_t *direction) const;
    const char *GetName() const;
    const RoadSplineSpan *GetSplineSection(uint32_t index) const;
    Mat44f GetEndpointMatrix(uint32_t endpointIdx) const;
    void RefreshSplineSpanCache(float dist, RoadSplineSpanCache *outCache) const;
    Mat44f GetTransformAtDistanceAndLateral(float distAlong, float distAcross, RoadSampleHint *hint) const;
    Mat44f GetFrameAtDistance(float distAlong, RoadSampleHint *hint) const;
};

struct RoadEndpointLink {
    uint16_t m_packedRoadId; // +0x00
    uint16_t m_extra;        // +0x02

    RoadSegment *GetTargetRoad() const;
    uint16_t GetTargetEndIndex() const;
};

struct RoadJunctionLink {
    uint16_t m_packedRoadId; // +0x00
    uint16_t m_extra;        // +0x02
};

struct RoadJunction {
    uint8_t m_pad00[4];
    uint16_t m_armStartIndex;
    uint16_t m_armCount;
};

extern RoadSegment *g_RoadSegmentTable;

#define ROAD_SEGMENT_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
ROAD_SEGMENT_STATIC_ASSERT(sizeof(RoadSegment) == 0x34, assert_road_segment_size);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_totalLength) == 0x00, assert_road_segment_length);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_laneCount) == 0x22, assert_lane_counts);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_adjLinkStart) == 4, assert_adjacent_start);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_juncLinkStart) == 8, assert_junction_start);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_laneStart) == 0x0C, assert_lane_start);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_junctionIdx) == 0x10, assert_junction_idx);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_firstSplineSectionIdx) == 0x18, assert_spline_start);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_drivabilityDirMask) == 0x29, assert_direction_mask);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_splineSectionCount) == 0x26, assert_road_segment_sections);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_flags) == 0x2A, assert_road_segment_flags);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_nameOffset) == 0x1C, assert_road_segment_name);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadEndpointLink, m_packedRoadId) == 0, assert_endpoint_road_id);
ROAD_SEGMENT_STATIC_ASSERT(sizeof(RoadEndpointLink) == 4, assert_endpoint_link_size);
ROAD_SEGMENT_STATIC_ASSERT(sizeof(RoadJunctionLink) == 4, assert_junction_link_size);
ROAD_SEGMENT_STATIC_ASSERT(sizeof(RoadJunction) == 8, assert_junction_size);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadJunction, m_armStartIndex) == 4, assert_junction_arm_start);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadJunction, m_armCount) == 6, assert_junction_arm_count);
#undef ROAD_SEGMENT_STATIC_ASSERT

#endif // DSF_DECOMP_COMMON_ROAD_SEGMENT_H
