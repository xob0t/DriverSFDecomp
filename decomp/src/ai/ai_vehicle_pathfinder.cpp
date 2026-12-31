#include "ai/AiBehaviourTreeLeaves.h"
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
        if (dist > 0.0f && dist < road.GetSegmentPtr()->m_totalLength) {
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
    return GetSegmentPtr()->m_totalLength;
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

// FUNCTION: DRIVER 0x0047E2C0
bool AIRoadHandle::HasSameCarriageway(const AIRoadHandle *other) const {
    return ((m_raw ^ other->m_raw) & 0xC000) == 0;
}

// PC 1.04 zero-filled storage.
RoadSegment *g_RoadSegmentTable = 0; // 0x016DA800
const char *g_RoadNameStringPool = 0; // 0x016DA828

// FUNCTION: DRIVER 0x00459CD0
uint16_t AIRoadHandle::HasFlagBit1() const {
    return (GetSegmentPtr()->m_flags >> 1) & 1;
}

// FUNCTION: DRIVER 0x00459D10
uint16_t AIRoadHandle::HasFlagBit8() const {
    return (GetSegmentPtr()->m_flags >> 8) & 1;
}

// FUNCTION: DRIVER 0x00459D50
uint16_t AIRoadHandle::HasFlagBit10() const {
    return (GetSegmentPtr()->m_flags >> 10) & 1;
}

// FUNCTION: DRIVER 0x00459D90
uint16_t AIRoadHandle::HasFlagBit2() const {
    return (GetSegmentPtr()->m_flags >> 2) & 1;
}

// FUNCTION: DRIVER 0x009072E0
const char *RoadSegment::GetName() const {
    return g_RoadNameStringPool + m_nameOffset;
}

// FUNCTION: DRIVER 0x00906DC0
RoadSegment *RoadEndpointLink::GetTargetRoad() const {
    return &g_RoadSegmentTable[m_packedRoadId & 0x7FFF];
}

// FUNCTION: DRIVER 0x00906DE0
uint16_t RoadEndpointLink::GetTargetEndIndex() const {
    return m_packedRoadId >> 15;
}

// FUNCTION: DRIVER 0x00420230
uint16_t AIRoadHandle::IsFlagBit6Set() const {
    return (GetSegmentPtr()->m_flags >> 6) & 1;
}

// FUNCTION: DRIVER 0x00467F10
bool8_t AIBTSelector::Start() {
    bool8_t started = AIBTNode::Start();
    if (started) {
        currentChild = children;
        children[0]->Start();
    }
    return started;
}

// FUNCTION: DRIVER 0x0046BA00
bool8_t AIBTConditionLeafNode::Start() {
    bool8_t started = AIBTNode::Start();
    if (started) condition->Start();
    return started;
}

// FUNCTION: DRIVER 0x00468950
bool8_t AIBTSequenceWithFallback::Start() {
    bool8_t started = AIBTNode::Start();
    if (started) {
        fallbackActive = 0;
        primaryStarted = 0;
        entryCondition->Start();
        continueCondition->Start();
    }
    return started;
}

// FUNCTION: DRIVER 0x004680F0
bool8_t AIBTTimerNode::Start() {
    bool8_t started = AIBTNode::Start();
    if (started) remainingTime = duration;
    return started;
}

// FUNCTION: DRIVER 0x00469BE0
bool8_t AIBTExecuteBehaviour::Start() {
    if (AIBTNode::Start()) return behaviour->Start();
    return 0;
}

// FUNCTION: DRIVER 0x00469C00
bool8_t AIBTExecuteBehaviour::Stop() {
    behaviour->Stop();
    return AIBTNode::Stop();
}

// FUNCTION: DRIVER 0x0046A530
bool8_t AIBTUpdateDynamicPath::Start() {
    bool8_t started = AIBTNode::Start();
    if (started) {
        asyncStatus = BT_RUNNING;
        jobHandle = -1;
    }
    return started;
}

// FUNCTION: DRIVER 0x00420170
bool AIRouteIterator::Equals(const AIRouteIterator *other) const {
    return other->m_route == m_route && other->m_nodeIndex == m_nodeIndex;
}

// FUNCTION: DRIVER 0x0047B6A0
void AIRoadNetwork::ClearBuckets() {
    m_bucket0Count = 0;
    m_bucket1Count = 0;
    m_bucket2Count = 0;
    m_bucket3Count = 0;
}

// FUNCTION: DRIVER 0x0047BD60
void AIRoadNetwork::ClearBucketsAlt() {
    m_bucket0Count = 0;
    m_bucket1Count = 0;
    m_bucket2Count = 0;
    m_bucket3Count = 0;
}

// FUNCTION: DRIVER 0x00456000
RouteSearchEndpoint::RouteSearchEndpoint()
    : packed_road_dir_side(0), road_dist(0), extra_cost(0) {
}

// FUNCTION: DRIVER 0x00456020
bool RouteSearchEndpoint::DominatesOrMatches(const RouteSearchEndpoint &other) const {
    bool result = false;
    if (static_cast<uint16_t>(packed_road_dir_side) == static_cast<uint16_t>(other.packed_road_dir_side)) {
        if (((packed_road_dir_side >> 16) & 1u) == ((other.packed_road_dir_side >> 16) & 1u) &&
            ((packed_road_dir_side >> 18) & 3u) == ((other.packed_road_dir_side >> 18) & 3u)) {
            result = road_dist <= other.road_dist;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x00456070
bool RouteSearchEndpoint::MatchesGoal(const RouteSearchEndpoint &other) const {
    bool result = false;
    if (static_cast<uint16_t>(packed_road_dir_side) == static_cast<uint16_t>(other.packed_road_dir_side)) {
        if (((packed_road_dir_side >> 16) & 1u) == ((other.packed_road_dir_side >> 16) & 1u) &&
            ((packed_road_dir_side >> 18) & 3u) == ((other.packed_road_dir_side >> 18) & 3u)) {
            result = road_dist <= other.road_dist;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x00456150
AIRouteIterator AIRoute::GetAnchorIter() const {
    return m_anchorIter;
}

// FUNCTION: DRIVER 0x00427200
AIVehicleObstacleGatherer::AIVehicleObstacleGatherer()
    : route(0), controller(0) {
    self = this;
}

// FUNCTION: DRIVER 0x004531C0
void AIRouteNode::Init(uint16_t id, int32_t reverse, uint16_t extraFlags, bool8_t special) {
    flags = 0;
    roadId = id;
    if (reverse == 1) flags = 1;
    flags |= extraFlags;
    if (special) flags |= 0x4000;
    field00 = 0;
    field08 = 0;
}

// FUNCTION: DRIVER 0x004529E0
AStarRoadCostEvaluator::AStarRoadCostEvaluator()
    : goalCount(0), offroadPenalty(0.0f), preferredWidth(0.0f),
      graphData(0), dynamicCostContext(0), routeRequest(0), forbiddenRoad(0),
      flag202(0), flag203(0), preferStraight(0) {
}

// FUNCTION: DRIVER 0x00452530
void AStarRoadCostEvaluator::ClearContext() {
    graphData = 0;
    dynamicCostContext = 0;
    routeRequest = 0;
}

// FUNCTION: DRIVER 0x0045A240
int32_t AStarRouteSearch::ReconstructPath(AStarRouteNode *goalNode) {
    m_goalNode = goalNode;
    m_pathNodeCount = 1;
    AStarRouteNode *cur = goalNode;
    AStarRouteNode *parent = cur->m_parent;
    while (parent != 0) {
        parent->m_child = cur;
        cur = parent;
        parent = parent->m_parent;
        m_pathNodeCount++;
        if (m_pathNodeCount == 0xFF) {
            m_state = 4;
            return 4;
        }
    }
    m_startNode = cur;
    m_state = 3;
    return 3;
}

// FUNCTION: DRIVER 0x0044C0C0
PtrHandleArg<AIVehiclePredictionTask> AIVehiclePredictionManager::PeekNextPendingTask() {
    AIVehiclePredictionTask **it = m_pendingTasks.Begin();
    AIVehiclePredictionTask **end = m_pendingTasks.End();
    for (; it != end; ++it) {
        AIVehiclePredictionTask *cand = *it;
        bool isActive = false;
        for (uint32_t i = 0; i < 1; ++i) {
            if (cand == m_activeTasks[i]) {
                isActive = true;
                break;
            }
        }
        if (!isActive) {
            return PtrHandleArg<AIVehiclePredictionTask>(cand);
        }
    }
    return PtrHandleArg<AIVehiclePredictionTask>(0);
}

// FUNCTION: DRIVER 0x00437870
void AIPotentialFieldGrid::SetCellSurfaceNibble(uint32_t cell, int8_t surface) {
    uint32_t index = cell >> 1;
    uint32_t shift = (cell & 1) * 4;
    uint8_t mask = static_cast<uint8_t>(15u << shift);
    uint8_t bits = static_cast<uint8_t>(static_cast<uint8_t>(surface) << shift);
    surface_nibble_grid[index] = (surface_nibble_grid[index] & ~mask) | bits;
}

// FUNCTION: DRIVER 0x0044B2D0
PtrHandleArg<PredictionLink> AIVehiclePredictionManager::FindEntryIter(GameVehicle *vehicle) {
    PredictionLink *end = &m_entrySentinel;
    for (PredictionLink *it = m_entrySentinel.next; it != end; it = it->next) {
        AIVehiclePredictionNode *node = static_cast<AIVehiclePredictionNode *>(it);
        if (node->data.m_isValid && node->data.m_vehicle == vehicle) return PtrHandleArg<PredictionLink>(it);
    }
    return PtrHandleArg<PredictionLink>(end);
}

// FUNCTION: DRIVER 0x0044B310
AIVehiclePredictionData *AIVehiclePredictionManager::GetPredictionData(GameVehicle *vehicle) {
    PredictionLink *end = &m_entrySentinel;
    for (PredictionLink *it = m_entrySentinel.next; it != end; it = it->next) {
        AIVehiclePredictionNode *node = static_cast<AIVehiclePredictionNode *>(it);
        if (node->data.m_isValid && node->data.m_vehicle == vehicle) return &node->data;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00453030
void AStarNodePool::AllocNode(const AStarRouteNode &initVal) {
    Node *node = m_freeHead;
    if (m_freeCount) {
        Node *next = static_cast<Node *>(node->prev);
        new (&node->value) AStarRouteNode(initVal);
        --m_freeCount;
        m_freeHead = next;
    } else {
        new (&node->value) AStarRouteNode(initVal);
        ++m_freeHead;
    }
    ++m_activeCount;
    node->prev = m_sentinel.prev;
    node->next = &m_sentinel;
    m_sentinel.prev->next = node;
    m_sentinel.prev = node;
}

// FUNCTION: DRIVER 0x004524C0
void AStarRoadCostEvaluator::Init(void *graph, void *costContext, const HighLevelAIRoute *request,
                                  float offroad, float width, float avoid, uint16_t road, bool prefer) {
    dynamicCostContext = costContext;
    avoidPenalty = avoid;
    graphData = graph;
    routeRequest = request;
    offroadPenalty = offroad;
    preferredWidth = width;
    forbiddenRoad = road;
    preferStraight = prefer;
}

// FUNCTION: DRIVER 0x00455F70 SIZE 29
HighLevelAIRouteWorkspace::HighLevelAIRouteWorkspace() {
    taskGroup = 0;
    output.Init();
}

// FUNCTION: DRIVER 0x004123C0 SIZE 0xE
bool8_t AITrackedTarget::MatchesVehicle(const GameVehicle *target) const {
    return m_vehicle == target ? 1 : 0;
}

// FUNCTION: DRIVER 0x0043D3E0
uint8_t AIRoadHandle::GetLaneStripCount() const {
    return GetSegmentPtr()->m_laneStripCount;
}

// FUNCTION: DRIVER 0x0043D410
bool AIRoadHandle::EqualsRoadSegment(const RoadSegment *segment) const {
    return GetSegmentPtr() == segment;
}

// FUNCTION: DRIVER 0x0047EA00
uint32_t AIRoadHandle::IsDividedRoad() const {
    return GetSegmentPtr()->m_flags & 1;
}

// FUNCTION: DRIVER 0x0047E870
__forceinline uint8_t AIRoadHandle::GetSideLaneCount(uint32_t side) const {
    uint32_t dir = m_raw >> 14;
    switch (dir) {
    case 0: return side == 0 ? GetSegmentPtr()->m_laneCount[0] : 0;
    case 1: return side == 1 ? GetSegmentPtr()->m_laneCount[1] : 0;
    default: return GetSegmentPtr()->m_laneCount[side];
    }
}

// FUNCTION: DRIVER 0x0047F590
uint32_t AIRoadHandle::GetTotalLaneCount() const {
    return GetSideLaneCount(0) + GetSideLaneCount(1);
}

// FUNCTION: DRIVER 0x0040D4E0
int32_t AIVehicleController::HasContactOrFlagCD7() const {
    if (m_fakeDamageContactFlag || m_drivingParams.m_forceHighLodAI) return 1;
    return 0;
}
