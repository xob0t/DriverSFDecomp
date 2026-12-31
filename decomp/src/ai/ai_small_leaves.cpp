#include "ai/AiBehaviourTreeLeaves.h"
#include "ai/AIBarrierSegment.h"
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
    *static_cast<AIVec4 *>(this) = Vec4_Select(mask, lanes, wSplat.lanes);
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

// FUNCTION: DRIVER 0x004195F0
AIBarrierSegment &AIBarrierSegment::operator=(const AIBarrierSegment &rhs) {
    m_pointA = rhs.m_pointA;
    m_pointB = rhs.m_pointB;
    m_extra[0] = rhs.m_extra[0];
    m_extra[1] = rhs.m_extra[1];
    m_extra[2] = rhs.m_extra[2];
    m_extra[3] = rhs.m_extra[3];
    m_spatialCellId = rhs.m_spatialCellId;
    m_rayIntersectT = rhs.m_rayIntersectT;
    return *this;
}

// FUNCTION: DRIVER 0x0046BB00
void AIBTCondition::InitControllerPtr46BB00(AIVehicleController *p) {
    controller = p;
}

// FUNCTION: DRIVER 0x0046BDC0
void AIBTCondition::InitIsNearEndOfRoute(AIVehicleController *p) {
    controller = p;
}

// FUNCTION: DRIVER 0x0046BFE0
void AIBTCondition::InitNotPastStopTarget(AIVehicleController *p) {
    controller = p;
}

// FUNCTION: DRIVER 0x0046C2A0
void AIBTCondition::InitOnRouteWithinRoadWidth(AIVehicleController *p) {
    controller = p;
}

// FUNCTION: DRIVER 0x0046C640
void AIBTCondOffRoute::InitIsOffRouteOrWrongWay(AIVehicleController *p) {
    controller = p;
}

// FUNCTION: DRIVER 0x0046D000
void AIBTCondition::InitIsOutsideRoadBounds(AIVehicleController *p) {
    controller = p;
}

// FUNCTION: DRIVER 0x0046D840
void AIBTCondition::InitControllerPtr54(AIVehicleController *p) {
    controller = p;
}

// FUNCTION: DRIVER 0x0046D8D0
void AIBTCondition::InitControllerPtr46D8D0(AIVehicleController *p) {
    controller = p;
}

// FUNCTION: DRIVER 0x0046D950
void AIBTCondition::InitWithinStopRadius(AIVehicleController *p) {
    controller = p;
}

// FUNCTION: DRIVER 0x0046C200
void AIBTCondFlagMask::InitFlagMask(AIVehicleController *p, uint32_t v) {
    controller = p;
    flagMask = v;
}

// FUNCTION: DRIVER 0x0046D290
void AIBTCondRouteTail::InitTargetPastRouteTail(AIVehicleController *p, int v) {
    controller = p;
    tailOffset = v;
}

// FUNCTION: DRIVER 0x0046D6E0
void AIBTCondRouteTail::InitIsRouteTailNodeValid(AIVehicleController *p, int v) {
    controller = p;
    tailOffset = v;
}

// FUNCTION: DRIVER 0x0046D1C0
void AIBTCondRouteCount::Init(AIVehicleController *p, uint8_t v) {
    controller = p;
    minNodes = v;
}

// FUNCTION: DRIVER 0x00466E70
bool8_t AIBTNode::Start() {
    isActive = 1;
    ownerTree->currentNode = this;
    return true;
}

// FUNCTION: DRIVER 0x00466E80
bool8_t AIBTNode::Stop() {
    AIBTNode *p = parent;
    isActive = 0;
    ownerTree->currentNode = p;
    return true;
}

// FUNCTION: DRIVER 0x00444730
uint32_t __cdecl AIManoeuvre_AlwaysTrue() {
    return 1;
}

// FUNCTION: DRIVER 0x0044C710
void AIVehiclePredictionTask::Deactivate() {
    if (m_active) {
        m_active = 0;
    }
}

// FUNCTION: DRIVER 0x0044C9F0
AIVehiclePredictionTask::~AIVehiclePredictionTask() {
    Deactivate();
}

// FUNCTION: DRIVER 0x00452480
void AIRouteTransition::Reset() {
    m_segmentCount = 0;
}

// FUNCTION: DRIVER 0x004663B0
bool AIBTTree::HasNoRootNode() const {
    return rootNode == 0;
}

// FUNCTION: DRIVER 0x004722F0
void AIGroupFollowController::Init(AIVehicleGroup *group) {
    m_owner = group;
    m_params.m_resortTimer = 2.0f;
}

