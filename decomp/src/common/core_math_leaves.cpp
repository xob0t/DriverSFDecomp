#include "common/IndexedVectorLane.h"
#include "common/CoreMathLeaves.h"
#include "world/ChunkProvidersAsync.h"

// Linker aliases for ABI-identical multi-class/C-linkage caller declarations:
#pragma comment(linker, "/alternatename:?SetIdentity@Mat44@@QAEXXZ=?SetIdentity@AIMat44@@QAEXXZ")
#pragma comment(linker, "/alternatename:?SetIdentity@Mat44Ex@@QAEXXZ=?SetIdentity@AIMat44@@QAEXXZ")
#pragma comment(linker, "/alternatename:?SetIdentity@Mat44fEx@@QAEXXZ=?SetIdentity@AIMat44@@QAEXXZ")
#pragma comment(linker, "/alternatename:?SetIdentity@Mat44fOps@@QAEXXZ=?SetIdentity@AIMat44@@QAEXXZ")
#pragma comment(linker, "/alternatename:?TransformVec4@Mat44fEx@@QBEPAUVec4Ctor@@PAU2@PBU2@@Z=?TransformVec4@Mat44Ex@@QBE?AUVec4Ex@@ABU2@@Z")

namespace {

static __forceinline Vec4Ex Vec4Ex_Make(float x, float y, float z, float w) {
    Vec4Ex r;
    r.x = x;
    r.y = y;
    r.z = z;
    r.w = w;
    return r;
}

static __forceinline Vec4Ex Vec4Ex_MakeXZYW(float x, float z, float y, float w) {
    Vec4Ex r;
    r.x = x;
    r.y = y;
    r.z = z;
    r.w = w;
    return r;
}

static __forceinline Vec4Ex Vec4Ex_Add(const Vec4Ex &a, const Vec4Ex &b) {
    return Vec4Ex_Make(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w);
}

static __forceinline Vec4Ex Vec4Ex_Sub(const Vec4Ex &a, const Vec4Ex &b) {
    return Vec4Ex_Make(a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w);
}

static __forceinline Vec4Ex Vec4Ex_Mul(const Vec4Ex &a, const Vec4Ex &b) {
    return Vec4Ex_Make(a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w);
}

static __forceinline Vec4Ex Vec4Ex_Nmsub(const Vec4Ex &a, const Vec4Ex &b, const Vec4Ex &c) {
    return Vec4Ex_Make(-(a.x * b.x - c.x), -(a.y * b.y - c.y), -(a.z * b.z - c.z), -(a.w * b.w - c.w));
}

static __forceinline Vec4Ex Vec4Ex_SplatIdx(const Vec4Ex &v, int idx) {
    float s = (&v.x)[idx];
    return Vec4Ex_Make(s, s, s, s);
}

} // namespace

// FUNCTION: DRIVER 0x004085D0
AIVec4 __cdecl Vec4_Select(const AIVec4 &mask, const Vec4f &a, const Vec4f &b) {
    uint32_t av[4], bv[4];
    memcpy(av, &a, sizeof(av));
    memcpy(bv, &b, sizeof(bv));
    AIVec4 tmp;
    tmp.u[0] = (~mask.u[0] & av[0]) | (mask.u[0] & bv[0]);
    tmp.u[1] = (~mask.u[1] & av[1]) | (mask.u[1] & bv[1]);
    tmp.u[2] = (~mask.u[2] & av[2]) | (mask.u[2] & bv[2]);
    tmp.u[3] = (~mask.u[3] & av[3]) | (mask.u[3] & bv[3]);
    AIVec4 out;
    out = tmp;
    return out;
}

