#ifndef DSF_MINIMAP_QUAD_BATCHER_H
#define DSF_MINIMAP_QUAD_BATCHER_H

#include <stddef.h>
#include "common/dsf_integer_types.h"

// Single-quad storage used by Clear (0x005A98E0) and Draw (0x005A9940).
class QuadBatcher {
public:
    uint8_t  m_pad_00[0x10];
    uint64_t m_shaderUid; // +0x10 (MoviePlayer +0x18)
    uint8_t  m_pad_18[0x70];

    ~QuadBatcher() {
        Clear();
    }

    void Clear();
};

#define QUAD_STATIC_ASSERT(expr, name) typedef char name[(expr) ? 1 : -1]
QUAD_STATIC_ASSERT(offsetof(QuadBatcher, m_shaderUid) == 0x10, assert_quad_shader_uid);
QUAD_STATIC_ASSERT(sizeof(QuadBatcher) == 0x88, assert_quad_batcher_size);
QUAD_STATIC_ASSERT(__alignof(QuadBatcher) == 8, assert_quad_batcher_alignment);
#undef QUAD_STATIC_ASSERT

#endif
