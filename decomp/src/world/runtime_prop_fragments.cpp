#include "world/CharacterAndTerrainQueries.h"
#include "world/RuntimePropFragments.h"

// ============================================================================
// PropSystem Tail & Helpers
// ============================================================================

// FUNCTION: DRIVER 0x0058A8A0
bool8_t PropSystem::QueryPropProvider(uint64_t uid, PropTypeProxy *outProxy) {
    PropProvider *prov = GetEngineSingleton()->m_propProvider;
    _ReadWriteBarrier();
    return prov->QueryOwnedWrappers(uid, outProxy);
}

// FUNCTION: DRIVER 0x0058B710
PropHandleRet PropSystem::SpawnRuntimePropByUid(const PropSpawnParams *params, uint32_t arg3) {
    uint64_t uid = params->m_propUid;
    PropTypeProxy proxy;
    if (!GetPropProviderRef()->QueryOwnedWrappers(uid, &proxy)) {
        PropHandleRet result;
        memcpy(&result, &g_InvalidPropHandle, sizeof(result));
        return result;
    }
    return SpawnRuntimePropFromProxy(&proxy, params, arg3);
}

// FUNCTION: DRIVER 0x0058BB20
void PropSystem::DisablePropTypes(uint64_t propTypeHash) {
    if (m_disabledPropTypeCount < 5) {
        WorldSectorPool *pool = GetEngineSingleton()->m_worldSectorPool;
        if (propTypeHash != 0xFFFFFFFFFFFFFFFFULL) {
            m_disabledPropTypes[m_disabledPropTypeCount++] = propTypeHash;
            pool->SetPropTypeEnabled(propTypeHash, 0);
            if (m_replayPropEventRecorder != 0) {
                m_replayPropEventRecorder->OnDisablePropType(propTypeHash);
            }
        }
    }
}

// FUNCTION: DRIVER 0x0058BBA0
void PropSystem::ClearDisablePropTypes() {
    WorldSectorPool *pool = GetEngineSingleton()->m_worldSectorPool;
    for (uint8_t i = 0; i < m_disabledPropTypeCount; ++i) {
        pool->SetPropTypeEnabled(m_disabledPropTypes[i], 1);
        m_disabledPropTypes[i] = 0xFFFFFFFFFFFFFFFFULL;
    }
    m_disabledPropTypeCount = 0;
    if (m_replayPropEventRecorder != 0) {
        m_replayPropEventRecorder->OnClearDisabledPropTypes();
    }
}

// FUNCTION: DRIVER 0x0058DD90
void PropSystem::Tick() {
    SpoolCentrePos centre = *GetEngineSingleton()->m_shiftTerrainManager->m_primarySpoolCentre;
    RuntimePropLink *end = &m_activePropListSentinel;
    for (RuntimePropLink *link = end->m_next; link != end; link = link->m_next) {
        RuntimeProp *prop = static_cast<RuntimeProp *>(link);
        if (prop->m_isAnimatedFixedStep == 0) {
            prop->Tick(&centre, 40000.0f);
        }
    }
    UpdateAttachedProps();
}

// FUNCTION: DRIVER 0x0058E510
float PropDamageRingBuffer::Accumulate(uint32_t key, float damage) {
    PropDamageEntry *it = m_head;
    PropDamageEntry *end = m_tail;
    while (it != end) {
        if (it->m_key == key) {
            it->m_damage = damage + it->m_damage;
            return it->m_damage;
        }
        ++it;
        if (it == m_end) {
            it = m_entries;
        }
    }
    _ReadWriteBarrier();
    if (m_head == m_entries) {
        m_head = m_end;
    }
    --m_head;
    _ReadWriteBarrier();
    if (m_head == m_tail) {
        _ReadWriteBarrier();
        if (m_tail == m_entries) {
            m_tail = m_end;
        }
        --m_tail;
    }
    PropDamageEntry *front = m_head;
    front->m_key = key;
    m_head->m_damage = damage;
    return damage;
}

// FUNCTION: DRIVER 0x0058E5A0
void PropEventListenerList::Notify(const PropEventPayload *payload) {
    PropEventListenerEntry *it = m_entries;
    PropEventListenerEntry *end = it + m_count;
    for (; it != end; ++it) {
        it->m_listener->OnPropEvent(payload, it->m_userData);
    }
}

