#ifndef DSF_AI_MATH_VEC4_LEAVES_H
#define DSF_AI_MATH_VEC4_LEAVES_H

#include "common/dsf_base.h"
#include "ai/AIVec4.h"
#include "ai/AIMat44.h"
#include "fx/ParticleExplosions.h"
#include <math.h>
#include <stddef.h>

extern AIVec4 __cdecl Vec4_Select(const AIVec4 &mask, const AIVec4 &a, const AIVec4 &b);
extern float  __cdecl Math_FastSin(float angle);

struct AIInt4 {
    int32_t x; // +0x00
    int32_t y; // +0x04
    int32_t z; // +0x08
    int32_t w; // +0x0C
};

DSF_LAYOUT_ASSERT(sizeof(AIInt4) == 0x10, ai_int4_size);
DSF_LAYOUT_ASSERT(offsetof(AIInt4, x) == 0x00, ai_int4_x);
DSF_LAYOUT_ASSERT(offsetof(AIInt4, y) == 0x04, ai_int4_y);
DSF_LAYOUT_ASSERT(offsetof(AIInt4, z) == 0x08, ai_int4_z);
DSF_LAYOUT_ASSERT(offsetof(AIInt4, w) == 0x0C, ai_int4_w);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(AIInt4) == 4, ai_int4_align);
#endif

struct AIUint4 {
    uint32_t x; // +0x00
    uint32_t y; // +0x04
    uint32_t z; // +0x08
    uint32_t w; // +0x0C
};

DSF_LAYOUT_ASSERT(sizeof(AIUint4) == 0x10, ai_uint4_size);
DSF_LAYOUT_ASSERT(offsetof(AIUint4, x) == 0x00, ai_uint4_x);
DSF_LAYOUT_ASSERT(offsetof(AIUint4, w) == 0x0C, ai_uint4_w);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(AIUint4) == 4, ai_uint4_align);
#endif

struct AIMathVec4 : public AIVec4 {
    AIMathVec4() {}
    AIMathVec4(float vx, float vy, float vz, float vw) : AIVec4(vx, vy, vz, vw) {}

    void     SetX(AIVec4 xSplat);
    void     SetY(AIVec4 ySplat);
    void     SetZ(AIVec4 zSplat);
    void     SetW(AIVec4 wSplat);
    AIVec4   SplatW() const;
    uint32_t IsLengthSqLessThan(float threshold) const;
    void     SetMax(const AIVec4 &a, const AIVec4 &b);
    void     SetMin(const AIVec4 &a, const AIVec4 &b);
    AIVec4   NegateInto() const;
    int32_t  IsLength3SqLessThanSq(float radius) const;
    AIVec4   Normalize4() const;
};

DSF_LAYOUT_ASSERT(sizeof(AIMathVec4) == 0x10, ai_math_vec4_size);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(AIMathVec4) == 4, ai_math_vec4_align);
#endif

struct AIVec4ElementRef {
    const float *m_vec;   // +0x00
    int32_t      m_index; // +0x04

    AIVec4 AddSplat(const AIVec4ElementRef &other) const;
    AIVec4 SubSplat(const AIVec4ElementRef &other) const;
};

DSF_LAYOUT_ASSERT(sizeof(AIVec4ElementRef) == 0x08, ai_vec4_elem_ref_size);
DSF_LAYOUT_ASSERT(offsetof(AIVec4ElementRef, m_vec) == 0x00, ai_vec4_elem_ref_vec);
DSF_LAYOUT_ASSERT(offsetof(AIVec4ElementRef, m_index) == 0x04, ai_vec4_elem_ref_idx);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(AIVec4ElementRef) == 4, ai_vec4_elem_ref_align);
#endif

struct AIMathMat44 : public AIMat44 {
    void TransposeUpper3x3(const AIMathMat44 &src);
    void SetRotationY(float angleRad);
};

DSF_LAYOUT_ASSERT(sizeof(AIMathMat44) == 0x40, ai_math_mat44_size);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(AIMathMat44) == 4, ai_math_mat44_align);
#endif

AIUint4  __cdecl Vec4_RoundToInt4_Impl(const AIVec4 &inVec);
AIVec4   __stdcall Vec4_UnpackMaskedUintToFloat_Impl(const uint32_t *packedWord, const AIUint4 *laneMasks, uint32_t unusedArg);
AIVec4   __cdecl Vec4_Clamp_Impl(const AIVec4 &val, const AIVec4 &minV, const AIVec4 &maxV);
float    __cdecl Math_SignFloat_Impl(float x);
int32_t  __cdecl Vec4_BitwiseEquals_Impl(const AIInt4 &a, const AIInt4 &b);
Vec4f   *__cdecl Vec4_RotateY_Impl(Vec4f *outVec, const Vec4f *inVec, float yawRad);

// TrafficSplineTarget (0x00462A20)
struct TrafficSplineTarget {
    uint8_t m_pad_00[0x38];
    Mat44f m_transform;
    uint8_t m_pad_78[0x1C];
    float m_dist;

    void SetTransform(const Mat44f *mat4);
};
DSF_LAYOUT_ASSERT(offsetof(TrafficSplineTarget, m_transform) == 0x38, spline_target_mat);
DSF_LAYOUT_ASSERT(offsetof(TrafficSplineTarget, m_dist) == 0x94, spline_target_dist);
DSF_LAYOUT_ASSERT(sizeof(TrafficSplineTarget) == 0x98, spline_target_size);

#endif // DSF_AI_MATH_VEC4_LEAVES_H
