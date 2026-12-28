#ifndef DSF_DECOMP_COMMON_ROAD_SPLINE_SPAN_H
#define DSF_DECOMP_COMMON_ROAD_SPLINE_SPAN_H

#include "dsf_decomp.h"
#include <stddef.h>

struct RoadCrossSectionStrip;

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

    const RoadCrossSectionStrip *GetCrossSectionStrip(uint32_t stripIdx, uint32_t profileIdx) const;
    Vec4f GetSubsegmentStartPosition(int32_t subsegIndex) const;
    Vec4f GetSubsegmentEndPosition(int32_t subsegIndex) const;
};

#define ROAD_SPAN_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
ROAD_SPAN_STATIC_ASSERT(sizeof(RoadSplineSpan) == 0x50, assert_road_span_size);
ROAD_SPAN_STATIC_ASSERT(offsetof(RoadSplineSpan, m_subsegmentCount) == 0x30, assert_road_span_count);
ROAD_SPAN_STATIC_ASSERT(offsetof(RoadSplineSpan, m_crossSectionProfileIds) == 0x34, assert_road_span_profiles);
#undef ROAD_SPAN_STATIC_ASSERT

#endif
