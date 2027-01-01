#include "citylock/RoadSpawnDirectionalScorers.h"
#include "citylock/CityLockBarriers.h"
#include <intrin.h>

// FUNCTION: DRIVER 0x007D01B0
void CityLockManager::TriggerProgressionBoundaryPushback(Vec4f pos, int32_t localId) {
    if (m_cityLockEnabled) {
        m_lastPushbackPos = pos;
        m_lastPushbackLocalId = localId;
        lua_getfield(g_lua_State, -10002, "ForceInsideProgressionBoundaries");
        lua_createtable(g_lua_State, 0, 0);
        lua_pushstring(g_lua_State, "localID");
        lua_pushinteger(g_lua_State, localId);
        lua_rawset(g_lua_State, -3);
        Lua_PCall(g_lua_State, 1, 0, 1);
        GetEngine()->m_soundProgressionService->PlayBoundaryPushbackEvent();
    }
}

// FUNCTION: DRIVER 0x007D04A0
void CityLockManager::BindWorldOverlayShaderParams(ShaderParamBlock *block) {
    BindBoundaryShaderParams(block, 0);
    Vec4f val = g_CityLockWorldOverlayParams;
    val.x = (float)m_worldOverlayMode;
    block->AddVec4Param(g_ShaderConstId_CityLockOverlayStyle, val);
}

// FUNCTION: DRIVER 0x007D0520
void CityLockManager::BindMinimapShaderParams(ShaderParamBlock *block) {
    if (m_minimapMaskEnabled) {
        BindBoundaryShaderParams(block, 1);
        block->AddVec4Param(g_ShaderConstId_CityLockOverlayStyle, g_CityLockMinimapOverlayParams);
        return;
    }
    uint64_t texId = g_CityLockDefaultMaskTextureId;
    block->AddTextureRef(&g_ShaderParam_CityLockMaskTexture, &texId);
}

// FUNCTION: DRIVER 0x007D05C0
RoadMaskRange CityLockManager::GetLockedRoadMaskRange() {
    CityLockRoadMaskProvider *prov = GetEngine()->m_cityLockRoadMaskProvider;
    uint32_t maskPtr = (uint32_t)prov->m_roadMask;
    if (m_boundaryActive && maskPtr != 0) {
        return RoadMaskRange(maskPtr, maskPtr + prov->m_roadMaskSize);
    }
    uint32_t start = m_defaultRoadMaskPtr;
    return RoadMaskRange(start, start + 0x10);
}

// FUNCTION: DRIVER 0x007D0620
bool CityLockManager::IsRoadAllowed(uint32_t roadId) {
    bool allowed = true;
    CityLockRoadMask *mask = GetEngine()->GetCityLockRoadMaskProvider()->m_roadMask;
    if (m_boundaryActive && mask != 0) {
        allowed = mask->IsRoadAllowed(roadId);
    }
    return allowed;
}

// FUNCTION: DRIVER 0x007D08B0
void CityLockManager::HideBarrierVisualSlot(CityLockBarrierVisualSlot *slot) {
    MinimapMarkerManager *mgr = GetEngine()->m_minimapMarkerManager;
    mgr->SetWorldMarkerVisible(slot->m_lowerMarkerId, 0);
    mgr->SetWorldMarkerVisible(slot->m_upperMarkerId, 0);
    slot->m_isFree = 1;
}

// FUNCTION: DRIVER 0x007D1560
float CityLockManager::GetSignedDistanceToBoundary(const Vec4f &queryPos) {
    if (m_cityLockEnabled && m_boundaryActive) {
        ComputeClosestBoundaryPoint(&queryPos);
        return m_boundaryDistanceMetric;
    }
    return FLT_MAX;
}

// FUNCTION: DRIVER 0x007D15A0
float CityLockManager::GetSignedDistanceAndClosestPoint(const Vec4f *queryPos, Vec4f *outClosestPoint) {
    if (m_cityLockEnabled && m_boundaryActive) {
        ComputeClosestBoundaryPoint(queryPos);
        *outClosestPoint = m_closestBoundaryPoint;
        return m_boundaryDistanceMetric;
    }
    return FLT_MAX;
}

