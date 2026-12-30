#include "common/CoreMathBandLeaves.h"

// Linker aliases binding ABI-identical callees to existing canonical symbols:
// 0x0073B4A0: PinnedRoadMap::AllocPairNode16 (decomp/include/minimap/TrafficRoadSelector.h, matched in 000F07CB)
#pragma comment(linker, "/alternatename:?AllocPairNode16@RoadAtlasHashMap@@QAEPAURoadAtlasHashNode@@PBURoadAtlasHashPair@@@Z=?AllocPairNode16@PinnedRoadMap@@QAEPAUPinnedRoadNode@@PBUPinnedRoadPair@@@Z")
// 0x0040B490: Vec4Ex::QuatMultiply (decomp/include/render/Vec4Ex.h, matched in 000F07C4; physically leaves eax = out sret)
#pragma comment(linker, "/alternatename:?QuatMultiplyPtr@CoreVec4@@QBEPAU1@PAU1@PBU1@@Z=?QuatMultiply@Vec4Ex@@QBEXPAU1@PBU1@@Z")

namespace {

static __forceinline CoreVec4 MakeRaw(float x, float y, float z, float w) {
    CoreVec4 r;
    r.x = x;
    r.y = y;
    r.z = z;
    r.w = w;
    return r;
}

static __forceinline CoreVec4 MulRaw(const CoreVec4 &a, const CoreVec4 &b) {
    return MakeRaw(a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w);
}

static __forceinline CoreVec4 RsqrtRaw(const CoreVec4 &v) {
    CoreVec4 r;
    r.x = 1.0f / sqrtf(v.x);
    r.y = 1.0f / sqrtf(v.y);
    r.z = 1.0f / sqrtf(v.z);
    r.w = 1.0f / sqrtf(v.w);
    return r;
}

static __forceinline CoreVec4 SplatRaw(float s) {
    return MakeRaw(s, s, s, s);
}

static __forceinline void SetXYZRaw(CoreVec4 &dst, float vx, float vy, float vz) {
    dst = MakeRaw(vx, vy, vz, dst.w);
}

} // namespace

// FUNCTION: DRIVER 0x004083E0
float __cdecl Math_FastAtan(float x) {
    float sign = 1.0f;
    if (x < 0.0f) {
        x = static_cast<float>(fabs(x));
        sign = -1.0f;
    }
    float u = x;
    if (x > 1.0f) {
        u = 1.0f / x;
    }
    float res = u / (u * u * 0.28f + 1.0f);
    if (x > 1.0f) {
        res = 1.57079637f - res;
    }
    return res * sign;
}

// FUNCTION: DRIVER 0x00408520
float __cdecl Math_FastAcosNonNeg(float x) {
    float root = sqrtf(1.0f - x);
    float r = -0.0187293f;
    r = r * x;
    r += 0.074261f;
    r = r * x;
    r -= 0.2121144f;
    r = r * x;
    r += 1.5707288f;
    return r * root;
}

// FUNCTION: DRIVER 0x00408550
float __cdecl Math_FastAsin(float x) {
    if (x < 0.0f) {
        return -(1.57079637f - Math_FastAcosNonNeg(-x));
    }
    return 1.57079637f - Math_FastAcosNonNeg(x);
}

