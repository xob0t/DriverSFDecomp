#include "vehicle/VehicleSimArbiter.h"

// ============================================================================
// VehicleCarrierCallbackMgr
// ============================================================================

// FUNCTION: DRIVER 0x008F62E0
void VehicleCarrierCallbackMgr::ClearUnlinkLuaCallback(int32_t luaRef) {
    if (m_luaUnlinkCallbackRef != -1) {
        lua_rawgeti(g_lua_State, LUA_REGISTRYINDEX, luaRef);
        lua_rawgeti(g_lua_State, LUA_REGISTRYINDEX, m_luaUnlinkCallbackRef);
        if (lua_rawequal(g_lua_State, -1, -2) == 1) {
            lua_settop(g_lua_State, -3);
            luaL_unref(g_lua_State, LUA_REGISTRYINDEX, m_luaUnlinkCallbackRef);
            m_luaUnlinkCallbackRef = -1;
        } else {
            lua_settop(g_lua_State, -3);
        }
    }
}

// FUNCTION: DRIVER 0x008F6370
void VehicleCarrierCallbackMgr::NotifyVehicleMounted(VehicleHandle vehA, VehicleHandle vehB) {
    IntrusiveNode<int32_t> *end = reinterpret_cast<IntrusiveNode<int32_t> *>(&m_mountCallbacks.sentinel);
    for (IntrusiveNode<int32_t> *it = m_mountCallbacks.sentinel.next; it != end; it = it->next) {
        lua_rawgeti(g_lua_State, LUA_REGISTRYINDEX, it->value);
        Lua_PushGameVehicle(g_lua_State, vehA);
        Lua_PushGameVehicle(g_lua_State, vehB);
        Lua_PCall(g_lua_State, 2, 0, 1);
    }
}

// FUNCTION: DRIVER 0x008F63F0
void VehicleCarrierCallbackMgr::NotifyVehicleUnlinked(VehicleHandle veh) {
    if (m_luaUnlinkCallbackRef != -1) {
        lua_rawgeti(g_lua_State, LUA_REGISTRYINDEX, m_luaUnlinkCallbackRef);
        Lua_PushGameVehicle(g_lua_State, veh);
        Lua_PCall(g_lua_State, 1, 0, 1);
    }
}

// FUNCTION: DRIVER 0x008F6440
void VehicleCarrierCallbackMgr::Reset() {
    m_mountCallbacks.pool_free_head = m_mountCallbacks.nodes;
    m_mountCallbacks.free_count = 0;
    m_mountCallbacks.active_count = 0;
    IntrusiveNode<int32_t> *sent = reinterpret_cast<IntrusiveNode<int32_t> *>(&m_mountCallbacks.sentinel);
    m_mountCallbacks.sentinel.next = sent;
    m_mountCallbacks.sentinel.prev = sent;
    m_luaUnlinkCallbackRef = -1;
}

// FUNCTION: DRIVER 0x008F6520
void VehicleCarrierCallbackMgr::AddMountLuaCallback(int32_t luaRef) {
    if (m_mountCallbacks.active_count < 4) {
        lua_rawgeti(g_lua_State, LUA_REGISTRYINDEX, luaRef);
        luaRef = luaL_ref(g_lua_State, LUA_REGISTRYINDEX);
        m_mountCallbacks.PushFront(&luaRef);
    }
}

// ============================================================================
// DemoPathFollowEntry & DemoVehiclePathFollowerMgr
// ============================================================================

// FUNCTION: DRIVER 0x008F6600
void DemoPathFollowEntry::Step120Hz() {
    m_cutsceneTrack->StepAtTime(&m_startSimTime);
    float next = m_elapsedTime + (1.0f / 120.0f);
    m_elapsedTime = next;
    m_syncTime = next;
}