// FUNCTION: DRIVER 0x0058E5E0
void AttachedPropList::Remove(RuntimeProp * const &prop) {
    Link *it = sentinel.next;
    while (it != &sentinel) {
        Node *node = static_cast<Node *>(it);
        if (node->value == prop) {
            Link *prev = it->prev;
            Link *next = it->next;
            next->prev = prev;
            prev->next = next;
            node->nextFree = static_cast<Node *>(pool_free_head);
            ++free_count;
            --active_count;
            pool_free_head = node;
            it = next;
        } else {
            it = it->next;
        }
    }
}

// FUNCTION: DRIVER 0x0058E630
StaticFragmentPool::Node *StaticFragmentPool::AllocStaticNodeCopy(const StaticPropFragment &val) {
    Node *slot = m_poolFreeHead;
    if (m_freeCount != 0) {
        Node *nextFree = slot->prev;
        new (&slot->value) StaticPropFragment(val);
        --m_freeCount;
        ++m_activeCount;
        m_poolFreeHead = nextFree;
        return slot;
    }
    new (&slot->value) StaticPropFragment(val);
    ++m_poolFreeHead;
    ++m_activeCount;
    return slot;
}

// FUNCTION: DRIVER 0x0058E680
int32_t Mat44fEx::ApproxEquals(const Mat44fEx &other) const {
    if (static_cast<const Vec4fEx &>(row0).ApproxEquals(static_cast<const Vec4fEx &>(other.row0)) &&
        static_cast<const Vec4fEx &>(row1).ApproxEquals(static_cast<const Vec4fEx &>(other.row1)) &&
        static_cast<const Vec4fEx &>(row2).ApproxEquals(static_cast<const Vec4fEx &>(other.row2)) &&
        static_cast<const Vec4fEx &>(row3).ApproxEquals(static_cast<const Vec4fEx &>(other.row3))) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0058E6E0
void AttachedPropList::PushBack(RuntimeProp * const &prop) {
    Node *slot = static_cast<Node *>(pool_free_head);
    if (free_count != 0) {
        Node *nextFree = slot->nextFree;
        new (&slot->value) RuntimeProp *(prop);
        --free_count;
        pool_free_head = nextFree;
    } else {
        new (&slot->value) RuntimeProp *(prop);
        pool_free_head = static_cast<IntrusiveNode<RuntimeProp *> *>(pool_free_head) + 1;
    }
    ++active_count;

    Link *end = &sentinel;
    slot->prev = end->prev;
    slot->next = end;
    end->prev->next = slot;
    end->prev = slot;
}

// FUNCTION: DRIVER 0x0058E740
void PropFragmentManager::RemovePhysicsFragment(PhysicsPropFragment *frag, PhysicsFragmentPool *pool) {
    PhysicsFragmentPool::Node *end = pool->End();
    for (PhysicsFragmentPool::Node *it = pool->m_sentinel.next; it != end; it = it->next) {
        if (&it->value == frag) {
            it->value.ReleasePhysics();
            PhysicsFragmentPool::Node *prev = it->prev;
            PhysicsFragmentPool::Node *next = it->next;
            prev->next = next;
            next->prev = prev;
            it->value.~PhysicsPropFragment();
            it->prev = pool->m_poolFreeHead;
            ++pool->m_freeCount;
            --pool->m_activeCount;
            pool->m_poolFreeHead = it;
            return;
        }
    }
}

// FUNCTION: DRIVER 0x0058E7B0
void StaticFragmentPool::PushFrontStatic(const StaticPropFragment &val) {
    Node *slot = m_poolFreeHead;
    if (m_freeCount != 0) {
        Node *nextFree = slot->prev;
        new (&slot->value) StaticPropFragment(val);
        --m_freeCount;
        m_poolFreeHead = nextFree;
    } else {
        new (&slot->value) StaticPropFragment(val);
        ++m_poolFreeHead;
    }
    ++m_activeCount;
    Node *sent = End();
    slot->prev = sent;
    slot->next = m_sentinel.next;
    m_sentinel.next->prev = slot;
    m_sentinel.next = slot;
}

// FUNCTION: DRIVER 0x0058E820
bool PropFragmentManager::SpawnDynamic(const void *desc, PhysicsFragmentPool *pool, PhysicsPropFragment **outFrag) {
    if (pool->m_activeCount == 32) {
        if (!EvictOldestPhysicsFragment(pool)) {
            return false;
        }
    }
    if (outFrag != 0) {
        *outFrag = 0;
    }
    pool->PushFront(PhysicsPropFragment());
    PhysicsPropFragment *frag = &pool->m_sentinel.next->value;
    if (!frag->Init(desc)) {
        PhysicsFragmentPool::Node *node = pool->m_sentinel.next;
        PhysicsFragmentPool::Node *next = node->next;
        node->value.~PhysicsPropFragment();
        node->prev = pool->m_poolFreeHead;
        ++pool->m_freeCount;
        --pool->m_activeCount;
        pool->m_poolFreeHead = node;
        next->prev = pool->End();
        pool->m_sentinel.next = next;
        return false;
    }
    if (outFrag != 0) {
        *outFrag = frag;
    }
    return true;
}

// FUNCTION: DRIVER 0x0058E8E0
bool PropFragmentManager::SpawnHinged(const void *desc, PhysicsFragmentPool *pool, PhysicsPropFragment **outFrag) {
    if (pool->m_activeCount == 32) {
        if (!EvictOldestPhysicsFragment(pool)) {
            return false;
        }
    }
    if (outFrag != 0) {
        *outFrag = 0;
    }
    pool->PushFront(PhysicsPropFragment());
    PhysicsPropFragment *frag = &pool->m_sentinel.next->value;
    if (!frag->InitConstrained(desc)) {
        PhysicsFragmentPool::Node *node = pool->m_sentinel.next;
        PhysicsFragmentPool::Node *next = node->next;
        node->value.~PhysicsPropFragment();
        node->prev = pool->m_poolFreeHead;
        ++pool->m_freeCount;
        --pool->m_activeCount;
        pool->m_poolFreeHead = node;
        next->prev = pool->End();
        pool->m_sentinel.next = next;
        return false;
    }
    if (outFrag != 0) {
        *outFrag = frag;
    }
    return true;
}

// FUNCTION: DRIVER 0x0058E9A0
void PropSystem::DeleteRuntimePropImmediate(PropHandle handle) {
    if (handle.m_prop != 0 &&
        (reinterpret_cast<uint32_t>(handle.m_prop) - reinterpret_cast<uint32_t>(m_runtimePropPool)) % sizeof(RuntimeProp) == 0 &&
        handle.m_prop->m_generation == handle.m_generation &&
        handle.m_generation != -1) {
        DestroyRuntimePropInternal(handle.m_prop, 1);
    }
}

// FUNCTION: DRIVER 0x0058E9F0
PropSystem *PropSystem::ScalarDeletingDtor(uint8_t flags) {
    this->PropSystem::~PropSystem();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// ============================================================================
// RuntimeProp Methods
// ============================================================================

// FUNCTION: DRIVER 0x0058ED60
void RuntimeProp::ReleasePhysicsBody() {
    if (m_physicsBody != 0) {
        m_savedPhysicsMotionState = PhysicsBody_GetMotionState(m_physicsBody);
        PhysicsBody_Destroy(m_physicsBody);
        m_physicsBody = 0;
    }
}

// FUNCTION: DRIVER 0x0058EDA0
void RuntimeProp::DeactivatePhysicsBody() {
    if (m_physicsBody != 0) {
        m_savedPhysicsMotionState = PhysicsBody_GetMotionState(m_physicsBody);
        PhysicsBody_Destroy(m_physicsBody);
        m_physicsBody = 0;
    }
    m_flags &= 0xFE;
}

// FUNCTION: DRIVER 0x0058EDE0
void RuntimeProp::SnapshotTransform() {
    m_prevWorldMat = m_currentWorldMat;
    m_interpTickCounter = 0;
}

// FUNCTION: DRIVER 0x0058EE00
Vec4fArr RuntimeProp::GetLinearVelocity() {
    if (m_physicsBody != 0) {
        return PhysicsBody_GetLinearVelocity(m_physicsBody);
    }
    Vec4fArr res;
    res.m[0] = m_linearVelPerTick.m[0] * 120.0f;
    res.m[1] = m_linearVelPerTick.m[1] * 120.0f;
    res.m[2] = m_linearVelPerTick.m[2] * 120.0f;
    res.m[3] = m_linearVelPerTick.m[3] * 120.0f;
    return res;
}

// FUNCTION: DRIVER 0x0058EEA0
Vec4fArr RuntimeProp::GetAngularVelocity() {
    if (m_physicsBody != 0) {
        return PhysicsBody_GetAngularVelocity(m_physicsBody);
    }
    Vec4fArr res;
    res.m[0] = m_angularVelPerTick.m[0] * 120.0f;
    res.m[1] = m_angularVelPerTick.m[1] * 120.0f;
    res.m[2] = m_angularVelPerTick.m[2] * 120.0f;
    res.m[3] = m_angularVelPerTick.m[3] * 120.0f;
    return res;
}

// FUNCTION: DRIVER 0x0058EF40
void RuntimeProp::Destroy(bool8_t notifyCallback) {
    if (m_smashCallbackIface != 0 && notifyCallback != 0) {
        PropHandle h;
        h.m_prop = this;
        h.m_generation = m_generation;
        m_smashCallbackIface->OnDestroy(h, m_smashCallbackUserData);
    }
    m_smashCallbackIface = 0;
    if (m_physicsBody != 0) {
        m_savedPhysicsMotionState = PhysicsBody_GetMotionState(m_physicsBody);
        PhysicsBody_Destroy(m_physicsBody);
        m_physicsBody = 0;
    }
    m_generation = -1;
}

// FUNCTION: DRIVER 0x0058EFE0
Mat44fEx RuntimeProp::GetTransform() {
    Mat44fEx worldMat;
    Mat44fEx bodyMat;
    const Mat44fEx *src;
    if (m_physicsBody != 0) {
        const Mat44fEx *localMat = m_propTypeProxy.GetLocalMat();
        src = PhysicsBody_GetTransformOut(&bodyMat, m_physicsBody)->MultiplyOut(&worldMat, localMat);
    } else {
        src = &m_currentWorldMat;
    }
    return *src;
}

// FUNCTION: DRIVER 0x0058F3D0
void RuntimeProp::SetTransform(const Mat44fEx *mat) {
    m_currentWorldMat = *mat;
    if (m_physicsBody != 0) {
        Mat44fEx bodyMat = m_currentWorldMat.Multiply(m_propTypeProxy.m_invLocalMat);
        PhysicsBody_SetTransform(m_physicsBody, &bodyMat);
    }
}

// FUNCTION: DRIVER 0x0058F430
void RuntimeProp::SyncTransformFromPhysics() {
    if (m_physicsBody != 0) {
        m_currentWorldMat = GetTransform();
    }
}

// FUNCTION: DRIVER 0x0058F780
Mat44fEx RuntimeProp::GetTransformReturnOut() {
    return GetTransform();
}

// FUNCTION: DRIVER 0x00590380
void RuntimeProp::BuildRenderSubmission(RuntimePropRenderSubmission *outSub) {
    Engine *eng = GetEngineSingleton();
    float alpha = (static_cast<float>(m_interpTickCounter) + eng->m_simClock120Hz->m_interpAlpha) /
                  static_cast<float>(m_interpSteps);
    Mat44fEx interpMat;
    Mat4_Lerp(&interpMat, &m_prevWorldMat, &m_currentWorldMat, alpha);
    m_lodScreenMetric = 0.0f;
    const RenderBoundsBox *bounds = g_ModelBoundsTable[m_modelUidIndex];
    if (bounds != 0) {
        outSub->m_bounds = *bounds;
        outSub->m_bounds.TransformByMatrix(&interpMat);
        if (m_isAnimatedFixedStep != 1 && (*m_propTypeProxy.m_flagsPtr & 1) != 0) {
            outSub->m_flags = 0x200;
        } else {
            outSub->m_flags = 0x100;
        }
        outSub->m_flags |= 1;
        outSub->m_prop = this;
    }
}

// ============================================================================
// PropFragmentManager & Fragment Pools
// ============================================================================

// FUNCTION: DRIVER 0x00590AA0
bool PropFragmentManager::ForEachPhysicsFragment(IPhysicsFragmentVisitor *visitor) {
    PhysicsFragmentPool::Node *end = m_dynamicFragmentPool.End();
    PhysicsFragmentPool::Node *it = m_dynamicFragmentPool.m_sentinel.next;
    while (it != end) {
        PhysicsFragmentPool::Node *cur = it;
        it = it->next;
        if (!visitor->OnFragment(&cur->value)) {
            return false;
        }
    }
    return true;
}

// FUNCTION: DRIVER 0x00590AF0
bool PropFragmentManager::HasNoOtherFragmentForVehicle(VehiclePtr vehicle, const VehiclePartFragment *exclude) {
    VehiclePartFragmentPool::Node *end = m_vehiclePartFragmentPool.End();
    for (VehiclePartFragmentPool::Node *it = m_vehiclePartFragmentPool.m_sentinel.next; it != end; it = it->next) {
        if (&it->value != exclude && it->value.MatchesVehicle(vehicle)) {
            return false;
        }
    }
    return true;
}

// FUNCTION: DRIVER 0x00590B40
bool PropFragmentManager::CanUnregisterVehicleListener(VehiclePtr vehicle, const VehiclePartFragment *exclude) {
    if (m_suppressVehicleUnregister != 0) {
        return false;
    }
    VehiclePartFragmentPool::Node *end = m_vehiclePartFragmentPool.End();
    for (VehiclePartFragmentPool::Node *it = m_vehiclePartFragmentPool.m_sentinel.next; it != end; it = it->next) {
        if (&it->value != exclude && it->value.MatchesVehicle(vehicle)) {
            return false;
        }
    }
    return true;
}

// FUNCTION: DRIVER 0x00590BA0
void PropFragmentManager::RemoveAllFragments() {
    ClearPhysicsFragments(&m_dynamicFragmentPool);
    ClearBallisticFragments(&m_particleDebrisPool);
    ClearStaticFragments(&m_fadingDebrisPool);
    ClearVehiclePartFragments(&m_vehiclePartFragmentPool);
}

// FUNCTION: DRIVER 0x00590C30
void PropFragmentManager::RemoveFragmentsByOwnerTag(OwnerTag ownerTag) {
    RemovePhysicsByOwnerTag(ownerTag, &m_dynamicFragmentPool);
    RemoveBallisticByOwnerTag(ownerTag, &m_particleDebrisPool);
    RemoveStaticByOwnerTag(ownerTag, &m_fadingDebrisPool);
}

// FUNCTION: DRIVER 0x00591990
PropFragmentManager::PropFragmentManager()
    : ShiftRenderableNodeBase(&PropFragmentManager_RenderNodeCallbackThunk),
      m_frameCounter(0),
      m_activeImpactCarrierBody(0),
      m_suppressVehicleUnregister(0) {
}

// FUNCTION: DRIVER 0x00591C60
void PhysicsFragmentPool::ClearPhysics() {
    Node *end = End();
    for (Node *it = m_sentinel.next; it != end; it = it->next) {
        it->value.~PhysicsPropFragment();
    }
    m_poolFreeHead = StorageBegin();
    m_sentinel.next = end;
    m_freeCount = 0;
    m_activeCount = 0;
    m_sentinel.prev = end;
}

// FUNCTION: DRIVER 0x00591CA0
void VehiclePartFragmentPool::ClearVehicleParts() {
    Node *end = End();
    for (Node *it = m_sentinel.next; it != end; it = it->next) {
        it->value.~VehiclePartFragment();
    }
    m_poolFreeHead = StorageBegin();
    m_sentinel.next = end;
    m_freeCount = 0;
    m_activeCount = 0;
    m_sentinel.prev = end;
}

// FUNCTION: DRIVER 0x00591CE0
VehiclePartFragmentPool::Node *VehiclePartFragmentPool::AllocVehiclePartNodeCopy(const VehiclePartFragment &val) {
    Node *slot = m_poolFreeHead;
    if (m_freeCount != 0) {
        Node *nextFree = slot->prev;
        new (&slot->value) VehiclePartFragment(val);
        --m_freeCount;
        ++m_activeCount;
        m_poolFreeHead = nextFree;
        return slot;
    }
    new (&slot->value) VehiclePartFragment(val);
    ++m_poolFreeHead;
    ++m_activeCount;
    return slot;
}

// FUNCTION: DRIVER 0x00591D30
void PropFragmentManager::RemoveVehiclePartFragment(VehiclePartFragment *frag, VehiclePartFragmentPool *pool) {
    VehiclePartFragmentPool::Node *end = pool->End();
    for (VehiclePartFragmentPool::Node *it = pool->m_sentinel.next; it != end; it = it->next) {
        if (&it->value == frag) {
            it->value.Destroy();
            VehiclePartFragmentPool::Node *prev = it->prev;
            VehiclePartFragmentPool::Node *next = it->next;
            prev->next = next;
            next->prev = prev;
            it->value.~VehiclePartFragment();
            it->prev = pool->m_poolFreeHead;
            ++pool->m_freeCount;
            --pool->m_activeCount;
            pool->m_poolFreeHead = it;
            return;
        }
    }
}

// FUNCTION: DRIVER 0x00591DA0
void PropFragmentManager::ClearPhysicsFragments(PhysicsFragmentPool *pool) {
    PhysicsFragmentPool::Node *end = pool->End();
    for (PhysicsFragmentPool::Node *it = pool->m_sentinel.next; it != end; it = it->next) {
        it->value.ReleasePhysics();
    }
    for (PhysicsFragmentPool::Node *it = pool->m_sentinel.next; it != end; it = it->next) {
        it->value.~PhysicsPropFragment();
    }
    pool->m_poolFreeHead = pool->StorageBegin();
    pool->m_freeCount = 0;
    pool->m_activeCount = 0;
    pool->m_sentinel.next = end;
    pool->m_sentinel.prev = end;
}

// FUNCTION: DRIVER 0x00591E00
void PropFragmentManager::ClearBallisticFragments(BallisticFragmentPool *pool) {
    BallisticFragmentPool::Node *end = pool->End();
    for (BallisticFragmentPool::Node *it = pool->m_sentinel.next; it != end; it = it->next) {
        it->value.MarkExpired();
    }
    pool->m_poolFreeHead = pool->StorageBegin();
    pool->m_sentinel.next = end;
    pool->m_freeCount = 0;
    pool->m_activeCount = 0;
    pool->m_sentinel.prev = end;
}

// FUNCTION: DRIVER 0x00591E50
void PropFragmentManager::ClearStaticFragments(StaticFragmentPool *pool) {
    StaticFragmentPool::Node *end = pool->End();
    for (StaticFragmentPool::Node *it = pool->m_sentinel.next; it != end; it = it->next) {
        it->value.MarkExpired();
    }
    pool->m_poolFreeHead = pool->StorageBegin();
    pool->m_sentinel.next = end;
    pool->m_freeCount = 0;
    pool->m_activeCount = 0;
    pool->m_sentinel.prev = end;
}

// FUNCTION: DRIVER 0x00591EA0
void PropFragmentManager::ClearVehiclePartFragments(VehiclePartFragmentPool *pool) {
    VehiclePartFragmentPool::Node *end = pool->End();
    for (VehiclePartFragmentPool::Node *it = pool->m_sentinel.next; it != end; it = it->next) {
        it->value.Destroy();
    }
    for (VehiclePartFragmentPool::Node *it = pool->m_sentinel.next; it != end; it = it->next) {
        it->value.~VehiclePartFragment();
    }
    pool->m_poolFreeHead = pool->StorageBegin();
    pool->m_freeCount = 0;
    pool->m_activeCount = 0;
    pool->m_sentinel.next = end;
    pool->m_sentinel.prev = end;
}

// FUNCTION: DRIVER 0x00592080 SIZE 0x74
void PropFragmentManager::RemovePhysicsByOwnerTag(OwnerTag ownerTag, PhysicsFragmentPool *pool) {
    PhysicsFragmentPool::Node *it = pool->m_sentinel.next;
    while (it != pool->End()) {
        PhysicsFragmentPool::Node *cur = it;
        uint32_t curTag = cur->value.m_ownerTag;
        it = it->next;
        if (curTag == ownerTag.m_id) {
            cur->value.ReleasePhysics();
            PhysicsFragmentPool::Node *prev = cur->prev;
            PhysicsFragmentPool::Node *next = cur->next;
            prev->next = next;
            next->prev = prev;
            cur->value.~PhysicsPropFragment();
            cur->prev = pool->m_poolFreeHead;
            ++pool->m_freeCount;
            --pool->m_activeCount;
            pool->m_poolFreeHead = cur;
        }
    }
}

// FUNCTION: DRIVER 0x00592100 SIZE 0x61
void PropFragmentManager::RemoveBallisticByOwnerTag(OwnerTag ownerTag, BallisticFragmentPool *pool) {
    BallisticFragmentPool::Node *it = pool->m_sentinel.next;
    while (it != pool->End()) {
        BallisticFragmentPool::Node *cur = it;
        uint32_t curTag = cur->value.m_ownerTag;
        it = it->next;
        if (curTag == ownerTag.m_id) {
            cur->value.MarkExpired();
            BallisticFragmentPool::Node *prev = cur->prev;
            BallisticFragmentPool::Node *next = cur->next;
            prev->next = next;
            next->prev = prev;
            cur->prev = pool->m_poolFreeHead;
            ++pool->m_freeCount;
            --pool->m_activeCount;
            pool->m_poolFreeHead = cur;
        }
    }
}

// FUNCTION: DRIVER 0x00592170
void PropFragmentManager::RemoveStaticByOwnerTag(OwnerTag ownerTag, StaticFragmentPool *pool) {
    StaticFragmentPool::Node *it = pool->m_sentinel.next;
    while (it != pool->End()) {
        StaticFragmentPool::Node *cur = it;
        uint32_t curTag = cur->value.m_ownerTag;
        it = it->next;
        if (curTag == ownerTag.m_id) {
            cur->value.MarkExpired();
            StaticFragmentPool::Node *prev = cur->prev;
            StaticFragmentPool::Node *next = cur->next;
            prev->next = next;
            next->prev = prev;
            cur->prev = pool->m_poolFreeHead;
            ++pool->m_freeCount;
            --pool->m_activeCount;
            pool->m_poolFreeHead = cur;
        }
    }
}

// FUNCTION: DRIVER 0x005921D0
bool PropFragmentManager::EvictOldestVehiclePart(VehiclePartFragmentPool *pool) {
    if (pool->m_activeCount > 0) {
        VehiclePartFragmentPool::Node *node = pool->m_sentinel.prev;
        if (m_activeImpactCarrierBody == node->value.m_carrierBody) {
            node = node->prev;
        }
        node->value.Destroy();
        VehiclePartFragmentPool::Node *prev = node->prev;
        VehiclePartFragmentPool::Node *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->value.~VehiclePartFragment();
        node->prev = pool->m_poolFreeHead;
        pool->m_poolFreeHead = node;
        ++pool->m_freeCount;
        --pool->m_activeCount;
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x00592230
void PhysicsFragmentPool::SplicePhysicsNodeBefore(Iter pos, PhysicsFragmentPool *src, Iter node) {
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
                Node *copy = AllocNode(node.m_node->value);
                prev->next = next;
                next->prev = prev;
                copy->next = pos.m_node;
                copy->prev = posPrev;
                posPrev->next = copy;
                pos.m_node->prev = copy;
                node.m_node->value.~PhysicsPropFragment();
                Node *n = node.m_node;
                n->prev = src->m_poolFreeHead;
                ++src->m_freeCount;
                --src->m_activeCount;
                src->m_poolFreeHead = n;
            }
        }
    }
}

// FUNCTION: DRIVER 0x005922D0
void StaticFragmentPool::SpliceStaticNodeBefore(Iter pos, StaticFragmentPool *src, Iter node) {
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
                Node *copy = AllocStaticNodeCopy(node.m_node->value);
                prev->next = next;
                next->prev = prev;
                copy->next = pos.m_node;
                copy->prev = posPrev;
                posPrev->next = copy;
                pos.m_node->prev = copy;
                Node *n = node.m_node;
                n->prev = src->m_poolFreeHead;
                ++src->m_freeCount;
                --src->m_activeCount;
                src->m_poolFreeHead = n;
            }
        }
    }
}