// FUNCTION: DRIVER 0x007D1700
void CityLockManager::UnrequestSpooledLockPackage() {
    if (m_spoolState == 4 && m_loadedPackageId != 0) {
        GetEngine()->GetSpoolSystem()->UnrequestEntityWrapper(3, m_loadedPackageId, 0, 1);
    } else if (m_spoolState == 1 || m_spoolState == 3 || m_spoolState == 2) {
        GetEngine()->GetSpoolSystem()->UnrequestEntityWrapper(3, m_pendingPackageId, 0, 1);
    }
}

// FUNCTION: DRIVER 0x007D1790
CityLockManager::~CityLockManager() {
    m_defaultRoadMaskPtr = 0;
    GetEngine()->m_cityLockRoadMaskProvider->m_active = 0;
    GetEngine()->m_cityLockBoundaryGeometryProvider->m_active = 0;
    UnrequestSpooledLockPackage();
}

// FUNCTION: DRIVER 0x007D1810
void CityLockManager::ShutdownActiveBarriers() {
    if (m_activeBarrierList.active_count != 0) {
        CityLockActiveBarrierNode *end = reinterpret_cast<CityLockActiveBarrierNode *>(&m_activeBarrierList.sentinel);
        for (CityLockActiveBarrierNode *it = m_activeBarrierList.sentinel.next; it != end; it = it->next) {
            it->ValuePtr()->DestroyPhysicsWall();
            it->ValuePtr()->Reset();
        }
    }
    for (int32_t i = 0; i < 12; ++i) {
        HideBarrierVisualSlot(&m_barrierVisualSlots[i]);
        m_barrierVisualSlots[i].m_isFree = 1;
    }
    m_activeBarrierList.Clear();
}

// FUNCTION: DRIVER 0x007D1FD0
void CityLockManager::ClearActiveBarriers() {
    if (m_activeBarrierList.active_count != 0) {
        CityLockActiveBarrierNode *end = reinterpret_cast<CityLockActiveBarrierNode *>(&m_activeBarrierList.sentinel);
        for (CityLockActiveBarrierNode *it = m_activeBarrierList.sentinel.next; it != end; it = it->next) {
            it->ValuePtr()->DestroyPhysicsWall();
            it->ValuePtr()->Reset();
        }
    }
    for (int32_t i = 0; i < 12; ++i) {
        HideBarrierVisualSlot(&m_barrierVisualSlots[i]);
        m_barrierVisualSlots[i].m_isFree = 1;
    }
    m_activeBarrierList.Clear();
}

// FUNCTION: DRIVER 0x007D2180
bool CityLockManager::InsideLockedArea(Vec4f pos) {
    if (m_cityLockEnabled && m_boundaryActive) {
        ComputeClosestBoundaryPoint(&pos);
        return (m_boundaryDistanceMetric > 0.0f) ? 1 : 0;
    }
    return true;
}

// FUNCTION: DRIVER 0x007D21D0
void CityLockManager::RequestLockPackage(uint32_t packageEntityId) {
    UnrequestSpooledLockPackage();
    GetEngine()->m_spoolSystem->RequestEntityChecked(3, (uint16_t)packageEntityId, 0, 1);
    m_pendingPackageId = (uint16_t)packageEntityId;
    m_spoolState = 1;
    m_loadedPackageId = 0;
}

// FUNCTION: DRIVER 0x007D2230
void CityLockManager::OnLockPackageSpoolEvent(int32_t resourceKind) {
    if (m_spoolState != 3 && m_spoolState != 2) {
        m_spoolState = (resourceKind == 1) ? 3 : 2;
        return;
    }
    m_loadedPackageId = m_pendingPackageId;
    m_spoolState = 4;
    ClearActiveBarriers();
    int32_t ref = m_luaLoadCallbackRef;
    m_cityLockEnabled = 1;
    if (ref != -1) {
        m_luaLoadCallbackRef = -1;
        LuaCallback_InvokeVoid(g_lua_State, ref);
        LuaCallback_ReleaseRef(g_lua_State, ref);
    }
}

// FUNCTION: DRIVER 0x007D2350
LineSegmentQuery &LineSegmentQuery::Copy(const LineSegmentQuery &src) {
    m_segStart = src.m_segStart;
    m_segEnd = src.m_segEnd;
    m_queryPoint = src.m_queryPoint;
    m_segDelta = src.m_segDelta;
    m_clampedT = src.m_clampedT;
    m_offsetToPoint = src.m_offsetToPoint;
    m_closestPoint = src.m_closestPoint;
    m_distSq = src.m_distSq;
    return *this;
}