// FUNCTION: DRIVER 0x008F6760
void DemoVehiclePathFollowerMgr::Update() {
    DemoPathMapNode *it = m_activeMapSentinel.m_next;
    DemoPathMapNode *end = reinterpret_cast<DemoPathMapNode *>(&m_activeMapSentinel);
    while (it != end) {
        if (it->m_entry.m_key->IsSplineFollowerDeviated()) {
            CutsceneVehicleTrack *track = it->m_entry.m_value.m_cutsceneTrack;
            it->m_entry.m_value.m_cutsceneTrack = 0;
            track->StopPlayback();
            track->SetTargetVehicle(VehicleHandle(0));
            it->m_entry.m_key->SetControlMode(0);
            DemoPathMapNode *prev = it->m_prev;
            DemoPathMapNode *next = it->m_next;
            prev->m_next = next;
            next->m_prev = prev;
            it->m_prev = m_poolFreeHead;
            ++m_poolFreeCount;
            --m_activeCount;
            m_poolFreeHead = it;
            it = next;
            end = reinterpret_cast<DemoPathMapNode *>(&m_activeMapSentinel);
        } else {
            it->m_entry.m_value.m_cutsceneTrack->ApplyAtTime(&it->m_entry.m_value.m_startSimTime, 1);
            it = it->m_next;
        }
    }
}

// FUNCTION: DRIVER 0x008F6960
void DemoVehiclePathFollowerMgr::StopGameVehiclePathFollowing(GameVehicle *veh) {
    DemoPathMapRange range;
    EqualRange(&range, veh);
    DemoPathMapNode *it = range.first;
    if (it == range.second) {
        it = reinterpret_cast<DemoPathMapNode *>(&m_activeMapSentinel);
    }
    if (it != reinterpret_cast<DemoPathMapNode *>(&m_activeMapSentinel)) {
        CutsceneVehicleTrack *track = it->m_entry.m_value.m_cutsceneTrack;
        it->m_entry.m_value.m_cutsceneTrack = 0;
        track->StopPlayback();
        track->SetTargetVehicle(VehicleHandle(0));
        veh->SetControlMode(0);
        DemoPathMapNode *prev = it->m_prev;
        DemoPathMapNode *next = it->m_next;
        prev->m_next = next;
        next->m_prev = prev;
        it->m_prev = m_poolFreeHead;
        ++m_poolFreeCount;
        --m_activeCount;
        m_poolFreeHead = it;
    }
}

// FUNCTION: DRIVER 0x008F6A10 SIZE 0x49
__declspec(noinline) DemoPathMapRange *DemoVehiclePathFollowerMgr::EqualRange(
    DemoPathMapRange *out,
    GameVehicle * const &key)
{
    DemoPathMapNode *first = m_activeMapSentinel.m_next;
    DemoPathMapNode *end = reinterpret_cast<DemoPathMapNode *>(&m_activeMapSentinel);
    while (first != end && first->m_entry.m_key < key) {
        first = first->m_next;
    }
    DemoPathMapNode *second = first;
    while (second != end && !(key < second->m_entry.m_key)) {
        second = second->m_next;
    }
    out->first = first;
    out->second = second;
    return out;
}

// FUNCTION: DRIVER 0x008F6A60
DemoPathFollowEntry &DemoVehiclePathFollowerMgr::FindOrInsert(GameVehicle * const &key) {
    DemoPathMapRange range;
    EqualRange(&range, key);
    DemoPathMapNode *pos = range.first;
    if (pos != range.second) {
        return pos->m_entry.m_value;
    }
    DemoPathMapNode *node = Pool28_AllocAndCopy20(DemoPathMapPair(key, DemoPathFollowEntry()));
    DemoPathMapNode *prev = pos->m_prev;
    node->m_next = pos;
    node->m_prev = prev;
    pos->m_prev = node;
    prev->m_next = node;
    return node->m_entry.m_value;
}

// ============================================================================
// VehicleSimAnchor subclasses
// ============================================================================

// FUNCTION: DRIVER 0x008F6B30
__declspec(noinline) void VehicleTargetSimAnchor::Init(
    GameVehicle *veh,
    float innerRadius,
    float outerRadius,
    float priorityWeight,
    float secondaryPriority,
    int32_t priorityTier,
    int32_t roleMode,
    bool8_t isEnabled)
{
    m_innerRadius = innerRadius;
    m_outerRadius = outerRadius;
    m_vehicle = veh;
    m_roleMode = roleMode;
    m_priorityWeight = priorityWeight;
    m_isEnabled = isEnabled;
    m_secondaryPriority = secondaryPriority;
    m_priorityTier = priorityTier;
}

