#ifndef DSF_SPIKE_000F07D4_MAT4_H
#define DSF_SPIKE_000F07D4_MAT4_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "common/dsf_integer_types.h"
#include <stddef.h>

#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]

// Non-POD default ctor on Vec4f enables VC9 direct sret forwarding (RVO) while
// keeping trivial dword copy semantics and the exact same 16-byte layout, ABI,
// and COFF symbol (`?Mat4_ExtractQuaternion@@YA?AUVec4f@@ABUMat44f@@@Z`).
struct Vec4f {
    float x;
    float y;
    float z;
    float w;

    __forceinline Vec4f() {}
};

struct Mat34f {
    Vec4f row0;
    Vec4f row1;
    Vec4f row2;
};

struct Mat44f {
    Vec4f row0;
    Vec4f row1;
    Vec4f row2;
    Vec4f row3;
};

DSF_LAYOUT_ASSERT(sizeof(Vec4f) == 0x10, m4q_vec4_size);
DSF_LAYOUT_ASSERT(offsetof(Vec4f, w) == 0x0C, m4q_vec4_w);
DSF_LAYOUT_ASSERT(sizeof(Mat34f) == 0x30, m4q_mat34_size);
DSF_LAYOUT_ASSERT(offsetof(Mat34f, row2) == 0x20, m4q_mat34_row2);
DSF_LAYOUT_ASSERT(sizeof(Mat44f) == 0x40, m4q_mat44_size);
DSF_LAYOUT_ASSERT(offsetof(Mat44f, row3) == 0x30, m4q_mat44_row3);

extern Vec4f __cdecl Mat3x3_ToQuaternion(const Mat34f &mat34);
extern Vec4f __cdecl Mat4_ExtractQuaternion(const Mat44f &mat);

#endif // DSF_SPIKE_000F07D4_MAT4_H
