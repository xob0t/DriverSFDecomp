#include "ui/MmDkRenderViewport.h"
#include "ui/MmDkMath.h"
#include "lua/LuaHost.h"

// FUNCTION: DRIVER 0x0071C2C0
MmDkVec3 __cdecl MmDkMatrix3D_TransformPoint(const MmDkVec3 &inVec, const MmDkMatrix3D &mat) {
    return MmDkVec3(
        mat.m00 * inVec.x * mat.sx + mat.m10 * inVec.y * mat.sy + mat.m20 * inVec.z * mat.sz + mat.translation.x,
        mat.m01 * inVec.x * mat.sx + mat.m11 * inVec.y * mat.sy + mat.m21 * inVec.z * mat.sz + mat.translation.y,
        mat.m02 * inVec.x * mat.sx + mat.m12 * inVec.y * mat.sy + mat.m22 * inVec.z * mat.sz + mat.translation.z);
}

// FUNCTION: DRIVER 0x0071C460
MmDkColorArgb::MmDkColorArgb(const MmDkColorBgra8 *bgra) {
    r = static_cast<float>(bgra->r) / 255.0f;
    g = static_cast<float>(bgra->g) / 255.0f;
    b = static_cast<float>(bgra->b) / 255.0f;
    a = static_cast<float>(bgra->a) / 255.0f;
}

// FUNCTION: DRIVER 0x0071C4C0
void __cdecl MmDkMatrix3D_ToMat44f(LuaMat44f *outMat, const MmDkMatrix3D *srcMat) {
    outMat->SetTransposedScalars(
        srcMat->m00 * srcMat->sx, srcMat->m10 * srcMat->sy, srcMat->m20 * srcMat->sz, srcMat->translation.x,
        srcMat->m01 * srcMat->sx, srcMat->m11 * srcMat->sy, srcMat->m21 * srcMat->sz, srcMat->translation.y,
        srcMat->m02 * srcMat->sx, srcMat->m12 * srcMat->sy, srcMat->m22 * srcMat->sz, srcMat->translation.z,
        0.0f, 0.0f, 0.0f, 1.0f);
}

