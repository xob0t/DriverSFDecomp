#ifndef DSF_RENDER_VEC4_EX_H
#define DSF_RENDER_VEC4_EX_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace renderer 4-component float vector (size 0x10).
struct Vec4Ex {
    float x;
    float y;
    float z;
    float w;

    Vec4Ex SplatComponent(int idx) const;
    void QuatMultiply(Vec4Ex *out, const Vec4Ex *rhs) const;
};

DSF_LAYOUT_ASSERT(sizeof(Vec4Ex) == 0x10, Vec4Ex_size);
DSF_LAYOUT_ASSERT(offsetof(Vec4Ex, x) == 0x00, Vec4Ex_x);
DSF_LAYOUT_ASSERT(offsetof(Vec4Ex, y) == 0x04, Vec4Ex_y);
DSF_LAYOUT_ASSERT(offsetof(Vec4Ex, z) == 0x08, Vec4Ex_z);
DSF_LAYOUT_ASSERT(offsetof(Vec4Ex, w) == 0x0C, Vec4Ex_w);

#endif // DSF_RENDER_VEC4_EX_H
