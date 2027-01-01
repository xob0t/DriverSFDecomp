#ifndef DSF_MINIMAP_QUAD_BATCHER_H
#define DSF_MINIMAP_QUAD_BATCHER_H

#include <stddef.h>
#include "common/dsf_integer_types.h"

struct QuadVertex {
    float x, y, u, v;
    uint32_t rgba;
    float z;
};

struct QuadVerts {
    QuadVertex vertices[4];
};

// Single-quad storage used by Clear (0x005A98E0) and Draw (0x005A9940).
class QuadBatcher {
public:
    uint64_t m_vertexBuffers[1];
    uint32_t m_vertexBufferCount;
    uint32_t m_pad_0C;
    uint64_t m_shaderUid; // +0x10 (MoviePlayer +0x18)
    QuadVerts m_quads[1];
    uint32_t m_quadCount;
    uint32_t m_pad_7C;
    bool8_t  m_dirty;
    uint8_t  m_pad_81[3];
    uint32_t m_primsPerQuad;

    ~QuadBatcher() {
        Clear();
    }

    void Clear();
};

#define QUAD_STATIC_ASSERT(expr, name) typedef char name[(expr) ? 1 : -1]
QUAD_STATIC_ASSERT(offsetof(QuadBatcher, m_shaderUid) == 0x10, assert_quad_shader_uid);
QUAD_STATIC_ASSERT(sizeof(QuadBatcher) == 0x88, assert_quad_batcher_size);
QUAD_STATIC_ASSERT(__alignof(QuadBatcher) == 8, assert_quad_batcher_alignment);
QUAD_STATIC_ASSERT(offsetof(QuadBatcher, m_vertexBufferCount) == 0x08, assert_quad_vertexBufferCount);
QUAD_STATIC_ASSERT(offsetof(QuadBatcher, m_quadCount) == 0x78, assert_quad_quadCount);
QUAD_STATIC_ASSERT(offsetof(QuadBatcher, m_dirty) == 0x80, assert_quad_dirty);
QUAD_STATIC_ASSERT(offsetof(QuadBatcher, m_primsPerQuad) == 0x84, assert_quad_primsPerQuad);
QUAD_STATIC_ASSERT(sizeof(QuadVertex) == 24, assert_quad_vertex_size);
QUAD_STATIC_ASSERT(sizeof(QuadVerts) == 0x60, assert_quad_vertices_size);
QUAD_STATIC_ASSERT(offsetof(QuadBatcher, m_quads) == 0x18, assert_quad_vertices);
#undef QUAD_STATIC_ASSERT

#endif