// FUNCTION: DRIVER 0x0071CED0
MmDkVec3 __cdecl MmDkVec3_Sub(const MmDkVec3 &lhs, const MmDkVec3 &rhs) {
    return MmDkVec3(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
}

// FUNCTION: DRIVER 0x0071CF60
MmDkVec2::MmDkVec2(float inX, float inY) {
    x = inX;
    y = inY;
}

// FUNCTION: DRIVER 0x0071CF80
void MmDkVec2::Set(float inX, float inY) {
    x = inX;
    y = inY;
}

// FUNCTION: DRIVER 0x0071CFA0
MmDkVec2 __cdecl MmDkVec2_Sub(const MmDkVec2 &lhs, const MmDkVec2 &rhs) {
    return MmDkVec2(lhs.x - rhs.x, lhs.y - rhs.y);
}

// FUNCTION: DRIVER 0x0071CFD0
void MmDkMatrix2D::UpdateRotationFlag() {
    if (m00 == 1.0f && m11 == 1.0f && m10 == 0.0f && m01 == 0.0f) {
        flags |= kIdentityRotation;
    } else {
        flags &= ~static_cast<uint32_t>(kIdentityRotation);
    }
}

// FUNCTION: DRIVER 0x0071D020
void MmDkMatrix2D::UpdateScaleFlag() {
    if (sx == 1.0f && sy == 1.0f) {
        flags |= kIdentityScale;
    } else {
        flags &= ~static_cast<uint32_t>(kIdentityScale);
    }
}

// FUNCTION: DRIVER 0x0071D050
void MmDkMatrix2D::UpdateTranslationFlag() {
    if (tx == 0.0f && ty == 0.0f) {
        flags |= kIdentityTranslation;
    } else {
        flags &= ~static_cast<uint32_t>(kIdentityTranslation);
    }
}

// FUNCTION: DRIVER 0x0071D080
void MmDkMatrix2D::UpdateAllFlags() {
    UpdateScaleFlag();
    UpdateRotationFlag();
    UpdateTranslationFlag();
}

// FUNCTION: DRIVER 0x0071D1B0
int32_t __cdecl MmDkMath_FloatNearEqual(float a, float b) {
    float diff = a - b;
    if (diff < 0.0f) {
        diff = -diff;
    }
    if (diff <= 1.0e-5f) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0071D570
int32_t MmDkVec2::Equals(const MmDkVec2 *other) const {
    if (x == other->x && y == other->y) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0071DF90
MmDkVec3::MmDkVec3(float inX, float inY, float inZ) {
    x = inX;
    y = inY;
    z = inZ;
}

// FUNCTION: DRIVER 0x0071DFC0
void MmDkMatrix3D::TransposeRotation() {
    float tmp = m01;
    m01 = m10;
    m10 = tmp;

    tmp = m02;
    m02 = m20;
    m20 = tmp;

    tmp = m12;
    m12 = m21;
    m21 = tmp;
}

// FUNCTION: DRIVER 0x00720A20
MmDkVec3 MmDkTransformObject::GetMatrix3DTranslation() const {
    const MmDkMatrix3D *mat = m_matrix3D;
    if (mat != 0) {
        return MmDkVec3(mat->translation.x, mat->translation.y, mat->translation.z);
    }
    return MmDkVec3(0.0f, 0.0f, 0.0f);
}

// FUNCTION: DRIVER 0x00720A70
void MmDkMatrix2D::SetIdentityRotation() {
    flags |= kIdentityRotation;
    m11 = 1.0f;
    m00 = 1.0f;
    m10 = 0.0f;
    m01 = 0.0f;
}

// FUNCTION: DRIVER 0x00720AA0
void MmDkMatrix2D::SetIdentityScale() {
    flags |= kIdentityScale;
    sx = 1.0f;
    sy = 1.0f;
}

// FUNCTION: DRIVER 0x00722AC0
void MmDkMatrix2D::SetIdentity() {
    flags |= kIdentityAll;
    m11 = 1.0f;
    m00 = 1.0f;
    m10 = 0.0f;
    m01 = 0.0f;
    ty = 0.0f;
    tx = 0.0f;
    sx = 1.0f;
    sy = 1.0f;
}

// FUNCTION: DRIVER 0x007141D0
void __cdecl MmDkMatrix_ConvertToEngineMat4NegZRow(LuaMat44f *outMat4, const MmDkMatrix3D *m) {
    outMat4->SetTransposedScalars(
        m->m00 * m->sx,
        m->m10 * m->sy,
        m->m20 * m->sz,
        m->translation.x,
        m->m01 * m->sx,
        m->m11 * m->sy,
        m->m21 * m->sz,
        m->translation.y,
        -(m->m02 * m->sx),
        -(m->m12 * m->sy),
        -(m->m22 * m->sz),
        m->translation.z,
        0.0f,
        0.0f,
        0.0f,
        1.0f);
}

// FUNCTION: DRIVER 0x007142C0
void __stdcall MmDkMatrix_ConvertToEngineMat4NegZCol(LuaMat44f *outMat4, const MmDkMatrix3D *m) {
    outMat4->SetTransposedScalars(
        m->m00 * m->sx,
        m->m10 * m->sy,
        -(m->m20 * m->sz),
        m->translation.x,
        m->m01 * m->sx,
        m->m11 * m->sy,
        -(m->m21 * m->sz),
        m->translation.y,
        m->m02 * m->sx,
        m->m12 * m->sy,
        -(m->m22 * m->sz),
        m->translation.z,
        0.0f,
        0.0f,
        0.0f,
        1.0f);
}

// FUNCTION: DRIVER 0x0071A8E0
void MmDkVec3::Set(float vx, float vy, float vz) {
    x = vx;
    y = vy;
    z = vz;
}

// FUNCTION: DRIVER 0x0071A970
void MmDkMatrix3D::ResetScale() {
    sz = 1.0f;
    sy = 1.0f;
    sx = 1.0f;
}

// FUNCTION: DRIVER 0x0071A9B0
void MmDkMatrix3D::ResetRotation() {
    m00 = 1.0f;
    m02 = 0.0f;
    m01 = 0.0f;
    m11 = 1.0f;
    m12 = 0.0f;
    m10 = 0.0f;
    m22 = 1.0f;
    m21 = 0.0f;
    m20 = 0.0f;
}

// FUNCTION: DRIVER 0x0071C1E0
MmDkVec3::MmDkVec3() {
    z = 0.0f;
    y = 0.0f;
    x = 0.0f;
}

// FUNCTION: DRIVER 0x0071C200
MmDkVec3::MmDkVec3(const MmDkVec3 &src) {
    x = src.x;
    y = src.y;
    z = src.z;
}

// FUNCTION: DRIVER 0x0071C240
void MmDkMatrix3D::SetIdentity() {
    translation.z = 0.0f;
    translation.y = 0.0f;
    translation.x = 0.0f;
    m00 = 1.0f;
    m02 = 0.0f;
    m01 = 0.0f;
    m11 = 1.0f;
    m12 = 0.0f;
    m10 = 0.0f;
    m22 = 1.0f;
    m21 = 0.0f;
    m20 = 0.0f;
    sz = 1.0f;
    sy = 1.0f;
    sx = 1.0f;
}

// FUNCTION: DRIVER 0x0071C2A0
MmDkVec3 MmDkMatrix3D::GetTranslation() const {
    return translation;
}

// FUNCTION: DRIVER 0x0071AA20
uint32_t MmDkRenderViewport::GetDirectMode() const {
    return direct_mode_flag;
}

// FUNCTION: DRIVER 0x0071AA30
float MmDkRenderViewport::GetDepthRange2D() const {
    return depth_range_2d;
}

// FUNCTION: DRIVER 0x0071AA40
float MmDkRenderViewport::GetDepthRange3D() const {
    return depth_range_3d;
}

// FUNCTION: DRIVER 0x0071AA50
float MmDkRenderViewport::GetDepthBias3D() const {
    return depth_bias_3d;
}

// FUNCTION: DRIVER 0x0071AA60
float MmDkRenderViewport::GetDepthBias2D() const {
    return depth_bias_2d;
}

// FUNCTION: DRIVER 0x0071AA70
int32_t MmDkRenderViewport::GetOffsetX() const {
    return viewport_offset_x;
}

// FUNCTION: DRIVER 0x0071AA80
int32_t MmDkRenderViewport::GetOffsetY() const {
    return viewport_offset_y;
}

// FUNCTION: DRIVER 0x0071AA90
float MmDkRenderViewport::GetScaleX() const {
    return viewport_scale_x;
}

// FUNCTION: DRIVER 0x0071AAA0
float MmDkRenderViewport::GetScaleY() const {
    return viewport_scale_y;
}

// FUNCTION: DRIVER 0x0071A990
void MmDkMatrix3D::ResetTranslation() {
    translation.z = 0.0f;
    translation.y = 0.0f;
    translation.x = 0.0f;
}

// FUNCTION: DRIVER 0x0071CF40
MmDkVec2::MmDkVec2(const MmDkVec2 &src) : x(src.x), y(src.y) {}

// FUNCTION: DRIVER 0x0071D120
MmDkVec2 MmDkMatrix2D::GetTranslation() const {
    MmDkVec2 out;
    out.x = tx;
    out.y = ty;
    return out;
}

// FUNCTION: DRIVER 0x0071D140
MmDkVec2 MmDkMatrix2D::GetScale() const {
    MmDkVec2 out;
    out.x = sx;
    out.y = sy;
    return out;
}

// FUNCTION: DRIVER 0x00720AC0
void MmDkMatrix2D::SetZeroTranslation() {
    flags |= kIdentityTranslation;
    ty = 0.0f;
    tx = 0.0f;
}
