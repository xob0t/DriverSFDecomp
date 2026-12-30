#ifndef DSF_WORLD_PROP_VECTOR_H
#define DSF_WORLD_PROP_VECTOR_H

struct Vec4fArr {
    float m[4];

    __forceinline Vec4fArr() {}

    __forceinline Vec4fArr operator*(float s) const {
        Vec4fArr r;
        r.m[0] = m[0] * s;
        r.m[1] = m[1] * s;
        r.m[2] = m[2] * s;
        r.m[3] = m[3] * s;
        return r;
    }
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(Vec4fArr) == 0x10, prop_vec4f_arr_size);
DSF_LAYOUT_ASSERT(offsetof(Vec4fArr, m) == 0, prop_vec4f_arr_m);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