// FUNCTION: DRIVER 0x008F6C90
__declspec(noinline) void PlayerSpoolSimAnchor::Init(
    int32_t spoolSlot,
    float innerRadius,
    float outerRadius,
    float priorityWeight,
    int32_t roleMode,
    bool8_t isEnabled)
{
    m_spoolSlot = spoolSlot;
    m_innerRadius = innerRadius;
    m_outerRadius = outerRadius;
    m_priorityWeight = priorityWeight;
    m_roleMode = roleMode;
    m_isEnabled = isEnabled;
}

// FUNCTION: DRIVER 0x008F6E60
__declspec(noinline) void PropSimAnchor::Init(
    const RuntimePropHandle &propHandle,
    float innerRadius,
    float outerRadius,
    float priorityWeight,
    int32_t roleMode,
    bool8_t isEnabled)
{
    m_propHandle = propHandle;
    m_innerRadius = innerRadius;
    m_outerRadius = outerRadius;
    m_priorityWeight = priorityWeight;
    m_roleMode = roleMode;
    m_isEnabled = isEnabled;
}

// FUNCTION: DRIVER 0x008F6F30
Mat44fEx PropSimAnchor::GetWorldMatrix() const {
    GetEngine();
    uint32_t gen = *reinterpret_cast<const uint32_t volatile *>(&m_propHandle.m_generation);
    RuntimeProp *prop = m_propHandle.m_prop;
    RuntimePropHandle tmp;
    tmp.m_prop = prop;
    *reinterpret_cast<uint32_t volatile *>(&tmp.m_generation) = gen;
    return tmp.m_prop->GetTransformReturnOut();
}

// ============================================================================
// VehicleSimulationArbiter
// ============================================================================

// FUNCTION: DRIVER 0x008F7080
void VehicleSimulationArbiter::Init() {
    ObjectPool_Create(0x49, 0x19);
    m_updateCountdown = 0;
    m_tier1AnchorCount = 0;
    m_tier2AnchorCount = 0;
}

// FUNCTION: DRIVER 0x008F7120
__declspec(noinline) VehicleSimAnchorHandle VehicleSimulationArbiter::FindVehicleAnchor(PodVehicleHandle veh) {
    VehicleSimAnchor **it = m_anchors.Begin();
    VehicleSimAnchor **end = m_anchors.End();
    for (; it != end; ++it) {
        VehicleSimAnchor *anchor = *it;
        if (anchor->m_anchorKind == 2 &&
            static_cast<VehicleTargetSimAnchor *>(anchor)->GetVehicle() == veh) {
            return VehicleSimAnchorHandle(anchor);
        }
    }
    return VehicleSimAnchorHandle(0);
}

// FUNCTION: DRIVER 0x008F7180
__declspec(noinline) bool VehicleSimulationArbiter::TryDemoteVehicleToCarrier(PodVehicleHandle veh) {
    if (!veh->IsActive() || veh->m_simMode != 3) {
        return true;
    }
    if (!veh->BeginClosePanelsForSimDemotion()) {
        return false;
    }
    veh->TransitionSimulationMode(2);
    if (veh->m_simMode != 2 && veh->m_simMode != 1) {
        return false;
    }
    return true;
}

// FUNCTION: DRIVER 0x008F7410
__declspec(noinline) VehicleSimAnchorHandle VehicleSimulationArbiter::AllocVehicleTargetAnchor(
    PodVehicleHandle veh,
    float innerRadius,
    float outerRadius,
    float priorityWeight,
    float secondaryPriority,
    int32_t priorityTier,
    int32_t roleMode,
    bool8_t isEnabled)
{
    if (ObjectPool_GetFreeCount(0x49) > 0) {
        ClassFactoryHandle h = ClassFactory_MakeObject(0xFD);
        VehicleTargetSimAnchor *anchor = static_cast<VehicleTargetSimAnchor *>(h.m_ptr);
        ClassFactory_GetClassInfo(0xFD);
        anchor->Init(veh.m_ptr, innerRadius, outerRadius, priorityWeight, secondaryPriority, priorityTier, roleMode, isEnabled);
        return VehicleSimAnchorHandle(anchor);
    }
    return VehicleSimAnchorHandle(0);
}

