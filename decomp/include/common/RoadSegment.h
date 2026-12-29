#ifndef DSF_DECOMP_COMMON_ROAD_SEGMENT_H
#define DSF_DECOMP_COMMON_ROAD_SEGMENT_H

#include "dsf_decomp.h"
#include <stddef.h>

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
    uint8_t  m_fwdLaneCount;          // +0x22
    uint8_t  m_revLaneCount;          // +0x23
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

    const RoadSplineSpan *GetSplineSection(uint32_t index) const;
    Mat44f GetEndpointMatrix(uint32_t endpointIdx) const;
    void RefreshSplineSpanCache(float dist, RoadSplineSpanCache *outCache) const;
    Mat44f GetTransformAtDistanceAndLateral(float distAlong, float distAcross, RoadSampleHint *hint) const;
    Mat44f GetFrameAtDistance(float distAlong, RoadSampleHint *hint) const;
};

#define ROAD_SEGMENT_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
ROAD_SEGMENT_STATIC_ASSERT(sizeof(RoadSegment) == 0x34, assert_road_segment_size);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_totalLength) == 0x00, assert_road_segment_length);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_fwdLaneCount) == 0x22, assert_road_segment_fwd_lanes);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_revLaneCount) == 0x23, assert_road_segment_rev_lanes);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_splineSectionCount) == 0x26, assert_road_segment_sections);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_flags) == 0x2A, assert_road_segment_flags);
#undef ROAD_SEGMENT_STATIC_ASSERT

#endif // DSF_DECOMP_COMMON_ROAD_SEGMENT_H
