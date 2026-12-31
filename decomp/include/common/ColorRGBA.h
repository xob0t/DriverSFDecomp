#ifndef DSF_COMMON_COLOR_RGBA_H
#define DSF_COMMON_COLOR_RGBA_H

#include "common/dsf_integer_types.h"

struct ColorRGBA {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;

    __forceinline ColorRGBA(uint8_t r_, uint8_t g_, uint8_t b_, uint8_t a_) {
        a = a_;
        b = b_;
        g = g_;
        r = r_;
    }

    bool operator==(const ColorRGBA &rhs) const {
        return r == rhs.r && g == rhs.g && b == rhs.b && a == rhs.a;
    }
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif
DSF_LAYOUT_ASSERT(sizeof(ColorRGBA) == 4, ColorRGBA_size);

#endif // DSF_COMMON_COLOR_RGBA_H
