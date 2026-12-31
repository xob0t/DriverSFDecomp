#ifndef DSF_COMMON_VEC2F_H
#define DSF_COMMON_VEC2F_H

#include <stddef.h>

struct Vec2f {
    float x;
    float y;

    Vec2f() {}
    void Zero();
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_VEC2F_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(Vec2f) == 0x08, vec2f_size);
DSF_LAYOUT_ASSERT(offsetof(Vec2f, x) == 0x00, vec2f_x);
DSF_LAYOUT_ASSERT(offsetof(Vec2f, y) == 0x04, vec2f_y);
#ifdef DSF_LOCAL_VEC2F_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_VEC2F_ASSERT
#endif

#endif // DSF_COMMON_VEC2F_H