namespace {
static __forceinline void SetLaneBits(float &lane, uint32_t bits) {
    memcpy(&lane, &bits, 4);
}

static __forceinline void StoreRow(Vec4f &dst, const AIVec4 &src) {
    memcpy(&dst, &src, sizeof(dst));
}

static __forceinline AIVec4 MulVec(const AIVec4 &a, const AIVec4 &b) {
    return AIVec4(a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w);
}

static __forceinline AIVec4 AddVec(const AIVec4 &a, const AIVec4 &b) {
    return AIVec4(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w);
}

static __forceinline AIVec4 SwizYZXW(const AIVec4 &v) {
    return AIVec4(v.y, v.z, v.x, v.w);
}

static __forceinline AIVec4 SwizZXYW(const AIVec4 &v) {
    return AIVec4(v.z, v.x, v.y, v.w);
}

static __forceinline AIVec4 SplatW(const AIVec4 &v) {
    return AIVec4(v.w, v.w, v.w, v.w);
}

static __forceinline AIVec4 ScaleBy2(const AIVec4 &v) {
    AIVec4 r;
    r.x = v.x * 2.0f;
    r.y = v.y * 2.0f;
    r.z = v.z * 2.0f;
    r.w = v.w * 2.0f;
    return r;
}

static __forceinline AIVec4 Nmsub(const AIVec4 &a, const AIVec4 &b, const AIVec4 &c) {
    return AIVec4(-(a.x * b.x - c.x), -(a.y * b.y - c.y), -(a.z * b.z - c.z), -(a.w * b.w - c.w));
}

static __forceinline AIVec4 Madd(const AIVec4 &a, const AIVec4 &b, const AIVec4 &c) {
    return AddVec(MulVec(a, b), c);
}
} // namespace

// FUNCTION: DRIVER 0x00420490
void Mat44fEx::FromQuatAndTranslation(const Vec4f *quat, const AIVec4 *translation) {
    AIVec4 xyzw;
    memcpy(&xyzw, quat, sizeof(xyzw));
    AIVec4 zero(0.0f, 0.0f, 0.0f, 0.0f);
    AIVec4 one(1.0f, 1.0f, 1.0f, 1.0f);
    AIVec4 maskX;
    SetLaneBits(maskX.x, 0xFFFFFFFFu); SetLaneBits(maskX.y, 0); SetLaneBits(maskX.z, 0); SetLaneBits(maskX.w, 0);
    AIVec4 maskZ;
    SetLaneBits(maskZ.x, 0); SetLaneBits(maskZ.y, 0); SetLaneBits(maskZ.z, 0xFFFFFFFFu); SetLaneBits(maskZ.w, 0);
    AIVec4 maskW;
    SetLaneBits(maskW.x, 0); SetLaneBits(maskW.y, 0); SetLaneBits(maskW.z, 0); SetLaneBits(maskW.w, 0xFFFFFFFFu);

    AIVec4 xyzw_2 = ScaleBy2(xyzw);
    AIVec4 wwww = SplatW(xyzw);
    AIVec4 yzxw = SwizYZXW(xyzw);
    AIVec4 zxyw = SwizZXYW(xyzw);
    AIVec4 yzxw_2 = SwizYZXW(xyzw_2);
    AIVec4 zxyw_2 = SwizZXYW(xyzw_2);

    AIVec4 tmp0, tmp1, tmp2, tmp3, tmp4, tmp5;
    tmp0 = Madd(wwww, yzxw_2, zero);
    tmp1 = Nmsub(yzxw_2, yzxw, one);
    tmp2 = Madd(yzxw, xyzw_2, zero);
    tmp0 = Madd(zxyw, xyzw_2, tmp0);
    tmp1 = Nmsub(zxyw_2, zxyw, tmp1);
    tmp2 = Nmsub(wwww, zxyw_2, tmp2);

    tmp3 = Vec4_Select(maskX, tmp0.lanes, tmp1.lanes);
    tmp4 = Vec4_Select(maskX, tmp1.lanes, tmp2.lanes);
    tmp5 = Vec4_Select(maskX, tmp2.lanes, tmp0.lanes);

    StoreRow(row0, Vec4_Select(maskW, Vec4_Select(maskZ, tmp3.lanes, tmp2.lanes).lanes, zero.lanes));
    StoreRow(row1, Vec4_Select(maskW, Vec4_Select(maskZ, tmp4.lanes, tmp0.lanes).lanes, zero.lanes));
    StoreRow(row2, Vec4_Select(maskW, Vec4_Select(maskZ, tmp5.lanes, tmp1.lanes).lanes, zero.lanes));
    StoreRow(row3, Vec4_Select(maskW, translation->lanes, one.lanes));
}

