#ifndef DSF_SHARED_RENDER_BOUNDS_BOX_H
#define DSF_SHARED_RENDER_BOUNDS_BOX_H
#include "common/dsf_base.h"
#include <stddef.h>
struct Mat44Ex;
struct RenderBoundsBox {
    Vec4f m_origin;
    Vec4f m_axisExtents[3];
    void TransformByMatrix(const Mat44Ex *mat);
};

DSF_LAYOUT_ASSERT(sizeof(RenderBoundsBox) == 0x40, world_bounds_size);
DSF_LAYOUT_ASSERT(offsetof(RenderBoundsBox, m_origin) == 0, world_bounds_origin);
DSF_LAYOUT_ASSERT(offsetof(RenderBoundsBox, m_axisExtents) == 0x10, world_bounds_axes);
#endif