RuntimePropHandle g_InvalidPropHandle; // 0x01224064

// FUNCTION: DRIVER 0x00887710
void VehiclePartFragmentPool::PushFront(const VehiclePartFragment &val) {
    Node *node = m_poolFreeHead;
    if (m_freeCount) {
        Node *nextFree = node->prev;
        new (&node->value) VehiclePartFragment(val);
        --m_freeCount;
        m_poolFreeHead = nextFree;
    } else {
        new (&node->value) VehiclePartFragment(val);
        ++m_poolFreeHead;
    }
    ++m_activeCount;
    node->prev = End();
    node->next = m_sentinel.next;
    m_sentinel.next->prev = node;
    m_sentinel.next = node;
}

// FUNCTION: DRIVER 0x0056ED80
PedSidewalkSegment::PedSidewalkSegment() {
    geometry.startAndDirection = AIVec4(0.0f, 0.0f, 0.0f, 0.0f);
    geometry.startY = 0.0f;
    geometry.deltaY = 0.0f;
    geometry.lengthXZ = 0.0f;
    geometry.slopeY = 0.0f;
    links_and_flags.nextSegment = 0xffff;
    links_and_flags.previousSegment = 0xffff;
    links_and_flags.ownerChain = 0xffff;
    links_and_flags.flags = 0;
}
