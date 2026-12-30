#ifndef DSF_MM_DK_RENDER_VIEWPORT_H
#define DSF_MM_DK_RENDER_VIEWPORT_H

#include "common/dsf_base.h"

// Known viewport prefix through the direct mode flag.
struct MmDkRenderViewport {
    uint8_t opaque_00[0x44];                    // +0x00
    float depth_bias_2d;                        // +0x44
    float depth_bias_3d;                        // +0x48
    float depth_range_2d;                       // +0x4C
    float depth_range_3d;                       // +0x50
    uint8_t opaque_54[0x760];                   // +0x54
    int32_t viewport_offset_x;                  // +0x7B4
    int32_t viewport_offset_y;                  // +0x7B8
    uint8_t opaque_7BC[0x4];                    // +0x7BC
    float viewport_scale_x;                     // +0x7C0
    float viewport_scale_y;                     // +0x7C4
    uint32_t direct_mode_flag;                  // +0x7C8

    uint32_t GetDirectMode() const;
    float GetDepthRange2D() const;
    float GetDepthRange3D() const;
    float GetDepthBias3D() const;
    float GetDepthBias2D() const;
    int32_t GetOffsetX() const;
    int32_t GetOffsetY() const;
    float GetScaleX() const;
    float GetScaleY() const;
};

DSF_LAYOUT_ASSERT(offsetof(MmDkRenderViewport, depth_bias_2d) == 0x44, MmDkRenderViewport_depth_bias_2d);
DSF_LAYOUT_ASSERT(offsetof(MmDkRenderViewport, depth_bias_3d) == 0x48, MmDkRenderViewport_depth_bias_3d);
DSF_LAYOUT_ASSERT(offsetof(MmDkRenderViewport, depth_range_2d) == 0x4C, MmDkRenderViewport_depth_range_2d);
DSF_LAYOUT_ASSERT(offsetof(MmDkRenderViewport, depth_range_3d) == 0x50, MmDkRenderViewport_depth_range_3d);
DSF_LAYOUT_ASSERT(offsetof(MmDkRenderViewport, viewport_offset_x) == 0x7B4, MmDkRenderViewport_viewport_offset_x);
DSF_LAYOUT_ASSERT(offsetof(MmDkRenderViewport, viewport_offset_y) == 0x7B8, MmDkRenderViewport_viewport_offset_y);
DSF_LAYOUT_ASSERT(offsetof(MmDkRenderViewport, viewport_scale_x) == 0x7C0, MmDkRenderViewport_viewport_scale_x);
DSF_LAYOUT_ASSERT(offsetof(MmDkRenderViewport, viewport_scale_y) == 0x7C4, MmDkRenderViewport_viewport_scale_y);
DSF_LAYOUT_ASSERT(offsetof(MmDkRenderViewport, direct_mode_flag) == 0x7C8, MmDkRenderViewport_direct_mode_flag);
DSF_LAYOUT_ASSERT(sizeof(MmDkRenderViewport) == 0x7CC, MmDkRenderViewport_size);

#endif