// FUNCTION: DRIVER 0x00472340
void AIGroupFollowController::SetParams(const AIGroupFollowParams *params, bool8_t includeTimer) {
    if (includeTimer) {
        m_params = *params;
    } else {
        m_params.m_baseFollowDistance = params->m_baseFollowDistance;
    }
}

// FUNCTION: DRIVER 0x00472480
void AIGroupTakedownController::Init(AIVehicleGroup *group) {
    m_owner = group;
}

// FUNCTION: DRIVER 0x004757C0
float AIDynamicPathPlanner::SampleDistanceAtTime(float time) const {
    uint32_t index = static_cast<uint32_t>(time * 20.0f);
    if (index >= 39) index = 38;
    float fraction = 20.0f * (time - static_cast<float>(index) * 0.05f);
    return (1.0f - fraction) * m_distLut[index] + m_distLut[index + 1] * fraction;
}

// FUNCTION: DRIVER 0x004758F0
float AIDynamicPathPlanner::SampleTimeAtDistance(float dist) const {
    uint32_t hi = 39, lo = 0;
    do {
        uint32_t mid = (hi + lo) >> 1;
        if (dist < m_distLut[mid]) hi = mid;
        else lo = mid;
    } while (hi - lo > 1);
    float fraction;
    if (m_distLut[hi] - m_distLut[lo] < 0.0001f) {
        fraction = 0.0f;
    } else {
        fraction = (dist - m_distLut[lo]) / (m_distLut[hi] - m_distLut[lo]);
    }
    return (lo + fraction) * 0.05f;
}

// FUNCTION: DRIVER 0x004634A0
int32_t AIBTTree::Update(float dt) {
    if (!rootNode) return BT_FAILURE;
    BTStatus status = rootNode->Tick(dt);
    if (status != BT_RUNNING) {
        rootNode->Stop();
        currentNode = 0;
    }
    return status;
}

// FUNCTION: DRIVER 0x004634E0
bool8_t AIBTTree::Start() {
    AIBTNode *node = rootNode;
    bool started = false;
    if (node && node->isActive == static_cast<bool8_t>(started)) {
        node->Start();
        started = true;
    }
    return started;
}

// FUNCTION: DRIVER 0x00463520
void AIBTTree::Restart() {
    AIBTNode *node = rootNode;
    if (node && node->isActive) {
        node->Stop();
        rootNode->Start();
    }
}

// FUNCTION: DRIVER 0x00466E40
void AIBTNode::Shutdown() {
    if (isInitialized) {
        if (isActive) Stop();
        if (ownerTree->currentNode == this) ownerTree->currentNode = 0;
        parent = 0;
        ownerTree = 0;
        isInitialized = 0;
    }
}

// FUNCTION: DRIVER 0x00468230
BTStatus AIBTConditionalExecNode::Tick(float dt) {
    BTStatus status = BT_FAILURE;
    if (condition->Evaluate()) status = child->Tick(dt);
    return status;
}

// FUNCTION: DRIVER 0x00468CD0
BTStatus AIBTTimedLoopNode::Tick(float dt) {
    BTStatus status = BT_SUCCESS;
    if (remainingTime > 0.0f) {
        status = child->Tick(dt);
        if (status == BT_SUCCESS) {
            child->Stop();
            child->Start();
            status = BT_RUNNING;
        }
        remainingTime -= dt;
    }
    return status;
}

// FUNCTION: DRIVER 0x00468350
BTStatus AIBTConditionalLoopNode::Tick(float dt) {
    BTStatus status = BT_SUCCESS;
    if (forceOnce || (checkBeforeFirst && (!precheckFirstOnly || hasExecuted)) || condition->Evaluate()) {
        status = child->Tick(dt);
        if (condition->Evaluate() && status == BT_SUCCESS) {
            child->Stop();
            child->Start();
            status = BT_RUNNING;
            forceOnce = 0;
        }
        hasExecuted = 1;
    }
    return status;
}

// FUNCTION: DRIVER 0x004689C0
BTStatus AIBTSequenceWithFallback::Tick(float dt) {
    if (!fallbackActive) {
        if (primaryStarted) {
            if (!continueCondition->Evaluate()) {
                if (!fallbackActive) {
                    child->Stop();
                    fallbackChild->Start();
                    fallbackActive = 1;
                }
            } else {
                return child->Tick(dt);
            }
        } else {
            if (entryCondition->Evaluate()) {
                primaryStarted = 1;
                child->Start();
                return child->Tick(dt);
            }
            goto waiting;
        }
    }
    return fallbackChild->Tick(dt);
waiting:
    return BT_RUNNING;
}

