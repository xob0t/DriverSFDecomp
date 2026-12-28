#ifndef DSF_NETWORK_MAKE_VEC4F_H
#define DSF_NETWORK_MAKE_VEC4F_H

#include "dsf_decomp.h"

inline Vec4f MakeVec4f(float x, float y, float z, float w) {
    Vec4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

#endif
