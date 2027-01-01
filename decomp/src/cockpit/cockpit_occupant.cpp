#include "cockpit/PedestrianActors.h"
#include "common/FastRand.h"
#include <new>

// FUNCTION: DRIVER 0x00561BF0
void __cdecl VehicleOccupant_GetSeatAttachmentMatrix(GameVehicle *veh, int32_t seatIndex, Mat44 *outMat) {
    if (veh != 0) {
        *outMat = VehicleOccupant_BuildSeatAttachmentMatrix(veh, seatIndex);
    } else {
        Mat44 ident;
        ident.SetIdentity();
        *outMat = ident;
    }
}

// FUNCTION: DRIVER 0x00562C70
float __cdecl Math_FastPowFractional(float base, float exp) {
    float result = 1.0f;
    for (int32_t i = 0; i < 8; ++i) {
        base = sqrtf(base);
        exp *= 2.0f;
        if (exp > 1.0f) {
            result *= base;
            exp -= 1.0f;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x00562E00
CharacterHeldAccessory::CharacterHeldAccessory(uint64_t modelUid)
    : m_modelUid(modelUid) {
    m_attachBoneIndex = 0;
    m_worldMatrix.SetIdentity();
}

// FUNCTION: DRIVER 0x00562E30
void CharacterHeldAccessory::ResetPendulumState() {
    m_worldMatrix.SetIdentity();
    Vec4fInit z1(0.0f, 0.0f, 0.0f, 0.0f);
    m_prevPivotPos = z1;
    Vec4fInit z2(0.0f, 0.0f, 0.0f, 0.0f);
    m_pendulumAngle = 0.0f;
    m_pendulumAngularVel = 0.0f;
    m_pendulumDtAccumLastT[2] = 0.0f;
    m_pendulumDtAccumLastT[1] = 0.0f;
    m_pendulumDtAccumLastT[0] = 0.0f;
    m_prevPrevPivotPos = z2;
}

// FUNCTION: DRIVER 0x00562ED0
void CharacterHeldAccessory::ResetPendulumStateWorker() {
    m_worldMatrix.SetIdentity();
    Vec4fInit z1(0.0f, 0.0f, 0.0f, 0.0f);
    m_prevPivotPos = z1;
    Vec4fInit z2(0.0f, 0.0f, 0.0f, 0.0f);
    m_pendulumAngle = 0.0f;
    m_pendulumAngularVel = 0.0f;
    m_pendulumDtAccumLastT[2] = 0.0f;
    m_pendulumDtAccumLastT[1] = 0.0f;
    m_pendulumDtAccumLastT[0] = 0.0f;
    m_prevPrevPivotPos = z2;
}

// FUNCTION: DRIVER 0x00563B10
PhysicsFragmentPool::Node *PhysicsFragmentPool::AllocNode(const PhysicsPropFragment &val) {
    Node *node = m_poolFreeHead;
    if (m_freeCount != 0) {
        Node *nextFree = node->prev;
        new (&node->value) PhysicsPropFragment(val);
        --m_freeCount;
        ++m_activeCount;
        m_poolFreeHead = nextFree;
        return node;
    }
    new (&node->value) PhysicsPropFragment(val);
    ++m_poolFreeHead;
    ++m_activeCount;
    return node;
}

// FUNCTION: DRIVER 0x00563B60
bool PropFragmentManager::EvictOldestPhysicsFragment(PhysicsFragmentPool *pool) {
    if (pool->m_activeCount > 0) {
        PhysicsFragmentPool::Node *node = pool->m_sentinel.prev;
        if (m_activeImpactCarrierBody == node->value.m_carrierBody) {
            node = node->prev;
        }
        node->value.ReleasePhysics();
        PhysicsFragmentPool::Node *prev = node->prev;
        PhysicsFragmentPool::Node *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->value.~PhysicsPropFragment();
        node->prev = pool->m_poolFreeHead;
        pool->m_poolFreeHead = node;
        ++pool->m_freeCount;
        --pool->m_activeCount;
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x00563BC0
void PhysicsFragmentPool::PushFront(const PhysicsPropFragment &val) {
    Node *node = m_poolFreeHead;
    if (m_freeCount != 0) {
        Node *nextFree = node->prev;
        new (&node->value) PhysicsPropFragment(val);
        --m_freeCount;
        m_poolFreeHead = nextFree;
    } else {
        new (&node->value) PhysicsPropFragment(val);
        ++m_poolFreeHead;
    }
    ++m_activeCount;
    Node *end = End();
    node->prev = end;
    node->next = m_sentinel.next;
    m_sentinel.next->prev = node;
    m_sentinel.next = node;
}

// FUNCTION: DRIVER 0x00563C30
template <>
void BallisticFragmentPool::PushBack(const BallisticPropFragment &val) {
    Node *node = static_cast<Node *>(m_freeHead);
    if (m_freeCount != 0) {
        void *nextFree = node->next;
        new (&node->value) BallisticPropFragment(val);
        --m_freeCount;
        m_freeHead = nextFree;
    } else {
        new (&node->value) BallisticPropFragment(val);
        m_freeHead = static_cast<uint8_t *>(m_freeHead) + sizeof(Node);
    }
    ++m_count;
    Node *end = End();
    node->next = end;
    node->prev = m_sentinel.prev;
    m_sentinel.prev->next = node;
    m_sentinel.prev = node;
}

// FUNCTION: DRIVER 0x00563CA0
bool PropFragmentManager::SpawnPhysicsFragment(const void *params, PhysicsFragmentPool *pool, PhysicsPropFragment **outFrag) {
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
    if (!frag->SpawnRigidBodyAndInit(params)) {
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

// FUNCTION: DRIVER 0x00563D60
bool PropFragmentManager::SpawnBallisticFragment(const void *params, BallisticFragmentPool *pool, BallisticPropFragment **outFrag) {
    if (pool->m_count == 60) {
        BallisticFragmentPool::Node *node = pool->m_sentinel.next;
        node->value.MarkExpired();
        BallisticFragmentPool::Node *next = node->next;
        BallisticFragmentPool::Node *prev = node->prev;
        next->prev = prev;
        prev->next = next;
        node->next = static_cast<BallisticFragmentPool::Node *>(pool->m_freeHead);
        ++pool->m_freeCount;
        --pool->m_count;
        pool->m_freeHead = node;
    }
    if (outFrag != 0) {
        *outFrag = 0;
    }
    pool->PushBack(BallisticPropFragment());
    BallisticPropFragment *frag = &pool->Back();
    if (!frag->Init(params)) {
        BallisticFragmentPool::Node *node = pool->m_sentinel.prev;
        BallisticFragmentPool::Node *prev = node->prev;
        node->next = static_cast<BallisticFragmentPool::Node *>(pool->m_freeHead);
        ++pool->m_freeCount;
        --pool->m_count;
        pool->m_freeHead = node;
        prev->next = pool->End();
        pool->m_sentinel.prev = prev;
        return false;
    }
    if (outFrag != 0) {
        *outFrag = frag;
    }
    return true;
}

// FUNCTION: DRIVER 0x00563E40
void PedestrianPropManager::GetAttachBoneHash(uint32_t *outHash, uint32_t unused) {
    (void)unused;
    *outHash = 0xD8D4C694;
}

// FUNCTION: DRIVER 0x00563EC0 SIZE 0x6A
PedestrianPropManager::~PedestrianPropManager() {
}

// FUNCTION: DRIVER 0x00563F30
void PedestrianPropManager::UpdateDroppedAccessories() {
    CockpitPoolNode<DroppedAccessory> *end = m_droppedAccessoryPool.End();
    CockpitPoolNode<DroppedAccessory> *it = m_droppedAccessoryPool.m_sentinel.prev;
    while (it != end) {
        DroppedAccessory *acc = &it->value;
        acc->TickPhysics();
        if (acc->IsExpired()) {
            CockpitPoolNode<DroppedAccessory> *next = it->next;
            CockpitPoolNode<DroppedAccessory> *prev = it->prev;
            next->prev = prev;
            prev->next = next;
            acc->~DroppedAccessory();
            it->next = static_cast<CockpitPoolNode<DroppedAccessory> *>(m_droppedAccessoryPool.m_freeHead);
            ++m_droppedAccessoryPool.m_freeCount;
            --m_droppedAccessoryPool.m_count;
            m_droppedAccessoryPool.m_freeHead = it;
            it = prev;
        } else {
            it = it->prev;
        }
    }
}

// FUNCTION: DRIVER 0x00563FA0
void PedestrianPropManager::ReleaseHeldAccessory(CharacterHeldAccessory *accessory) {
    CockpitPoolNode<CharacterHeldAccessory> *end = m_heldAccessoryPool.End();
    CockpitPoolNode<CharacterHeldAccessory> *it = m_heldAccessoryPool.m_sentinel.prev;
    while (it != end) {
        if (&it->value == accessory) {
            CockpitPoolNode<CharacterHeldAccessory> *next = it->next;
            CockpitPoolNode<CharacterHeldAccessory> *prev = it->prev;
            next->prev = prev;
            prev->next = next;
            it->value.~CharacterHeldAccessory();
            it->next = static_cast<CockpitPoolNode<CharacterHeldAccessory> *>(m_heldAccessoryPool.m_freeHead);
            ++m_heldAccessoryPool.m_freeCount;
            --m_heldAccessoryPool.m_count;
            m_heldAccessoryPool.m_freeHead = it;
            return;
        }
        it = it->prev;
    }
}

// FUNCTION: DRIVER 0x00563FF0
CharacterHeldAccessory *PedestrianPropManager::AllocHeldAccessory(uint64_t modelUid) {
    if (!m_heldAccessoryPool.IsFull()) {
        m_heldAccessoryPool.PushFront(CharacterHeldAccessory(modelUid));
        m_heldAccessoryPool.Front().ResetPendulumState();
        return &m_heldAccessoryPool.Front();
    }
    return 0;
}

// FUNCTION: DRIVER 0x00564110
void PedestrianPropManager::QueueDroppedRender() {
    Engine *eng = GetEngine();
    CockpitPoolNode<DroppedAccessory> *it = m_droppedAccessoryPool.m_sentinel.prev;
    ShiftRenderOwner *owner = eng->m_shiftRenderOwner;
    CockpitPoolNode<DroppedAccessory> *end = m_droppedAccessoryPool.End();
    ShiftRequestManager *reqMgr = &owner->m_requestManager;
    for (; it != end; it = it->prev) {
        RenderBoundsBlock bounds;
        bounds.m_flags = 0;
        it->value.BuildRenderBounds(&bounds);
        reqMgr->SubmitDynamicObject(&bounds, this);
    }
}

// FUNCTION: DRIVER 0x00564180
template <>
void CockpitPoolList<CharacterHeldAccessory, 256, 8>::PushFront(const CharacterHeldAccessory &val) {
    Node *node = static_cast<Node *>(m_freeHead);
    if (m_freeCount != 0) {
        void *nextFree = node->next;
        new (&node->value) CharacterHeldAccessory(val);
        --m_freeCount;
        m_freeHead = nextFree;
    } else {
        new (&node->value) CharacterHeldAccessory(val);
        m_freeHead = static_cast<uint8_t *>(m_freeHead) + sizeof(Node);
    }
    ++m_count;
    Node *end = End();
    node->next = end->next;
    node->prev = end;
    end->next->prev = node;
    end->next = node;
}

// FUNCTION: DRIVER 0x00564240
PedestrianPropManager *PedestrianPropManager::ScalarDeletingDtor(uint8_t flags) {
    this->PedestrianPropManager::~PedestrianPropManager();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00564280
PedestrianPropManager::PedestrianPropManager()
    : ShiftRenderableBase(reinterpret_cast<void *>(&PedestrianPropManager_RenderNodeCallbackThunk)) {
}

// FUNCTION: DRIVER 0x00564330 SIZE 0xAB
void CharacterUpdateScheduler::BatchStepCirclingBirds(SchedulerSlotPool<CirclingBirdTask> *pool, CharacterUpdateOutput *out) {
    int32_t idx = 0;
    for (SchedulerSlotEntry<CirclingBirdTask> *entry = pool->GetFirst(); entry != 0; entry = pool->GetNext(entry), ++idx) {
        out[idx].Reset();
        entry->m_data.Step(&out[idx]);
    }
}

// FUNCTION: DRIVER 0x00564400
void *AnimOffsetTable::GetEntryPtr(int32_t row, int32_t col) {
    int32_t offset = m_offsets[row][col];
    if (offset != 0) {
        return reinterpret_cast<uint8_t *>(this) + offset;
    }
    return 0;
}

#pragma float_control(precise, on, push)
#include "render/ShiftSceneSnapshot.h"

struct Vec2Precise {
    float x;
    float y;
    Vec2Precise() {}
    Vec2Precise(float ix, float iy) : x(ix), y(iy) {}
};

struct __declspec(align(8)) FloatInVec {
    float x;
    float y;
    float z;
    float w;
};

static __forceinline FloatInVec ExtractFloatInVec(float v) {
    FloatInVec r;
    r.x = v;
    return r;
}

static __forceinline Vec4Precise Neg4Precise(Vec4Precise v) {
    return Vec4Precise(-v.x, -v.y, -v.z, -v.w);
}

static __forceinline Vec4Precise BuildUvTransformPrecise(Vec4Precise neg, Vec4Precise b) {
    Vec4Precise prod;
    prod.z = neg.z * b.x;
    prod.w = neg.w * b.y;
    return Vec4Precise(b.z, b.w, prod.z, prod.w);
}

// FUNCTION: DRIVER 0x00564420
void __cdecl ShiftSceneSnapshot_BuildCellUvTransform(Vec4f *outTransform, const Vec4Precise *cellRect) {
    *outTransform = BuildUvTransformPrecise(Neg4Precise(*cellRect), *cellRect);
}

// FUNCTION: DRIVER 0x005645D0
uint32_t __cdecl ShiftSceneSnapshot_WorldPosToCellIndex(const Vec4f *worldPos, Vec2Precise *outCellCoord, const Vec2Precise *origin, float cellSize) {
    FloatInVec z = ExtractFloatInVec(worldPos->z);
    FloatInVec x = ExtractFloatInVec(worldPos->x);
    Vec2Precise delta(x.x - origin->x, z.x - origin->y);
    *outCellCoord = Vec2Precise(delta.x / cellSize, -delta.y / cellSize);
    return static_cast<uint32_t>(outCellCoord->y) * 29 + static_cast<uint32_t>(outCellCoord->x);
}
#pragma float_control(pop)

// FUNCTION: DRIVER 0x00564680
Mat44f * __cdecl Mat4_ComposeFromMat34AndPos(Mat44f *outMat, const Mat34f *rot, const Vec4f *pos) {
    outMat->row0 = rot->row0;
    outMat->row1 = rot->row1;
    outMat->row2 = rot->row2;
    outMat->row3 = *pos;
    outMat->row3.SetWFromSelectMask();
    return outMat;
}

// FUNCTION: DRIVER 0x005668E0 SIZE 0xAB
void CharacterUpdateScheduler::BatchStepCutsceneChars(SchedulerSlotPool<CutsceneCharUpdateSlot> *pool, CharacterUpdateOutput *out) {
    int32_t idx = 0;
    for (SchedulerSlotEntry<CutsceneCharUpdateSlot> *entry = pool->GetFirst(); entry != 0; entry = pool->GetNext(entry), ++idx) {
        out[idx].Reset();
        entry->m_data.ComputeTransform(&out[idx]);
    }
}

// FUNCTION: DRIVER 0x005669B0 SIZE 0xB1
void CharacterUpdateScheduler::BatchStepInCarArms(SchedulerSlotPool<InCarArmsUpdateSlot> *pool, CharacterUpdateOutput *out) {
    int32_t idx = 0;
    for (SchedulerSlotEntry<InCarArmsUpdateSlot> *entry = pool->GetFirst(); entry != 0; entry = pool->GetNext(entry), ++idx) {
        out[idx].Reset();
        entry->m_data.ComputeUpdate(&out[idx]);
    }
}

// FUNCTION: DRIVER 0x00566BE0 SIZE 0xB6
void CharacterUpdateScheduler::BatchStepPedestrians(void *ctx, SchedulerSlotPool<PedestrianUpdateSlot> *pool, CharacterUpdateOutput *out) {
    int32_t idx = 0;
    for (SchedulerSlotEntry<PedestrianUpdateSlot> *entry = pool->GetFirst(); entry != 0; entry = pool->GetNext(entry), ++idx) {
        out[idx].Reset();
        entry->m_data.ComputeUpdate(ctx, &out[idx]);
    }
}

// FUNCTION: DRIVER 0x00566CC0 SIZE 0xAB
void CharacterUpdateScheduler::BatchStepOutdoorGroundChars(SchedulerSlotPool<OutdoorCharUpdateSlot> *pool, CharacterUpdateOutput *out) {
    int32_t idx = 0;
    for (SchedulerSlotEntry<OutdoorCharUpdateSlot> *entry = pool->GetFirst(); entry != 0; entry = pool->GetNext(entry), ++idx) {
        out[idx].Reset();
        entry->m_data.ComputeTransform(&out[idx]);
    }
}

// FUNCTION: DRIVER 0x00566D90 SIZE 0xB1
void CharacterUpdateScheduler::BatchStepVehicleOccupants(SchedulerSlotPool<VehicleOccupantUpdateSlot> *pool, CharacterUpdateOutput *out) {
    int32_t idx = 0;
    for (SchedulerSlotEntry<VehicleOccupantUpdateSlot> *entry = pool->GetFirst(); entry != 0; entry = pool->GetNext(entry), ++idx) {
        out[idx].Reset();
        entry->m_data.ComputeUpdate(&out[idx]);
    }
}

// FUNCTION: DRIVER 0x00566E70
InCarArms::~InCarArms() {
}

// FUNCTION: DRIVER 0x00566E90
void InCarArms::AddImpactImpulse(const Vec4f *impulse) {
    m_accumulatedImpactImpulse += Vec4_LengthSSE(impulse);
}

// FUNCTION: DRIVER 0x00566EF0
void InCarArms::SetShaderTintColor(const Vec4f *color) {
    m_shaderTintColor = *color;
}

// FUNCTION: DRIVER 0x00566F20
InCarArms::InCarArms() {
    m_modelDescs[0] = 0;
    m_modelDescs[1] = 0;
    m_attachedVehicle = 0;
    m_playerIndex = 0;
    m_field35D = 0;
    m_schedulerTaskHandle = 0;
    m_shaderTintColor = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_armBlendWeights[0] = 0.0f;
    m_armBlendWeights[1] = 0.0f;
    m_accumulatedImpactImpulse = 0.0f;
    m_useAltModel = 1;
}

// FUNCTION: DRIVER 0x00567400
void InCarArms::DetachAndClear() {
    bool8_t active = m_base.m_isActive;
    if (active != 0) {
        CharacterUpdateScheduler *sched = GetEngine()->m_characterUpdateScheduler;
        if (sched != 0) {
            sched->UnregisterInCarArms(&m_schedulerTaskHandle, this);
        }
        if (m_attachedVehicle != 0 && m_attachedVehicle->IsActive()) {
            DeletionListenerPtr listener(static_cast<IActiveLifeBehaviour *>(this));
            m_attachedVehicle->UnregisterDeletionListener(listener, 0);
        }
        m_modelDescs[0] = 0;
        m_modelDescs[1] = 0;
        m_attachedVehicle = 0;
        m_base.DeactivateAnim();
        return;
    }
    m_modelDescs[0] = 0;
    m_modelDescs[1] = 0;
    m_attachedVehicle = 0;
}

// FUNCTION: DRIVER 0x00567840 SIZE 0x5F
int32_t InCarArmsBatchRenderer::RenderBatchCallback(const InCarArmsRenderBatch *batch, void *p2, void *p3, void *p4, void *p5) {
    (void)p3;
    RenderStateStack_PushLayerB(5);
    for (uint32_t i = 0; i < batch->m_count; ++i) {
        InCarArms *arms = batch->m_items[i].m_arms;
        arms->UpdatePose();
        RenderContextArg ctx(p2);
        arms->Render(ctx, p4, p5);
    }
    RenderStateStack_PopLayerB();
    return 0;
}

// FUNCTION: DRIVER 0x005678A0
CharacterBase::CharacterBase() {
    m_worldMatrix.SetIdentity();
    m_prevWorldMatrix.SetIdentity();
    m_renderWorldMatrix.SetIdentity();
    m_linearVelocity = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_animControl.Construct();
    m_masterScale = 1.0f;
    m_field320 = 0.0f;
    m_field324 = 0;
    m_updateSliceIndex = 0;
    m_isActive = 0;
    m_isUpgradedLod = 0;
    m_field329 = 0;
    m_useSecondarySlice = 0;
    m_useAsyncSkinning = 0;
}

// FUNCTION: DRIVER 0x00567960
InCarArms *InCarArms::ScalarDeletingDtor(uint8_t flags) {
    this->InCarArms::~InCarArms();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00567990
VehicleOccupant::~VehicleOccupant() {
}

// FUNCTION: DRIVER 0x005679A0
void VehicleOccupant::SetLookAtEnabled(uint8_t enabled) {
    m_lookAtAndHideFlags[2] = enabled;
}

// FUNCTION: DRIVER 0x005679B0
void VehicleOccupant::SetShaderTintColor(const Vec4f *color) {
    m_shaderTintColor = *color;
}

// FUNCTION: DRIVER 0x005679F0
void VehicleOccupant::AddImpactForce(const Vec4f *impulse, const Vec4f *force) {
    m_accumulatedImpactImpulse += Vec4_LengthSSE(impulse);
    m_accumulatedImpactForce = m_accumulatedImpactForce + *force;
}

// FUNCTION: DRIVER 0x00567AD0
void VehicleOccupant::TriggerLookAtEvent(uint32_t eventId, Vec4f target) {
    m_animControl.PushEvent(&eventId);
    m_lookAtAndHideFlags[1] = 1;
    m_lookAtAndHideFlags[0] = 1;
    m_lookAtTarget = target;
    m_lookAtAndHideFlags[3] = 1;
}

// FUNCTION: DRIVER 0x00567C70
void VehicleOccupant::ClearLookAtActive() {
    m_lookAtAndHideFlags[1] = 0;
}

// FUNCTION: DRIVER 0x00567C80
VehicleOccupant::VehicleOccupant() {
    m_modelDesc = 0;
    m_vehicle = 0;
    m_seatIndex = 0;
    m_seatAnimBankOverride = 0;
    m_cutsceneCurClip = 0;
    m_cutscenePrevClip = 0;
    m_lookAtAndHideFlags[0] = 0;
    m_lookAtAndHideFlags[1] = 0;
    m_lookAtAndHideFlags[2] = 0;
    m_lookAtAndHideFlags[3] = 0;
    m_lookAtAndHideFlags[4] = 0;
    m_field390 = 0;
    m_schedulerTaskHandle = 0;
    m_cutsceneCurT = 0.0f;
    m_cutscenePrevT = 0.0f;
    m_cutscenePrevCurT = 0.0f;
    m_cutsceneBlendDur = 0.0f;
    m_field38A = 1;
}

static __forceinline Vec4f MakeVec4fCtor(float x, float y, float z, float w) {
    Vec4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

static __forceinline Vec4f ScaleVec(const Vec4f &v, float s) {
    return MakeVec4fCtor(v.x * s, v.y * s, v.z * s, v.w * s);
}

// FUNCTION: DRIVER 0x00562890
void DroppedAccessory::BuildRenderBounds(RenderBoundsBlock *outBounds) {
    Vec4f axisX = ScaleVec(MakeVec4fCtor(1.0f, 0.0f, 0.0f, 0.0f), 0.2f);
    Vec4f axisY = ScaleVec(MakeVec4fCtor(0.0f, 1.0f, 0.0f, 0.0f), 0.2f);
    Vec4f axisZ = ScaleVec(MakeVec4fCtor(0.0f, 0.0f, 1.0f, 0.0f), 0.2f);
    Vec4f origin = MakeVec4fCtor(m_position.x - 0.1f, m_position.y - 0.1f, m_position.z - 0.1f, m_position.w);
    outBounds->m_obb.SetOriginAndAxes(origin, axisX, axisY, axisZ);
    outBounds->m_owner = this;
    outBounds->m_flags = 0x10u;
}

// FUNCTION: DRIVER 0x005731E0
void CharacterBase::DeactivateAnim() {
    m_animControl.ClearActiveHeaders();
    m_isActive = 0;
}

// FUNCTION: DRIVER 0x00569290
void Pedestrian::UpdateBounds() {
    const Vec4f &pos = world_matrix.row3;
    Vec4f origin = { pos.x - 0.5f, pos.y - 0.2f, pos.z - 0.5f, pos.w };
    Vec4f x = { 1, 0, 0, 0 };
    Vec4f y = { 0, 2, 0, 0 };
    Vec4f z = { 0, 0, 1, 0 };
    cull_bounds_packet.SetOriginAndAxes(origin, x, y, z);
}

// FUNCTION: DRIVER 0x00559920
uint32_t __cdecl CharacterOccupant_RandomizeFemaleVariationMask() {
    float variant = FastRand_NextFloat01();
    float group = FastRand_NextFloat01();
    float accessory = FastRand_NextFloat01();
    uint32_t mask;
    if (group < 0.5f) {
        mask = variant < 0.5f ? 1 : 2;
    } else {
        mask = variant < 0.5f ? 4 : 8;
        float detail = FastRand_NextFloat01() * 4.0f;
        if (detail < 1.0f) mask |= 0x10;
        else if (detail < 2.0f) mask |= 0x20;
        else if (detail < 3.0f) mask |= 0x40;
        else mask |= 0x80;
    }
    if (!(mask & 4) || !(mask & 8)) {
        if (accessory < 0.2f) mask |= 0x01000000;
        else if (accessory < 0.4f) mask |= 0x02000000;
        else if (accessory < 0.6f) mask |= 0x10000000;
        else if (accessory < 0.8f) mask |= 0x20000000;
        else mask |= 0x80000000;
    } else if (accessory < 0.5f) {
        mask |= 0x02000000;
    }
    return mask;
}

// FUNCTION: DRIVER 0x00567B30 SIZE 15
void VehicleOccupant::ClearLookAtFlags() {
    m_lookAtAndHideFlags[1] = 0;
    m_lookAtAndHideFlags[3] = 0;
}

// FUNCTION: DRIVER 0x00566990 SIZE 21
void __cdecl CharacterUpdate_CutsceneJob(CharacterJobPacket<CutsceneCharUpdateSlot> *p) {
    p->scheduler.BatchStepCutsceneChars(p->pool, p->output);
}

// FUNCTION: DRIVER 0x00566A70 SIZE 21
void __cdecl CharacterUpdate_ArmsJob(CharacterJobPacket<InCarArmsUpdateSlot> *p) {
    p->scheduler.BatchStepInCarArms(p->pool, p->output);
}

// FUNCTION: DRIVER 0x00566CA0 SIZE 25
void __cdecl CharacterUpdate_PedestrianJob(PedestrianJobPacket *p) {
    p->scheduler.BatchStepPedestrians(p->context, p->pool, p->output);
}

// FUNCTION: DRIVER 0x00566D70 SIZE 21
void __cdecl CharacterUpdate_OutdoorJob(CharacterJobPacket<OutdoorCharUpdateSlot> *p) {
    p->scheduler.BatchStepOutdoorGroundChars(p->pool, p->output);
}

// FUNCTION: DRIVER 0x00566E50 SIZE 21
void __cdecl CharacterUpdate_OccupantJob(CharacterJobPacket<VehicleOccupantUpdateSlot> *p) {
    p->scheduler.BatchStepVehicleOccupants(p->pool, p->output);
}

// FUNCTION: DRIVER 0x00567290 SIZE 25
void InCarArms::OnVehicleDeleted(GameVehicle *vehicle) {
    if (m_attachedVehicle == vehicle) m_attachedVehicle = 0;
}

// FUNCTION: DRIVER 0x00577A20 SIZE 67
void PedestrianUpdateSlot::ClearLookAt() {
    m_hasLookAt = 0;
    m_lookAtTarget = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: DRIVER 0x005731D0 SIZE 11
CharacterBase::~CharacterBase() {}

// FUNCTION: DRIVER 0x0057F1B0
CutsceneCharacter::CutsceneCharacter() {
    m_archetype = 0;
    m_schedulerTask = 0;
    m_currentClip = 0;
    m_previousClip = 0;
    m_hidden = 0;
    m_currentTime = 0.0f;
    m_previousTime = 0.0f;
    m_savedTime = 0.0f;
    m_blendDuration = 0.0f;
    m_visible = 1;
}

// FUNCTION: DRIVER 0x00576C00
void PedestrianUpdateSlot::StepWalkIdleTimer(CharacterUpdateOutput *out) {
    if (idleTimer > 0.0f) {
        idleTimer -= 0.05f;
        if (idleTimer <= 0.0f) {
            SchedulerHandle event;
            event.m_val = 0xf1e7d8f2;
            out->events[out->eventCount++] = event;
        }
    } else if (anim_state_ids[1] == 0x6b6c6157 && randomSample < 0.0001) {
        SchedulerHandle event;
        event.m_val = 0xf6eaebee;
        out->events[out->eventCount++] = event;
    }
}

// FUNCTION: DRIVER 0x0057D5D0
void CharacterUpdateOutput::PushFlag(const uint32_t *hash, bool8_t enabled) {
    flags[flagCount++] = CharacterFlagCommand(*hash, enabled);
}

// FUNCTION: DRIVER 0x00575AF0
void CharacterUpdateOutput::PushFloat(const uint32_t *hash, float value) {
    params[paramCount++] = CharacterParamCommand(*hash, static_cast<uint8_t>(valueCount), 1);
    values[valueCount++] = value;
}

// FUNCTION: DRIVER 0x0057E780
void CharacterUpdateOutput::PushVec2(const uint32_t *hash, float x, float y) {
    params[paramCount++] = CharacterParamCommand(*hash, static_cast<uint8_t>(valueCount), 2);
    values[valueCount++] = x;
    values[valueCount++] = y;
}

// FUNCTION: DRIVER 0x005746A0
float InCarArmsUpdateSlot::EvalHandOverHandState() {
    float angle = 0.0f;
    if (m_activeAnimStateIds[0] == 0xB8B0B539) {
        m_filteredSteer[1] = 0.25f;
        m_filteredSteer[0] = 0.25f;
        angle = 1.7455555f;
    } else if (m_activeAnimStateIds[0] == 0xC4AFB1BF) {
        m_filteredSteer[1] = -0.25f;
        m_filteredSteer[0] = -0.25f;
        angle = -1.7455555f;
    }
    return angle;
}
