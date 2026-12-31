#include "world/SkyDomeAnimatedProp.h"
#include "cockpit/DroppedAccessory.h"
#include <string.h>

// FUNCTION: DRIVER 0x0048FEC0
uint64_t GlutTable::FindUidByIndex(uint32_t index) const {
    for (uint32_t i = 0; i < m_count; ++i) {
        if (m_ids[i] == index) {
            uint64_t uid;
            // Packed UIDs follow the 16-bit ID array without alignment padding.
            const uint8_t *bytes = reinterpret_cast<const uint8_t *>(m_uids);
            memcpy(&uid, bytes + i * sizeof(uid), sizeof(uid));
            return uid;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x0048FF50
uint64_t GlutProvider::LookupUidByIndex(uint32_t index) {
    uint64_t result = 0;
    if (m_isLoaded) result = m_table->FindUidByIndex(index);
    return result;
}

// Keep the lifetime check separate from PedestrianPropManager so VC9 reloads
// the accessory pointer before calling its destructor.
// FUNCTION: DRIVER 0x00562530
bool DroppedAccessory::IsExpired() const {
    return m_ageSeconds > 2.0f;
}

// ============================================================================
// PropFragments Tail
// ============================================================================

// FUNCTION: DRIVER 0x00592360
void VehiclePartFragmentPool::SpliceNodeBefore(Iter pos, VehiclePartFragmentPool *src, Iter node) {
    if (pos.m_node != node.m_node) {
        Node *next = node.m_node->next;
        if (pos.m_node != next) {
            Node *posPrev = pos.m_node->prev;
            Node *prev = node.m_node->prev;
            if (src == this) {
                prev->next = next;
                next->prev = prev;
                node.m_node->next = pos.m_node;
                node.m_node->prev = posPrev;
                posPrev->next = node.m_node;
                pos.m_node->prev = node.m_node;
            } else {
                Node *copy = AllocVehiclePartNodeCopy(node.m_node->value);
                prev->next = next;
                next->prev = prev;
                copy->next = pos.m_node;
                copy->prev = posPrev;
                posPrev->next = copy;
                pos.m_node->prev = copy;
                node.m_node->value.~VehiclePartFragment();
                Node *n = node.m_node;
                n->prev = src->m_poolFreeHead;
                ++src->m_freeCount;
                --src->m_activeCount;
                src->m_poolFreeHead = n;
            }
        }
    }
}

static __forceinline ListenerPair *FindListenerByKey(ListenerPair *begin, ListenerPair *end, void *key) {
    for (; begin != end; ++begin) {
        if (begin->m_key == key) {
            break;
        }
    }
    return begin;
}

// FUNCTION: DRIVER 0x00592400 SIZE 0x4C
void ListenerPairArray::RemoveByKey(void *key) {
    ListenerPair *end = m_entries + m_count;
    ListenerPair *it = FindListenerByKey(m_entries, end, key);
    _ReadWriteBarrier();
    if (it != end) {
        for (ListenerPair *src = it + 1; src != end; ++src) {
            *(src - 1) = *src;
        }
        --m_count;
    }
}

// FUNCTION: DRIVER 0x005925C0
PropFragmentManager *PropFragmentManager::ScalarDeletingDtor(uint8_t flags) {
    this->PropFragmentManager::~PropFragmentManager();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00592630
void BallisticPropFragment::MarkExpired() {
    m_remainingTicks = -1200;
}

// FUNCTION: DRIVER 0x00592640
void BallisticPropFragment::BuildRenderSubmission(FragmentRenderSubmission *outSub) {
    outSub->m_bounds = *g_ModelBoundsTable[m_modelUidIndex];
    outSub->m_bounds.TransformByMatrix(&m_worldMat);
    outSub->m_flags = 0x200;
    outSub->m_flags |= 1;
    outSub->m_userPtr = this;
}

// FUNCTION: DRIVER 0x00593290
Vec4f __cdecl PropFragment_SampleWorldLightColor(const Vec4f *worldPos, const Mat44fEx *mat) {
    int32_t vp = GetEngineSingleton()->m_shiftRenderOwner->GetActiveViewportIndexClamped();
    Vec4f fogA;
    Vec4f fogB;
    CityState *cs = Engine::GetServiceRef(&Engine::m_cityState).ptr;
    EnvironmentLightingState *env = cs->m_viewports[vp].m_envLighting;
    env->GetFogShaderParams(&fogA, &fogB);
    Vec4f result;
    WorldLight_ComputeHeightAttenuatedAmbient(&result, &fogA, &fogB, worldPos, mat);
    return result;
}

// FUNCTION: DRIVER 0x00593310
void __cdecl PhysicsConstraint_SetParamType1A(void *constraint, float val) {
    PhysicsConstraint_SetLimitA(constraint, val, 0.0f, 1);
}

// FUNCTION: DRIVER 0x00593330
void __cdecl PhysicsConstraint_SetParamType2A(void *constraint, float val) {
    PhysicsConstraint_SetLimitA(constraint, 0.0f, val, 2);
}

// FUNCTION: DRIVER 0x00593350
void __cdecl PhysicsConstraint_SetAngularLimit(void *constraint, float val) {
    PhysicsConstraint_SetAngular(constraint, val, 1);
}

// FUNCTION: DRIVER 0x00593370
void __cdecl PhysicsConstraint_SetParamType1B(void *constraint, float val) {
    PhysicsConstraint_SetLimitB(constraint, val, 0.0f, 1);
}

// FUNCTION: DRIVER 0x00593390
void __cdecl PhysicsConstraint_SetParamType2B(void *constraint, float val) {
    PhysicsConstraint_SetLimitB(constraint, 0.0f, val, 2);
}

// FUNCTION: DRIVER 0x005933B0
PhysicsPropFragment::PhysicsPropFragment() {
    m_modelUidIndex = -1;
    m_carrierBody = 0;
    m_physicsConstraint = 0;
    m_flagCC = 0;
}

// FUNCTION: DRIVER 0x005933F0
__declspec(noinline) void PhysicsPropFragment::ReleasePhysics() {
    if (m_physicsConstraint != 0) {
        PhysicsConstraint_Destroy(m_physicsConstraint, 1);
        m_physicsConstraint = 0;
        m_carrierBody = 0;
        return;
    }
    if (m_carrierBody != 0) {
        PhysicsBody_Destroy(m_carrierBody);
    }
    m_physicsConstraint = 0;
    m_carrierBody = 0;
}

// FUNCTION: DRIVER 0x00593B70
void PhysicsPropFragment::BuildRenderSubmission(FragmentRenderSubmission *outSub) {
    outSub->m_bounds = *g_ModelBoundsTable[m_modelUidIndex];
    outSub->m_bounds.TransformByMatrix(
        &static_cast<const Mat44fEx &>(PhysicsBody_GetTransform(m_carrierBody).Multiply(m_localOffsetMat)));
    outSub->m_flags = 0x200;
    outSub->m_flags |= 1;
    outSub->m_userPtr = this;
    ++m_renderFrameCount;
}

// FUNCTION: DRIVER 0x00593BF0
Mat44fEx PhysicsPropFragment::GetInterpolatedTransform(float interpAlpha, uint32_t frameCounter) {
    float step = static_cast<float>(frameCounter & 3u);
    Mat44fEx bodyMat;
    PhysicsBody_GetTransformOut(&bodyMat, m_carrierBody);
    Mat44fEx out;
    Mat4_Lerp(&out, &m_prevWorldMat, &bodyMat, (interpAlpha + step) / (step + 1.0f));
    return out;
}

// FUNCTION: DRIVER 0x00594560
void StaticPropFragment::MarkExpired() {
    m_isExpired = 1;
}

// FUNCTION: DRIVER 0x00594570
void StaticPropFragment::BuildRenderSubmission(FragmentRenderSubmission *outSub) {
    m_flag4C = 0;
    outSub->m_bounds = *g_ModelBoundsTable[m_modelUidIndex];
    outSub->m_bounds.TransformByMatrix(&m_worldMat);
    outSub->m_flags = 0x200;
    outSub->m_flags |= 1;
    outSub->m_userPtr = this;
}

// FUNCTION: DRIVER 0x00594790
void VehiclePartFragment::Tick() {
    PhysicsPropFragment::Tick();
    m_ageSec += 1.0f / 30.0f;
    m_idleAgeSec += 1.0f / 30.0f;
}

// FUNCTION: DRIVER 0x005947D0
bool VehiclePartFragment::IsAlive() {
    return m_ageSec < 20.0f && m_idleAgeSec < 5.0f;
}

// FUNCTION: DRIVER 0x00594890
bool VehiclePartFragment::MatchesVehicle(VehiclePtr vehicle) const {
    return m_vehicle.m_ptr == vehicle.m_ptr;
}

// FUNCTION: DRIVER 0x00594A60
void VehiclePartFragment::Destroy() {
    ReleasePhysics();
    PropFragmentManager *mgr = GetEngineSingleton()->m_propFragmentManager;
    if (mgr->CanUnregisterVehicleListener(m_vehicle, this)) {
        m_vehicle->UnregisterDeletionListener(mgr, 0);
    }
}

// FUNCTION: DRIVER 0x00594FF0
VehicleDamagePartList &VehicleDamagePartList::operator=(const VehicleDamagePartList &src) {
    m_count = src.m_count;
    const VehicleDamagePartEntry *end = src.m_entries + m_count;
    if (src.m_entries != end) {
        memcpy(m_entries, src.m_entries, reinterpret_cast<const char *>(end) - reinterpret_cast<const char *>(src.m_entries));
    }
    return *this;
}

// ============================================================================
// SkyDomeManager
// ============================================================================

// FUNCTION: DRIVER 0x00595250
void SkyDomeManager::InitSelfRef(SkyDomeManager **outSelf) {
    *outSelf = this;
}

// FUNCTION: DRIVER 0x00595650
void SkyDomeManager::UnloadSkyDome() {
    if (m_spoolEntityId != 0xFFFFu) {
        Engine::GetServiceRef(&Engine::m_spoolSystem).ptr->UnrequestEntityWrapper(1, m_spoolEntityId, 0, 1);
        m_spoolEntityId = 0xFFFFu;
        m_requestedUid = 0;
        m_isBound = 0;
    }
}

// FUNCTION: DRIVER 0x005956E0
void SkyDomeManager::RequestSkyDomeByUid(uint64_t uid) {
    SpolProvider *spol = GetEngineSingleton()->m_spolProvider;
    uint16_t pkgIdx = spol->FindPackageIndexByUid(uid);
    if (pkgIdx != 0xFFFFu) {
        SpoolSystem *spool = GetEngineSingleton()->m_spoolSystem;
        uint16_t curId = m_spoolEntityId;
        if (pkgIdx != curId) {
            if (curId != 0xFFFFu) {
                spool->UnrequestEntityWrapper(1, curId, 0, 1);
            }
            spool->RequestEntityChecked(1, pkgIdx, 0, 1);
            m_spoolEntityId = pkgIdx;
            m_isSpooledLoaded = 0;
            m_requestedUid = uid;
            m_isBound = 0;
        }
    }
}

// FUNCTION: DRIVER 0x00595780
bool8_t SkyDomeManager::IsSkyDomeLoaded() {
    if (m_spoolEntityId == 0xFFFFu) {
        return 1;
    }
    if (m_isSpooledLoaded == 0) {
        Engine *eng = GetEngineSingleton();
        uint16_t entityId = m_spoolEntityId;
        SpoolSystem *spool = eng->m_spoolSystem;
        _ReadWriteBarrier();
        m_isSpooledLoaded = spool->IsLoaded(1, entityId);
    }
    return m_isSpooledLoaded;
}

// FUNCTION: DRIVER 0x005957D0
void SkyDomeManager::PreRenderUpdate() {
    if (m_isBound != 0 && SkyLua_IsEnabled() != 0) {
        SubmitToRenderOwner();
    }
}

// FUNCTION: DRIVER 0x00595A40
void SkyDomeManager::RenderCallback(void *renderCtx, void *unusedArg, void *arg2, void *arg3) {
    (void)unusedArg;
    Render(renderCtx, arg2, arg3);
}

// FUNCTION: DRIVER 0x00595A60
bool SkyDomeManager::RequestSkyDomeByName(const NameHash *nameHash) {
    UidlManager *uidl = GetEngineSingleton()->m_uidlManager;
    uint64_t uid = uidl->LookupUidByHash(nameHash);
    if (uid != 0xFFFFFFFFFFFFFFFFULL) {
        m_nameHash.m_hash = nameHash->m_hash;
        if (m_replayMoodClient != 0) {
            m_replayMoodClient->RecordSetSkyDome(nameHash);
        }
        RequestSkyDomeByUid(uid);
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x00595AD0
void SkyDomeManager::ResolveAndBindModel() {
    if (m_requestedUid == 0) {
        CityInitData *cityData = CityInitData::GetSingleton();
        if (cityData->m_defaultSkyDomeName[0] != '\0') {
            NameHash hash(cityData->m_defaultSkyDomeName);
            RequestSkyDomeByName(&hash);
            return;
        }
        m_modelUidIndex = g_UidTable.Insert(GetEngineSingleton()->m_cityGlutProvider->LookupUidByIndex(1));
    } else {
        m_modelUidIndex = g_UidTable.Insert(m_requestedUid);
    }
    m_isBound = 1;
}

// FUNCTION: DRIVER 0x00595B60
void SkyDomeManager::EnsureBound(MoodState *activeMood) {
    (void)activeMood;
    if (m_isBound == 0) {
        ResolveAndBindModel();
    }
}

// ============================================================================
// AnimatedPropManager
// ============================================================================

// FUNCTION: DRIVER 0x00595EE0
void AnimatedPropManager::StartPlayback(AnimatedPropHandle handle) {
    uintptr_t offset = reinterpret_cast<uintptr_t>(handle.m_instance) - reinterpret_cast<uintptr_t>(m_instances);
    if (offset < sizeof(m_instances) && offset % sizeof(AnimatedPropInstance) == 0) {
        if (handle.m_instance->m_generation == handle.m_generation) {
            handle.m_instance->m_playbackState = 1;
        }
    }
}

// FUNCTION: DRIVER 0x00595F80
AnimatedPropHandle AnimatedPropManager::EvictOldestIfFull(uint32_t unused1, uint32_t unused2) {
    (void)unused1;
    (void)unused2;
    if (m_freeListSentinel.IsEmpty()) {
        AnimatedPropInstance *oldest = static_cast<AnimatedPropInstance *>(m_activeListSentinel.m_prev);
        oldest->Release();
        m_freeListSentinel.InsertBefore(m_activeListSentinel.m_prev);
    }
    return g_InvalidAnimatedPropHandle;
}

// FUNCTION: DRIVER 0x00595FE0
void AnimatedPropManager::ReleaseInstance(AnimatedPropInstance *inst) {
    inst->Release();
    m_freeListSentinel.InsertBefore(inst);
}

// FUNCTION: DRIVER 0x00596020
void AnimatedPropManager::OnDestroy(PropHandle handle, AnimatedPropInstance *userData) {
    (void)handle;
    userData->Release();
    m_freeListSentinel.InsertBefore(userData);
}

// FUNCTION: DRIVER 0x00596060 SIZE 0x50
void AnimatedPropManager::ClearAll() {
    while (!m_activeListSentinel.IsEmpty()) {
        AnimatedPropInstance *inst = static_cast<AnimatedPropInstance *>(m_activeListSentinel.m_next);
        inst->Release();
        m_freeListSentinel.InsertBefore(inst);
    }
}

// FUNCTION: DRIVER 0x005960B0
AnimatedPropManager::AnimatedPropManager() {
    for (AnimatedPropInstance *p = m_instances; p != m_instances + 30; ++p) {
        m_freeListSentinel.InsertBefore(p);
    }
}

// FUNCTION: DRIVER 0x00596130 SIZE 0x8C
AnimatedPropManager::~AnimatedPropManager() {
    ClearAll();
}

// FUNCTION: DRIVER 0x005961C0
void AnimatedPropManager::Init() {
    m_halfRateAccumulator = 0.0f;
    ClearAll();
}

// FUNCTION: DRIVER 0x005961D0
void AnimatedPropManager::DestroyByHandle(AnimatedPropHandle handle) {
    uintptr_t offset = reinterpret_cast<uintptr_t>(handle.m_instance) - reinterpret_cast<uintptr_t>(m_instances);
    if (offset < sizeof(m_instances) && offset % sizeof(AnimatedPropInstance) == 0) {
        if (handle.m_instance->m_generation == handle.m_generation) {
            handle.m_instance->Release();
            m_freeListSentinel.InsertBefore(handle.m_instance);
        }
    }
}

// FUNCTION: DRIVER 0x00596260
void AnimatedPropManager::Tick() {
    float nextAccum = m_halfRateAccumulator + 0.5f;
    float frac = nextAccum - floorf(nextAccum);
    m_halfRateAccumulator = frac;
    if (frac < 0.5f) {
        SpoolCentrePos centre = *GetEngineSingleton()->m_shiftTerrainManager->m_primarySpoolCentre;
        for (AnimatedPropListNode *node = m_activeListSentinel.m_next;
             node != &m_activeListSentinel;
             node = node->m_next) {
            static_cast<AnimatedPropInstance *>(node)->Update(&centre, 40000.0f);
        }
    }
}

// FUNCTION: DRIVER 0x00596300
bool AnimatedPropManager::HasAnimationData(uint64_t uid, void **outWrapper) {
    AnodProvider *anod = GetEngineSingleton()->m_anodProvider;
    void *wrapper = anod->FindOwnedWrapper(uid);
    *outWrapper = wrapper;
    return wrapper != 0;
}

// FUNCTION: DRIVER 0x00596730
AnimatedPropManager *AnimatedPropManager::ScalarDeletingDtor(uint8_t flags) {
    this->AnimatedPropManager::~AnimatedPropManager();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// Zero-initialized instance and generation at 0x0122457C.
AnimatedPropHandle g_InvalidAnimatedPropHandle;
