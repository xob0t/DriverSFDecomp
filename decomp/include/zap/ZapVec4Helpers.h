#ifndef DSF_ZAP_VEC4_HELPERS_H
#define DSF_ZAP_VEC4_HELPERS_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

static inline Vec4f ZapVec4Make(float x, float y, float z, float w) {
    Vec4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

// Shared global-namespace Zap Vec4f point/vector default-init wrappers preserving VC9 COMDAT mangling.
struct Vec4Point {
    Vec4f value;

    Vec4Point() : value(ZapVec4Make(0.0f, 0.0f, 0.0f, 1.0f)) {}
};

struct Vec4Vector {
    Vec4f value;

    Vec4Vector() : value(ZapVec4Make(0.0f, 0.0f, 0.0f, 0.0f)) {}
};

DSF_LAYOUT_ASSERT(sizeof(Vec4Point) == 0x10, Vec4Point_size);
DSF_LAYOUT_ASSERT(offsetof(Vec4Point, value) == 0x00, Vec4Point_value);
DSF_LAYOUT_ASSERT(sizeof(Vec4Vector) == 0x10, Vec4Vector_size);
DSF_LAYOUT_ASSERT(offsetof(Vec4Vector, value) == 0x00, Vec4Vector_value);

#endif // DSF_ZAP_VEC4_HELPERS_H
