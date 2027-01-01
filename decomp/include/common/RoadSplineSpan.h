#ifndef DSF_DECOMP_COMMON_ROAD_SPLINE_SPAN_H
#define DSF_DECOMP_COMMON_ROAD_SPLINE_SPAN_H

#include "dsf_decomp.h"
#include <stddef.h>

struct RoadCrossSectionStrip;
struct RoadSplineSpan;

struct RoadSplineSubsegCache {
    const RoadSplineSpan *m_span;        // +0x00
    int32_t               m_subsegIndex; // +0x04
};

// Both section accessors (0x00906DF0 and 0x00906E10) index the table at 0x016DA804.
struct RoadSplineSpan {
    Vec4f    m_lengthVec;                 // +0x00
    Vec4f    m_startOffsetVec;            // +0x10
    Vec4f    m_endDistSplat;              // +0x20
    int32_t  m_subsegmentCount;           // +0x30
    uint16_t m_crossSectionProfileIds[2]; // +0x34
    uint16_t m_cubicCoeffStartIndex;      // +0x38
    uint16_t m_controlPointStartIndex;    // +0x3A
    uint16_t m_arcLengthKnotStartIndex;   // +0x3C
    uint16_t m_pad_3E;                    // +0x3E
    uint8_t  m_rawSubsegmentCount;        // +0x40
    uint8_t  m_pad_41[2];                 // +0x41
    bool8_t  m_hasDividedMedian;          // +0x43
    uint8_t  m_pad_44[8];                 // +0x44
    void    *m_packedSplineData;          // +0x4C

    Vec4f EvaluateSubsegmentPosition(Vec4f t, int32_t subsegIndex) const;
    bool IsSpecialCrossSectionProfile() const;
    const RoadCrossSectionStrip *GetCrossSectionStrip(uint32_t stripIdx, uint32_t profileIdx) const;
    Vec4f GetSubsegmentStartPosition(int32_t subsegIndex) const;
    Vec4f GetSubsegmentEndPosition(int32_t subsegIndex) const;
    int32_t FindSubsegmentForDistance(Vec4f distSplat, const RoadSplineSubsegCache *inCache, RoadSplineSubsegCache *outCache) const;
    Vec4f GetCarriagewayEdgeAtEnd(uint8_t side, int32_t endIndex) const;
    Vec4f GetOuterEdgeAtEnd(uint8_t side, int32_t endIndex) const;
    void EvaluateMatrixAtDistanceEx(Mat44f *outMat, Vec4f distSplat, const RoadSplineSubsegCache *inCache, RoadSplineSubsegCache *outCache) const;
    Mat44f EvaluateEndpointMatrix(int32_t endIndex) const;
    Vec4f EvaluatePositionAtDistanceEx(Vec4f distSplat, const RoadSplineSubsegCache *inCache, RoadSplineSubsegCache *outCache) const;
    Vec4f EvaluateEndpointPosition(int32_t endIndex) const;
    int32_t UpdateSubsegmentCache(Vec4f distSplat, RoadSplineSubsegCache *inoutCache) const;
    void EvaluateMatrixAtDistance(Mat44f *outMat, Vec4f distSplat, const RoadSplineSubsegCache *inCache) const;
    Vec4f EvaluatePositionAtDistanceCached(Vec4f distSplat, RoadSplineSubsegCache *inoutCache) const;
    Vec4f EvaluatePositionAtDistance(Vec4f distSplat, const RoadSplineSubsegCache *inCache) const;
};

#define ROAD_SPAN_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
ROAD_SPAN_STATIC_ASSERT(sizeof(RoadSplineSubsegCache) == 0x08, assert_road_subseg_cache_size);
ROAD_SPAN_STATIC_ASSERT(sizeof(RoadSplineSpan) == 0x50, assert_road_span_size);
ROAD_SPAN_STATIC_ASSERT(offsetof(RoadSplineSpan, m_subsegmentCount) == 0x30, assert_road_span_count);
ROAD_SPAN_STATIC_ASSERT(offsetof(RoadSplineSpan, m_crossSectionProfileIds) == 0x34, assert_road_span_profiles);

struct RoadCrossSectionStrip {
    float   m_leftEdgeOffset;  // +0x00
    float   m_rightEdgeOffset; // +0x04
    int16_t m_surfaceType;     // +0x08
    int8_t  m_leftHeight4cm;   // +0x0A
    int8_t  m_rightHeight4cm;  // +0x0B
    uint8_t m_pad_0C[2];       // +0x0C
    uint8_t m_flags;           // +0x0E
    uint8_t m_pad_0F;          // +0x0F
};

struct RoadCrossSectionProfile {
    uint16_t m_stripStartIndex; // +0x00
    uint16_t m_stripCount;      // +0x02
    uint8_t  m_profileType;     // +0x04
    uint8_t  m_pad_05[3];
};

ROAD_SPAN_STATIC_ASSERT(sizeof(RoadCrossSectionProfile) == 8, assert_section_profile_size);
ROAD_SPAN_STATIC_ASSERT(offsetof(RoadCrossSectionProfile, m_stripStartIndex) == 0, assert_section_first_strip);
ROAD_SPAN_STATIC_ASSERT(sizeof(RoadCrossSectionStrip) == 16, assert_section_strip_size);
ROAD_SPAN_STATIC_ASSERT(offsetof(RoadCrossSectionProfile, m_profileType) == 4, assert_section_profile_type);
#undef ROAD_SPAN_STATIC_ASSERT

extern RoadCrossSectionProfile *g_RoadCrossSectionTable;

#endif