// FUNCTION: DRIVER 0x007D2410
void LineSegmentQueryResult::ResetExt() {
    m_extCount = 0;
    m_extVec0 = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_extVec1 = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: DRIVER 0x007D24A0
CityLockActiveBarrierList::Iterator CityLockActiveBarrierList::EraseNode(Iterator it) {
    CityLockActiveBarrierNode *node = it.node;
    CityLockActiveBarrierNode *prev = node->prev;
    CityLockActiveBarrierNode *next = node->next;
    prev->next = next;
    next->prev = prev;
    it.node->ValuePtr()->~CityLockActiveBarrier();
    CityLockActiveBarrierNode *dead = it.node;
    dead->prev = pool_free_head;
    ++free_count;
    --active_count;
    pool_free_head = dead;
    return Iterator(next);
}

// FUNCTION: DRIVER 0x007D24E0
void CityLockActiveBarrierList::PushBack(const CityLockActiveBarrier &src) {
    CityLockActiveBarrierNode *node = pool_free_head;
    if (free_count != 0) {
        CityLockActiveBarrierNode *nextFree = node->prev;
        new (node->ValuePtr()) CityLockActiveBarrier(src);
        --free_count;
        pool_free_head = nextFree;
    } else {
        new (node->ValuePtr()) CityLockActiveBarrier(src);
        pool_free_head++;
    }
    ++active_count;
    CityLockActiveBarrierNode *end = reinterpret_cast<CityLockActiveBarrierNode *>(&sentinel);
    node->prev = sentinel.prev;
    node->next = end;
    sentinel.prev->next = node;
    sentinel.prev = node;
}

// FUNCTION: DRIVER 0x007D2540
CityLockActiveBarrierList::Iterator CityLockActiveBarrierList::InsertBefore(Iterator beforeIt, const CityLockActiveBarrier &src) {
    CityLockActiveBarrierNode *node = pool_free_head;
    if (free_count != 0) {
        CityLockActiveBarrierNode *nextFree = node->prev;
        new (node->ValuePtr()) CityLockActiveBarrier(src);
        --free_count;
        pool_free_head = nextFree;
    } else {
        new (node->ValuePtr()) CityLockActiveBarrier(src);
        pool_free_head++;
    }
    ++active_count;
    CityLockActiveBarrierNode *prev = beforeIt.node->prev;
    node->prev = prev;
    node->next = beforeIt.node;
    beforeIt.node->prev = node;
    prev->next = node;
    return Iterator(node);
}

// FUNCTION: DRIVER 0x007D2600
void CityLockBarrierBuilder::Reset() {
    m_count = 0;
    do {
        m_barriers[m_count].Clear();
        ++m_count;
    } while (m_count < 200);
    m_count = 0;
}

// FUNCTION: DRIVER 0x007D2FE0
void CityLockBarrierBuilder::AddJunctionBarrier(void *junctionInfo, Vec4f pos) {
    (void)junctionInfo;
    uint32_t idx = m_count;
    CityLockBarrierDesc *desc = &m_barriers[idx];
    if (idx < 199) {
        m_count = idx + 1;
    }
    Mat44fInit xform = GetEngine()->GetCityLockManager()->BuildBoundaryTransformAtPoint(&pos);
    Vec4fInit dir = xform.row2;
    desc->m_pos = xform.row3;
    desc->m_pos.y = pos.y;
    desc->m_dir.CopyFrom(dir);
    desc->m_width = 4.0f;
}

// FUNCTION: DRIVER 0x007D3330
void CityLockBarrierBuilder::TestRoadSpanCrossing(RoadChunk *chunk, RoadSplineSpan *span, uint32_t spanIndex) {
    CityLockManager *clm = GetEngine()->m_cityLockManager;
    float d0 = clm->GetSignedDistanceToBoundary(span->GetSubsegmentStartPosition(spanIndex));
    float d1 = clm->GetSignedDistanceToBoundary(span->GetSubsegmentEndPosition(spanIndex));
    if ((d0 <= 0.0f && d1 >= 0.0f) || (d0 >= 0.0f && d1 <= 0.0f)) {
        AddRoadSpanBarrier(chunk, span, spanIndex);
    }
}

// FUNCTION: DRIVER 0x007D33D0
void CityLockBarrierBuilder::ProcessRoadSpansRange(RoadChunk *chunk, RoadSplineSpan *span, uint32_t endIdx, uint32_t startIdx) {
    for (; endIdx > startIdx; ++startIdx) {
        TestRoadSpanCrossing(chunk, span, startIdx);
    }
}

// FUNCTION: DRIVER 0x007D34F0
void CityLockBarrierBuilder::ProcessRoadSectionsRange(RoadChunk *chunk, RoadSplineSpan *sectionsBase, uint32_t endIdx, uint32_t startIdx) {
    for (; endIdx > startIdx; ++startIdx) {
        TestRoadSectionCrossing(chunk, &sectionsBase[startIdx]);
    }
}

// FUNCTION: DRIVER 0x007D3630
void CityLockBarrierBuilder::GenerateFromRoadNetwork() {
    Reset();
    const RoadAtlas *tbl = g_TrafficSettingsTable;
    RoadSegment *chunk = tbl->m_roads;
    uint32_t count = tbl->m_roadCount;
    for (uint32_t i = 0; i < count; ++i) {
        TestRoadChunkCrossing(chunk);
        ++chunk;
    }
}

// FUNCTION: DRIVER 0x007D3670
void CityLockBarrierDesc::Clear() {
    m_pos = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_dir = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_width = 0.0f;
}

// FUNCTION: DRIVER 0x007D36F0
CityLockBarrierDesc::CityLockBarrierDesc() {
    m_pos = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_dir = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_width = 0.0f;
}

// FUNCTION: DRIVER 0x007D3770
CityLockBarrierDesc::~CityLockBarrierDesc() {
    m_pos = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_dir = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_width = 0.0f;
}

// FUNCTION: DRIVER 0x007D37F0
void CityLockPhysicsWall::Destroy() {
    if (m_physicsBody != 0) {
        PhysicsBody_Destroy(m_physicsBody);
        m_physicsBody = 0;
    }
}

// FUNCTION: DRIVER 0x007D3C20
CityLockPhysicsWall::CityLockPhysicsWall() : m_physicsBody(0) {
}

// FUNCTION: DRIVER 0x007D3C50
void CityLockActiveBarrier::Reset() {
    m_visualSlotIndex = 0xFFFFFF;
    m_segment = 0;
}

// FUNCTION: DRIVER 0x007D3C70
void CityLockActiveBarrier::SpawnPhysicsWall() {
    if (m_segment != 0) {
        m_physicsWall.Create(m_segment->m_pos, m_segment->m_dir, m_segment->m_width);
    }
}

// FUNCTION: DRIVER 0x007D3CC0
void CityLockActiveBarrier::DestroyPhysicsWall() {
    m_physicsWall.Destroy();
}

// FUNCTION: DRIVER 0x007D3CD0
CityLockBarrierVisualSlot::CityLockBarrierVisualSlot() {
    m_isFree = 0;
    m_lowerMarkerId = 0xFFFFFFFF;
    m_upperMarkerId = 0xFFFFFFFF;
}

// FUNCTION: DRIVER 0x007D3CF0
CityLockActiveBarrier::CityLockActiveBarrier(const CityLockActiveBarrier &src) {
    m_visualSlotIndex = 0xFFFFFF;
    m_segment = 0;
    m_segment = src.m_segment;
    m_visualSlotIndex = src.m_visualSlotIndex;
    m_hasVisualSlot = src.m_hasVisualSlot;
}

// FUNCTION: DRIVER 0x007D3F10
CityLockActiveBarrier::CityLockActiveBarrier() {
    m_visualSlotIndex = 0xFFFFFF;
    m_segment = 0;
}

// FUNCTION: DRIVER 0x007D3F30
float CityLockActiveBarrier::GetDistanceToNearestPlayer() const {
    if (m_segment != 0) {
        return CityLockBarrierSegment_DistanceToNearestPlayer(m_segment);
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x007D42B0
void RouteArrowsManager::SetSimpleDrawMode(int32_t playerIdx, bool8_t enabled) {
    m_slots[playerIdx].m_simpleDrawMode = enabled;
}

// FUNCTION: DRIVER 0x007D42D0
void RouteArrowsManager::SetActiveArrowColour(int32_t playerIdx, uint32_t rgbaPacked) {
    m_slots[playerIdx].m_activeArrowColour = rgbaPacked;
}

// FUNCTION: DRIVER 0x007D42F0
void RouteArrowsManager::SetInactiveArrowColour(int32_t playerIdx, uint32_t rgbaPacked) {
    m_slots[playerIdx].m_inactiveArrowColour = rgbaPacked;
}

// FUNCTION: DRIVER 0x007D4310
void RouteArrowsManager::SetDistanceToShowArrowsInFront(int32_t playerIdx, float distanceM) {
    m_slots[playerIdx].m_distanceInFront = distanceM;
}

// FUNCTION: DRIVER 0x007D4330
void RouteArrowsManager::SetDistanceToShowArrowsBehind(int32_t playerIdx, float distanceM) {
    m_slots[playerIdx].m_distanceBehind = distanceM;
}

// ===========================================================================
// Road spawn scoring, chase parameters and timers
// ===========================================================================

// FUNCTION: DRIVER 0x007F9090
__declspec(noinline) void __cdecl LaneIntervalSort_PushHeap(
    LaneIntervalEventHeapIter first,
    ptrdiff_t holeIdx,
    ptrdiff_t topIdx,
    LaneIntervalEventHeap val) {
    for (ptrdiff_t idx = (holeIdx - 1) / 2;
         topIdx < holeIdx && *(first + idx) < val;
         idx = (holeIdx - 1) / 2) {
        *(first + holeIdx) = *(first + idx);
        holeIdx = idx;
    }
    *(first + holeIdx) = val;
}

// FUNCTION: DRIVER 0x007F9110
LaneIntervalEventCopyIter __cdecl Pair8_CopyBackward(
    LaneIntervalEventCopyIter first,
    LaneIntervalEventCopyIter last,
    LaneIntervalEventCopyIter destEnd) {
    while (first != last) {
        *--destEnd = *--last;
    }
    return destEnd;
}

// FUNCTION: DRIVER 0x007F9310
void __cdecl LaneIntervalSort_Median3(
    LaneIntervalEventIter first,
    LaneIntervalEventIter mid,
    LaneIntervalEventIter last) {
    if (*mid < *first) {
        std::iter_swap(mid, first);
    }
    if (*last < *mid) {
        std::iter_swap(last, mid);
    }
    if (*mid < *first) {
        std::iter_swap(mid, first);
    }
}

// FUNCTION: DRIVER 0x007F93F0 SIZE 0x9B
void __cdecl LaneIntervalSort_AdjustHeap(
    LaneIntervalEventHeapIter first,
    ptrdiff_t holeIdx,
    ptrdiff_t count,
    LaneIntervalEventHeap val) {
    ptrdiff_t topIdx = holeIdx;
    ptrdiff_t idx = holeIdx + holeIdx + 2;
    for (; idx < count; idx = idx + idx + 2) {
        if (*(first + idx) < *(first + (idx - 1))) {
            --idx;
        }
        *(first + holeIdx) = *(first + idx);
        holeIdx = idx;
    }
    if (idx == count) {
        *(first + holeIdx) = *(first + (count - 1));
        holeIdx = count - 1;
    }
    LaneIntervalSort_PushHeap(first, holeIdx, topIdx, val);
}

// FUNCTION: DRIVER 0x007FB5A0 SIZE 0x7B
void __cdecl RoadSpawnCandidate_PushHeap(
    RoadSpawnCandidateIter first,
    ptrdiff_t holeIdx,
    ptrdiff_t topIdx,
    RoadSpawnCandidate val) {
    for (ptrdiff_t idx = (holeIdx - 1) / 2;
         topIdx < holeIdx && *(first + idx) < val;
         idx = (holeIdx - 1) / 2) {
        *(first + holeIdx) = *(first + idx);
        holeIdx = idx;
    }
    *(first + holeIdx) = val;
}

// FUNCTION: DRIVER 0x007FB620
RoadSpawnCandidateIter __cdecl RoadSpawnCandidate_CopyBackward(
    RoadSpawnCandidateIter first,
    RoadSpawnCandidateIter last,
    RoadSpawnCandidateIter destEnd) {
    while (first != last) {
        *--destEnd = *--last;
    }
    return destEnd;
}

// FUNCTION: DRIVER 0x007FB660
void __cdecl RoadSpawnCandidate_MedianOf3(
    RoadSpawnCandidateIter first,
    RoadSpawnCandidateIter mid,
    RoadSpawnCandidateIter last) {
    if (*mid < *first) {
        std::iter_swap(mid, first);
    }
    if (*last < *mid) {
        std::iter_swap(last, mid);
    }
    if (*mid < *first) {
        std::iter_swap(mid, first);
    }
}

// FUNCTION: DRIVER 0x007FC5E0
void RoadSpawnRandomScorer::SetParams(float paramA, float paramB) {
    m_paramA = paramA;
    m_paramB = paramB;
}

static __forceinline void RingRotMat44_SetRotationY(Mat44fOps &m, float angle) {
    m.SetIdentity();
    float c = Math_FastSin(angle + 1.5707963705062866f);
    float s = Math_FastSin(angle);
    m.row0.x = c;
    m.row0.z = -s;
    m.row2.x = s;
    m.row2.z = c;
}

static __forceinline AIVec4 RingRotMat44_RotateVec(const Mat44fOps &m, const AIVec4 &v) {
    AIVec4 r0(m.row0.x, m.row0.y, m.row0.z, m.row0.w);
    AIVec4 r1(m.row1.x, m.row1.y, m.row1.z, m.row1.w);
    AIVec4 r2(m.row2.x, m.row2.y, m.row2.z, m.row2.w);
    return (r0 * v.x + r1 * v.y) + r2 * v.z;
}

// FUNCTION: DRIVER 0x007FC720
void RoadSpawnRingScorer::BuildTargetRing(
    AIVec4 center,
    float radius,
    float startAngle,
    bool halfStepOffset) {
    float step = 6.2831854820251465f / static_cast<float>(static_cast<uint32_t>(m_maxResults));
    float angle = startAngle;
    if (halfStepOffset) {
        angle += step;
    }
    uint32_t i = 0;
    if (static_cast<uint32_t>(m_maxResults) > 0) {
        AIVec4 origin;
        origin.x = center.x;
        origin.y = center.y;
        origin.z = center.z;
        origin.w = center.w;
        _ReadWriteBarrier();
        do {
            Mat44fOps rot;
            rot.SetIdentity();
            RingRotMat44_SetRotationY(rot, angle);
            angle += step;
            AIVec4 dir = RingRotMat44_RotateVec(rot, AIVec4(radius, 0.0f, 0.0f, 0.0f));
            Vec4f pt;
            pt.x = dir.x + origin.x;
            pt.y = dir.y + origin.y;
            pt.z = dir.z + origin.z;
            pt.w = dir.w + origin.w;
            m_ringTargetPoints[i] = pt;
            ++i;
        } while (i < static_cast<uint32_t>(m_maxResults));
    }
}

// FUNCTION: DRIVER 0x007FD670
FelonyEventRecord *FelonyEventRecordList::FindByKeyPair(int32_t key0, int32_t key1) {
    FelonyEventRecord *it = m_records;
    FelonyEventRecord *end = m_records + m_count;
    for (; it != end; ++it) {
        if (key0 == it->m_key0 && key1 == it->m_key1) {
            return it;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x007FD7F0
int32_t FelonyTimer::IsFull() const {
    return (m_remaining / m_duration == 1.0f) ? 1 : 0;
}

static __forceinline float ClampFloat(float v, float lo, float hi) {
    float r = (v > hi) ? hi : v;
    return (r < lo) ? lo : r;
}

// FUNCTION: DRIVER 0x007FFB10
void FelonyTimer::Tick() {
    if (m_isPaused == 0) {
        m_remaining -= m_stepRate;
        m_remaining = ClampFloat(m_remaining, 0.0f, m_remaining);
        if (m_remaining == 0.0f) {
            m_hasExpired = 1;
        }
    }
}

// FUNCTION: DRIVER 0x007FFBF0
AIDrivingParams FelonyChase::BuildGetawayDrivingParams() const {
    AIDrivingParams out = m_baseGetawayDrivingParams;
    if (m_catchupWindowTicks == 0 && m_getawayHelperTicks != 0) {
        out.m_rubberBandPlayerFollowDistance = m_normalRbRadiusFollowDistMult * m_radius;
    } else {
        out.m_flag2E = 0;
        out.m_rubberBandVelocity0 = m_fullPaRbVelocity0;
        out.m_rubberBandVelocity1 = m_fullPaRbVelocity1;
        out.m_rubberBandPlayerStrength = m_fullPaRbPlayerStrength;
        out.m_rubberBandPlayerFollowDistance = m_fullPaRbPlayerFollowDistance;
        out.m_rubberBandPlayerFollowRange = m_fullPaRbPlayerFollowRange;
        out.m_rubberBandCatchupPerformanceTweak = m_fullPaRbCatchupPerformanceTweak;
    }
    return out;
}

// FUNCTION: DRIVER 0x00801760
FelonyActiveMapIter FelonyActiveMap::Find(const uint32_t &keyVehicle) {
    FelonyActiveMapLink *lb = m_sentinel.next;
    FelonyActiveMapLink *end = &m_sentinel;
    while (lb != end && static_cast<FelonyActiveMapNode *>(lb)->key < keyVehicle) {
        lb = lb->next;
    }
    FelonyActiveMapLink *ub = lb;
    while (ub != end && !(keyVehicle < static_cast<FelonyActiveMapNode *>(ub)->key)) {
        ub = ub->next;
    }
    if (lb != ub) {
        return FelonyActiveMapIter(lb);
    }
    return FelonyActiveMapIter(end);
}

// FUNCTION: DRIVER 0x007FBF90
void RoadSpawnScorerVariantA::SetTargetVehicle(GameVehicle *vehicle) { m_targetVehicle = vehicle; }

// FUNCTION: DRIVER 0x007FBFA0
void RoadSpawnScorerVariantA::SetTargetDistance(float distance) { m_targetDistance = distance; }

// FUNCTION: DRIVER 0x007FBFD0
void RoadSpawnScorerAhead::SetTargetVehicle(GameVehicle *vehicle) { m_targetVehicle = vehicle; }

// FUNCTION: DRIVER 0x007FBFE0
void RoadSpawnScorerAhead::SetTargetDistance(float distance) { m_targetDistance = distance; }

// FUNCTION: DRIVER 0x007FC020
void RoadSpawnScorerVariantC::SetTargetVehicle(GameVehicle *vehicle) { m_targetVehicle = vehicle; }

// FUNCTION: DRIVER 0x007FC030
void RoadSpawnScorerVariantC::SetTargetDistance(float distance) { m_targetDistance = distance; }

// FUNCTION: DRIVER 0x007FC060
void RoadSpawnScorerBehind::SetTargetVehicle(GameVehicle *vehicle) { m_targetVehicle = vehicle; }

// FUNCTION: DRIVER 0x007FC070
void RoadSpawnScorerBehind::SetTargetDistance(float distance) { m_targetDistance = distance; }

// FUNCTION: DRIVER 0x007FC2F0
void RoadSpawnScorerSide::SetTargetVehicle(GameVehicle *vehicle) { m_targetVehicle = vehicle; }

// FUNCTION: DRIVER 0x007FC300
void RoadSpawnScorerSide::SetTargetDistance(float distance) { m_targetDistance = distance; }

// FUNCTION: DRIVER 0x007F9730
void __cdecl LaneIntervalSort_MedianOfNine(
    LaneIntervalEventIter first, LaneIntervalEventIter mid, LaneIntervalEventIter last) {
    ptrdiff_t count = last.m_ptr - first.m_ptr;
    if (count > 40) {
        ptrdiff_t step = (count + 1) / 8;
        LaneIntervalSort_Median3(first, first + step, first + step * 2);
        LaneIntervalSort_Median3(mid + -step, mid, mid + step);
        LaneIntervalSort_Median3(last + -step * 2, last + -step, last);
        LaneIntervalSort_Median3(first + step, mid, last + -step);
    } else {
        LaneIntervalSort_Median3(first, mid, last);
    }
}

// PC 1.04 initial values in .data.
uint32_t g_ShaderParam_CityLockMaskTexture = 0x5F317DF2u; // 0x00F4017C
uint32_t g_ShaderConstId_CityLockOverlayStyle = 0x6FB1BEB4u; // 0x00F40180

// FUNCTION: DRIVER 0x007FD850
GameVehicle **FelonyChase::GetTargetVehiclePtr() {
    return &m_targetVehicle;
}

// FUNCTION: DRIVER 0x007FD860 SIZE 0x7
int32_t FelonyChase::GetChaserCount() const {
    return m_chaserCount;
}

// FUNCTION: DRIVER 0x007FD840 SIZE 7
FelonyChaseChaser *FelonyChase::GetChasers() {
    return m_chasers;
}

Vec4f g_CityLockWorldOverlayParams;                 // 0x01438844
Vec4f g_CityLockMinimapOverlayParams;               // 0x01438854
uint64_t g_CityLockDefaultMaskTextureId;            // 0x01244D78
