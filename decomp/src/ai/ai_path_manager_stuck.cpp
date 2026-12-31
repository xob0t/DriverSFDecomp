#include "ai/AIPathManagerStuck.h"
#include <string.h>

// FUNCTION: DRIVER 0x00415200
void AIVehicleAgent::CancelDynamicRequest(const int32_t &requestId) {
    AIEngineDirectory::GetAIManager()->m_lowLevelDynamicManager.CancelRequest(requestId);
    m_pendingDynamicRequestCount--;
}

// FUNCTION: DRIVER 0x00415340
AIVehicleAgent::~AIVehicleAgent() {
    Shutdown(0);
}

// FUNCTION: DRIVER 0x00415350
void AIVehicleAgent::OnPathCompleted(VehicleTrajectoryBuffer *traj, uint32_t /*unusedFlag*/) {
    if (m_isInitialised != 0) {
        ApplyPlannedTrajectory(traj);
        m_pendingPathRequestId = -1;
    }
}

// FUNCTION: DRIVER 0x00415380
void AIVehicleAgent::OnDynamicPathCompleted(VehicleTrajectoryBuffer *traj) {
    if (m_isInitialised != 0) {
        m_field_B8C = 0;
        ApplyPlannedTrajectory(traj);
        m_controller->SetIndicators(0, 0);
        m_pendingDynamicRequestCount--;
    }
}

// FUNCTION: DRIVER 0x004153C0
void AIMat44::BuildPoseFromRaw(const RawTrajectorySample &raw) {
    row0 = raw.m_right;
    row3 = raw.m_position;
    row1 = raw.m_up;
    row2 = raw.m_up;
}

// FUNCTION: DRIVER 0x00415430
void Vec4f::SetWFromSelectMask() {
    AIVec4 one(1.0f, 1.0f, 1.0f, 1.0f);
    AIVec4 mask;
    mask.u[0] = 0;
    mask.u[1] = 0;
    mask.u[2] = 0;
    mask.u[3] = 0xFFFFFFFFu;
    *this = Vec4_Select(mask, *this, one.lanes).lanes;
}

static inline Vec4f Vec4f_Dot3Vec(const AIVec4 &a, const AIVec4 &b) {
    float d = a.x * b.x + a.y * b.y + a.z * b.z;
    Vec4f r;
    r.x = d;
    r.y = d;
    r.z = d;
    r.w = d;
    return r;
}

static inline Vec4f Vec4f_Rsqrt(const Vec4f &v) {
    Vec4f r;
    r.x = 1.0f / sqrtf(v.x);
    r.y = 1.0f / sqrtf(v.y);
    r.z = 1.0f / sqrtf(v.z);
    r.w = 1.0f / sqrtf(v.w);
    return r;
}

static inline Vec4f Vec4f_Mul(const AIVec4 &a, const Vec4f &b) {
    Vec4f r;
    r.x = a.x * b.x;
    r.y = a.y * b.y;
    r.z = a.z * b.z;
    r.w = a.w * b.w;
    return r;
}

// FUNCTION: DRIVER 0x004154A0
AIVec4 AIVec4::Normalized3Copy() const {
    Vec4f lenSq = Vec4f_Dot3Vec(*this, *this);
    Vec4f invLen = Vec4f_Rsqrt(lenSq);
    Vec4f mul = Vec4f_Mul(*this, invLen);
    AIVec4 out(0.0f, 0.0f, 0.0f, 0.0f);
    DSF_AI2_STATIC_ASSERT(sizeof(out) == sizeof(mul), normalized_vector_size);
    memcpy(&out, &mul, sizeof(out));
    out.SetWZeroFromSelect();
    return out;
}

// FUNCTION: DRIVER 0x00415550
void AIMat44::SetRotationX(float angle) {
    SetIdentity();
    float c = Math_FastSin(angle + 1.57079637f);
    float s = Math_FastSin(angle);
    row1.y = c;
    row2.z = c;
    row1.z = s;
    row2.y = -s;
}

// FUNCTION: DRIVER 0x004155A0
void AIMat44::SetRotationZ(float angle) {
    SetIdentity();
    float c = Math_FastSin(angle + 1.57079637f);
    float s = Math_FastSin(angle);
    row0.x = c;
    row1.y = c;
    row0.y = s;
    row1.x = -s;
}

// FUNCTION: DRIVER 0x004155F0
AIVec4 VehicleSpec::ComputeCollisionBoxHalfExtents(int32_t idx, const VehicleSpecConfig *cfg) const {
    AIVec4 out;
    out = m_wheelRestPositions[idx] - m_wheelSuspensionDrops[idx];
    if (cfg != 0) {
        float offset = VehicleSpec_GetConfigParam_29C4(idx, m_field_48A8, cfg);
        out = AIVec4(out.x, out.y - offset, out.z, out.w);
    }
    out.lanes.SetWFromSelectMask();
    return out;
}

