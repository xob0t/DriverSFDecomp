#ifndef DSF_SPIKE_000F07D2_CORE_MATH_1HOP_H
#define DSF_SPIKE_000F07D2_CORE_MATH_1HOP_H

#include "dsf_decomp.h"
#include "common/SafeString.h"
#include "ai/AIVec4.h"
#include "common/LaggedFibRng.h"
#include "render/Vec4Ex.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// ============================================================================
// Callee declarations (canonical Wave 7/8 COFF signatures)
// ============================================================================

// 0x00407A20 (000F07D1): _Gear_MemFree
extern "C" void __cdecl Gear_MemFree(uint32_t kind, void *ptr, const char *file, uint32_t line);

// 0x004085D0 (000F07C4): ?Vec4_Select@@YA?AUAIVec4@@ABU1@00@Z
extern AIVec4 __cdecl Vec4_Select(const AIVec4 &mask, const AIVec4 &a, const AIVec4 &b);

// 0x00519AB0 (000F07CD): ?SetTransposedScalars@LuaMat44f@@QAEXMMMMMMMMMMMMMMMM@Z
class LuaMat44f {
public:
    Vec4f m_row0;
    Vec4f m_row1;
    Vec4f m_row2;
    Vec4f m_row3;

    void SetTransposedScalars(
        float m00, float m01, float m02, float m03,
        float m10, float m11, float m12, float m13,
        float m20, float m21, float m22, float m23,
        float m30, float m31, float m32, float m33);
};

// ============================================================================
// Mat44Ex / Mat44fOps / Vec4fExt / Mat34f
// ============================================================================

// Declare interlocked intrinsics directly without <intrin.h> (matches GearCore.h).
extern "C" {
    long __cdecl _InterlockedDecrement(long volatile *Addend);
    long __cdecl _InterlockedExchangeAdd(long volatile *Addend, long Value);
}
#pragma intrinsic(_InterlockedDecrement)
#pragma intrinsic(_InterlockedExchangeAdd)

struct Mat44Ex : public LuaMat44f {
    Mat44Ex() {}
    Mat44Ex(float m00, float m01, float m02, float m03,
            float m10, float m11, float m12, float m13,
            float m20, float m21, float m22, float m23,
            float m30, float m31, float m32, float m33, ...);
};

struct Mat44fOps {
    Vec4Ex row[4];

    Mat44fOps operator*(const Mat44fOps &rhs) const;
};

struct Vec4fExt : public AIVec4 {
    void SetWFromSelect();
};

struct Mat34f {
    Vec4f row0;
    Vec4f row1;
    Vec4f row2;
};

// 0x006BE810: ?Mat3x3_ToQuaternion@@YA?AUVec4f@@ABUMat34f@@@Z
extern Vec4f __cdecl Mat3x3_ToQuaternion(const Mat34f &mat34);


// ============================================================================
// GearArray (0x00403900)
// ============================================================================

struct GearAllocator;

struct GearRefStringHeader {
    volatile long refCount;
};

struct GearStringEntry {
    uint32_t             field0;   // +0x00
    GearRefStringHeader *buffer;   // +0x04

    __forceinline void Release() {
        if (buffer != 0) {
            if (_InterlockedDecrement(&buffer->refCount) == 0) {
                Gear_MemFree(4, buffer, 0, 0);
            }
            buffer = 0;
        }
    }
};

struct GearArray {
    GearAllocator   *allocator; // +0x00
    uint32_t         capacity;  // +0x04
    uint32_t         count;     // +0x08
    GearStringEntry *data;      // +0x0C

    void Clear();
};

DSF_LAYOUT_ASSERT(sizeof(LuaMat44f) == 0x40, LuaMat44f_size);
DSF_LAYOUT_ASSERT(sizeof(Mat44Ex) == 0x40, Mat44Ex_size);
DSF_LAYOUT_ASSERT(sizeof(Mat44fOps) == 0x40, Mat44fOps_size);
DSF_LAYOUT_ASSERT(sizeof(Vec4fExt) == 0x10, Vec4fExt_size);
DSF_LAYOUT_ASSERT(sizeof(Mat34f) == 0x30, Mat34f_size);
DSF_LAYOUT_ASSERT(sizeof(GearStringEntry) == 0x08, GearStringEntry_size);
DSF_LAYOUT_ASSERT(offsetof(GearStringEntry, buffer) == 0x04, GearStringEntry_buffer);
DSF_LAYOUT_ASSERT(sizeof(GearArray) == 0x10, GearArray_size);
DSF_LAYOUT_ASSERT(offsetof(GearArray, count) == 0x08, GearArray_count);
DSF_LAYOUT_ASSERT(offsetof(GearArray, data) == 0x0C, GearArray_data);

#endif // DSF_SPIKE_000F07D2_CORE_MATH_1HOP_H
