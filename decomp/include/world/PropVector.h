#ifndef DSF_WORLD_PROP_VECTOR_H
#define DSF_WORLD_PROP_VECTOR_H

struct Vec4fArr {
    float m[4];

    __forceinline Vec4fArr() {}

    __forceinline Vec4fArr operator*(float s) const {
        Vec4fArr r;
        r.m[0] = m[0] * s;
        r.m[1] = m[1] * s;
        r.m[2] = m[2] * s;
        r.m[3] = m[3] * s;
        return r;
    }
};

#endif