// FUNCTION: DRIVER 0x004086C0
Vec4Ex Vec4Ex::SplatComponent(int idx) const {
    float v = (&x)[idx];
    Vec4Ex tmp;
    tmp.x = v;
    tmp.y = v;
    tmp.z = v;
    tmp.w = v;
    Vec4Ex out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x00408F70
Vec4Ex Mat44Ex::TransformVec4(const Vec4Ex &v) const {
    return Vec4Ex_Add(
        Vec4Ex_Add(
            Vec4Ex_Add(
                Vec4Ex_Mul(row0, Vec4Ex_SplatIdx(v, 0)),
                Vec4Ex_Mul(row1, Vec4Ex_SplatIdx(v, 1))),
            Vec4Ex_Mul(row2, Vec4Ex_SplatIdx(v, 2))),
        Vec4Ex_Mul(row3, Vec4Ex_SplatIdx(v, 3)));
}

// FUNCTION: DRIVER 0x0040A4F0
void AIMat44::SetIdentity() {
    row0 = Vec4(1.0f, 0.0f, 0.0f, 0.0f);
    row1 = Vec4(0.0f, 1.0f, 0.0f, 0.0f);
    row2 = Vec4(0.0f, 0.0f, 1.0f, 0.0f);
    row3 = Vec4(0.0f, 0.0f, 0.0f, 1.0f);
}

// FUNCTION: DRIVER 0x0040A750
const char * __cdecl debugOptions_versionString() {
    return "Alpha - Nov 14 2011 - 09:01:11";
}

// FUNCTION: DRIVER 0x0040B110
float __cdecl Math_FastSin(float angle) {
    float x = static_cast<float>(fabs(angle + 1.5707963705062866f));
    int turns = static_cast<int>(x * 0.15915493667125702f);
    float reduced = x - static_cast<float>(turns) * 6.2831854820251465f - 3.1415927410125732f;
    float x2 = reduced * reduced;
    float x4 = x2 * x2;
    return (x4 * x4) * ((2.4801587642286904e-05f - x2 * 2.755731998149713e-07f)
            + x4 * (2.0876755879584152e-09f - x2 * 1.147074536050896e-11f))
        + (x4 * (0.0416666679084301f - x2 * 0.0013888889225199819f)
            + (1.0f - x2 * 0.5f));
}

// FUNCTION: DRIVER 0x0040B490
void Vec4Ex::QuatMultiply(Vec4Ex *out, const Vec4Ex *rhs) const {
    Vec4Ex a = *this;
    Vec4Ex b = *rhs;
    Vec4Ex t0 = Vec4Ex_Mul(Vec4Ex_SplatIdx(a, 3), b);
    Vec4Ex bw = Vec4Ex_SplatIdx(b, 3);
    Vec4Ex t1 = Vec4Ex_Add(Vec4Ex_Mul(bw, a), t0);
    Vec4Ex t2 = Vec4Ex_Add(
        Vec4Ex_Mul(Vec4Ex_MakeXZYW(b.z, b.y, a.z, a.w), Vec4Ex_Make(a.y, b.x, a.x, bw.w)),
        t1);
    Vec4Ex xyz = Vec4Ex_Nmsub(
        Vec4Ex_Make(b.y, b.z, a.y, b.z),
        Vec4Ex_Make(a.z, a.x, b.x, a.z),
        t2);
    Vec4Ex wz = Vec4Ex_Nmsub(Vec4Ex_SplatIdx(b, 2), Vec4Ex_SplatIdx(a, 2), Vec4Ex_Mul(bw, a));
    Vec4Ex wxy = Vec4Ex_Add(
        Vec4Ex_Mul(Vec4Ex_SplatIdx(b, 0), Vec4Ex_SplatIdx(a, 0)),
        Vec4Ex_Mul(Vec4Ex_SplatIdx(b, 1), Vec4Ex_SplatIdx(a, 1)));
    Vec4Ex wv = Vec4Ex_Sub(wz, wxy);
    *out = Vec4Ex_Make(xyz.x, xyz.y, xyz.z, wv.w);
}

// FUNCTION: DRIVER 0x0040B630
void __cdecl Vec4_MakeZero(Vec4f *out) {
    Vec4f zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    zero.w = 0.0f;
    *out = zero;
}

// FUNCTION: DRIVER 0x0087E5A0
void Vec4MaskOps::MaskKeepX() {
    AIVec4 mask;
    mask.u[1] = 0u;
    mask.u[2] = 0u;
    mask.u[3] = 0u;
    AIVec4 zero(0.0f, 0.0f, 0.0f, 0.0f);
    mask.u[0] = 0xFFFFFFFFu;
    static_cast<AIVec4 &>(*this) = Vec4_Select(mask, lanes, zero.lanes);
}

// FUNCTION: DRIVER 0x005C2840
float __cdecl Math_EaseInOutPow(float t, uint32_t exponent) {
    if (t < 0.5f) {
        float result = 1.0f;
        t *= 2.0f;
        for (; exponent; exponent >>= 1) {
            if (exponent & 1) result *= t;
            t *= t;
        }
        return result * 0.5f;
    }
    float x = (1.0f - t) * 2.0f;
    float result = 1.0f;
    for (; exponent; exponent >>= 1) {
        if (exponent & 1) result *= x;
        x *= x;
    }
    return 1.0f - result * 0.5f;
}

// FUNCTION: DRIVER 0x004209E0
Mat44fEx * __cdecl Mat4_ConstructFromQuatAndTranslation(Mat44fEx *out, const Vec4f *q, const AIVec4 *t) {
    out->FromQuatAndTranslation(q, t);
    return out;
}

// FUNCTION: DRIVER 0x005CADF0
IndexedScaleVector *IndexedScaleVector::ScaleByIndexedFloatRef(IndexedScaleVector *out,
                                                            const IndexedVectorLane *ref) const {
    FloatLanes copy = *ref->value;
    float value = copy.values[ref->index];
    IndexedScaleVector temp;
    temp.x = x * value;
    temp.y = y * value;
    temp.z = z * value;
    temp.w = w * value;
    *out = temp;
    return out;
}

// FUNCTION: DRIVER 0x0040F390
AIVec4 __cdecl Vec4_CmpLtMask(const Vec4f &a, const Vec4f &b) {
    AIVec4 r;
    r.u[0] = b.x > a.x ? 0xffffffffu : 0;
    r.u[1] = b.y > a.y ? 0xffffffffu : 0;
    r.u[2] = b.z > a.z ? 0xffffffffu : 0;
    r.u[3] = b.w > a.w ? 0xffffffffu : 0;
    return r;
}

// FUNCTION: DRIVER 0x0040F400
AIVec4 __cdecl Vec4_CmpGtMask(const Vec4f &a, const Vec4f &b) {
    AIVec4 r;
    r.u[0] = a.x > b.x ? 0xffffffffu : 0;
    r.u[1] = a.y > b.y ? 0xffffffffu : 0;
    r.u[2] = a.z > b.z ? 0xffffffffu : 0;
    r.u[3] = a.w > b.w ? 0xffffffffu : 0;
    return r;
}

// FUNCTION: DRIVER 0x0040F4F0
bool __cdecl Vec4_AllLt(const Vec4f &a, const Vec4f &b) {
    int x = b.x > a.x ? -1 : 0;
    int y = b.y > a.y ? -1 : 0;
    int z = b.z > a.z ? -1 : 0;
    int w = b.w > a.w ? -1 : 0;
    return x && y && z && w;
}

// FUNCTION: DRIVER 0x0040F560
bool __cdecl Vec4_AllGt(const Vec4f &a, const Vec4f &b) {
    int x = a.x > b.x ? -1 : 0;
    int y = a.y > b.y ? -1 : 0;
    int z = a.z > b.z ? -1 : 0;
    int w = a.w > b.w ? -1 : 0;
    return x && y && z && w;
}

// FUNCTION: DRIVER 0x0040F650
bool Vec4f::AllGreater(const Vec4f &b) const {
    int a = x > b.x ? -1 : 0;
    int c = y > b.y ? -1 : 0;
    int d = z > b.z ? -1 : 0;
    int e = w > b.w ? -1 : 0;
    return a && c && d && e;
}

// FUNCTION: DRIVER 0x0040F310
Vec4f __cdecl Vec4_AddAssignReturnStatic(Vec4f &a, const Vec4f &b) {
    Vec4f result = {a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w};
    a = result;
    return a;
}

// FUNCTION: DRIVER 0x0040F5D0
Vec4f Vec4f::AddAssignReturn(const Vec4f &b) {
    Vec4f result = {b.x + x, b.y + y, b.z + z, b.w + w};
    *this = result;
    return *this;
}
