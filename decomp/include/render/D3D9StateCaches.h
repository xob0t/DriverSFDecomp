#ifndef D3D9_STATE_CACHES_H
#define D3D9_STATE_CACHES_H

#include "common/dsf_base.h"
#include <stddef.h>

// ============================================================================
// D3D9 Render State & Sampler State Cache (0x00BC21A0, 0x00BC2850, 0x00BC3880)
// ============================================================================

struct D3D9RenderStateSlot {
    uint32_t value;  // +0x00
    uint8_t  dirty;  // +0x04
    uint8_t  pad[3]; // +0x05..+0x07
};

struct D3D9RenderStateCache {
    D3D9RenderStateSlot slots[34];       // +0x000..+0x10F
    int32_t             viewport_x;      // +0x110
    int32_t             viewport_y;      // +0x114
    uint32_t            viewport_width;  // +0x118
    uint32_t            viewport_height; // +0x11C

    D3D9RenderStateCache();
    void SetViewportRect(int32_t x, int32_t y, uint32_t width, uint32_t height);
};

struct D3D9SamplerStateCache {
    uint32_t sampler_states[16][11];     // +0x000..+0x2BF
    uint32_t per_sampler_dirty_mask[16]; // +0x2C0..+0x2FF
    uint32_t dirty_samplers_mask;        // +0x300
    uint32_t srgb_dirty_mask;            // +0x304
    uint32_t srgb_enable_mask;           // +0x308
    uint32_t sampler_count;              // +0x30C
    bool     is_vertex_sampler;          // +0x310
    uint8_t  pad_311[3];                 // +0x311..+0x313

    D3D9SamplerStateCache(bool is_vertex);
};

DSF_LAYOUT_ASSERT(sizeof(D3D9RenderStateSlot) == 0x08, D3D9RenderStateSlot_size);
DSF_LAYOUT_ASSERT(offsetof(D3D9RenderStateSlot, dirty) == 0x04, D3D9RenderStateSlot_dirty);
DSF_LAYOUT_ASSERT(offsetof(D3D9RenderStateCache, viewport_x) == 0x110, D3D9RenderStateCache_vx);
DSF_LAYOUT_ASSERT(offsetof(D3D9RenderStateCache, viewport_y) == 0x114, D3D9RenderStateCache_vy);
DSF_LAYOUT_ASSERT(offsetof(D3D9RenderStateCache, viewport_width) == 0x118, D3D9RenderStateCache_vw);
DSF_LAYOUT_ASSERT(offsetof(D3D9RenderStateCache, viewport_height) == 0x11C, D3D9RenderStateCache_vh);
DSF_LAYOUT_ASSERT(sizeof(D3D9RenderStateCache) == 0x120, D3D9RenderStateCache_size);

DSF_LAYOUT_ASSERT(offsetof(D3D9SamplerStateCache, sampler_states) == 0x000, D3D9SamplerStateCache_states);
DSF_LAYOUT_ASSERT(offsetof(D3D9SamplerStateCache, per_sampler_dirty_mask) == 0x2C0, D3D9SamplerStateCache_dirty);
DSF_LAYOUT_ASSERT(offsetof(D3D9SamplerStateCache, dirty_samplers_mask) == 0x300, D3D9SamplerStateCache_global);
DSF_LAYOUT_ASSERT(offsetof(D3D9SamplerStateCache, srgb_dirty_mask) == 0x304, D3D9SamplerStateCache_srgb);
DSF_LAYOUT_ASSERT(offsetof(D3D9SamplerStateCache, srgb_enable_mask) == 0x308, D3D9SamplerStateCache_srgb_enable);
DSF_LAYOUT_ASSERT(offsetof(D3D9SamplerStateCache, sampler_count) == 0x30C, D3D9SamplerStateCache_count);
DSF_LAYOUT_ASSERT(offsetof(D3D9SamplerStateCache, is_vertex_sampler) == 0x310, D3D9SamplerStateCache_vtx);
DSF_LAYOUT_ASSERT(sizeof(D3D9SamplerStateCache) == 0x314, D3D9SamplerStateCache_size);

#endif // D3D9_STATE_CACHES_H