// PC 1.04 route preset tables. Indexed reads in SetPreset use four distinct bases.
extern const float g_AIRouteDifficultyWeight2Lut[8] = { 250, 250, 250, 250, 250, 250, 250, 250 }; // 0x00DD68A4
extern const float g_AIRouteDifficultyWeight0Lut[8] = { 500, 500, 500, 500, 500, 500, 500, 500 }; // 0x00DD68C4
extern const float g_AIRouteDifficultyWeight3Lut[8] = { 250, 250, 250, 250, 250, 250, 250, 250 }; // 0x00DD68E4
extern const float g_AIRouteDifficultyWeight1Lut[8] = { 250, 250, 250, 250, 250, 250, 250, 250 }; // 0x00DD6904

// FUNCTION: DRIVER 0x00463550
uint32_t AIBTTree::IsRunning() const {
    return rootNode && rootNode->isActive ? 1 : 0;
}

// FUNCTION: DRIVER 0x00424460
void AIMathVec4::SetX(AIVec4 xSplat) {
    AIVec4 mask;
    mask.u[0] = 0xFFFFFFFFu;
    mask.u[1] = 0;
    mask.u[2] = 0;
    mask.u[3] = 0;
    *static_cast<AIVec4 *>(this) = Vec4_Select(mask, lanes, xSplat.lanes);
}

// FUNCTION: DRIVER 0x0041E410
void AIMathVec4::SetY(AIVec4 ySplat) {
    AIVec4 mask;
    mask.u[0] = 0;
    mask.u[1] = 0xFFFFFFFFu;
    mask.u[2] = 0;
    mask.u[3] = 0;
    *static_cast<AIVec4 *>(this) = Vec4_Select(mask, lanes, ySplat.lanes);
}

// FUNCTION: DRIVER 0x00419AC0
void AIMathVec4::SetZ(AIVec4 zSplat) {
    AIVec4 mask;
    mask.u[0] = 0;
    mask.u[1] = 0;
    mask.u[2] = 0xFFFFFFFFu;
    mask.u[3] = 0;
    *static_cast<AIVec4 *>(this) = Vec4_Select(mask, lanes, zSplat.lanes);
}

// FUNCTION: DRIVER 0x004178B0
AIVec4 AIMathVec4::SplatW() const {
    float value = w;
    AIVec4 result;
    result = AIVec4(value, value, value, value);
    return result;
}

// FUNCTION: DRIVER 0x0041E3B0
uint32_t AIMathVec4::IsLengthSqLessThan(float threshold) const {
    return Vec4f_Dot4Splat(*this, *this).x < threshold * threshold ? 1 : 0;
}

