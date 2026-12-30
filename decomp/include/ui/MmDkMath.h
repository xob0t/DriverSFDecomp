#ifndef DSF_UI_MMDK_MATH_H
#define DSF_UI_MMDK_MATH_H

#include "common/dsf_base.h"

struct MmDkVec2 {
    float x; // +0x00
    float y; // +0x04

    MmDkVec2() {}
    MmDkVec2(float inX, float inY);
    MmDkVec2(const MmDkVec2 &src);
    void Set(float inX, float inY);
    int32_t Equals(const MmDkVec2 *other) const;
};

struct MmDkVec3 {
    float x; // +0x00
    float y; // +0x04
    float z; // +0x08

    MmDkVec3();
    MmDkVec3(const MmDkVec3 &src);
    MmDkVec3(float inX, float inY, float inZ);
    void Set(float vx, float vy, float vz);
};

struct MmDkColorBgra8 {
    uint8_t b; // +0x00
    uint8_t g; // +0x01
    uint8_t r; // +0x02
    uint8_t a; // +0x03
};

struct MmDkColorArgb {
    float a; // +0x00
    float r; // +0x04
    float g; // +0x08
    float b; // +0x0C

    MmDkColorArgb() {}
    explicit MmDkColorArgb(const MmDkColorBgra8 *bgra);
};

class MmDkMatrix3D {
public:
    float m00; // +0x04
    float m01; // +0x08
    float m02; // +0x0C
    float sx;  // +0x10
    float m10; // +0x14
    float m11; // +0x18
    float m12; // +0x1C
    float sy;  // +0x20
    float m20; // +0x24
    float m21; // +0x28
    float m22; // +0x2C
    float sz;  // +0x30
    MmDkVec3 translation; // +0x34..+0x3C

    virtual void VSlot00() {}
    virtual void VSlot01() {}
    virtual int32_t GetMatrixType() { return 2; }

    MmDkMatrix3D();
    void ResetScale();
    void ResetTranslation();
    void ResetRotation();
    void SetIdentity();
    MmDkVec3 GetTranslation() const;
    void TransposeRotation();
};

class MmDkMatrix2D {
public:
    enum Flags {
        kIdentityRotation    = 1,
        kIdentityTranslation = 2,
        kIdentityScale       = 4,
        kIdentityAll         = 7
    };

    float    m00;   // +0x04
    float    m10;   // +0x08
    float    sx;    // +0x0C
    float    m01;   // +0x10
    float    m11;   // +0x14
    float    sy;    // +0x18
    float    tx;    // +0x1C
    float    ty;    // +0x20
    uint32_t flags; // +0x24

    virtual void VSlot00() {}
    virtual void VSlot01() {}
    virtual int32_t GetMatrixType() { return 1; }

    explicit MmDkMatrix2D(int32_t initIdentity);

    void UpdateRotationFlag();
    void UpdateScaleFlag();
    void UpdateTranslationFlag();
    void UpdateAllFlags();
    MmDkVec2 GetTranslation() const;
    MmDkVec2 GetScale() const;
    void SetZeroTranslation();
    void SetIdentityRotation();
    void SetIdentityScale();
    void SetIdentity();
};

struct MmDkTransformObject {
    uint8_t       m_pad00[0x7C];
    MmDkMatrix3D *m_matrix3D; // +0x7C

    MmDkVec3 GetMatrix3DTranslation() const;
};

class LuaMat44f;

MmDkVec3 __cdecl MmDkMatrix3D_TransformPoint(const MmDkVec3 &inVec, const MmDkMatrix3D &mat);
void __cdecl MmDkMatrix_ConvertToEngineMat4NegZRow(LuaMat44f *outMat4, const MmDkMatrix3D *mmDkTransform);
void __stdcall MmDkMatrix_ConvertToEngineMat4NegZCol(LuaMat44f *outMat4, const MmDkMatrix3D *mmDkTransform);
void __cdecl MmDkMatrix3D_ToMat44f(LuaMat44f *outMat, const MmDkMatrix3D *srcMat);
MmDkVec3 __cdecl MmDkVec3_Sub(const MmDkVec3 &lhs, const MmDkVec3 &rhs);
MmDkVec2 __cdecl MmDkVec2_Sub(const MmDkVec2 &lhs, const MmDkVec2 &rhs);
int32_t __cdecl MmDkMath_FloatNearEqual(float a, float b);

