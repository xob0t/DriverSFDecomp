#ifndef DSF_COMMON_MAT34F_H
#define DSF_COMMON_MAT34F_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace 3x4 row-major matrix (3 Vec4f rows, size 0x30).
struct Mat34f {
    Vec4f row0;
    Vec4f row1;
    Vec4f row2;
};

DSF_LAYOUT_ASSERT(sizeof(Mat34f) == 0x30, Mat34f_size);
DSF_LAYOUT_ASSERT(offsetof(Mat34f, row0) == 0x00, Mat34f_row0);
DSF_LAYOUT_ASSERT(offsetof(Mat34f, row1) == 0x10, Mat34f_row1);
DSF_LAYOUT_ASSERT(offsetof(Mat34f, row2) == 0x20, Mat34f_row2);

#endif // DSF_COMMON_MAT34F_H
