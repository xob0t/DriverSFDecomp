#ifndef DSF_SPIKE_000F07D7_H
#define DSF_SPIKE_000F07D7_H

#include "dsf_decomp.h"
#include "ai/AIVec4.h"
#include "common/dsf_base.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

struct CoreVec4;

struct CoreVec4ComponentRef {
    CoreVec4 *vec;   // +0x00
    int32_t   index; // +0x04

    CoreVec4ComponentRef(CoreVec4 *v, int32_t i) : vec(v), index(i) {}
};

DSF_LAYOUT_ASSERT(sizeof(CoreVec4ComponentRef) == 0x08, CoreVec4ComponentRef_size);
DSF_LAYOUT_ASSERT(offsetof(CoreVec4ComponentRef, vec) == 0x00, CoreVec4ComponentRef_vec);
DSF_LAYOUT_ASSERT(offsetof(CoreVec4ComponentRef, index) == 0x04, CoreVec4ComponentRef_index);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(CoreVec4ComponentRef) == 4, CoreVec4ComponentRef_align);
#endif

struct CoreVec4 {
    float x; // +0x00
    float y; // +0x04
    float z; // +0x08
    float w; // +0x0C

    CoreVec4ComponentRef MakeComponentRef(int32_t component_idx);
    void Set(float vx, float vy, float vz, float vw);
    CoreVec4 SplatX() const;
    CoreVec4 SplatY() const;
    CoreVec4 SplatZ() const;
    CoreVec4 Dot4Splat(const CoreVec4 &rhs) const;
    CoreVec4 &operator*=(const CoreVec4 &rhs);
    CoreVec4 &operator+=(const CoreVec4 &rhs);
    CoreVec4 &operator/=(float scalar);
    CoreVec4 Mul(const CoreVec4 &rhs) const;
    CoreVec4 operator+(const CoreVec4 &rhs) const;
    CoreVec4 operator-(const CoreVec4 &rhs) const;
    CoreVec4 operator*(float scalar) const;
    CoreVec4 MulAlt(const CoreVec4 &rhs) const;
    float Length() const;
    CoreVec4 operator/(const CoreVec4 &rhs) const;
    void Zero();
    CoreVec4 Dot3Splat(const CoreVec4 &rhs) const;
    CoreVec4 &operator*=(float scalar);
    CoreVec4 operator/(float scalar) const;
    CoreVec4 operator-() const;
    void SetPoint3(float vx, float vy, float vz);
    CoreVec4 *QuatMultiplyPtr(CoreVec4 *out, const CoreVec4 *rhs) const; // 0x0040B490 (000F07C4)
    CoreVec4 RotateByQuat(const CoreVec4 &quat) const;
};

DSF_LAYOUT_ASSERT(sizeof(CoreVec4) == 0x10, CoreVec4_size);
DSF_LAYOUT_ASSERT(offsetof(CoreVec4, x) == 0x00, CoreVec4_x);
DSF_LAYOUT_ASSERT(offsetof(CoreVec4, y) == 0x04, CoreVec4_y);
DSF_LAYOUT_ASSERT(offsetof(CoreVec4, z) == 0x08, CoreVec4_z);
DSF_LAYOUT_ASSERT(offsetof(CoreVec4, w) == 0x0C, CoreVec4_w);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(CoreVec4) == 4, CoreVec4_align);
#endif

struct CoreVec4Norm : public AIVec4 {
    void Normalize3Into(const CoreVec4 *src);
};

DSF_LAYOUT_ASSERT(sizeof(CoreVec4Norm) == 0x10, CoreVec4Norm_size);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(CoreVec4Norm) == 4, CoreVec4Norm_align);
#endif

struct RoadAtlasHashPair {
    uint32_t m_key;   // +0x00
    void    *m_value; // +0x04
};

struct RoadAtlasHashNode {
    RoadAtlasHashNode *m_bucketNext; // +0x00
    RoadAtlasHashNode *m_listNext;   // +0x04
    uint32_t           m_key;        // +0x08
    void              *m_value;      // +0x0C
};

struct RoadAtlasHashMap {
    void              *m_poolFreeHead; // +0x000
    uint32_t           m_freeCount;    // +0x004
    uint32_t           m_activeCount;  // +0x008
    RoadAtlasHashNode  m_nodes[60];    // +0x00C .. +0x3CB
    RoadAtlasHashNode *m_buckets[61];  // +0x3CC .. +0x4BF
    RoadAtlasHashNode *m_listHead;     // +0x4C0
    uint32_t           m_pad_4C4;      // +0x4C4

    RoadAtlasHashNode *AllocPairNode16(const RoadAtlasHashPair *pair); // 0x0073B4A0 (000F07CB)
    void **GetOrInsert(const uint32_t *key);
};

DSF_LAYOUT_ASSERT(sizeof(RoadAtlasHashPair) == 0x08, RoadAtlasHashPair_size);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlasHashPair, m_key) == 0x00, RoadAtlasHashPair_key);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlasHashPair, m_value) == 0x04, RoadAtlasHashPair_value);
DSF_LAYOUT_ASSERT(sizeof(RoadAtlasHashNode) == 0x10, RoadAtlasHashNode_size);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlasHashNode, m_bucketNext) == 0x00, RoadAtlasHashNode_bucketNext);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlasHashNode, m_listNext) == 0x04, RoadAtlasHashNode_listNext);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlasHashNode, m_key) == 0x08, RoadAtlasHashNode_key);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlasHashNode, m_value) == 0x0C, RoadAtlasHashNode_value);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlasHashMap, m_poolFreeHead) == 0x000, RoadAtlasHashMap_freeHead);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlasHashMap, m_freeCount) == 0x004, RoadAtlasHashMap_freeCount);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlasHashMap, m_activeCount) == 0x008, RoadAtlasHashMap_activeCount);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlasHashMap, m_nodes) == 0x00C, RoadAtlasHashMap_nodes);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlasHashMap, m_buckets) == 0x3CC, RoadAtlasHashMap_buckets);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlasHashMap, m_listHead) == 0x4C0, RoadAtlasHashMap_listHead);
DSF_LAYOUT_ASSERT(sizeof(RoadAtlasHashMap) == 0x4C8, RoadAtlasHashMap_size);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(RoadAtlasHashMap) == 4, RoadAtlasHashMap_align);
#endif

// Free scalar & vector math functions (CoreMath band 0x00408000..0x0040D000)
float __cdecl Math_FastAtan(float x);
float __cdecl Math_FastAcosNonNeg(float x);
float __cdecl Math_FastAsin(float x);
float __cdecl Math_MinFloat(float a, float b);
float __cdecl Math_MaxFloat(float a, float b);
float __cdecl Math_ClampFloat(float val, float min_val, float max_val);

CoreVec4 __cdecl Vec4_SplatScalar(float value);
CoreVec4 __cdecl Vec4_ScaleStatic(float scalar, const CoreVec4 &vec);
CoreVec4 __cdecl Vec4_MulStatic(const CoreVec4 &lhs, const CoreVec4 &rhs);
CoreVec4 __cdecl Vec4_Make(float x, float y, float z, float w);
CoreVec4 __cdecl Vec4_MakeUnitY();
CoreVec4 __cdecl Vec4_MakeUnitZ();
CoreVec4 __cdecl Vec4_RecipSqrt(const CoreVec4 &v);

#endif // DSF_SPIKE_000F07D7_H
