#ifndef DSF_COMMON_COLOR4F_H
#define DSF_COMMON_COLOR4F_H

#include "dsf_decomp.h"
#include <stddef.h>
#include <string.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace RGBA float color (size 0x10) preserving VC9 COMDAT mangling.
struct Color4f {
    float r;
    float g;
    float b;
    float a;

    Color4f() {}
    Color4f(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    Color4f &operator=(const Color4f &o) {
        memcpy(this, &o, sizeof(Color4f));
        return *this;
    }
};

DSF_LAYOUT_ASSERT(sizeof(Color4f) == 0x10, Color4f_size);
DSF_LAYOUT_ASSERT(offsetof(Color4f, r) == 0x00, Color4f_r);
DSF_LAYOUT_ASSERT(offsetof(Color4f, g) == 0x04, Color4f_g);
DSF_LAYOUT_ASSERT(offsetof(Color4f, b) == 0x08, Color4f_b);
DSF_LAYOUT_ASSERT(offsetof(Color4f, a) == 0x0C, Color4f_a);

#endif // DSF_COMMON_COLOR4F_H
