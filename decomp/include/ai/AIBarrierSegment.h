#ifndef DSF_DECOMP_AI_BARRIER_SEGMENT_H
#define DSF_DECOMP_AI_BARRIER_SEGMENT_H

#include "common/dsf_base.h"

typedef Vec4f dsf_vec4f;

struct AIBarrierSegment {
    dsf_vec4f m_pointA;        // +0x00
    dsf_vec4f m_pointB;        // +0x10
    uint32_t m_extra[4];         // +0x20; meaning not established
    uint16_t m_spatialCellId; // +0x30
    uint16_t m_pad_32;        // +0x32; not copied by assignment
    float    m_rayIntersectT; // +0x34

    AIBarrierSegment &operator=(const AIBarrierSegment &rhs);
};

DSF_LAYOUT_ASSERT(offsetof(AIBarrierSegment, m_pointA) == 0x00, barrier_point_a_offset);
DSF_LAYOUT_ASSERT(offsetof(AIBarrierSegment, m_pointB) == 0x10, barrier_point_b_offset);
DSF_LAYOUT_ASSERT(offsetof(AIBarrierSegment, m_extra) == 0x20, barrier_extra_offset);
DSF_LAYOUT_ASSERT(offsetof(AIBarrierSegment, m_spatialCellId) == 0x30, barrier_cell_offset);
DSF_LAYOUT_ASSERT(offsetof(AIBarrierSegment, m_pad_32) == 0x32, barrier_padding_offset);
DSF_LAYOUT_ASSERT(offsetof(AIBarrierSegment, m_rayIntersectT) == 0x34, barrier_ray_offset);
DSF_LAYOUT_ASSERT(sizeof(AIBarrierSegment) == 0x38, barrier_size);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(AIBarrierSegment) == 4, barrier_align);
#endif

#endif