// FUNCTION: DRIVER 0x00415750
bool8_t LowLevelAIPathManager::IsCurrentRequest(PtrHandleArg<LowLevelAIPathRequest> req) const {
    for (uint32_t i = 0; i < 1; ++i) {
        if (req.ptr == m_activeTasks[i]) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00415780
RequestPtrArray24::Iter RequestPtrArray24::Erase(RequestPtrArray24::Iter it) {
    void **dst = it.ptr;
    void **src = it.ptr + 1;
    void **end = m_items + m_count;
    for (; src != end; ++src, ++dst) {
        *dst = *src;
    }
    m_count--;
    return it;
}

// FUNCTION: DRIVER 0x004158D0
void VehicleTrajectoryBuffer::FindSampleAtTime(float time, uint32_t *outIdx, float *outFrac) const {
    float dt = time - m_startTime;
    if (dt < 0.0f) {
        *outIdx = 0;
        *outFrac = 0.0f;
        return;
    }
    float scaled = m_invSampleDt * dt;
    uint32_t idx = static_cast<uint32_t>(scaled);
    *outIdx = idx;
    int32_t maxIdx = static_cast<int32_t>(m_sampleCount) - 2;
    int32_t clamped = (maxIdx < static_cast<int32_t>(idx)) ? maxIdx : static_cast<int32_t>(idx);
    clamped = (clamped < 0) ? 0 : clamped;
    uint32_t finalIdx = static_cast<uint32_t>(clamped);
    *outIdx = finalIdx;
    *outFrac = scaled - static_cast<float>(finalIdx);
    const float fraction = *outFrac;
    *outFrac = fraction > 1.0f ? 1.0f : (fraction < 0.0f ? 0.0f : fraction);
}

// FUNCTION: DRIVER 0x00415C70 SIZE 0xD8
AITrajectoryHistory::AITrajectoryHistory()
    : m_field_AA4(0.0f)
    , m_field_AA8(0)
    , m_field_AAC(-1)
    , m_field_AB0(0)
    , m_field_AB4(-1)
    , m_field_AB8(0)
    , m_field_ABC(0)
    , m_field_ABD(0)
{
}

template <typename T>
static __forceinline void ClassFactory_DestroyTypedPtr(T **ptr) {
    T *obj = *ptr;
    int32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->~T();
        ClassFactory_FreeObject(classId, obj);
        return;
    }
    if (obj != 0) {
        delete obj;
    }
}

// FUNCTION: DRIVER 0x00415F30
void __cdecl ClassFactory_DestroyAIRoutePtr_Impl(AIRoute **ptr) {
    ClassFactory_DestroyTypedPtr(ptr);
}

// FUNCTION: DRIVER 0x00415F80
void __cdecl ClassFactory_DestroyHighLevelAIRoutePtr_Impl(HighLevelAIRoute **ptr) {
    ClassFactory_DestroyTypedPtr(ptr);
}

// FUNCTION: DRIVER 0x00415FD0
void __cdecl ClassFactory_DestroyLowLevelAIDynamicPtr_Impl(LowLevelAIDynamic **ptr) {
    ClassFactory_DestroyTypedPtr(ptr);
}

// FUNCTION: DRIVER 0x004161F0
void AIVehicleNavState::SetStuckPosition(const AIVec4 &pos) {
    m_orientationA = pos;
}

// FUNCTION: DRIVER 0x004162C0
PropTypeProxy PropSystem::CopyPropTypeProxy(const PropEntity *entity, uint32_t /*handleTag*/) const {
    return entity->m_typeProxy;
}

// FUNCTION: DRIVER 0x004162E0
bool __cdecl Pointer_IsNull_Impl(void * const *ptr) {
    return *ptr == 0;
}

// FUNCTION: DRIVER 0x00416390
bool8_t __cdecl AIStuckDetector_TestPropObstacle_Impl(const AIVec4 *pos, float radius) {
    AIStuckRuntimePropVisitor visitor;
    visitor.m_vftable = g_vftable_AIStuckRuntimePropVisitor;
    visitor.m_pos = *pos;
    visitor.m_radius = radius;
    visitor.m_hit = 0;
    AIEngineDirectory::GetPropSystem()->EnumerateActiveRuntimeProps(&visitor);
    return visitor.m_hit;
}

// FUNCTION: DRIVER 0x00416400
bool8_t __cdecl AIStuckDetector_TestPropFragmentObstacle_Impl(const AIVec4 *pos, float radius) {
    AIStuckPropFragmentVisitor visitor;
    visitor.m_vftable = g_vftable_AIStuckPropFragmentVisitor;
    visitor.m_pos = *pos;
    visitor.m_radius = radius;
    visitor.m_hit = 0;
    AIEngineDirectory::GetPropFragmentManager()->ForEachPhysicsFragment(&visitor);
    return visitor.m_hit;
}

// FUNCTION: DRIVER 0x00416470
bool __cdecl AIStuckDetector_TestVehicleObstacle_Impl(const AIVehicleController *ctrl, const AIVec4 *pos, const float *radiusSq) {
    VehicleQueryList700 list;
    float radius = *radiusSq;
    AIEngineDirectory::GetGameVehicleManager()->QueryVehiclesInRadius(
        pos, radius, &list, 0, 1, 0, 1);
    if (list.m_activeCount > 0) {
        if (list.m_activeCount <= 1) {
            GameVehicle *selfVeh = ctrl->ReadGameVehicle();
            const VehicleQueryList700::Node *only =
                static_cast<const VehicleQueryList700::Node *>(list.m_sentinel.links.next);
            if (only->value == selfVeh) {
                return false;
            }
        }
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x00416650
int32_t __cdecl AIStuckDetector_HasAnyObstacleInFront_Impl(
    const AIVehicleController * volatile ctrl,
    const AIVec4 *pos,
    const AIVec4 *pos2,
    float radius,
    const float *radiusSq)
{
    if (!AIStuckDetector_TestStaticBarrierObstacle(ctrl, pos, pos2, radiusSq) &&
        !AIStuckDetector_TestVehicleObstacle_Impl(ctrl, pos, radiusSq) &&
        !AIStuckDetector_TestPropFragmentObstacle_Impl(pos, radius) &&
        !AIStuckDetector_TestPropObstacle_Impl(pos2, radius)) {
        return 0;
    }
    return 1;
}

// FUNCTION: DRIVER 0x00416E20 SIZE 0x54
const char *LowLevelAIPathRequest::GetStateName() const {
    switch (m_state) {
    case 0:
        return "STATE_FAILED,        ";
    case 1:
        return "STATE_INITIALISED,   ";
    case 2:
        return "BUILDING_OBSTACLES,  ";
    case 3:
        return "BUILDING_MID_LEVEL_AND_POTENTIAL_FIELD,";
    case 4:
        return "STATE_SEARCHING,     ";
    case 5:
        return "STATE_PATH_COMPLETED,";
    default:
        return "INVALID STATE !,     ";
    }
}

// FUNCTION: DRIVER 0x00416E80
LowLevelAIPathRequest::LowLevelAIPathRequest()
    : m_state(0)
    , m_isNotCancelled(1)
    , m_isActive(0)
    , m_isReverseRecovery(0)
    , m_field_0B(0)
    , m_ownerController(0)
    , m_completionCallback(0)
    , m_outputTrajectory(0)
    , m_spliceStartTime(0.0f)
    , m_phaseElapsedSec(0.0f)
    , m_buildStartTime(0.0f)
    , m_planStartTime(0.0f)
    , m_sampleDt(0.0f)
    , m_waitForRouteRetries(0)
    , m_requestId(-1)
{
}

// FUNCTION: DRIVER 0x00417150
void LowLevelAIPathRequest::Deactivate() {
    if (m_isActive != 0) {
        m_isActive = 0;
        m_ownerController = 0;
        m_completionCallback = 0;
    }
    if (m_outputTrajectory != 0) {
        AIEngineDirectory::GetTrajectoryPoolMgr()->FreeBuffer(&m_outputTrajectory);
        m_outputTrajectory = 0;
    }
}

// FUNCTION: DRIVER 0x004171A0
void LowLevelAIPathRequest::Init(
    AIVehicleController *ctrl,
    void *cb,
    float spliceStart,
    float planStart,
    float sampleDt,
    bool isReverseRecovery)
{
    m_spliceStartTime = spliceStart;
    m_ownerController = ctrl;
    m_planStartTime = planStart;
    m_completionCallback = cb;
    m_sampleDt = sampleDt;
    m_isNotCancelled = 1;
    m_isActive = 1;
    m_isReverseRecovery = isReverseRecovery;
    m_field_0B = 0;
    m_outputTrajectory = AIEngineDirectory::GetTrajectoryPoolMgr()->AllocFullBuffer().m_ptr;
}

// FUNCTION: DRIVER 0x00417220
LowLevelAIPathRequest::~LowLevelAIPathRequest() {
    if (m_isActive != 0) {
        m_isActive = 0;
        m_ownerController = 0;
        m_completionCallback = 0;
    }
    if (m_outputTrajectory != 0) {
        AIEngineDirectory::GetTrajectoryPoolMgr()->FreeBuffer(&m_outputTrajectory);
        m_outputTrajectory = 0;
    }
}

// FUNCTION: DRIVER 0x004173C0
LowLevelAIPathRequest *LowLevelAIPathRequest::ScalarDeletingDtor(uint8_t flags) {
    this->LowLevelAIPathRequest::~LowLevelAIPathRequest();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x004173E0
AIVec4 __cdecl Vec4_CmpNeqMask_Impl(const AIVec4 &a, const AIVec4 &b) {
    AIVec4 out;
    out.u[0] = (a.u[0] != b.u[0]) ? 0xFFFFFFFFu : 0u;
    out.u[1] = (a.u[1] != b.u[1]) ? 0xFFFFFFFFu : 0u;
    out.u[2] = (a.u[2] != b.u[2]) ? 0xFFFFFFFFu : 0u;
    out.u[3] = (a.u[3] != b.u[3]) ? 0xFFFFFFFFu : 0u;
    return out;
}

// FUNCTION: DRIVER 0x00417420
AIVec4 __cdecl Vec4_CmpLeMask_Impl(const AIVec4 &a, const AIVec4 &b) {
    AIVec4 out;
    out.u[0] = (a.x <= b.x) ? 0xFFFFFFFFu : 0u;
    out.u[1] = (a.y <= b.y) ? 0xFFFFFFFFu : 0u;
    out.u[2] = (a.z <= b.z) ? 0xFFFFFFFFu : 0u;
    out.u[3] = (a.w <= b.w) ? 0xFFFFFFFFu : 0u;
    return out;
}

// FUNCTION: DRIVER 0x00417490
bool __cdecl Vec4_AllLe_Impl(const AIVec4 &a, const AIVec4 &b) {
    uint32_t m0 = (a.x <= b.x) ? 0xFFFFFFFFu : 0u;
    uint32_t m1 = (a.y <= b.y) ? 0xFFFFFFFFu : 0u;
    uint32_t m2 = (a.z <= b.z) ? 0xFFFFFFFFu : 0u;
    uint32_t m3 = (a.w <= b.w) ? 0xFFFFFFFFu : 0u;
    return (m0 != 0 && m1 != 0 && m2 != 0 && m3 != 0);
}

// FUNCTION: DRIVER 0x00417500
AIVec4 __cdecl Vec4_Permute2_Impl(const AIVec4 &a, const AIVec4 &b, const AIVec4 &ctrl) {
    uint32_t s0 = ctrl.u[0] >> 26;
    uint32_t s1 = ctrl.u[1] >> 26;
    uint32_t s2 = ctrl.u[2] >> 26;
    uint32_t s3 = ctrl.u[3] >> 26;
    AIVec4 out;
    out.x = (s0 <= 3) ? a.m[s0] : b.m[s0 & 3];
    out.y = (s1 <= 3) ? a.m[s1] : b.m[s1 & 3];
    out.z = (s2 <= 3) ? a.m[s2] : b.m[s2 & 3];
    out.w = (s3 <= 3) ? a.m[s3] : b.m[s3 & 3];
    return out;
}

// FUNCTION: DRIVER 0x004175A0
AIVec4 AIVec4::AssignReturn(const AIVec4 &rhs) {
    *this = rhs;
    return *this;
}

// FUNCTION: DRIVER 0x004175E0
AIVec4 AIVec4::SubCopy(const AIVec4 &rhs) const {
    AIVec4 out = *this;
    out = out - rhs;
    return out;
}

// FUNCTION: DRIVER 0x00417660
AIVec4 AIVec4::MulCopy(const AIVec4 &rhs) const {
    AIVec4 out = *this;
    out *= rhs;
    return out;
}

// FUNCTION: DRIVER 0x004176E0
bool AIVec4::MemberAllLe(const AIVec4 &rhs) const {
    uint32_t m0 = (x <= rhs.x) ? 0xFFFFFFFFu : 0u;
    uint32_t m1 = (y <= rhs.y) ? 0xFFFFFFFFu : 0u;
    uint32_t m2 = (z <= rhs.z) ? 0xFFFFFFFFu : 0u;
    uint32_t m3 = (w <= rhs.w) ? 0xFFFFFFFFu : 0u;
    return (m0 != 0 && m1 != 0 && m2 != 0 && m3 != 0);
}

// FUNCTION: DRIVER 0x00417750
bool AIVec4::MemberAllLt(const AIVec4 &rhs) const {
    uint32_t m0 = (x < rhs.x) ? 0xFFFFFFFFu : 0u;
    uint32_t m1 = (y < rhs.y) ? 0xFFFFFFFFu : 0u;
    uint32_t m2 = (z < rhs.z) ? 0xFFFFFFFFu : 0u;
    uint32_t m3 = (w < rhs.w) ? 0xFFFFFFFFu : 0u;
    return (m0 != 0 && m1 != 0 && m2 != 0 && m3 != 0);
}

// FUNCTION: DRIVER 0x004177C0
bool AIVec4::MemberAllGe(const AIVec4 &rhs) const {
    uint32_t m0 = (x >= rhs.x) ? 0xFFFFFFFFu : 0u;
    uint32_t m1 = (y >= rhs.y) ? 0xFFFFFFFFu : 0u;
    uint32_t m2 = (z >= rhs.z) ? 0xFFFFFFFFu : 0u;
    uint32_t m3 = (w >= rhs.w) ? 0xFFFFFFFFu : 0u;
    return (m0 != 0 && m1 != 0 && m2 != 0 && m3 != 0);
}

// FUNCTION: DRIVER 0x00417830
AIVec4 __cdecl Vec4_Square_Impl(const AIVec4 &v) {
    AIVec4 out = v;
    out *= v;
    return out;
}

// FUNCTION: DRIVER 0x00428F30
AIRoadVisitEntry * __cdecl AIRoadVisitList_FindByHandle_Impl(
    AIRoadVisitEntry * volatile first,
    AIRoadVisitEntry *last,
    AIRoadHandle key)
{
    AIRoadVisitEntry *it = first;
    while (it != last) {
        if (it->m_road == key) {
            break;
        }
        ++it;
        first = it;
    }
    return it;
}

// FUNCTION: DRIVER 0x0044EF30
AIRoute::AIRoute()
    : m_nodeCount(0)
    , m_anchorPos()
{
    m_anchorIter = AIRouteIterator(this, -1, 0);
    m_anchorLocalDist = 0.0f;
    m_totalLength = 0.0f;
    m_loopIndex = -1;
    m_hash = 0x80000000u;
    m_flag230 = 0;
    m_isLooping = 0;
}

// FUNCTION: DRIVER 0x00450710
AIRoadConnEntry * __cdecl AIRoadConnArray_FindByRoadAndDir_Impl(
    AIRoadConnEntry * volatile first,
    AIRoadConnEntry *last,
    AIRoadHandle roadId,
    int32_t dir)
{
    AIRoadConnEntry *it = first;
    while (it != last) {
        if (it->m_road == roadId && it->m_dir == dir) {
            break;
        }
        ++it;
        first = it;
    }
    return it;
}

// FUNCTION: DRIVER 0x00459E40
PtrHandleArg<HighLevelAIRoute> HighLevelAIRouteManager::PeekNextPending() {
    HighLevelAIRoute **it = m_activeRequests.Begin().ptr;
    HighLevelAIRoute **end = m_activeRequests.End().ptr;
    for (; it != end; ++it) {
        HighLevelAIRoute *req = *it;
        bool isActive = false;
        for (uint32_t i = 0; i < 1; ++i) {
            if (req == m_asyncTasks[i]) {
                isActive = true;
                break;
            }
        }
        if (!isActive) {
            return PtrHandleArg<HighLevelAIRoute>(req);
        }
    }
    return PtrHandleArg<HighLevelAIRoute>(0);
}

// FUNCTION: DRIVER 0x00453C90
void HighLevelAIRoute::BindContext(void *workspace, AIVehicleController *controller,
                                   void *callback, AIRoute *route) {
    m_workspace = workspace;
    m_controller = controller;
    m_completionCallback = callback;
    m_resultRoute = route;
    m_isActive = 1;
}

// FUNCTION: DRIVER 0x0041E040
void LowLevelAIPathLowLodRequest::Init(AIVehicleController *ctrl, void *cb, float spliceStart,
                                    float planStart, float sampleDt) {
    LowLevelAIPathRequest::Init(ctrl, cb, spliceStart, planStart, sampleDt, false);
}

// FUNCTION: DRIVER 0x00454450
void HighLevelAIRoute::Deactivate() {
    if (m_isActive) {
        if (m_resultRoute) {
            ClassFactory_DestroyAIRoutePtr_Impl(&m_resultRoute);
            m_resultRoute = 0;
        }
        m_completionCallback = 0;
        m_controller = 0;
        m_workspace = 0;
        m_isActive = 0;
    }
}