// FUNCTION: DRIVER 0x008F74A0
__declspec(noinline) VehicleSimAnchorHandle VehicleSimulationArbiter::AllocPlayerSpoolAnchor(
    int32_t spoolSlot,
    float innerRadius,
    float outerRadius,
    float priorityWeight,
    int32_t roleMode,
    bool8_t isEnabled)
{
    if (ObjectPool_GetFreeCount(0x49) > 0) {
        ClassFactoryHandle h = ClassFactory_MakeObject(0xFE);
        PlayerSpoolSimAnchor *anchor = static_cast<PlayerSpoolSimAnchor *>(h.m_ptr);
        ClassFactory_GetClassInfo(0xFE);
        anchor->Init(spoolSlot, innerRadius, outerRadius, priorityWeight, roleMode, isEnabled);
        return VehicleSimAnchorHandle(anchor);
    }
    return VehicleSimAnchorHandle(0);
}

// FUNCTION: DRIVER 0x008F7520
__declspec(noinline) VehicleSimAnchorHandle VehicleSimulationArbiter::AllocPropAnchor(
    const RuntimePropHandle &propHandle,
    float innerRadius,
    float outerRadius,
    float priorityWeight,
    int32_t roleMode,
    bool8_t isEnabled)
{
    if (ObjectPool_GetFreeCount(0x49) > 0) {
        ClassFactoryHandle h = ClassFactory_MakeObject(0xFF);
        PropSimAnchor *anchor = static_cast<PropSimAnchor *>(h.m_ptr);
        ClassFactory_GetClassInfo(0xFF);
        anchor->Init(propHandle, innerRadius, outerRadius, priorityWeight, roleMode, isEnabled);
        return VehicleSimAnchorHandle(anchor);
    }
    return VehicleSimAnchorHandle(0);
}

// FUNCTION: DRIVER 0x008F7930
void VehicleSimulationArbiter::CancelPendingDemotionsForKept(FixedArray8Cap48 *activeScores) {
    GetEngine();
    SimScorePair *it = activeScores->m_data;
    SimScorePair *end = it + activeScores->m_count;
    for (; it != end; ++it) {
        if (!FloatEqual(it->m_score, 0.0f, 5e-6f) && it->m_vehicle->IsPanelClosePendingForDemotion()) {
            it->m_vehicle->EndClosePanelsForSimDemotion();
        }
    }
}

