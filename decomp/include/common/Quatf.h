#ifndef DSF_COMMON_QUATF_H
#define DSF_COMMON_QUATF_H

#include "common/Vec3f.h"
#include <stddef.h>

struct Quatf {
    float x;
    float y;
    float z;
    float w;

    Quatf() {}
    Quatf(float qx, float qy, float qz, float qw)
        : x(qx), y(qy), z(qz), w(qw) {}
    Quatf(const Vec3f &v, float qw)
        : x(v.x), y(v.y), z(v.z), w(qw) {}

    inline float LengthSqrScalar() const {
        return x * x + y * y + z * z + w * w;
    }

    bool IsFinite() const;
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_QUATF_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(Quatf) == 0x10, quatf_size);
DSF_LAYOUT_ASSERT(offsetof(Quatf, x) == 0x00, quatf_x);
DSF_LAYOUT_ASSERT(offsetof(Quatf, y) == 0x04, quatf_y);
DSF_LAYOUT_ASSERT(offsetof(Quatf, z) == 0x08, quatf_z);
DSF_LAYOUT_ASSERT(offsetof(Quatf, w) == 0x0C, quatf_w);
#ifdef DSF_LOCAL_QUATF_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_QUATF_ASSERT
#endif

#endif // DSF_COMMON_QUATF_H
