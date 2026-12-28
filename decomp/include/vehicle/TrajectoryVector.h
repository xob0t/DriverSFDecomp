#ifndef DSF_DECOMP_VEHICLE_TRAJECTORY_VECTOR_H
#define DSF_DECOMP_VEHICLE_TRAJECTORY_VECTOR_H

#include "dsf_decomp.h"

struct Vec4 : public Vec4f {
    Vec4() {}
    Vec4(const Vec4f &v) : Vec4f(v) {}
    Vec4(float ix, float iy, float iz, float iw) {
        x = ix;
        y = iy;
        z = iz;
        w = iw;
    }

    Vec4 operator-(const Vec4 &rhs) const {
        return Vec4(x - rhs.x, y - rhs.y, z - rhs.z, w - rhs.w);
    }

    Vec4 operator*(float s) const {
        return Vec4(x * s, y * s, z * s, w * s);
    }
};

#endif
