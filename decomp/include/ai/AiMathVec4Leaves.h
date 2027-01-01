#ifndef DSF_AI_MATH_VEC4_LEAVES_H
#define DSF_AI_MATH_VEC4_LEAVES_H

#include "common/dsf_base.h"
#include "ai/AIVec4.h"
#include "ai/AIMat44.h"
#include "fx/ParticleExplosions.h"
#include <math.h>
#include <stddef.h>

extern AIVec4 __cdecl Vec4_Select(const AIVec4 &mask, const Vec4f &a, const Vec4f &b);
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

#include "minimap/TrafficSplineEvalCache.h"

// Civilian traffic copies this nine-word record into an interloper entry.
struct TrafficSplineSample {
    const TrafficLaneTrack *m_track;
    TrafficSplineIter m_iter;
    Vec4f m_refPos;

    TrafficSplineSample *Init(const TrafficLaneTrack *track, const TrafficSplineIter *iter,
                              const Vec4f *refPos);
};

DSF_LAYOUT_ASSERT(offsetof(TrafficSplineSample, m_track) == 0, spline_sample_track);
DSF_LAYOUT_ASSERT(offsetof(TrafficSplineSample, m_iter) == 4, spline_sample_iter);
DSF_LAYOUT_ASSERT(offsetof(TrafficSplineSample, m_refPos) == 0x14, spline_sample_position);
DSF_LAYOUT_ASSERT(sizeof(TrafficSplineSample) == 0x24, spline_sample_size);

// The AI constructor at 0x00462BB0 installs the type-2 target table at
// 0x00DD7B80. Numbered methods retain the native zero-based slot numbers
// where the callers do not yet establish a more specific meaning.
struct TrafficSplineTarget {
    const void *m_vftable;
    TrafficSplineEvalCache m_cache;
    TrafficSplineIter m_iter;
    Mat44f m_transform;
    Vec4f m_velocity;
    uint16_t m_currentRoadId;
    uint16_t m_nextRoadId;
    const TrafficLaneTrack *m_track;
    float m_roadDistance;
    float m_dist;
    float m_speed;
    float m_startTime;
    uint32_t m_metadata[2];
    bool8_t m_updated;

    void SetTransform(const Mat44f *mat4);
    Mat44f *GetTransform();
    Mat44f *GetTransformSlot6();
    float GetSlot13() const;
    float GetSpeed() const;
    float GetSlot15() const;
    uint16_t *GetCurrentRoadId(uint16_t *out) const;
    uint16_t *GetNextRoadId(uint16_t *out) const;
    bool QuerySlot11() const;
    Vec4f *GetVelocity();
    float GetRoadDistance() const;
    float GetSlot9() const;
    uint32_t GetTargetType() const;
    uint32_t GetDirectionFlags() const;
    uint32_t *ClearSlot10Output(uint32_t *out) const;
    bool8_t IsUpdated() const;
};

DSF_LAYOUT_ASSERT(offsetof(TrafficSplineTarget, m_cache) == 0x4, spline_target_cache);
DSF_LAYOUT_ASSERT(offsetof(TrafficSplineTarget, m_iter) == 0x28, spline_target_iter);
DSF_LAYOUT_ASSERT(offsetof(TrafficSplineTarget, m_transform) == 0x38, spline_target_transform);
DSF_LAYOUT_ASSERT(offsetof(TrafficSplineTarget, m_velocity) == 0x78, spline_target_velocity);
DSF_LAYOUT_ASSERT(offsetof(TrafficSplineTarget, m_currentRoadId) == 0x88, spline_target_currentRoadId);
DSF_LAYOUT_ASSERT(offsetof(TrafficSplineTarget, m_nextRoadId) == 0x8A, spline_target_nextRoadId);
DSF_LAYOUT_ASSERT(offsetof(TrafficSplineTarget, m_track) == 0x8C, spline_target_track);
DSF_LAYOUT_ASSERT(offsetof(TrafficSplineTarget, m_roadDistance) == 0x90, spline_target_roadDistance);
DSF_LAYOUT_ASSERT(offsetof(TrafficSplineTarget, m_dist) == 0x94, spline_target_dist);
DSF_LAYOUT_ASSERT(offsetof(TrafficSplineTarget, m_speed) == 0x98, spline_target_speed);
DSF_LAYOUT_ASSERT(offsetof(TrafficSplineTarget, m_updated) == 0xA8, spline_target_updated);

struct AIVehicleObstacleBuffer {
    uint8_t pad00[0x1DC84];
    Vec4f primary[4];
    Vec4f secondary[4];

    void SetCorridorClipPlanes(const Vec4f *a, const Vec4f *b, const Vec4f *c,
                               const Vec4f *d, bool secondaryBox);
};

DSF_LAYOUT_ASSERT(offsetof(AIVehicleObstacleBuffer, primary) == 0x1DC84, AIVehicleObstacleBuffer_primary);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleObstacleBuffer, secondary) == 0x1DCC4, AIVehicleObstacleBuffer_secondary);

#endif // DSF_AI_MATH_VEC4_LEAVES_H
