#include "ai/AiSmallLeaves.h"
#include "ai/AiGridPathLeaves.h"
#include "ai/AiMathVec4Leaves.h"
#include <intrin.h>

// FUNCTION: DRIVER 0x0040FA70
void AIVehicleController::SetTacticalAction(float duration) {
    if (m_drivingParams.m_accidentProbability != 0.0f) {
        m_navState.m_tacticalActionTimer = duration;
    }
}

// FUNCTION: DRIVER 0x0044CDC0
int32_t AIRoute::GetNodeCount() const {
    return static_cast<int32_t>(m_nodeCount);
}

// FUNCTION: DRIVER 0x0042A6C0
int32_t AIGroupTakedownParams::HasActiveRole() const {
    if (static_cast<int32_t>(m_takedownMode) >= 0 && static_cast<int32_t>(m_takedownMode) <= 3) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0042C1F0
AIVec4 LowLevelAIPathContextView::ComputeTrailerPivotPos(
    const AIVec4 &parentPos,
    const AIVec4 &parentFwd,
    const AIVec4 &trailerFwd) const
{
    AIVec4 out;
    AIVec4 p = parentPos + parentFwd * m_parentHitchOffset;
    out = p - trailerFwd * m_trailerHitchOffset;
    return out;
}

// FUNCTION: DRIVER 0x0042C2D0
AIVec4 __stdcall AITrajectoryCandidate_GetWaypointDelta_Impl(
    int32_t stepIdx,
    const AIVec4 &pos,
    const AITrajectoryCandidateSet *candSet)
{
    const Vec4f &wp = candSet->m_targetWaypoints[stepIdx];
    AIVec4 out;
    out = AIVec4(wp.x - pos.x, wp.y - pos.y, wp.z - pos.z, wp.w - pos.w);
    return out;
}

// FUNCTION: DRIVER 0x00434BC0
AIManoeuvreCommandData::AIManoeuvreCommandData()
    : m_vec0()
    , m_vec1()
{
    m_f20 = 0.0f;
    m_f24 = 0.0f;
    m_f28 = 0.0f;
    m_b2C = 0;
    m_f30 = 0.0f;
    m_f34 = 0.0f;
    m_b38 = 0;
    m_b39 = 0;
    m_b3A = 0;
    m_b3B = 0;
    m_f3C = 0.0f;
}

// FUNCTION: DRIVER 0x00439D90
uint32_t AIGridMinHeap::SiftDown(uint32_t heapIdx) {
    uint32_t child = heapIdx * 2u + 1u;
    bool keepGoing = child < m_size;
    while (keepGoing) {
        uint32_t best = child;
        if (child + 1u < m_size &&
            m_priorities[m_entries[child].m_cellIdx] >= m_priorities[m_entries[child + 1u].m_cellIdx]) {
            best = child + 1u;
        }
        if (m_priorities[m_entries[best].m_cellIdx] < m_priorities[m_entries[heapIdx].m_cellIdx]) {
            AIGridHeapEntry childEntry = m_entries[best];
            AIGridHeapEntry curEntry = m_entries[heapIdx];
            m_entries[heapIdx] = childEntry;
            m_entries[best] = curEntry;
            if (m_tracker != 0) {
                m_tracker->m_nodeMeta[curEntry.m_cellIdx].m_heapPos = static_cast<uint16_t>(best);
                m_tracker->m_nodeMeta[m_entries[heapIdx].m_cellIdx].m_heapPos = static_cast<uint16_t>(heapIdx);
            }
            heapIdx = best;
            child = best * 2u + 1u;
            keepGoing = child < m_size;
        } else {
            keepGoing = false;
        }
    }
    return heapIdx;
}

// FUNCTION: DRIVER 0x0043D450
AIRoadCorridorBoundaryTemp::AIRoadCorridorBoundaryTemp() {
    m_vecs[0] = AIVec4(0.0f, 0.0f, 0.0f, 0.0f);
    m_vecs[1] = AIVec4(0.0f, 0.0f, 0.0f, 0.0f);
    m_vecs[2] = AIVec4(0.0f, 0.0f, 0.0f, 0.0f);
    m_vecs[3] = AIVec4(0.0f, 0.0f, 0.0f, 0.0f);
    m_vecs[4] = AIVec4(0.0f, 0.0f, 0.0f, 0.0f);
    m_count = 0;
}

// FUNCTION: DRIVER 0x0043D5E0 SIZE 0x98
uint32_t __stdcall AIRoadCorridor_ClassifyLaneZone_Impl(
    int32_t laneKind,
    uint8_t laneFlags,
    bool8_t isLeftSide,
    bool8_t isReversedDir,
    bool8_t hasDrivableLane,
    bool8_t isMedianBetweenDrivable)
{
    switch (laneKind) {
    case 2:
        return (isReversedDir == 0) ? 1u : 0u;
    case 3:
        return (isLeftSide != 0) ? 5u : 2u;
    case 0:
        if (hasDrivableLane != 0) {
            if ((laneFlags & 2u) != 0) {
                return (isLeftSide != 0) ? 10u : 9u;
            }
            if (isMedianBetweenDrivable != 0) {
                return 4u;
            }
            return (isLeftSide != 0) ? 7u : 6u;
        }
        return 6u;
    case 1:
        return (isReversedDir != 0) ? 1u : 0u;
    default:
        return 13u;
    }
}

// FUNCTION: DRIVER 0x00449290
GroundProbeResult::GroundProbeResult() {
    m_normal = AIVec4(0.0f, 1.0f, 0.0f, 0.0f);
    m_f10 = 0.0f;
    m_f14 = -500.0f;
    m_f18 = -500.0f;
    m_u1C = 0;
    m_u20 = 0;
}

static inline AIVec4 Vec4_SplatScalar(float s) {
    return AIVec4(s, s, s, s);
}

static inline AIVec4 Vec4_MinVal(const AIVec4 &a, const AIVec4 &b) {
    AIVec4 r;
    r.x = (a.x < b.x) ? a.x : b.x;
    r.y = (a.y < b.y) ? a.y : b.y;
    r.z = (a.z < b.z) ? a.z : b.z;
    r.w = (a.w < b.w) ? a.w : b.w;
    return r;
}

static inline AIVec4 Vec4_MaxVal(const AIVec4 &a, const AIVec4 &b) {
    AIVec4 r;
    r.x = (a.x > b.x) ? a.x : b.x;
    r.y = (a.y > b.y) ? a.y : b.y;
    r.z = (a.z > b.z) ? a.z : b.z;
    r.w = (a.w > b.w) ? a.w : b.w;
    return r;
}

static inline Vec4f Vec4f_Dot4Splat(const AIVec4 &a, const AIVec4 &b) {
    float d = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    Vec4f r;
    r.x = d;
    r.y = d;
    r.z = d;
    r.w = d;
    return r;
}

static inline Vec4f Vec4f_Rsqrt4(const Vec4f &v) {
    Vec4f r;
    r.x = 1.0f / sqrtf(v.x);
    r.y = 1.0f / sqrtf(v.y);
    r.z = 1.0f / sqrtf(v.z);
    r.w = 1.0f / sqrtf(v.w);
    return r;
}

static inline AIUint4 Vec4_MaskWord(const uint32_t *packedWord, const AIUint4 *laneMasks) {
    uint32_t w = *packedWord;
    AIUint4 r;
    r.x = laneMasks->x & w;
    r.y = laneMasks->y & w;
    r.z = laneMasks->z & w;
    r.w = laneMasks->w & w;
    return r;
}

// FUNCTION: DRIVER 0x0042BC80
void AIMathVec4::SetW(AIVec4 wSplat) {
    AIVec4 mask;
    mask.u[0] = 0;
    mask.u[1] = 0;
    mask.u[2] = 0;
    mask.u[3] = 0xFFFFFFFFu;
    *static_cast<AIVec4 *>(this) = Vec4_Select(mask, *this, wSplat);
}

// FUNCTION: DRIVER 0x0042BDA0
AIUint4 __cdecl Vec4_RoundToInt4_Impl(const AIVec4 &inVec) {
    AIUint4 out;
    out.x = static_cast<uint32_t>(inVec.x);
    out.y = static_cast<uint32_t>(inVec.y);
    out.z = static_cast<uint32_t>(inVec.z);
    out.w = static_cast<uint32_t>(inVec.w);
    return out;
}

// FUNCTION: DRIVER 0x0042BFE0
AIVec4 __stdcall Vec4_UnpackMaskedUintToFloat_Impl(const uint32_t *packedWord, const AIUint4 *laneMasks, uint32_t /*unusedArg*/) {
    AIUint4 masked = Vec4_MaskWord(packedWord, laneMasks);
    AIVec4 out;
    out.x = static_cast<float>(masked.x);
    out.y = static_cast<float>(masked.y);
    out.z = static_cast<float>(masked.z);
    out.w = static_cast<float>(masked.w);
    return out;
}

// FUNCTION: DRIVER 0x00434980
AIVec4 __cdecl Vec4_Clamp_Impl(const AIVec4 &val, const AIVec4 &minV, const AIVec4 &maxV) {
    AIVec4 hi = Vec4_MinVal(maxV, val);
    AIVec4 res = Vec4_MaxVal(minV, hi);
    AIVec4 out;
    out = res;
    return out;
}

// FUNCTION: DRIVER 0x00436080
float __cdecl Math_SignFloat_Impl(float x) {
    return (x < 0.0f) ? -1.0f : 1.0f;
}

// FUNCTION: DRIVER 0x004360B0
AIVec4 AIVec4ElementRef::AddSplat(const AIVec4ElementRef &other) const {
    float rhs = other.m_vec[other.m_index];
    AIVec4 out;
    out = Vec4_SplatScalar(m_vec[m_index]);
    out = AIVec4(out.x + rhs, out.y + rhs, out.z + rhs, out.w + rhs);
    return out;
}

// FUNCTION: DRIVER 0x00437480
void AIMathVec4::SetMax(const AIVec4 &a, const AIVec4 &b) {
    AIVec4 r;
    r.x = (a.x > b.x) ? a.x : b.x;
    r.y = (a.y > b.y) ? a.y : b.y;
    r.z = (a.z > b.z) ? a.z : b.z;
    r.w = (a.w > b.w) ? a.w : b.w;
    *static_cast<AIVec4 *>(this) = r;
}

// FUNCTION: DRIVER 0x00437520
void AIMathVec4::SetMin(const AIVec4 &a, const AIVec4 &b) {
    AIVec4 r;
    r.x = (a.x < b.x) ? a.x : b.x;
    r.y = (a.y < b.y) ? a.y : b.y;
    r.z = (a.z < b.z) ? a.z : b.z;
    r.w = (a.w < b.w) ? a.w : b.w;
    *static_cast<AIVec4 *>(this) = r;
}

// FUNCTION: DRIVER 0x004375C0
void AIMathMat44::TransposeUpper3x3(const AIMathMat44 &src) {
    float r0x = src.row0.x;
    float r2x = src.row2.x;
    float r0y = src.row0.y;
    float r2y = src.row2.y;
    float r0z = src.row0.z;
    float r2z = src.row2.z;
    Vec4 r1 = src.row1;
    _ReadWriteBarrier();
    row0 = Vec4(r0x, r1.x, r2x, src.row0.w);
    row1 = Vec4(r0y, r1.y, r2y, src.row1.w);
    row2 = Vec4(r0z, r1.z, r2z, src.row2.w);
    row3 = src.row3;
}

// FUNCTION: DRIVER 0x00437810
int32_t __cdecl Vec4_BitwiseEquals_Impl(const AIInt4 &a, const AIInt4 &b) {
    uint32_t ax = static_cast<uint32_t>(a.x);
    uint32_t ay = static_cast<uint32_t>(a.y);
    uint32_t az = static_cast<uint32_t>(a.z);
    uint32_t aw = static_cast<uint32_t>(a.w);
    _ReadWriteBarrier();
    uint32_t m0 = static_cast<uint32_t>((ax - static_cast<uint32_t>(b.x)) != 0) - 1u;
    uint32_t m1 = static_cast<uint32_t>((ay - static_cast<uint32_t>(b.y)) != 0) - 1u;
    uint32_t m2 = static_cast<uint32_t>((az - static_cast<uint32_t>(b.z)) != 0) - 1u;
    uint32_t m3 = static_cast<uint32_t>((aw - static_cast<uint32_t>(b.w)) != 0) - 1u;
    _ReadWriteBarrier();
    if (m0 != 0 && m1 != 0 && m2 != 0 && m3 != 0) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0043D560
AIVec4 AIMathVec4::NegateInto() const {
    AIVec4 out = *this;
    out = AIVec4(-out.x, -out.y, -out.z, -out.w);
    return out;
}

static inline Vec4f Vec4f_Dot3Splat(const AIVec4 &a, const AIVec4 &b) {
    float d = a.x * b.x + a.y * b.y + a.z * b.z;
    Vec4f r;
    r.x = d;
    r.y = d;
    r.z = d;
    r.w = d;
    return r;
}

// FUNCTION: DRIVER 0x00441390
int32_t AIMathVec4::IsLength3SqLessThanSq(float radius) const {
    return (Vec4f_Dot3Splat(*this, *this).x < radius * radius) ? 1 : 0;
}

// FUNCTION: DRIVER 0x00446D80
Vec4f * __cdecl Vec4_RotateY_Impl(Vec4f *outVec, const Vec4f *inVec, float yawRad) {
    Mat44fEx m;
    m.SetIdentity();
    float c = Math_FastSin(yawRad + 1.57079637f);
    float s = Math_FastSin(yawRad);
    m.row0.x = c;
    m.row2.z = c;
    m.row2.x = s;
    m.row0.z = -s;
    m.TransformVec4(reinterpret_cast<Vec4Ctor *>(outVec), reinterpret_cast<const Vec4Ctor *>(inVec));
    return outVec;
}

// FUNCTION: DRIVER 0x00448DB0
void AIMathMat44::SetRotationY(float angleRad) {
    SetIdentity();
    float c = Math_FastSin(angleRad + 1.57079637f);
    float s = Math_FastSin(angleRad);
    row0.x = c;
    row2.z = c;
    row2.x = s;
    row0.z = -s;
}

// FUNCTION: DRIVER 0x004491E0
AIVec4 AIVec4ElementRef::SubSplat(const AIVec4ElementRef &other) const {
    float rhs = other.m_vec[other.m_index];
    AIVec4 out;
    out = Vec4_SplatScalar(m_vec[m_index]);
    out = AIVec4(out.x - rhs, out.y - rhs, out.z - rhs, out.w - rhs);
    return out;
}

// FUNCTION: DRIVER 0x0044CBE0
AIVec4 AIMathVec4::Normalize4() const {
    Vec4f lenSq = Vec4f_Dot4Splat(*this, *this);
    Vec4f invLen = Vec4f_Rsqrt4(lenSq);
    AIVec4 out;
    out = AIVec4(x * invLen.x, y * invLen.y, z * invLen.z, w * invLen.w);
    return out;
}

// FUNCTION: DRIVER 0x0045E3F0
float __cdecl FastMath_Acos(float x) {
    if (x < 0.0f) {
        float ax = -x;
        float s = sqrtf(1.0f - ax);
        float p = (((ax * -0.0187293f) + 0.074261f) * ax - 0.2121144f) * ax + 1.5707288f;
        return 3.14159265f - p * s;
    }
    float s = sqrtf(1.0f - x);
    float p = (((x * -0.0187293f) + 0.074261f) * x - 0.2121144f) * x + 1.5707288f;
    return p * s;
}

// FUNCTION: DRIVER 0x00462A20
void TrafficSplineTarget::SetTransform(const Mat44f *mat4) {
    m_transform = *mat4;
}
