#ifndef DSF_COMMON_SCALAR_FLOAT_IN_VEC_H
#define DSF_COMMON_SCALAR_FLOAT_IN_VEC_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace 4-byte scalar float wrapper preserving VC9 COMDAT mangling.
struct ScalarFloatInVec {
    float v;

    ScalarFloatInVec() {}
    ScalarFloatInVec(float f) : v(f) {}
    operator float() const { return v; }
};

DSF_LAYOUT_ASSERT(sizeof(ScalarFloatInVec) == 0x04, ScalarFloatInVec_size);
DSF_LAYOUT_ASSERT(offsetof(ScalarFloatInVec, v) == 0x00, ScalarFloatInVec_v);

#endif // DSF_COMMON_SCALAR_FLOAT_IN_VEC_H
