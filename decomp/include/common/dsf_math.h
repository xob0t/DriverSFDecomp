#ifndef DSF_COMMON_MATH_H
#define DSF_COMMON_MATH_H

#include "dsf_base.h"

namespace dsf {

// Reuse the landed PODs so callers can migrate without a conversion.
typedef ::Vec4f Vec4f;
typedef ::Mat44f Mat44f;

struct Vec4fWords {
    union {
        Vec4f    vec;
        uint32_t u[4];
    };
};

DSF_LAYOUT_ASSERT(sizeof(Vec4f) == 0x10, vec4f_size);
DSF_LAYOUT_ASSERT(offsetof(Vec4f, w) == 0x0C, vec4f_w);
DSF_LAYOUT_ASSERT(sizeof(Vec4fWords) == 0x10, vec4f_words_size);
DSF_LAYOUT_ASSERT(offsetof(Vec4fWords, u) == 0, vec4f_words_u);
DSF_LAYOUT_ASSERT(sizeof(Mat44f) == 0x40, mat44f_size);
DSF_LAYOUT_ASSERT(offsetof(Mat44f, row3) == 0x30, mat44f_row3);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(Vec4f) == 4, vec4f_align);
DSF_LAYOUT_ASSERT(__alignof(Vec4fWords) == 4, vec4f_words_align);
DSF_LAYOUT_ASSERT(__alignof(Mat44f) == 4, mat44f_align);
#endif

} // namespace dsf

#endif
