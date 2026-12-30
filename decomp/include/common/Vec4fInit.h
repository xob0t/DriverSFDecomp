#ifndef DSF_COMMON_VEC4F_INIT_H
#define DSF_COMMON_VEC4F_INIT_H

#include "dsf_decomp.h"

// Shared global-namespace Vec4f initializer preserving VC9 COMDAT mangling.
struct Vec4fInit : public Vec4f {
    Vec4fInit() {}
    Vec4fInit(float vx, float vy, float vz, float vw) {
        x = vx;
        y = vy;
        z = vz;
        w = vw;
    }
};

#endif
