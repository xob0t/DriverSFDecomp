#include "zap/ZapMathSettingsLeaves.h"

static inline Vec4f Vec4Sub(const Vec4f &a, const Vec4f &b) {
    Vec4f r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    r.w = a.w - b.w;
    return r;
}

static inline Vec4f Vec4Add(const Vec4f &a, const Vec4f &b) {
    Vec4f r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    r.w = a.w + b.w;
    return r;
}

static inline Vec4f Vec4Scale(const Vec4f &a, float s) {
    Vec4f r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    r.w = a.w * s;
    return r;
}

// FUNCTION: DRIVER 0x007BDC90
float __stdcall ZapSpawn_ComputeClosestApproachDistSq(
    const Vec4f *posA,
    const Vec4f *velA,
    const Vec4f *posB,
    const Vec4f *velB,
    float maxTime) {
    Vec4f dv = Vec4Sub(*velA, *velB);
    float dvLenSq = dv.x * dv.x + dv.w * dv.w;
    dvLenSq += dv.y * dv.y;
    dvLenSq += dv.z * dv.z;
    if (dvLenSq < 1e-8) {
        return 0.0f;
    }

    Vec4f dp = Vec4Sub(*posA, *posB);
    float dot = dp.x * dv.x + dp.w * dv.w;
    dot += dp.y * dv.y;
    dot += dp.z * dv.z;
    float t = -dot;
    t /= dvLenSq;
    if (t < 0.0f) {
        t = 0.0f;
    }
    if (t > maxTime) {
        return 500.0f;
    }

    Vec4f pa = Vec4Add(*posA, Vec4Scale(*velA, t));
    Vec4f pb = Vec4Add(*posB, Vec4Scale(*velB, t));
    Vec4f diff = Vec4Sub(pa, pb);
    float volatile out = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
    return out;
}

static inline Vec4f &CopyLineVec4(Vec4f &dst, const LineQueryVec4 &o) {
    memcpy(&dst, &o, sizeof(Vec4f));
    return dst;
}

// FUNCTION: DRIVER 0x007C1580
void LineSegmentQuery::Init() {
    CopyLineVec4(m_segStart, LineQueryVec4(0.0f, 0.0f, 0.0f, 1.0f));
    CopyLineVec4(m_segEnd, LineQueryVec4(0.0f, 0.0f, 0.0f, 1.0f));
    CopyLineVec4(m_queryPoint, LineQueryVec4(0.0f, 0.0f, 0.0f, 1.0f));
    CopyLineVec4(m_closestPoint, LineQueryVec4(0.0f, 0.0f, 0.0f, 1.0f));
    CopyLineVec4(m_segDelta, LineQueryVec4(0.0f, 0.0f, 0.0f, 0.0f));
    CopyLineVec4(m_clampedT, LineQueryVec4(FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX));
    CopyLineVec4(m_offsetToPoint, LineQueryVec4(0.0f, 0.0f, 0.0f, 0.0f));
    m_distSq = 0.0f;
}

// FUNCTION: DRIVER 0x007C6550
AIVec4 *__cdecl ZapCamera_ComputeOrbitOffsetPoint(
    AIVec4 *outPos,
    const AIVec4 *center,
    float radius,
    float angleRad,
    float yOffset) {
    outPos->x = Math_FastSin(angleRad + 1.57079637f) * radius;
    outPos->y = yOffset;
    float *pz = &outPos->z;
    *pz = Math_FastSin(angleRad) * radius;
    AIVec4 sum = *center + *outPos;
    memcpy(outPos, &sum, sizeof(AIVec4));
    outPos->lanes.SetWFromSelectMask();
    return outPos;
}

// FUNCTION: DRIVER 0x007CD320
ZapSettings::ZapSettings()
    : m_param320(0.01f),
      m_param324(0.82f),
      m_param328(0.1f),
      m_param32C(0.002f),
      m_param330(0.5f),
      m_param334(1.0f),
      m_param338(40.0f),
      m_param33C(0.0f),
      m_param340(0.0f),
      m_param344(0.0f),
      m_param348(0.0f),
      m_param34C(0.0f),
      m_param350(0.0f),
      m_param358(0.0f),
      m_param35C(0.0f),
      m_leaveLevel0Param(1.0f),
      m_param364(0.5f),
      m_angleRateClamp(2.0e9f) {
}
