#include "world/ChunkReader.h"
#include "world/HinfPropSystem.h"

// ============================================================================
// Group 1: HinfProvider & HinfHeightGrid
// ============================================================================

extern const int32_t g_ResourceWrapperOffset8_VbTable[2] = { -8, 8 };

// FUNCTION: DRIVER 0x00586140
ServiceHandle<HinfProvider> __cdecl HinfProvider::Create() {
    HinfProvider * volatile p = 0;
    HinfProvider *obj = new HinfProvider();
    return ServiceHandle<HinfProvider>(obj);
}

// FUNCTION: DRIVER 0x005861A0
HeightGridQuad::HeightGridQuad(Vec4f v0, Vec4f v1, Vec4f v2, Vec4f v3) {
    m_v0 = v0;
    m_v1 = v1;
    m_v2 = v2;
    m_v3 = v3;
}

// FUNCTION: DRIVER 0x005865B0
float HinfHeightGrid::SampleHeight(Vec4f pos) {
    HeightGridQuad quad;
    return SampleHeightWithQuad(pos, &quad);
}

// FUNCTION: DRIVER 0x00586A30
float HinfHeightGrid::Raymarch(Vec4f origin, Vec4f dir, float maxDist, Vec4f *outHitPos) {
    HeightGridQuad quad;
    return RaymarchWithQuad(origin, dir, maxDist, outHitPos, &quad);
}

// ============================================================================
// Group 2: TerrainHeightBsp
// ============================================================================

// FUNCTION: DRIVER 0x00587450
void TerrainHeightBspQuery::EvalLayerPlane(const TerrainBspLayer *layer, const PackedTerrainPlane **outPlane, float *outHeight) {
    const TerrainBspNode *node = layer->m_nodes;
    const uint16_t *planeIdxPtr = 0;
    do {
        int8_t child;
        if (static_cast<float>(node->m_b) * m_localZ + static_cast<float>(node->m_a) * m_localX + static_cast<float>(node->m_c) > -1e-5f) {
            child = node->m_posChild;
        } else {
            child = node->m_negChild;
        }
        if (child >= 0) {
            planeIdxPtr = &layer->m_planeIndices[child];
        } else {
            node = &layer->m_nodes[-child];
        }
    } while (planeIdxPtr == 0);

    const PackedTerrainPlane *plane = &m_resource->m_planes[*planeIdxPtr];
    *outPlane = plane;
    Vec4f unpacked;
    plane->Unpack(&unpacked);
    *outHeight = (unpacked.w - m_worldX * unpacked.x - m_worldZ * unpacked.z) / unpacked.y;
}

// FUNCTION: DRIVER 0x005876A0
void PackedTerrainPlane::Unpack(Vec4f *outPlane) const {
    uint16_t rx = m_nxPacked;
    float nx = static_cast<float>(rx & 0x7FFF) * (1.0f / 32767.0f);
    uint16_t rz = m_nzPacked;
    int32_t dRaw = m_dPacked;
    float nz = static_cast<float>(rz & 0x7FFF) * (1.0f / 32767.0f);
    float d = static_cast<float>(dRaw) * (1.0f / 29.0f);
    nx = nx * nx;
    nz = nz * nz;
    if ((rx & 0x8000) != 0) {
        nx = -nx;
    }
    if ((rz & 0x8000) != 0) {
        nz = -nz;
    }
    *outPlane = Vec4fInit(nx, sqrtf(1.0f - nx * nx - nz * nz), nz, d);
}

// ============================================================================
// Group 3: ActiveLifeInputBehaviour & InputActionMap
// ============================================================================

// FUNCTION: DRIVER 0x00587780
void ActiveLifeInputBehaviour::Update() {
    m_inputActionMap.m_ptr->Update();
    m_consumer.m_ptr->Update();
}

// FUNCTION: DRIVER 0x00587810
void __cdecl InputActionMap_ReleasePtr(ClassFactoryPtr<InputActionMap> *ptr) {
    InputActionMap *obj = ptr->m_ptr;
    int32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->~InputActionMap();
        ClassFactory_FreeObject(classId, obj);
    } else {
        delete obj;
    }
}

