#ifndef DSF_COREMATHLEAVES_H
#define DSF_COREMATHLEAVES_H

#include "dsf_decomp.h"
#include "ai/AIMat44.h"
#include "ai/AIVec4.h"
#include "render/Vec4Ex.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

// Layout-identical to Mat44Ex in render/RendererMathParams.h.
struct Mat44Ex {
    Vec4Ex row0;
    Vec4Ex row1;
    Vec4Ex row2;
    Vec4Ex row3;

    Vec4Ex TransformVec4(const Vec4Ex &v) const;
};

DSF_LAYOUT_ASSERT(sizeof(Mat44Ex) == 0x40, Mat44Ex_size);
DSF_LAYOUT_ASSERT(offsetof(Mat44Ex, row0) == 0x00, Mat44Ex_row0);
DSF_LAYOUT_ASSERT(offsetof(Mat44Ex, row1) == 0x10, Mat44Ex_row1);
DSF_LAYOUT_ASSERT(offsetof(Mat44Ex, row2) == 0x20, Mat44Ex_row2);
DSF_LAYOUT_ASSERT(offsetof(Mat44Ex, row3) == 0x30, Mat44Ex_row3);

// Layout-identical to Vec4fCtor in vehicle/GameVehicleKinematics.h.
struct Vec4fCtor {
    float x;
    float y;
    float z;
    float w;

    Vec4fCtor() {}
    Vec4fCtor(float px, float py, float pz, float pw) : x(px), y(py), z(pz), w(pw) {}
    Vec4fCtor(const Vec4f &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}

    bool ApproxEquals(const Vec4f *other) const;
};

DSF_LAYOUT_ASSERT(sizeof(Vec4fCtor) == 0x10, Vec4fCtor_size);
DSF_LAYOUT_ASSERT(offsetof(Vec4fCtor, x) == 0x00, Vec4fCtor_x);
DSF_LAYOUT_ASSERT(offsetof(Vec4fCtor, y) == 0x04, Vec4fCtor_y);
DSF_LAYOUT_ASSERT(offsetof(Vec4fCtor, z) == 0x08, Vec4fCtor_z);
DSF_LAYOUT_ASSERT(offsetof(Vec4fCtor, w) == 0x0C, Vec4fCtor_w);

float __cdecl Math_FastSin(float angle);
AIVec4 __cdecl Vec4_Select(const AIVec4 &mask, const Vec4f &a, const Vec4f &b);
const char * __cdecl debugOptions_versionString();
void __cdecl Vec4_MakeZero(Vec4f *out);

struct Vec4MaskOps : public AIVec4 {
    void MaskKeepX(); // 0x0087E5A0
};

DSF_LAYOUT_ASSERT(sizeof(Vec4MaskOps) == 0x10, vec4_mask_ops_size);

AIVec4 __cdecl Vec4_CmpLtMask(const Vec4f &a, const Vec4f &b);
AIVec4 __cdecl Vec4_CmpGtMask(const Vec4f &a, const Vec4f &b);
bool __cdecl Vec4_AllLt(const Vec4f &a, const Vec4f &b);
bool __cdecl Vec4_AllGt(const Vec4f &a, const Vec4f &b);
Vec4f __cdecl Vec4_AddAssignReturnStatic(Vec4f &a, const Vec4f &b);

#endif // DSF_COREMATHLEAVES_H
