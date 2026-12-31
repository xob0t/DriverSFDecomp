#ifndef DSF_COMMON_VEC3F_H
#define DSF_COMMON_VEC3F_H

#include "dsf_decomp.h"
#include "common/ScalarFloatInVec.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

struct FloatInVec;

// Shared global-namespace 12-byte 3D vector preserving VC9 COMDAT mangling.
struct Vec3f {
    float x;
    float y;
    float z;

    Vec3f() {}
    Vec3f(float vx, float vy, float vz) {
        z = vz;
        y = vy;
        x = vx;
    }

    __forceinline Vec3f operator*(float s) const {
        Vec3f r;
        r.x = x * s;
        r.y = y * s;
        r.z = z * s;
        return r;
    }

    __forceinline void Set(float vx, float vy, float vz) {
        z = vz;
        y = vy;
        x = vx;
    }

    void Set(FloatInVec vx, FloatInVec vy, FloatInVec vz);

    inline void SetScalars(ScalarFloatInVec vx, ScalarFloatInVec vy, ScalarFloatInVec vz) {
        x = vx;
        y = vy;
        z = vz;
    }
};

DSF_LAYOUT_ASSERT(sizeof(Vec3f) == 0x0C, Vec3f_size);
DSF_LAYOUT_ASSERT(offsetof(Vec3f, x) == 0x00, Vec3f_x);
DSF_LAYOUT_ASSERT(offsetof(Vec3f, y) == 0x04, Vec3f_y);
DSF_LAYOUT_ASSERT(offsetof(Vec3f, z) == 0x08, Vec3f_z);

#endif // DSF_COMMON_VEC3F_H