template <typename T>
__forceinline void ClassFactoryPtr<T>::Release() {
    T *obj = m_ptr;
    int32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->~T();
        ClassFactory_FreeObject(classId, obj);
    } else {
        delete obj;
    }
}

// FUNCTION: DRIVER 0x00587860
ActiveLifeInputBehaviour::~ActiveLifeInputBehaviour() {
}

// FUNCTION: DRIVER 0x005878F0
ActiveLifeInputBehaviour *ActiveLifeInputBehaviour::ScalarDeletingDtor(uint8_t flags) {
    ActiveLifeInputBehaviour::~ActiveLifeInputBehaviour();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// ============================================================================
// Group 4: CollisionSeverityTracker & CollisionSeverityMap
// ============================================================================

// FUNCTION: DRIVER 0x00587F30
bool CollisionSeverityTracker::QueryTier(uint32_t idA, uint32_t idB, uint32_t *outTier) {
    CollisionPairKey key;
    key.m_idA = idA;
    key.m_idB = idB;
    CollisionSeverityMap *map = &m_map;
    CollisionSeverityRange range = map->EqualRange(key);
    CollisionSeverityNode *node = range.m_first;
    if (node == range.m_second) {
        node = map->End();
    }
    if (m_map.End() == node) {
        *outTier = 0;
        return true;
    }
    CollisionSeverityEntry &entry = map->FindOrInsert(key);
    float simTime = static_cast<float>(GetSimClock120HzRef()->m_tickCount120Hz) * (1.0f / 120.0f);
    if (simTime - entry.m_timestamp > 0.25f) {
        map->Erase(node);
        *outTier = 0;
        return true;
    }
    *outTier = entry.m_tier;
    return true;
}

// FUNCTION: DRIVER 0x00588110
CollisionSeverityRange CollisionSeverityMap::EqualRange(const CollisionPairKey &key) {
    CollisionSeverityNode *first = m_sentinel.m_next;
    CollisionSeverityNode *end = End();
    while (first != end && first->m_value.first < key) {
        first = first->m_next;
    }
    CollisionSeverityNode *second = first;
    while (second != end && !(key < second->m_value.first)) {
        second = second->m_next;
    }
    CollisionSeverityRange res;
    res.m_first = first;
    res.m_second = second;
    return res;
}

// FUNCTION: DRIVER 0x00588180
CollisionSeverityEntry &CollisionSeverityMap::FindOrInsert(const CollisionPairKey &key) {
    CollisionSeverityRange range = EqualRange(key);
    if (range.m_first != range.m_second) {
        return range.m_first->m_value.second;
    }
    CollisionSeverityKV kv(key, CollisionSeverityEntry());
    return (*InsertBefore(range.m_first, kv)).second;
}

// FUNCTION: DRIVER 0x00588220
CollisionSeverityTracker::CollisionSeverityTracker() {
    m_tierThresholds[0] = 0.375f;
    m_tierThresholds[1] = 0.875f;
    m_w0 = 5.0f;
    m_w1 = 3.0f;
    m_w2 = 1.0f;
    m_w3 = 2.0f;
    m_w4 = 11.0f;
    m_w5 = 1.0f / 11.0f;
    m_field00 = 0;
    m_map.Reset();
}

// ============================================================================
// Group 5: MotionRumbleService
// ============================================================================

// FUNCTION: DRIVER 0x00588310
void MotionRumbleService::SetPlayerEnabled(int32_t playerIndex, bool enabled) {
    m_playerEnabled[playerIndex] =
        enabled && (GetProfileManagerRef()->m_players[playerIndex].m_vibrationEnabled != 0);
    GetWwiseMotionManagerRef()->SetPlayerVibrationEnabled(m_playerEnabled[playerIndex], playerIndex);
}

// FUNCTION: DRIVER 0x00588380
void MotionRumbleService::SetAllPlayersEnabled(bool enabled) {
    for (int32_t i = 0; i < 2; ++i) {
        m_playerEnabled[i] =
            enabled && (GetProfileManagerRef()->m_players[i].m_vibrationEnabled != 0);
        GetWwiseMotionManagerRef()->SetPlayerVibrationEnabled(m_playerEnabled[i], i);
    }
}

// FUNCTION: DRIVER 0x00588400
void MotionRumbleService::EnableAllPlayers() {
    SetAllPlayersEnabled(true);
}

// ============================================================================
// Group 6: PropFragmentProxy, PropTypeProxy, MmDk, PropSpawnParams, PropSmashContext
// ============================================================================

// FUNCTION: DRIVER 0x00588550 SIZE 0x74
void PropFragmentProxy::Init(PropResourceHeader *resource, PropFragmentRecord *fragment) {
    m_resource = resource;
    m_fragment = fragment;
    if (fragment->m_physicsMode != 2 && fragment->m_physicsMode != 3) {
        m_massPtr = &g_PropMassPresetLight;
        return;
    }
    switch (fragment->m_massPreset) {
    case 0:
        m_massPtr = &g_PropMassPresetLight;
        return;
    case 1:
        m_massPtr = &g_PropMassPresetMedium;
        return;
    case 2:
        m_massPtr = &g_PropMassPresetHeavy;
        return;
    case 3:
        m_massPtr = &resource->m_fragmentMasses[fragment->m_massIndex].m_mass;
    default:
        return;
    }
}

// FUNCTION: DRIVER 0x005885D0
void PropTypeProxy::Init(PropResourceHeader *resource, PropTypeRecord *typeRecord) {
    m_resource = resource;
    m_typeRecord = typeRecord;
    m_invLocalMat.InvertRigidAffine(&typeRecord->m_localMat);
    m_overrides.m_mask = 0xFF;
    PropTypeOverrides overrides;
    overrides.m_mask = 0;
    ApplyOverrides(&overrides);
}

// FUNCTION: DRIVER 0x00588610
const float *PropTypeProxy::GetMatrixRow(int32_t index) const {
    return reinterpret_cast<const float *>(this) + index;
}

// FUNCTION: DRIVER 0x00588620
uint64_t PropTypeProxy::GetUid64() const {
    return m_typeRecord->m_uid64;
}

// FUNCTION: DRIVER 0x00588630
ResourceId PropTypeProxy::GetResourceId() const {
    return ResourceId(m_resource->m_resourceId);
}

// FUNCTION: DRIVER 0x00588640
const PropTypeOverrides *PropTypeProxy::GetOverridesPtr() const {
    return &m_overrides;
}

// FUNCTION: DRIVER 0x00588650
void MmDk_IDisplay::NoOpVslot55(uint32_t, uint32_t, uint32_t, uint32_t) {
}

// FUNCTION: DRIVER 0x00588690
PropSpawnParams::PropSpawnParams() {
    *reinterpret_cast<int32_t volatile *>(&m_sectorId) = -1;
    *reinterpret_cast<uint8_t volatile *>(&m_field78) = 0;
    *reinterpret_cast<uint32_t volatile *>(&m_flags) = 0;
    *reinterpret_cast<uint32_t volatile *>(&m_field80) = 0;
    *reinterpret_cast<uint32_t volatile *>(&m_field84) = 0;
    m_linearVel = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_angularVel = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: DRIVER 0x00588720
int32_t PropSystem::ValidateHandle(PropHandle handle) {
    if (handle.m_prop != 0 &&
        (reinterpret_cast<uint32_t>(handle.m_prop) - reinterpret_cast<uint32_t>(m_runtimePropPool)) % sizeof(RuntimeProp) == 0 &&
        handle.m_prop->m_generation == handle.m_generation &&
        handle.m_generation != -1) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00588760
PropSmashContext::PropSmashContext()
    : m_field20(0.0f), m_field24(0), m_field28(-1),
      m_forceSmash(0), m_flag2D(0), m_flag2E(0), m_flag2F(0),
      m_field30(0), m_field34(0.0f), m_flag38(true), m_field3C(0) {
    m_hitPos = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_impulse = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: DRIVER 0x00588800
StaticPropSmashContext::StaticPropSmashContext() : m_handle() {}

// ============================================================================
// Group 7: PropSystem & PropTypeProxy / PropFragmentProxy Helpers
// ============================================================================

// FUNCTION: DRIVER 0x00588A60
void PropSystem::SetPropIndestructible(PropHandle *handle, uint32_t value) {
    RuntimeProp *prop = handle->m_prop;
    uint8_t flags = *prop->m_propTypeProxy.m_flagsPtr;
    if (static_cast<uint8_t>(value) != 0) {
        flags &= 0xFE;
    } else {
        flags |= 1;
    }
    PropTypeOverrides overrides;
    overrides.m_flags = flags;
    overrides.m_mass = 0.0f;
    overrides.m_breakThreshold = 0.0f;
    overrides.m_shatterThreshold = 0.0f;
    overrides.m_mask = 1;
    overrides.m_field0E = 0;
    overrides.m_smashByPlayerOnly = 0;
    prop->m_propTypeProxy.ApplyOverrides(&overrides);
    if (m_replayPropEventRecorder != 0) {
        m_replayPropEventRecorder->OnSetIndestructible(handle->m_prop, handle->m_generation, value);
    }
}

// FUNCTION: DRIVER 0x00588AF0
void PropSystem::SetPropSmashByPlayerOnly(PropHandle *handle, uint32_t value) {
    RuntimeProp *prop = handle->m_prop;
    PropTypeOverrides overrides = prop->m_propTypeProxy.m_overrides;
    overrides.m_smashByPlayerOnly = static_cast<uint8_t>(value);
    overrides.m_mask |= 0x20;
    prop->m_propTypeProxy.ApplyOverrides(&overrides);
    if (m_replayPropEventRecorder != 0) {
        m_replayPropEventRecorder->OnSetSmashByPlayerOnly(handle->m_prop, handle->m_generation, value);
    }
}

// FUNCTION: DRIVER 0x00588B70
void PropSystem::SetPropBreakThreshold(PropHandle *handle, int32_t tier) {
    RuntimeProp *prop = handle->m_prop;
    PropTypeOverrides overrides = prop->m_propTypeProxy.m_overrides;
    overrides.m_mask |= 4;
    switch (tier) {
    case 0:
        overrides.m_breakThreshold = g_PropBreakThresholdPreset0;
        break;
    case 1:
        overrides.m_breakThreshold = g_PropBreakThresholdPreset1;
        break;
    }
    prop->m_propTypeProxy.ApplyOverrides(&overrides);
    if (m_replayPropEventRecorder != 0) {
        m_replayPropEventRecorder->OnSetBreakThreshold(handle->m_prop, handle->m_generation, tier);
    }
}

// FUNCTION: DRIVER 0x00588C10
void PropSystem::SetRuntimePropUserData(PropHandle handle, float userData) {
    if (ValidateHandle(handle)) {
        handle.m_prop->m_userData = userData;
    }
}

// FUNCTION: DRIVER 0x00588C80
int32_t __cdecl PropTypeProxy::CountAttachableChildren(const PropTypeProxy *proxy) {
    uint32_t count = proxy->m_typeRecord->m_childCount;
    int32_t total = 0;
    if (count != 0) {
        for (int32_t i = 0; i < static_cast<int32_t>(count); ++i) {
            PropTypeProxy child;
            child.m_overrides.m_mask = 0;
            child.Init(proxy->m_resource, &proxy->m_resource->m_types[proxy->m_typeRecord->m_firstChildIndex + i]);
            total += CountAttachableChildren(&child);
        }
    } else if ((*proxy->m_flagsPtr & 4) != 0) {
        return 1;
    }
    return total;
}

// FUNCTION: DRIVER 0x00588D00
PropPhysicsShapeDesc __stdcall PropTypeProxy::BuildPhysicsShapeDesc(const PropTypeProxy *proxy) {
    PropPhysicsShapeDesc desc;
    desc.m_shapeId = proxy->m_typeRecord->m_shapeId;
    desc.m_mass = *proxy->m_massPtr;
    const PropTypeRecord *rec = proxy->m_typeRecord;
    float mass = *proxy->m_massPtr;
    float iy = rec->m_inertia.y * mass;
    float iz = rec->m_inertia.z * mass;
    float ix = rec->m_inertia.x * mass;
    const PropResourceHeader *res = proxy->m_resource;
    desc.m_inertia.x = ix;
    desc.m_inertia.y = iy;
    desc.m_inertia.z = iz;
    if (res->m_resourceId != -0x10002) {
        uint32_t shapeId;
        if (PhysicsWorld_LookupPropShape(g_PhysicsWorldHandle, res->m_resourceId, &desc, &shapeId) != 0) {
            desc.m_shapeId = shapeId;
        }
    }
    return desc;
}

// FUNCTION: DRIVER 0x00588D80
PropPhysicsShapeDesc __stdcall PropFragmentProxy::BuildPhysicsShapeDesc(const PropFragmentProxy *proxy) {
    PropPhysicsShapeDesc desc;
    desc.m_shapeId = proxy->m_fragment->m_shapeId;
    desc.m_mass = *proxy->m_massPtr;
    const PropResourceHeader *res = proxy->m_resource;
    const PropFragmentMassEntry &entry = res->m_fragmentMasses[proxy->m_fragment->m_massIndex];
    float mass = *proxy->m_massPtr;
    float iy = entry.m_inertia.y * mass;
    float iz = entry.m_inertia.z * mass;
    float ix = entry.m_inertia.x * mass;
    desc.m_inertia.x = ix;
    desc.m_inertia.y = iy;
    desc.m_inertia.z = iz;
    if (res->m_resourceId != -0x10002) {
        uint32_t shapeId;
        if (PhysicsWorld_LookupPropShape(g_PhysicsWorldHandle, res->m_resourceId, &desc, &shapeId) != 0) {
            desc.m_shapeId = shapeId;
        }
    }
    _ReadWriteBarrier();
    return desc;
}

// FUNCTION: DRIVER 0x005892E0 SIZE 0x61
bool8_t PropSystem::FindAttachedProps(PropVehiclePtrArg vehicle, IPropVisitor *visitor) {
    AttachedPropNode *node = m_attachedPropListSentinel.m_next;
    AttachedPropNode *end = reinterpret_cast<AttachedPropNode *>(&m_attachedPropListSentinel);
    for (; node != end; node = node->m_next) {
        RuntimeProp *prop = node->m_prop;
        if (prop->m_parentVehicle == vehicle.m_ptr) {
            PropHandle h;
            h.m_prop = prop;
            h.m_generation = prop->m_generation;
            if (visitor->OnProp(h, 0.0f) == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// FUNCTION: DRIVER 0x005895C0
void PropSystem::ApplyDisabledTypesToSector(NonTrivialPtrArg<SceneResource> sector) {
    for (uint8_t i = 0; i < m_disabledPropTypeCount; ++i) {
        sector.m_ptr->SetPropTypeDisabledMask(m_disabledPropTypes[i], 0);
    }
}

// FUNCTION: DRIVER 0x00589F20
void PropSystem::UpdateActivePropVisuals() {
    RuntimePropLink *end = &m_activePropListSentinel;
    for (RuntimePropLink *link = end->m_next; link != end; link = link->m_next) {
        static_cast<RuntimeProp *>(link)->SnapshotTransform();
    }
}

// FUNCTION: DRIVER 0x0058A270
void PropSystem::DetachRuntimePropWithImpulse(const RuntimePropHandle *handle, const LuaVec4f *impulse) {
    // Both downstream interfaces carry the optional impulse address in a 32-bit word.
    uint32_t arg = reinterpret_cast<uint32_t>(impulse);
    DetachRuntimePropInternal(handle->m_prop, arg);
    if (m_replayPropEventRecorder != 0) {
        m_replayPropEventRecorder->OnDetachProp(handle->m_prop, handle->m_generation, arg);
    }
}

// FUNCTION: DRIVER 0x0058A2B0
void PropSystem::SetRuntimePropTransformStep(PropHandle handle, const void *arg4, uint32_t arg5) {
    if (ValidateHandle(handle)) {
        InterpolateRuntimePropTransform(handle.m_prop, arg4, arg5);
    }
}

// FUNCTION: DRIVER 0x0058A300
void PropSystem::DeleteRuntimeProp(PropHandle handle, uint32_t arg) {
    if (ValidateHandle(handle)) {
        DestroyRuntimePropInternal(handle.m_prop, arg);
    }
}

// FUNCTION: DRIVER 0x0058A350
bool8_t PropSystem::EnumerateActiveRuntimeProps(IPropVisitor *visitor) {
    RuntimePropLink *end = &m_activePropListSentinel;
    for (RuntimePropLink *link = end->m_next; link != end; link = link->m_next) {
        RuntimeProp *prop = static_cast<RuntimeProp *>(link);
        PropHandle h;
        h.m_prop = prop;
        h.m_generation = prop->m_generation;
        if (visitor->OnProp(h, 0.0f) == 0) {
            return 0;
        }
    }
    return 1;
}

// FUNCTION: DRIVER 0x0058A3A0
bool8_t PropSystem::FindRuntimeProps(const Vec4f *center, float radius, IPropVisitor *visitor) {
    float radiusSq = radius * radius;
    RuntimePropLink *end = &m_activePropListSentinel;
    for (RuntimePropLink *link = end->m_next; link != end; link = link->m_next) {
        RuntimeProp *prop = static_cast<RuntimeProp *>(link);
        Vec4fOps diff = Vec4fOps::Subtract(prop->GetTransformReturnOut().row3, *center);
        float &distSq = diff.x;
        distSq = diff.z * diff.z + (diff.y * diff.y + diff.x * diff.x);
        if (distSq < radiusSq) {
            PropHandle h;
            h.m_prop = prop;
            h.m_generation = prop->m_generation;
            if (visitor->OnProp(h, distSq) == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// FUNCTION: DRIVER 0x0058A470
bool8_t PropSystem::FindRuntimePropsFiltered(const Vec4f *center, float radius, IPropVisitor *visitor) {
    float radiusSq = radius * radius;
    RuntimePropLink *end = &m_activePropListSentinel;
    for (RuntimePropLink *link = end->m_next; link != end; link = link->m_next) {
        RuntimeProp *prop = static_cast<RuntimeProp *>(link);
        Vec4fOps diff = Vec4fOps::Subtract(prop->GetTransformReturnOut().row3, *center);
        float &distSq = diff.x;
        distSq = diff.z * diff.z + (diff.y * diff.y + diff.x * diff.x);
        if (distSq < radiusSq) {
            uint64_t uid = prop->m_propTypeProxy.m_typeRecord->m_uid64;
            if (uid != 0x2C7508E3CD5912C0ui64 && uid != 0x2C750268AE5912C0ui64) {
                PropHandle h;
                h.m_prop = prop;
                h.m_generation = prop->m_generation;
                if (visitor->OnProp(h, distSq) == 0) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

// FUNCTION: DRIVER 0x0058A7B0
void PropSystem::SubmitRenderPrimitives() {
    RuntimePropRenderSubmission sub;
    sub.m_flags = 0;
    Engine *eng = GetEngineSingleton();
    RuntimePropLink *link = m_activePropListSentinel.m_next;
    ShiftRenderOwner *owner = eng->GetShiftRenderOwnerVol();
    RuntimePropLink *end = &m_activePropListSentinel;
    ShiftRequestManager *reqMgr = &owner->m_requestManager;
    for (; link != end; link = link->m_next) {
        static_cast<RuntimeProp *>(link)->BuildRenderSubmission(&sub);
        reqMgr->SubmitDynamicObject(&sub, &m_secondaryVftable);
    }
}

// FUNCTION: DRIVER 0x005860F0
void HinfResourceWrapper::Unload() {
    m_data = 0;
}

// FUNCTION: DRIVER 0x005860D0
void HinfResourceWrapper::Load(ChunkReader *reader, uint32_t entryIndex) {
    m_data = reader->GetPtr(entryIndex);
}

// Zero-filled .data in PC 1.04.
float g_PropBreakThresholdPreset0 = 0.0f; // 0x01223FA0
float g_PropBreakThresholdPreset1 = 0.0f; // 0x01223FA4

// PropSystem::Initialize sets the three tuning values after startup.
float g_PropMassPresetHeavy = 0.0f;  // 0x01223FA8
float g_PropMassPresetMedium = 0.0f; // 0x01223FAC
float g_PropMassPresetLight = 0.0f;  // 0x01223FB0

// FUNCTION: DRIVER 0x00586FE0 SIZE 76
uint32_t TerrainHeightBspQuery::ClassifyTag(int32_t index) const {
    int32_t parity = index % 2;
    uint32_t tag;
    if (parity == 0) {
        tag = m_resource->m_packedTags[index / 2] >> 4;
        if (!tag) goto done;
    } else {
        tag = m_resource->m_packedTags[index / 2] & 15;
        if (!tag) goto done;
    }
    if (tag != 15 && tag != 14) tag = 1;
    done:
    return tag;
}
