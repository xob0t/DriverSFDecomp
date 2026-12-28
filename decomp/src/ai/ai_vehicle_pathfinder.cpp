#include "ai/AIVehiclePathfinder.h"
#include <new>

// FUNCTION: DRIVER 0x00410150
void AIVehicleController::SetLodLevel(int32_t lodLevel) {
    if (m_agent.GetTakedownActive() != 1) {
        float offset = 0.0f;
        m_agent.m_field_B8B = 0;
        if (lodLevel == 0) {
            float r = AIRng_RandFloat();
            offset = -0.6f * r - (1.0f - r) * 0.3f;
        }
        m_lowLodDriveState.SetLateralOffsetAndReset(offset);
        m_aiLodLevel = lodLevel;
        m_agent.RequeuePendingPathOnLodChange();
    }
}

// FUNCTION: DRIVER 0x00410680
bool AIVehicleController::DetachTrailerIfRoadLocked() {
    if (m_gameVehicle->GetParentVehicle().ptr != 0) {
        GameVehicle *veh = m_gameVehicle;
        _ReadWriteBarrier();
        SpatialRoadProxy *proxy = veh->GetSpatialRoadProxy().ptr;
        RoadSegment *seg = proxy->m_roadSegment;
        _ReadWriteBarrier();
        CityLockManager *clm = AIEngineDirectory::GetCityLockManager();
        uint32_t idx = seg->GetIndex();
        if (!clm->IsRoadAllowed(idx)) {
            m_gameVehicle->DetachTrailer(1);
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x00410970
bool AIVehicleController::HasTrackedTarget(const GameVehicle *target) const {
    TrackedTargetBinder pred = std::bind2nd(std::mem_fun_ref(&AITrackedTarget::MatchesVehicle), target);
    AITrackedTargetIter found = std::find_if(
        AITrackedTargetArray_Begin(m_trackedTargets),
        AITrackedTargetArray_End(m_trackedTargets),
        pred);
    return found != AITrackedTargetArray_End(m_trackedTargets);
}

static inline int32_t AIRoute_FindNodeIndex(const AIRoute * const &route, const AIRoadHandle &road) {
    AIRouteIterator it = (*const_cast<const AIRoute * const volatile *>(&route))->FindNodeByRoad(road, 2, 0);
    if ((*const_cast<const AIRoute * const volatile *>(&route)) != it.m_route || it.m_nodeIndex != -1) {
        return it.m_nodeIndex;
    }
    return -1;
}

// FUNCTION: DRIVER 0x00410D60
int32_t AIVehicleController::FindPredefinedRouteJoinNode(const AIRoute *route) const {
    int32_t result = -1;
    if (route != 0) {
        float dist = 0.0f;
        float lat = 0.0f;
        AIRoadHandle road = AIEngineDirectory::Get()->ReadAIRoadNetwork()->GetVehicleRoadLocationSimple(m_gameVehicle, &dist, &lat);
        if (dist > 0.0f && dist < road.GetSegmentPtr()->m_length) {
            result = AIRoute_FindNodeIndex(route, road);
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x00411EE0
AIVehicleController::~AIVehicleController() {
    Shutdown(0);
}

// FUNCTION: DRIVER 0x00411FB0
void AIVehicleController::ApplyDrivingParamsThunk(int32_t presetIdx) {
    ApplyDrivingParams(&g_AIDrivingParamsPresets[presetIdx]);
}

// FUNCTION: DRIVER 0x00411FD0
void AIVec4::SetPointOrigin() {
    *this = AIVec4(0.0f, 0.0f, 0.0f, 1.0f);
}

// FUNCTION: DRIVER 0x00412150
RoadSegment *AIRoadHandle::GetSegmentPtr() const {
    uint16_t idx = m_raw & 0x3FFF;
    if (idx == 0x3FFF) {
        return 0;
    }
    return &g_RoadSegmentTable[idx];
}

// FUNCTION: DRIVER 0x00412180
bool AIRoadHandle::operator==(const AIRoadHandle &other) const {
    RoadSegment *rhsSeg = other.GetSegmentPtr();
    RoadSegment *lhsSeg = GetSegmentPtr();
    return rhsSeg == lhsSeg && ((m_raw ^ other.m_raw) & 0xC000) == 0;
}

// FUNCTION: DRIVER 0x004121F0
bool AIRoadHandle::operator!=(const AIRoadHandle &other) const {
    RoadSegment *rhsSeg = other.GetSegmentPtr();
    RoadSegment *lhsSeg = GetSegmentPtr();
    return !(rhsSeg == lhsSeg && ((m_raw ^ other.m_raw) & 0xC000) == 0);
}

// FUNCTION: DRIVER 0x004123D0
AIRouteNodeHandle AIRouteIterator::GetCurrentNode() const {
    if (m_nodeIndex != -1) {
        return AIRouteNodeHandle(m_route->m_nodes[m_nodeIndex]);
    }
    return AIRouteNodeHandle(0);
}

// FUNCTION: DRIVER 0x00412400
AIRouteIterator &AIRouteIterator::Advance() {
    if (m_nodeIndex == m_route->GetNodeCount() - 1) {
        m_nodeIndex = (m_wrapIfLooping != 0 && m_route->m_isLooping != 0) ? 0 : -1;
        return *this;
    }
    m_nodeIndex++;
    return *this;
}

// FUNCTION: DRIVER 0x00412450
bool AIRouteIterator::operator!=(const AIRouteIterator &other) const {
    return !(other.m_route == m_route && other.m_nodeIndex == m_nodeIndex);
}

// FUNCTION: DRIVER 0x00412470
AIVec4 Vec4_InitPointOrigin_Impl() {
    AIVec4 v;
    v = AIVec4(0.0f, 0.0f, 0.0f, 1.0f);
    return v;
}

// FUNCTION: DRIVER 0x004124C0
float AIRoadHandle::GetSegmentLength() const {
    return GetSegmentPtr()->m_length;
}

// FUNCTION: DRIVER 0x004124F0
void AILowLodDriveState::Reset() {
    m_position = AIVec4(0.0f, 0.0f, 0.0f, 1.0f);
    m_direction = AIVec4(0.0f, 0.0f, 1.0f, 0.0f);
    m_isValid = 0;
    m_distAlong = 0.0f;
    m_field_30 = 3.402823466e+38f;
    m_field_34 = 0.0f;
}

// FUNCTION: DRIVER 0x00412580
template <>
AITrackedTargetIter __cdecl std::_Find_if(
    AITrackedTargetIter begin,
    AITrackedTargetIter end,
    TrackedTargetBinder pred)
{
    for (; begin != end; ++begin) {
        if (pred(*begin)) {
            break;
        }
    }
    return begin;
}

// FUNCTION: DRIVER 0x004125F0
AIVehicleController *AIVehicleController::ScalarDeletingDtor(uint8_t flags) {
    this->AIVehicleController::~AIVehicleController();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00412640
void AIVehicleNavState::SetFlag(uint32_t mask, bool8_t enable) {
    if (enable != 0) {
        m_navFlags |= mask;
        return;
    }
    m_navFlags &= ~mask;
}

// FUNCTION: DRIVER 0x004126A0
void AIRouteDifficultyConfig::SetPreset(AIVehicleController * volatile controller, int32_t preset) {
    bool same = (m_currentPreset == preset);
    m_currentPreset = preset;
    if (!same) {
        m_costWeights[3] = g_AIRouteDifficultyWeight3Lut[preset];
        m_costWeights[2] = g_AIRouteDifficultyWeight2Lut[preset];
        m_costWeights[0] = g_AIRouteDifficultyWeight0Lut[preset];
        m_costWeights[1] = g_AIRouteDifficultyWeight1Lut[preset];
    }
    controller->m_navState.m_navFlags |= 0x60000;
    _ReadWriteBarrier();
    controller->m_agent.TrimRouteBeyondHorizon();
}

// FUNCTION: DRIVER 0x00412700
void AIRouteDifficultyConfig::ResetHistory() {
    m_recentRoads.Clear();
    for (int i = 0; i < 4; ++i) {
        m_hintSlots[i] = 2;
    }
    m_field_20 = 0.0f;
    m_field_24 = 4;
    m_field_28 = 0;
    m_field_2C = 0;
    uint32_t r = AIRng_RandRangeInt(1, 100);
    m_field_31 = 0;
    m_preferLeftTurnCoin = (r < 50) ? 1 : 0;
}

// FUNCTION: DRIVER 0x00412900
void AIRouteDifficultyConfig::PushRecentRoad(const uint16_t &road) {
    if (m_recentRoads.active_count == 10) {
        m_recentRoads.PopBack();
    }
    m_recentRoads.PushFront(road);
}

// FUNCTION: DRIVER 0x00412970
AIVehicleNavState::AIVehicleNavState()
    : m_field_BC(0.0f)
{
    Reset();
}

// FUNCTION: DRIVER 0x00412A00
void AIVehicleNavState::SetGoal(const AIRouteGoal &goal) {
    m_routeGoal.Reset();
    m_routeGoal = goal;
    m_navFlags &= ~0x40u;
    if (m_routeGoal.m_goalType == 6) {
        m_routeGoal.m_payload.m_routePtr->SetAnchorPos(m_routeGoal.m_payload.m_targetPos);
    }
}

// FUNCTION: DRIVER 0x00412A90
template <>
void AIFixedPoolList<uint16_t, 10>::PushFront(const uint16_t &val) {
    Node *node = pool_free_head;
    if (free_count != 0) {
        Node *nextFree = node->nextFree;
        const uint16_t road = val;
        new (&node->value) uint16_t(road);
        free_count--;
        pool_free_head = nextFree;
    } else {
        const uint16_t road = val;
        new (&node->value) uint16_t(road);
        ++pool_free_head;
    }
    active_count++;
    node->next = sentinel.next;
    node->prev = &sentinel;
    sentinel.next->prev = node;
    sentinel.next = node;
}

// FUNCTION: DRIVER 0x00412AF0
AIRouteGoalPayload &AIRouteGoalPayload::CopyFrom(const AIRouteGoalPayload &src) {
    memcpy_s(m_data, src.m_dataSize, src.m_data, src.m_dataSize);
    m_dataSize = src.m_dataSize;
    m_targetPos[0] = src.m_targetPos[0];
    m_targetPos[1] = src.m_targetPos[1];
    m_targetPos[2] = src.m_targetPos[2];
    m_targetPos[3] = src.m_targetPos[3];
    m_field_78 = src.m_field_78;
    m_routePtr = src.m_routePtr;
    m_field_80 = src.m_field_80;
    m_field_84 = src.m_field_84;
    m_field_88 = src.m_field_88;
    m_field_8C = src.m_field_8C;
    m_isValidFlag = src.m_isValidFlag;
    return *this;
}

// FUNCTION: DRIVER 0x00412B80
AIVec4 Vec4_BitwiseAnd_Impl(const AIVec4 &a, const AIVec4 &b) {
    AIVec4 out;
    out.u[0] = a.u[0] & b.u[0];
    out.u[1] = a.u[1] & b.u[1];
    uint32_t w = a.u[3] & b.u[3];
    out.u[2] = a.u[2] & b.u[2];
    out.u[3] = w;
    return out;
}

// FUNCTION: DRIVER 0x00412BB0
AIVec4 Vec4_MulAssignReturn_Impl(AIVec4 &dst, const AIVec4 &rhs) {
    dst = AIVec4(dst.x * rhs.x, dst.y * rhs.y, dst.z * rhs.z, dst.w * rhs.w);
    return dst;
}

// FUNCTION: DRIVER 0x00412C30
AIVec4 AIVec4::LerpPerLane(const AIVec4 &target, AIVec4 t) const {
    AIVec4 d;
    d = AIVec4(target.x - x, target.y - y, target.z - z, target.w - w);
    t *= d;
    t = *this + t;
    return t;
}

// FUNCTION: DRIVER 0x00412CF0
AIVec4 AIVec4::Lerp(const AIVec4 &target, float t) const {
    AIVec4 res;
    res = *this + (target - *this) * t;
    return res;
}

// FUNCTION: DRIVER 0x00412DA0
AIVec4 &AIVec4::operator-=(const AIVec4 &rhs) {
    *this = AIVec4(x - rhs.x, y - rhs.y, z - rhs.z, w - rhs.w);
    return *this;
}

// FUNCTION: DRIVER 0x00412E10
void Mat44f::SetRows(const Vec4f *r0, const Vec4f *r1, const Vec4f *r2, const Vec4f *r3) {
    row0 = *r0;
    row1 = *r1;
    row2 = *r2;
    row3 = *r3;
}

// FUNCTION: DRIVER 0x00412E80
void AIVehicleAgent::OnPathRequestCancelled(const int32_t &requestId) {
    if (requestId == m_pendingPathRequestId) {
        m_pendingPathRequestId = -1;
    }
}

// FUNCTION: DRIVER 0x00413140
bool AIVehicleAgent::GetActiveTakedownTargetPos(AIVec4 &outPos) const {
    if (GetTakedownActive() == 1) {
        AIManoeuvreCommand cmd = m_manoeuvreRunner.EvaluateCommandPreview(m_controller.ptr);
        if (cmd.m_hasTargetPos != 0) {
            outPos = cmd.m_targetPos;
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x004131A0
void AIVehicleAgent::SetRoutePreset(int32_t preset) {
    AIVehicleController *ctrl = m_controller;
    if (ctrl->m_navState.m_activeFlag10C == 8) {
        AIRouteDifficultyConfig *diff = &ctrl->m_navState.m_routeDifficulty;
        if (preset == 8) {
            _ReadWriteBarrier();
            diff->SetPreset(m_controller, diff->m_currentPreset);
            return;
        }
        _ReadWriteBarrier();
        diff->SetPreset(m_controller, preset);
    }
}

// FUNCTION: DRIVER 0x004131F0
AIVehicleAgent::AIVehicleAgent()
    : m_pathAgeSec(0.0f)
    , m_field_B84(0.0f)
    , m_hasValidPath(0)
    , m_field_B89(0)
    , m_isInitialised(0)
    , m_field_B8B(0)
    , m_field_B8C(0)
    , m_pendingPathRequestId(-1)
    , m_pendingRouteRequestId(-1)
    , m_pendingDynamicRequestCount(0)
    , m_lastPathTargetSpeed(-3.402823466e+38f)
    , m_maxCornerAccel(0.0f)
    , m_vehicleMass(0.0f)
    , m_cogHeight(0.0f)
    , m_rollArmHeight(0.0f)
    , m_vehicleLength(0.0f)
    , m_vehicleWidth(0.0f)
    , m_suspensionStiffness(0.0f)
{
}

// FUNCTION: DRIVER 0x00413530
void AIVehicleAgent::InvalidatePath() {
    m_hasValidPath = 0;
    m_field_B8C = 0;
    if (m_trajectoryBuffer != 0) {
        AIEngineDirectory::GetAIManager()->m_lowLevelPathManager.BuildNetworkOrExtrapolatedTrajectory(
            m_controller, m_trajectoryBuffer, 0);
    }
}

static __forceinline void DestroyAIRouteViaFactory(AIRoute *&ptr) {
    AIRoute *route = ptr;
    int32_t classId = ClassFactory_ClassOf(route);
    if (classId != 0x5B) {
        route->Clear();
        ClassFactory_FreeObject(classId, route);
    } else {
        if (route != 0) {
            route->Clear();
            GameAllocator_Free(route);
        }
    }
}

// FUNCTION: DRIVER 0x00413580
void AIVehicleAgent::ClearBehaviour() {
    if (m_activeBehaviour != 0) {
        DestroyAIRouteViaFactory(m_activeBehaviour);
        m_activeBehaviour = 0;
    }
    m_controller->SetIndicators(0, 0);
}

// FUNCTION: DRIVER 0x004135F0
int32_t AIVehicleAgent::RequestRoute(void *callback, uint32_t routeFlags) {
    if (m_pendingRouteRequestId == -1) {
        m_pendingRouteRequestId = AIEngineDirectory::GetAIManager()->m_highLevelRouteManager.RequestRoute(
            m_controller, callback, routeFlags);
        return m_pendingRouteRequestId;
    }
    return -1;
}

// FUNCTION: DRIVER 0x004136B0
void AIVehicleAgent::NotifyPassedFrontNode(uint32_t passedCount) {
    AIEngineDirectory::GetAIManager()->m_highLevelRouteManager.OnPassedFrontNode(
        m_controller.ptr, m_activeBehaviour, passedCount);
}

// FUNCTION: DRIVER 0x00413C30
void AIVehicleAgent::RequestDynamicPath(void *callback) {
    m_pendingDynamicRequestCount++;
    AIEngineDirectory::GetAIManager()->m_lowLevelDynamicManager.QueueRequest(m_controller, callback);
}

// FUNCTION: DRIVER 0x00413C70
void AIVehicleAgent::SetRoute(AIRoute *newRoute) {
    AIRoute **slot = &m_activeBehaviour;
    AIRoute *old = *slot;
    AIRoute *r = newRoute;
    if (old != r) {
        if (old != 0) {
            ClassFactory_DestroyAIRoutePtr_Impl(slot);
            r = *const_cast<AIRoute * volatile *>(&newRoute);
            *slot = 0;
        }
        *slot = r;
        if (r != 0) {
            r->ComputeCornerSpeeds(m_maxCornerAccel, m_controller->m_drivingParams.m_corneringAccuracy);
        }
    }
    m_pendingRouteRequestId = -1;
}

// FUNCTION: DRIVER 0x00414330
void AIVehicleAgent::SeedVelocityTrajectory(float initialSpeed) {
    VehicleTrajectoryBuffer *buf = m_trajectoryBuffer;
    buf->m_sampleCount = 0;
    buf->m_startTime = 0.0f;
    buf->m_endTime = 0.0f;
    buf->m_sampleDt = 0.0f;
    buf->m_invSampleDt = 0.0f;
    buf->m_flags = 0;
    AIEngineDirectory::GetAIManager()->m_lowLevelPathManager.BuildLinearTrajectory(
        m_controller, m_trajectoryBuffer, initialSpeed, 0);
}

// FUNCTION: DRIVER 0x00414CA0
void AIVehicleAgent::Shutdown(bool8_t resetPendingHandles) {
    if (m_isInitialised != 0) {
        if (resetPendingHandles != 0) {
            m_pendingPathRequestId = -1;
            m_pendingRouteRequestId = -1;
            m_pendingDynamicRequestCount = 0;
        }
        m_controller->m_gameVehicle->SetControlMode(0);
        VehicleTrajectoryBuffer *buf = m_trajectoryBuffer;
        m_hasValidPath = 0;
        buf->m_sampleCount = 0;
        buf->m_startTime = 0.0f;
        buf->m_endTime = 0.0f;
        buf->m_sampleDt = 0.0f;
        buf->m_invSampleDt = 0.0f;
        buf->m_flags = 0;
        AIEngineDirectory::GetTrajectoryPoolMgr()->FreeBuffer(&m_trajectoryBuffer);
        m_trajectoryBuffer = 0;
        ClearBehaviour();
        m_controller = 0;
        m_isInitialised = 0;
    }
}

// FUNCTION: DRIVER 0x00415160
void AIVehicleAgent::CancelPathRequest(const int32_t &requestId) {
    if (AIEngineDirectory::GetAIManager()->m_lowLevelPathManager.CancelRequest(&requestId) != 0 &&
        requestId == m_pendingPathRequestId) {
        m_pendingPathRequestId = -1;
    }
}

// FUNCTION: DRIVER 0x004151B0
void AIVehicleAgent::CancelRouteRequest(const int32_t &requestId) {
    if (AIEngineDirectory::GetAIManager()->m_highLevelRouteManager.CancelRequest(&requestId) != 0 &&
        requestId == m_pendingRouteRequestId) {
        m_pendingRouteRequestId = -1;
    }
}