// FUNCTION: DRIVER 0x0046F990
bool AIVehicleGroup::ContainsGameVehicle(const GameVehicle *vehicle) const {
    const Link *end = &memberListSentinel;
    for (const Link *it = memberListSentinel.next; it != end; it = it->next) {
        if (static_cast<const Node *>(it)->controller->m_gameVehicle == vehicle) return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0046FCD0
void AIVehicleGroup::Clear() {
    for (Link *it = memberListSentinel.next; it != &memberListSentinel; it = it->next) {
        static_cast<Node *>(it)->controller->m_vehicleGroup = 0;
    }
    nodePoolFreeCount = 0;
    memberCount = 0;
    nodePoolHead = nodes;
    memberListSentinel.next = &memberListSentinel;
    memberListSentinel.prev = &memberListSentinel;
}

// FUNCTION: DRIVER 0x00428E00
SortRecordIterator<SortRecord12> __cdecl StlSort12_CopyBackward(
    SortRecordIterator<const SortRecord12> first, SortRecordIterator<const SortRecord12> last,
    SortRecordIterator<SortRecord12> dest) {
    while (first != last) *--dest = *--last;
    return dest;
}

// FUNCTION: DRIVER 0x0064E4B0
TrafficSplineSample *TrafficSplineSample::Init(const TrafficLaneTrack *track,
                                              const TrafficSplineIter *iter, const Vec4f *refPos) {
    m_track = track;
    m_iter = *iter;
    m_refPos = *refPos;
    return this;
}

// FUNCTION: DRIVER 0x00417900
void AIVec4::LengthSq3Splat(Vec4f *out) const {
    float n = x * x + y * y + z * z;
    Vec4f result = {n, n, n, n};
    *out = result;
}

// FUNCTION: DRIVER 0x00419A00
void __cdecl Vec4_Saturate(Vec4f *out, const Vec4f *v) {
    float x = v->x > 1 ? 1 : v->x;
    float y = v->y > 1 ? 1 : v->y;
    float z = v->z > 1 ? 1 : v->z;
    float w = v->w > 1 ? 1 : v->w;
    Vec4f result = {x < 0 ? 0 : x, y < 0 ? 0 : y, z < 0 ? 0 : z, w < 0 ? 0 : w};
    *out = result;
}

// FUNCTION: DRIVER 0x004249F0
void AIVehicleObstacleBuffer::SetCorridorClipPlanes(const Vec4f *a, const Vec4f *b,
        const Vec4f *c, const Vec4f *d, bool secondaryBox) {
    if (secondaryBox) {
        secondary[0] = *a;
        secondary[1] = *b;
        secondary[2] = *c;
        secondary[3] = *d;
    } else {
        primary[0] = *a;
        primary[1] = *b;
        primary[2] = *c;
        primary[3] = *d;
    }
}

// FUNCTION: DRIVER 0x00466C90
void ActiveLifeBTComposite::Shutdown() {
    if (isInitialized) {
        ClearChildren();
        AIBTNode::Shutdown();
    }
}

// FUNCTION: DRIVER 0x00472370
AIGroupFollowParams *AIGroupFollowController::GetParams() {
    return &m_params;
}

// FUNCTION: DRIVER 0x00472320
void AIGroupFollowController::OnMemberRemoved(AIVehicleController *) {
    m_params.m_resortTimer = 0.0f;
}

// FUNCTION: DRIVER 0x00472330
void AIGroupFollowController::OnMemberAdded(AIVehicleController *) {
    m_params.m_resortTimer = 0.0f;
}

// FUNCTION: DRIVER 0x00472510
AIGroupTakedownParams *AIGroupTakedownController::GetParams() {
    return &m_params;
}

// FUNCTION: DRIVER 0x0046F900
AIGroupFollowParams *AIVehicleGroup::GetFollowParams() {
    return m_followController.GetParams();
}

// FUNCTION: DRIVER 0x0046F910
AIGroupTakedownParams *AIVehicleGroup::GetTakedownParams() {
    return m_takedownController.GetParams();
}

// FUNCTION: DRIVER 0x00462A10 SIZE 4
Mat44f *TrafficSplineTarget::GetTransform() {
    return &m_transform;
}

// FUNCTION: DRIVER 0x00462A40 SIZE 4
Mat44f *TrafficSplineTarget::GetTransformSlot6() {
    return &m_transform;
}

// FUNCTION: DRIVER 0x00462A50 SIZE 3
float TrafficSplineTarget::GetSlot13() const {
    return 0.0f;
}

// FUNCTION: DRIVER 0x00462A60 SIZE 7
float TrafficSplineTarget::GetSpeed() const {
    return m_speed;
}

// FUNCTION: DRIVER 0x00462A70 SIZE 3
float TrafficSplineTarget::GetSlot15() const {
    return 0.0f;
}

// FUNCTION: DRIVER 0x00462A80 SIZE 17
uint16_t *TrafficSplineTarget::GetCurrentRoadId(uint16_t *out) const {
    *out = m_currentRoadId;
    return out;
}

// FUNCTION: DRIVER 0x00462AA0 SIZE 3
bool TrafficSplineTarget::QuerySlot11() const {
    return false;
}

// FUNCTION: DRIVER 0x00462AB0 SIZE 4
Vec4f *TrafficSplineTarget::GetVelocity() {
    return &m_velocity;
}

// FUNCTION: DRIVER 0x00462AD0 SIZE 7
float TrafficSplineTarget::GetRoadDistance() const {
    return m_roadDistance;
}

// FUNCTION: DRIVER 0x00462AE0 SIZE 3
float TrafficSplineTarget::GetSlot9() const {
    return 0.0f;
}

// FUNCTION: DRIVER 0x00462AF0 SIZE 6
uint32_t TrafficSplineTarget::GetTargetType() const {
    return 2;
}

// FUNCTION: DRIVER 0x00462B00 SIZE 4
uint32_t TrafficSplineTarget::GetDirectionFlags() const {
    return m_iter.m_directionFlags;
}

// FUNCTION: DRIVER 0x00462C90 SIZE 13
uint32_t *TrafficSplineTarget::ClearSlot10Output(uint32_t *out) const {
    *out = 0;
    return out;
}

// FUNCTION: DRIVER 0x00463130 SIZE 7
bool8_t TrafficSplineTarget::IsUpdated() const {
    return m_updated;
}