// FUNCTION: DRIVER 0x00408660
CoreVec4 __cdecl Vec4_SplatScalar(float value) {
    CoreVec4 tmp;
    tmp.x = value;
    tmp.y = value;
    tmp.z = value;
    tmp.w = value;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x004086B0
CoreVec4ComponentRef CoreVec4::MakeComponentRef(int32_t component_idx) {
    return CoreVec4ComponentRef(this, component_idx);
}

// FUNCTION: DRIVER 0x00408710
void CoreVec4::Set(float vx, float vy, float vz, float vw) {
    CoreVec4 tmp;
    tmp.x = vx;
    tmp.y = vy;
    tmp.z = vz;
    tmp.w = vw;
    *this = tmp;
}

// FUNCTION: DRIVER 0x00408770
CoreVec4 CoreVec4::SplatX() const {
    float v = x;
    CoreVec4 tmp;
    tmp.x = v;
    tmp.y = v;
    tmp.z = v;
    tmp.w = v;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x004087C0
CoreVec4 CoreVec4::SplatY() const {
    float v = y;
    CoreVec4 tmp;
    tmp.x = v;
    tmp.y = v;
    tmp.z = v;
    tmp.w = v;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x00408810
CoreVec4 CoreVec4::SplatZ() const {
    float v = z;
    CoreVec4 tmp;
    tmp.x = v;
    tmp.y = v;
    tmp.z = v;
    tmp.w = v;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x00408860
CoreVec4 CoreVec4::Dot4Splat(const CoreVec4 &rhs) const {
    float d = rhs.w * w + rhs.z * z + rhs.y * y + rhs.x * x;
    CoreVec4 tmp;
    tmp.x = d;
    tmp.y = d;
    tmp.z = d;
    tmp.w = d;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x004088E0
CoreVec4 &CoreVec4::operator*=(const CoreVec4 &rhs) {
    CoreVec4 tmp;
    tmp.x = rhs.x * x;
    tmp.y = rhs.y * y;
    tmp.z = rhs.z * z;
    tmp.w = rhs.w * w;
    *this = tmp;
    return *this;
}

// FUNCTION: DRIVER 0x00408950
CoreVec4 &CoreVec4::operator+=(const CoreVec4 &rhs) {
    CoreVec4 tmp;
    tmp.x = rhs.x + x;
    tmp.y = rhs.y + y;
    tmp.z = rhs.z + z;
    tmp.w = rhs.w + w;
    *this = tmp;
    return *this;
}

// FUNCTION: DRIVER 0x004089C0
CoreVec4 &CoreVec4::operator/=(float scalar) {
    float inv = 1.0f / scalar;
    CoreVec4 tmp;
    tmp.x = x * inv;
    tmp.y = y * inv;
    tmp.z = z * inv;
    tmp.w = w * inv;
    *this = tmp;
    return *this;
}

// FUNCTION: DRIVER 0x00408A30
CoreVec4 CoreVec4::Mul(const CoreVec4 &rhs) const {
    CoreVec4 tmp;
    tmp.x = rhs.x * x;
    tmp.y = rhs.y * y;
    tmp.z = rhs.z * z;
    tmp.w = rhs.w * w;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x00408AA0
CoreVec4 CoreVec4::operator+(const CoreVec4 &rhs) const {
    CoreVec4 tmp;
    tmp.x = rhs.x + x;
    tmp.y = rhs.y + y;
    tmp.z = rhs.z + z;
    tmp.w = rhs.w + w;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x00408B10
CoreVec4 CoreVec4::operator-(const CoreVec4 &rhs) const {
    CoreVec4 tmp;
    tmp.x = x - rhs.x;
    tmp.y = y - rhs.y;
    tmp.z = z - rhs.z;
    tmp.w = w - rhs.w;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x00408B80
CoreVec4 CoreVec4::operator*(float scalar) const {
    CoreVec4 tmp;
    tmp.x = x * scalar;
    tmp.y = y * scalar;
    tmp.z = z * scalar;
    tmp.w = w * scalar;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x00408BF0
CoreVec4 CoreVec4::MulAlt(const CoreVec4 &rhs) const {
    CoreVec4 r = rhs;
    CoreVec4 tmp;
    tmp.x = x * r.x;
    tmp.y = y * r.y;
    tmp.z = z * r.z;
    tmp.w = w * r.w;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x00408C80
float CoreVec4::Length() const {
    CoreVec4 tmp = SplatRaw(x * x + y * y + z * z + w * w);
    return sqrtf(tmp.x);
}

// FUNCTION: DRIVER 0x00408CD0
CoreVec4 __cdecl Vec4_ScaleStatic(float scalar, const CoreVec4 &vec) {
    CoreVec4 tmp;
    tmp.x = vec.x * scalar;
    tmp.y = vec.y * scalar;
    tmp.z = vec.z * scalar;
    tmp.w = vec.w * scalar;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x00408D40
CoreVec4 __cdecl Vec4_MulStatic(const CoreVec4 &lhs, const CoreVec4 &rhs) {
    CoreVec4 a = lhs;
    CoreVec4 tmp;
    tmp.x = rhs.x * a.x;
    tmp.y = rhs.y * a.y;
    tmp.z = rhs.z * a.z;
    tmp.w = rhs.w * a.w;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x004090E0
float __cdecl Math_MinFloat(float a, float b) {
    return (a < b) ? a : b;
}

// FUNCTION: DRIVER 0x00409110
float __cdecl Math_MaxFloat(float a, float b) {
    return (a > b) ? a : b;
}

// FUNCTION: DRIVER 0x0040A340
float __cdecl Math_ClampFloat(float val, float min_val, float max_val) {
    float clamped = (val > max_val) ? max_val : val;
    return (clamped < min_val) ? min_val : clamped;
}

// FUNCTION: DRIVER 0x0040A380
CoreVec4 __cdecl Vec4_Make(float x, float y, float z, float w) {
    CoreVec4 tmp;
    tmp.x = x;
    tmp.y = y;
    tmp.z = z;
    tmp.w = w;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x0040A3E0
CoreVec4 __cdecl Vec4_MakeUnitY() {
    CoreVec4 tmp;
    tmp.x = 0.0f;
    tmp.y = 1.0f;
    tmp.z = 0.0f;
    tmp.w = 0.0f;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x0040A430
CoreVec4 __cdecl Vec4_MakeUnitZ() {
    CoreVec4 tmp;
    tmp.x = 0.0f;
    tmp.y = 0.0f;
    tmp.z = 1.0f;
    tmp.w = 0.0f;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x0040B1C0
CoreVec4 __cdecl Vec4_RecipSqrt(const CoreVec4 &v) {
    CoreVec4 r;
    r.x = 1.0f / sqrtf(v.x);
    r.y = 1.0f / sqrtf(v.y);
    r.z = 1.0f / sqrtf(v.z);
    r.w = 1.0f / sqrtf(v.w);
    return r;
}

// FUNCTION: DRIVER 0x0040B200
CoreVec4 CoreVec4::operator/(const CoreVec4 &rhs) const {
    CoreVec4 r = *this;
    CoreVec4 tmp;
    tmp.x = r.x / rhs.x;
    tmp.y = r.y / rhs.y;
    tmp.z = r.z / rhs.z;
    tmp.w = r.w / rhs.w;
    r = tmp;
    return r;
}

// FUNCTION: DRIVER 0x0040B290
void CoreVec4::Zero() {
    CoreVec4 tmp;
    tmp.x = 0.0f;
    tmp.y = 0.0f;
    tmp.z = 0.0f;
    tmp.w = 0.0f;
    *this = tmp;
}

// FUNCTION: DRIVER 0x0040B2D0
CoreVec4 CoreVec4::Dot3Splat(const CoreVec4 &rhs) const {
    float d = rhs.z * z + rhs.y * y + rhs.x * x;
    CoreVec4 tmp;
    tmp.x = d;
    tmp.y = d;
    tmp.z = d;
    tmp.w = d;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x0040B340
CoreVec4 &CoreVec4::operator*=(float scalar) {
    CoreVec4 tmp;
    tmp.x = x * scalar;
    tmp.y = y * scalar;
    tmp.z = z * scalar;
    tmp.w = w * scalar;
    *this = tmp;
    return *this;
}

// FUNCTION: DRIVER 0x0040B3B0
CoreVec4 CoreVec4::operator/(float scalar) const {
    float inv = 1.0f / scalar;
    CoreVec4 tmp;
    tmp.x = x * inv;
    tmp.y = y * inv;
    tmp.z = z * inv;
    tmp.w = w * inv;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x0040B420
CoreVec4 CoreVec4::operator-() const {
    CoreVec4 tmp;
    tmp.x = -x;
    tmp.y = -y;
    tmp.z = -z;
    tmp.w = -w;
    CoreVec4 out;
    out = tmp;
    return out;
}

// FUNCTION: DRIVER 0x0040B760
void CoreVec4Norm::Normalize3Into(const CoreVec4 *src) {
    float d = src->x * src->x + src->y * src->y + src->z * src->z;
    CoreVec4 lenSq = SplatRaw(d);
    CoreVec4 invLen = RsqrtRaw(lenSq);
    CoreVec4 res = MulRaw(*src, invLen);
    memcpy(this, &res, sizeof(res));
    SetWZeroFromSelect();
}

// FUNCTION: DRIVER 0x0040B810
void CoreVec4::SetPoint3(float vx, float vy, float vz) {
    CoreVec4 tmp;
    tmp.x = vx;
    tmp.y = vy;
    tmp.z = vz;
    tmp.w = 1.0f;
    *this = tmp;
}