DSF_LAYOUT_ASSERT(sizeof(MmDkVec2) == 0x08, MmDkVec2_size);
DSF_LAYOUT_ASSERT(offsetof(MmDkVec2, x) == 0x00, MmDkVec2_x);
DSF_LAYOUT_ASSERT(offsetof(MmDkVec2, y) == 0x04, MmDkVec2_y);

DSF_LAYOUT_ASSERT(sizeof(MmDkVec3) == 0x0C, MmDkVec3_size);
DSF_LAYOUT_ASSERT(offsetof(MmDkVec3, x) == 0x00, MmDkVec3_x);
DSF_LAYOUT_ASSERT(offsetof(MmDkVec3, y) == 0x04, MmDkVec3_y);
DSF_LAYOUT_ASSERT(offsetof(MmDkVec3, z) == 0x08, MmDkVec3_z);

DSF_LAYOUT_ASSERT(sizeof(MmDkColorBgra8) == 0x04, MmDkColorBgra8_size);
DSF_LAYOUT_ASSERT(sizeof(MmDkColorArgb) == 0x10, MmDkColorArgb_size);
DSF_LAYOUT_ASSERT(offsetof(MmDkColorArgb, a) == 0x00, MmDkColorArgb_a);
DSF_LAYOUT_ASSERT(offsetof(MmDkColorArgb, r) == 0x04, MmDkColorArgb_r);
DSF_LAYOUT_ASSERT(offsetof(MmDkColorArgb, g) == 0x08, MmDkColorArgb_g);
DSF_LAYOUT_ASSERT(offsetof(MmDkColorArgb, b) == 0x0C, MmDkColorArgb_b);

DSF_LAYOUT_ASSERT(sizeof(MmDkMatrix3D) == 0x40, MmDkMatrix3D_size);
DSF_LAYOUT_ASSERT(offsetof(MmDkMatrix3D, m00) == 0x04, MmDkMatrix3D_m00);
DSF_LAYOUT_ASSERT(offsetof(MmDkMatrix3D, sx) == 0x10, MmDkMatrix3D_sx);
DSF_LAYOUT_ASSERT(offsetof(MmDkMatrix3D, m10) == 0x14, MmDkMatrix3D_m10);
DSF_LAYOUT_ASSERT(offsetof(MmDkMatrix3D, sy) == 0x20, MmDkMatrix3D_sy);
DSF_LAYOUT_ASSERT(offsetof(MmDkMatrix3D, m20) == 0x24, MmDkMatrix3D_m20);
DSF_LAYOUT_ASSERT(offsetof(MmDkMatrix3D, sz) == 0x30, MmDkMatrix3D_sz);
DSF_LAYOUT_ASSERT(offsetof(MmDkMatrix3D, translation) == 0x34, MmDkMatrix3D_translation);

DSF_LAYOUT_ASSERT(sizeof(MmDkMatrix2D) == 0x28, MmDkMatrix2D_size);
DSF_LAYOUT_ASSERT(offsetof(MmDkMatrix2D, m00) == 0x04, MmDkMatrix2D_m00);
DSF_LAYOUT_ASSERT(offsetof(MmDkMatrix2D, m10) == 0x08, MmDkMatrix2D_m10);
DSF_LAYOUT_ASSERT(offsetof(MmDkMatrix2D, sx) == 0x0C, MmDkMatrix2D_sx);
DSF_LAYOUT_ASSERT(offsetof(MmDkMatrix2D, m01) == 0x10, MmDkMatrix2D_m01);
DSF_LAYOUT_ASSERT(offsetof(MmDkMatrix2D, sy) == 0x18, MmDkMatrix2D_sy);
DSF_LAYOUT_ASSERT(offsetof(MmDkMatrix2D, tx) == 0x1C, MmDkMatrix2D_tx);
DSF_LAYOUT_ASSERT(offsetof(MmDkMatrix2D, ty) == 0x20, MmDkMatrix2D_ty);
DSF_LAYOUT_ASSERT(offsetof(MmDkMatrix2D, flags) == 0x24, MmDkMatrix2D_flags);

DSF_LAYOUT_ASSERT(offsetof(MmDkTransformObject, m_matrix3D) == 0x7C, MmDkTransformObject_m_matrix3D);

#endif // DSF_UI_MMDK_MATH_H