// FUNCTION: DRIVER 0x008F79C0
bool VehicleSimulationArbiter::PromoteCandidateWithEviction(
    PodVehicleHandle veh,
    float score,
    FixedArray8Cap48 *activeScores)
{
    GetEngine();
    veh->TransitionSimulationMode(3);
    if (veh->m_simMode == 3) {
        return true;
    }
    if (activeScores->m_count != 0 && score > activeScores->m_data[0].m_score) {
        if (TryDemoteVehicleToCarrier(activeScores->m_data[0].m_vehicle)) {
            activeScores->EraseAt(activeScores->m_data);
            if (PromoteCandidateWithEviction(veh, score, activeScores)) {
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x008F7A50
__declspec(noinline) void VehicleSimulationArbiter::DestroyAnchorPtr(VehicleSimAnchor **anchorSlot) {
    VehicleSimAnchor *anchor = *anchorSlot;
    int32_t poolId = ClassFactory_ClassOf(anchor);
    if (poolId != 0x5B) {
        anchor->~VehicleSimAnchor();
        ClassFactory_FreeObject(poolId, anchor);
    } else {
        if (anchor != 0) {
            delete anchor;
        }
    }
}

// FUNCTION: DRIVER 0x008F7B00
VehicleSimulationArbiter::VehicleSimulationArbiter() {
    m_activeDynamicScores.Clear();
    m_candidatePromotionScores.Clear();
    m_anchors.m_count = 0;
    m_updateCountdown = 0;
}

// FUNCTION: DRIVER 0x008F7B50 SIZE 0x76
void VehicleSimulationArbiter::RemovePlayerSpoolAnchor(int32_t spoolSlot) {
    VehicleSimAnchor **it = m_anchors.Begin();
    VehicleSimAnchor **end = m_anchors.End();
    while (it != end) {
        if ((*it)->m_anchorKind == 1 &&
            static_cast<PlayerSpoolSimAnchor *>(*it)->GetSpoolSlot() == spoolSlot) {
            DestroyAnchorAndDecrementTier(*it);
            m_anchors.EraseInline(it);
            return;
        }
        ++it;
    }
}

// FUNCTION: DRIVER 0x008F7BD0 SIZE 0xC3
__declspec(noinline) void VehicleSimulationArbiter::ClearPlayerSpoolAnchors() {
    VehicleSimAnchor **it = m_anchors.Begin();
    VehicleSimAnchor **end = m_anchors.End();
    while (it != end) {
        VehicleSimAnchor *anchor = *it;
        if (anchor->m_anchorKind == 1) {
            if (anchor->m_priorityTier == 1) {
                --m_tier1AnchorCount;
            } else if (anchor->m_priorityTier == 2) {
                --m_tier2AnchorCount;
            }
            int32_t poolId = ClassFactory_ClassOf(anchor);
            if (poolId != 0x5B) {
                anchor->~VehicleSimAnchor();
                ClassFactory_FreeObject(poolId, anchor);
            } else {
                delete anchor;
            }
            it = m_anchors.EraseInline(it);
            end = m_anchors.End();
        } else {
            ++it;
        }
    }
}

// FUNCTION: DRIVER 0x008F7CA0 SIZE 0x87
__declspec(noinline) void VehicleSimulationArbiter::RemoveVehicleTargetAnchor(PodVehicleHandle veh, int32_t priorityTier) {
    VehicleSimAnchor **it = m_anchors.Begin();
    VehicleSimAnchor **end = m_anchors.End();
    while (it != end) {
        if ((*it)->m_anchorKind == 2 &&
            (*it)->m_priorityTier == priorityTier &&
            static_cast<VehicleTargetSimAnchor *>(*it)->GetVehicle() == veh) {
            DestroyAnchorAndDecrementTier(*it);
            m_anchors.EraseInline(it);
            return;
        }
        ++it;
    }
}

// FUNCTION: DRIVER 0x008F7D30 SIZE 0xC3
__declspec(noinline) void VehicleSimulationArbiter::ClearVehicleTargetAnchors() {
    VehicleSimAnchor **it = m_anchors.Begin();
    VehicleSimAnchor **end = m_anchors.End();
    while (it != end) {
        VehicleSimAnchor *anchor = *it;
        if (anchor->m_anchorKind == 2) {
            if (anchor->m_priorityTier == 1) {
                --m_tier1AnchorCount;
            } else if (anchor->m_priorityTier == 2) {
                --m_tier2AnchorCount;
            }
            int32_t poolId = ClassFactory_ClassOf(anchor);
            if (poolId != 0x5B) {
                anchor->~VehicleSimAnchor();
                ClassFactory_FreeObject(poolId, anchor);
            } else {
                delete anchor;
            }
            it = m_anchors.EraseInline(it);
            end = m_anchors.End();
        } else {
            ++it;
        }
    }
}

// FUNCTION: DRIVER 0x008F7E00
void VehicleSimulationArbiter::RemovePropAnchor(const RuntimePropHandle &propHandle) {
    VehicleSimAnchor **it = m_anchors.Begin();
    VehicleSimAnchor **end = m_anchors.End();
    while (it != end) {
        if ((*it)->m_anchorKind == 3 &&
            static_cast<PropSimAnchor *>(*it)->GetPropHandle() == propHandle) {
            DestroyAnchorAndDecrementTier(*it);
            m_anchors.EraseInline(it);
            return;
        }
        ++it;
    }
}

// FUNCTION: DRIVER 0x008F7E90 SIZE 0xC3
__declspec(noinline) void VehicleSimulationArbiter::ClearPropAnchors() {
    VehicleSimAnchor **it = m_anchors.Begin();
    VehicleSimAnchor **end = m_anchors.End();
    while (it != end) {
        VehicleSimAnchor *anchor = *it;
        if (anchor->m_anchorKind == 3) {
            if (anchor->m_priorityTier == 1) {
                --m_tier1AnchorCount;
            } else if (anchor->m_priorityTier == 2) {
                --m_tier2AnchorCount;
            }
            int32_t poolId = ClassFactory_ClassOf(anchor);
            if (poolId != 0x5B) {
                anchor->~VehicleSimAnchor();
                ClassFactory_FreeObject(poolId, anchor);
            } else {
                delete anchor;
            }
            it = m_anchors.EraseInline(it);
            end = m_anchors.End();
        } else {
            ++it;
        }
    }
}

// FUNCTION: DRIVER 0x008F8410
void VehicleSimulationArbiter::Shutdown() {
    ClearPlayerSpoolAnchors();
    ClearVehicleTargetAnchors();
    ClearPropAnchors();
    ObjectPool_Destroy(0x49);
}

// FUNCTION: DRIVER 0x008F8440
__declspec(noinline) void VehicleSimulationArbiter::ExtractSortedActiveScores(FixedArray8Cap48 *outScores) {
    outScores->m_count = 0;
    SimScoreMapNode *end = reinterpret_cast<SimScoreMapNode *>(&m_activeDynamicScores.m_sentinelPrev);
    for (SimScoreMapNode *it = m_activeDynamicScores.m_sentinelNext; it != end; it = it->m_next) {
        if (static_cast<uint32_t>(outScores->m_count) < 48) {
            SimScorePair *slot = &outScores->m_data[outScores->m_count];
            if (slot != 0) {
                *slot = it->m_entry.m_value;
            }
            ++outScores->m_count;
        }
    }
    SimScorePair *first = outScores->m_data;
    SimScorePair *last = first + outScores->m_count;
    Pair8_IntroSortPred(first, last, last - first, SimScorePair_CompareAsc);
}

// FUNCTION: DRIVER 0x008F84B0
void VehicleSimulationArbiter::ExtractSortedCandidateScores(CandidateScoreArray100 *outScores) {
    outScores->m_count = 0;
    SimScoreMapNode *end = reinterpret_cast<SimScoreMapNode *>(&m_candidatePromotionScores.m_sentinelPrev);
    for (SimScoreMapNode *it = m_candidatePromotionScores.m_sentinelNext; it != end; it = it->m_next) {
        if (m_activeDynamicScores.m_activeCount < 48) {
            SimScorePair *slot = &outScores->m_data[outScores->m_count];
            if (slot != 0) {
                *slot = it->m_entry.m_value;
            }
            ++outScores->m_count;
        }
    }
    SimScorePair *first = outScores->m_data;
    SimScorePair *last = first + outScores->m_count;
    Pair8_IntroSortPred(first, last, last - first, SimScorePair_CompareDesc);
}

// FUNCTION: DRIVER 0x008F8530
__declspec(noinline) bool VehicleSimulationArbiter::EvictLowerTier2Anchor(float secondaryPriority) {
    FixedArray4Cap25 *anchors = &m_anchors;
    VehicleSimAnchor **first = anchors->Begin();
    VehicleSimAnchor **last = anchors->End();
    StdSort_IntroSort_Ptr32(first, last, last - first, AnchorPtr_CompareForEviction);
    if (first != anchors->End() &&
        (*first)->m_priorityTier == 2 &&
        secondaryPriority < (*first)->m_secondaryPriority) {
        --m_tier2AnchorCount;
        DestroyAnchorPtr(first);
        AnchorPtrPod pos;
        pos.m_ptr = first;
        anchors->EraseAt(pos);
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x008F85B0
__declspec(noinline) bool VehicleSimulationArbiter::EvictLowestTier2Anchor() {
    FixedArray4Cap25 *anchors = &m_anchors;
    VehicleSimAnchor **first = anchors->Begin();
    VehicleSimAnchor **last = anchors->End();
    StdSort_IntroSort_Ptr32(first, last, last - first, AnchorPtr_CompareForEviction);
    if (first != anchors->End() && (*first)->m_priorityTier == 2) {
        --m_tier2AnchorCount;
        DestroyAnchorPtr(first);
        AnchorPtrPod pos;
        pos.m_ptr = first;
        anchors->EraseAt(pos);
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x008F8620
bool VehicleSimulationArbiter::ReserveTier1AnchorSlot() {
    bool reserved = false;
    if (m_tier1AnchorCount + m_tier2AnchorCount < 25) {
        reserved = true;
    } else if (m_tier2AnchorCount > 0) {
        reserved = EvictLowestTier2Anchor();
    }
    if (reserved) {
        ++m_tier1AnchorCount;
    }
    return reserved;
}

// FUNCTION: DRIVER 0x008F8660
__declspec(noinline) bool VehicleSimulationArbiter::ReserveTier2AnchorSlot(float secondaryPriority) {
    bool reserved = false;
    if (m_tier1AnchorCount + m_tier2AnchorCount < 25) {
        reserved = true;
    } else {
        reserved = EvictLowerTier2Anchor(secondaryPriority);
    }
    if (reserved) {
        ++m_tier2AnchorCount;
    }
    return reserved;
}

// FUNCTION: DRIVER 0x008F8950
void VehicleSimulationArbiter::AddVehicleTargetAnchor(
    PodVehicleHandle veh,
    int32_t priorityTier,
    float innerRadius,
    float outerRadius,
    float priorityWeight,
    float secondaryPriority,
    int32_t roleMode,
    bool8_t isEnabled)
{
    bool reserved = false;
    if (priorityTier == 1) {
        VehicleSimAnchorHandle existing = FindVehicleAnchor(veh);
        if (existing.m_ptr != 0) {
            RemoveVehicleTargetAnchor(veh, existing.m_ptr->m_priorityTier);
        }
        reserved = ReserveTier1AnchorSlot();
    } else if (priorityTier == 2) {
        reserved = ReserveTier2AnchorSlot(secondaryPriority);
    } else {
        return;
    }
    if (reserved) {
        VehicleSimAnchorHandle anchor = AllocVehicleTargetAnchor(
            veh, innerRadius, outerRadius, priorityWeight, secondaryPriority, priorityTier, roleMode, isEnabled);
        VehicleSimAnchor **slot = &m_anchors.m_data[m_anchors.m_count];
        if (slot != 0) {
            *slot = anchor.m_ptr;
        }
        ++m_anchors.m_count;
        if (priorityTier == 1) {
            m_updateCountdown = 0;
        }
    }
}

// FUNCTION: DRIVER 0x008F8A50
void VehicleSimulationArbiter::AddPropAnchor(const RuntimePropHandle &propHandle) {
    if (m_tier1AnchorCount + m_tier2AnchorCount >= 25) {
        if (m_tier2AnchorCount <= 0 || !EvictLowestTier2Anchor()) {
            return;
        }
    }
    ++m_tier1AnchorCount;
    VehicleSimAnchorHandle anchor = AllocPropAnchor(propHandle, 50.0f, 0.0f, 1.0f, 2, 0);
    VehicleSimAnchor **slot = &m_anchors.m_data[m_anchors.m_count];
    if (slot != 0) {
        *slot = anchor.m_ptr;
    }
    ++m_anchors.m_count;
}

// ============================================================================
// PhysicsVehicle::SetSimPrioritySqrt & FixedArray4Cap25::EraseAt
// ============================================================================

static __forceinline float ClampPriority01(float p) {
    if (p > 1.0f) {
        return 1.0f;
    }
    float r = p;
    if (p < 0.0f) {
        r = 0.0f;
    }
    return r;
}

// FUNCTION: DRIVER 0x008F8BB0
void PhysicsVehicle::SetSimPrioritySqrt(float priority) {
    float clamped = ClampPriority01(priority);
    FloatInVec tmp(clamped);
    FloatInVec copy = tmp;
    FloatInVec *res = Vec4_SafeSqrt(&tmp, &copy);
    m_simPrioritySqrt = res->ToFloat();
}

// FUNCTION: DRIVER 0x008F8CB0
__declspec(noinline) AnchorPtrIter FixedArray4Cap25::EraseAt(AnchorPtrPod pos) {
    VehicleSimAnchor **dst = pos.m_ptr;
    VehicleSimAnchor **src = dst + 1;
    VehicleSimAnchor **end = m_data + m_count;
    while (src != end) {
        *dst = *src;
        ++dst;
        ++src;
    }
    --m_count;
    return AnchorPtrIter(pos.m_ptr);
}
