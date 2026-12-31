#ifndef DSF_DECOMP_AI_AIVEC4_H
#define DSF_DECOMP_AI_AIVEC4_H

#include "dsf_decomp.h"

struct AIVec4 {
    union {
        Vec4f lanes;
        struct {
            float x;
            float y;
            float z;
            float w;
        };
        float    m[4];
        uint32_t u[4];
        int32_t  i[4];
    };

    void LengthSq3Splat(Vec4f *out) const;
    AIVec4() {}
    AIVec4(float vx, float vy, float vz, float vw) {
        x = vx;
        y = vy;
        z = vz;
        w = vw;
    }

    AIVec4 operator-(const AIVec4 &rhs) const {
        return AIVec4(x - rhs.x, y - rhs.y, z - rhs.z, w - rhs.w);
    }

    AIVec4 operator+(const AIVec4 &rhs) const {
        return AIVec4(x + rhs.x, y + rhs.y, z + rhs.z, w + rhs.w);
    }

    AIVec4 operator*(float s) const {
        return AIVec4(x * s, y * s, z * s, w * s);
    }

    AIVec4 operator*(const AIVec4 &rhs) const {
        return AIVec4(x * rhs.x, y * rhs.y, z * rhs.z, w * rhs.w);
    }

    AIVec4 &operator*=(const AIVec4 &rhs) {
        *this = AIVec4(x * rhs.x, y * rhs.y, z * rhs.z, w * rhs.w);
        return *this;
    }

    void    SetPointOrigin();
    AIVec4  LerpPerLane(const AIVec4 &target, AIVec4 t) const;
    AIVec4  Lerp(const AIVec4 &target, float t) const;
    AIVec4 &operator-=(const AIVec4 &rhs);

    void   SetWZeroFromSelect(); // extern 0x0040A480
    AIVec4 Normalized3Copy() const;
    AIVec4 AssignReturn(const AIVec4 &rhs);
    AIVec4 SubCopy(const AIVec4 &rhs) const;
    AIVec4 MulCopy(const AIVec4 &rhs) const;
    bool   MemberAllLe(const AIVec4 &rhs) const;
    bool   MemberAllLt(const AIVec4 &rhs) const;
    bool   MemberAllGe(const AIVec4 &rhs) const;
};

#include <stddef.h>
typedef char assert_ai_vec4_lanes[offsetof(AIVec4, lanes) == 0 ? 1 : -1];
typedef char assert_ai_vec4_size[sizeof(AIVec4) == 0x10 ? 1 : -1];

#endif
