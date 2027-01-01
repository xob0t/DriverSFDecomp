#ifndef DSF_DECOMP_COMMON_ROAD_SEGMENT_H
#define DSF_DECOMP_COMMON_ROAD_SEGMENT_H

#include "dsf_decomp.h"
#include <stddef.h>

struct RoadQueryCache;
struct RoadJunctionGeometry;
struct ZeroVec4;
struct RoadEndpointLink;
struct RoadJunctionLink;
struct RoadJunctionArm;
struct RoadOverlapLink;
struct RoadPavement;
struct RoadRamp;
class RoadLane;
struct RoadSampleHint;
struct RoadSplineSpan;
struct RoadSplineSpanCache;

// The atlas and traffic tables index contiguous 0x34-byte road segments.
struct RoadChunk {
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

};

class RoadSegment : public RoadChunk {
public:
    RoadJunctionGeometry *GetJunctionGeometry(int32_t endIndex) const;
    int32_t GetClosestEndpointSectionIndex(float distance) const;
    int32_t FindSplineSectionAtDistance(float distance, const RoadQueryCache *inCache, RoadQueryCache *outCache) const;
    int32_t FindSplineSectionAtDistanceInPlace(float distance, RoadQueryCache *cache) const;
    float ProjectPoint3D(const Vec4f *position, RoadQueryCache *cache) const;
    float GetTotalWidthAtDistanceEx(float distance, const RoadQueryCache *inCache, RoadQueryCache *outCache) const;
    float GetTotalWidthAtDistance(float distance, RoadQueryCache *cache) const;
    float GetOuterEdgeOffsetAtDistanceEx(uint8_t side, float distance, const RoadQueryCache *inCache, RoadQueryCache *outCache) const;
    float GetOuterEdgeOffsetAtDistance(uint8_t side, float distance, RoadQueryCache *cache) const;
    void GetLeftRightEdgeOffsetsAtDistanceEx(float distance, float *right, float *left, const RoadQueryCache *inCache, RoadQueryCache *outCache) const;
    void GetLeftRightEdgeOffsetsAtDistance(float distance, float *right, float *left, RoadQueryCache *cache) const;
    float GetCarriagewayEdgeAtDistanceEx(uint8_t side, float distance, const RoadQueryCache *inCache, RoadQueryCache *outCache) const;
    float GetCarriagewayEdgeAtDistance(uint8_t side, float distance, RoadQueryCache *cache) const;
    float GetEdgeOffsetForLateralSideEx(float distance, float offset, const RoadQueryCache *inCache, RoadQueryCache *outCache) const;
    float GetEdgeOffsetForLateralSide(float distance, float offset, RoadQueryCache *cache) const;
    __forceinline bool8_t IsTunnel() const {
        return static_cast<bool8_t>((m_flags >> 1) & 1);
    }
    // End and direction are the two atlas indices, 0 and 1.
    const RoadSplineSpan * GetFirstSplineSection() const;
    RoadEndpointLink * GetAdjacentLinksBegin(int32_t end);
    const RoadEndpointLink * GetAdjacentLinksBegin(int32_t end) const;
    const RoadEndpointLink * GetAdjacentLinksEnd(int32_t end) const;
    RoadJunctionLink * GetJunctionLinksBegin(int32_t end);
    const RoadJunctionLink * GetJunctionLinksBegin(int32_t end) const;
    const RoadJunctionLink * GetJunctionLinksEnd(int32_t end) const;
    RoadLane * GetLanesBegin(int32_t direction) const;
    RoadLane * GetLane(int32_t direction, uint8_t index) const;
    RoadPavement * GetSidewalkLanesBegin() const;
    RoadPavement * GetSidewalkLane(uint8_t index) const;
    RoadRamp * GetRamp(int16_t index) const;
    RoadOverlapLink * GetOverlapLink(int32_t index) const;
    uint16_t GetOverlapLinkCount() const;
    uint32_t GetNameOffset() const;
    uint8_t GetAdjacentLinkCount(int32_t endIdx) const;
    RoadEndpointLink *GetAdjacentLink(int32_t endIdx, uint8_t idx) const;
    uint8_t GetJunctionLinkCount(int32_t endIdx) const;
    RoadJunctionLink *GetJunctionLink(int32_t endIdx, uint8_t idx) const;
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
    Mat44f GetTransformAtDistanceAndLateralEx(float distAlong, float distAcross, const RoadSampleHint *inHint, RoadSampleHint *outHint) const;
    Vec4f GetEndpointPosition(uint32_t endpointIdx) const;
    float GetEndpointEdgeOffset(uint8_t side, int32_t endIndex) const;
    float GetEndpointCurbOffset(uint8_t side, int32_t endIndex) const;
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

    void SetSegmentTable(uint32_t baseOffset, RoadSegment *roads);
};

struct RoadJunction {
    uint8_t m_pad00[4];
    uint16_t m_armStartIndex;
    uint16_t m_armCount;

    void SetArmTable(RoadJunctionArm *arms);
    RoadJunctionArm * GetArm(uint16_t index);
    RoadJunctionArm *FindArmForRoad(const RoadSegment *road);
    uint16_t FindArmIndexForRoad(const RoadSegment *road);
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
ROAD_SEGMENT_STATIC_ASSERT(sizeof(RoadChunk) == 0x34, assert_chunk_size);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_firstSidewalkLaneIdx) == 0x1A, RoadSegment_m_firstSidewalkLaneIdx);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_adjLinkCount) == 0x1E, RoadSegment_m_adjLinkCount);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_juncLinkCount) == 0x20, RoadSegment_m_juncLinkCount);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_firstRampIdx) == 0x2C, RoadSegment_m_firstRampIdx);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_firstOverlapLinkIdx) == 0x30, RoadSegment_m_firstOverlapLinkIdx);
ROAD_SEGMENT_STATIC_ASSERT(offsetof(RoadSegment, m_overlapLinkCount) == 0x32, RoadSegment_m_overlapLinkCount);
#undef ROAD_SEGMENT_STATIC_ASSERT

#endif // DSF_DECOMP_COMMON_ROAD_SEGMENT_H
