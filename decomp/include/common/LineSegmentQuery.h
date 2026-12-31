#ifndef DSF_COMMON_LINE_SEGMENT_QUERY_H
#define DSF_COMMON_LINE_SEGMENT_QUERY_H

#include "dsf_decomp.h"
#include <stddef.h>

struct LineSegmentQuery {
    Vec4f m_segStart;      // +0x00
    Vec4f m_segEnd;        // +0x10
    Vec4f m_queryPoint;    // +0x20
    Vec4f m_segDelta;      // +0x30
    Vec4f m_clampedT;      // +0x40
    Vec4f m_offsetToPoint; // +0x50
    Vec4f m_closestPoint;  // +0x60
    float m_distSq;        // +0x70

    void Init();
    LineSegmentQuery &Copy(const LineSegmentQuery &src);
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LSQ_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(LineSegmentQuery) == 0x74, lsq_size);
DSF_LAYOUT_ASSERT(offsetof(LineSegmentQuery, m_clampedT) == 0x40, lsq_clamped_t);
DSF_LAYOUT_ASSERT(offsetof(LineSegmentQuery, m_closestPoint) == 0x60, lsq_closest);
#ifdef DSF_LOCAL_LSQ_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LSQ_ASSERT
#endif

#endif // DSF_COMMON_LINE_SEGMENT_QUERY_H
