#include "common/Vec4fInit.h"
#include "core/VehicleShadowEngineSlots.h"

// =========================================================================
// ProjectedQuadPool / VehicleEffectsRenderManager
// =========================================================================

// FUNCTION: DRIVER 0x00535A50
void VehicleEffectsRenderManager::AddOrientedQuadSecondary(const float *quadParams, float priority) {
    quad_pool_1->AddOrientedQuad(quadParams, priority);
}

// =========================================================================
// VehicleShadowManager
// =========================================================================

// FUNCTION: DRIVER 0x00535BB0
ShadowInstanceHandle VehicleShadowManager::CreateInstance(GameVehicle *vehicle) {
    ObjectPool_GetFreeCount(0x1F);
    ClassFactoryHandle factoryHandle = ClassFactory_MakeObject(0x93);
    VehicleShadowInstance *inst = static_cast<VehicleShadowInstance *>(factoryHandle.m_ptr);
    ShadowInstanceHandle handle(inst);
    ClassFactory_GetClassInfo(0x93);
    handle.ptr->Init(m_atlasTextureHandle, vehicle);
    m_instances.PushBack(handle.ptr);
    return handle;
}

// FUNCTION: DRIVER 0x00535C20
void VehicleShadowManager::RebuildGpuMeshBuffers() {
    VehicleShadowMeshDesc desc(4, 16);
    uint32_t vertexCount = desc.GetVertexCount();
    uint32_t indexCount = desc.GetIndexCount();
    GraphicsManager *gm = Engine::GetSingleton()->m_graphicsManager;
    gm->UpdateDynamicMeshBuffers(
        &m_atlasTextureHandle, vertexCount, indexCount, DynamicMeshFillCallbackRef(&desc));
}

// FUNCTION: DRIVER 0x00535C80
void VehicleShadowManager::Shutdown() {
    if (m_atlasTextureHandle != ~0ULL) {
        GraphicsManager *gm = Engine::GetSingleton()->m_graphicsManager;
        ULARGE_INTEGER uid;
        uid.LowPart = m_atlasTextureHandlePts.lo;
        uid.HighPart = m_atlasTextureHandlePts.hi;
        gm->ReleaseDynamicMesh(uid.QuadPart);
    }
    m_atlasTextureHandle = ~0ULL;
    m_renderTargets.Clear();
    m_instances.m_size = 0;
    ObjectPool_Destroy(0x1F);
}

// FUNCTION: DRIVER 0x00535CE0
void VehicleShadowManager::DestroyInstance(ShadowInstanceHandle *handle) {
    VehicleShadowInstance **it = std::find(m_instances.Begin(), m_instances.End(), handle->ptr);
    m_instances.Erase(it);
    VehicleShadowInstance *obj = handle->ptr;
    uint32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->~VehicleShadowInstance();
        ClassFactory_FreeObject(classId, obj);
    } else {
        if (obj != NULL) {
            obj->~VehicleShadowInstance();
            operator delete(obj);
        }
    }
}

// FUNCTION: DRIVER 0x00535D80
void VehicleShadowManager::SubmitRenderables() {
    ShiftRenderOwner *shiftOwner = Engine::GetSingleton()->m_shiftRenderOwner;
    VehicleShadowInstance **it = m_instances.Begin();
    VehicleShadowInstance **end = m_instances.End();
    ShiftRequestManager *reqMgr = &shiftOwner->m_requestManager;
    for (; it != end; ++it) {
        VehicleShadowInstance *inst = *it;
        if (inst->m_flagA1 && inst->m_boundsValid) {
            DynamicRenderSubmission sub;
            sub.m_flags = 0;
            _ReadWriteBarrier();
            sub.m_bounds.InitFromMinMax(inst->m_aabbMin, inst->m_aabbMax);
            sub.m_flags = 0x8000;
            sub.m_userData = inst;
            reqMgr->SubmitDynamicObject(&sub, this);
        }
    }
}

// FUNCTION: DRIVER 0x00535ED0 SIZE 0x5C
VehicleShadowManager::~VehicleShadowManager() {
    Shutdown();
}

// FUNCTION: DRIVER 0x005361A0 SIZE 0x3F
template <>
void FixedArray<VehicleShadowTarget, 2>::Clear() {
    VehicleShadowTarget *first = Data();
    DestroyRange(first, first + m_size);
    m_size = 0;
}

// FUNCTION: DRIVER 0x005361E0
template <>
void FixedArray<VehicleShadowTarget, 2>::FillCopy(
    const VehicleShadowTarget &fillVal, VehicleShadowTarget *first, VehicleShadowTarget *last) {
    for (; first != last; ++first) {
        if (first != NULL) {
            new (first) VehicleShadowTarget(fillVal);
        }
    }
}

// FUNCTION: DRIVER 0x00536210
void __cdecl StdSort_MedianOfNine_Ptr32(
    ShadowPtrIter first,
    ShadowPtrIter mid,
    ShadowPtrIter last,
    ShadowPtrCompareFn pred) {
    if (40 < last - first) {
        size_t step = (last - first + 1) / 8;
        StdSort_MedianOfThree_Ptr32(first, first + step, first + 2 * step, pred);
        StdSort_MedianOfThree_Ptr32(mid - step, mid, mid + step, pred);
        StdSort_MedianOfThree_Ptr32(last - 2 * step, last - step, last, pred);
        StdSort_MedianOfThree_Ptr32(first + step, mid, last - step, pred);
    } else {
        StdSort_MedianOfThree_Ptr32(first, mid, last, pred);
    }
}

// FUNCTION: DRIVER 0x00536490 SIZE 0x76
template <>
void FixedArray<VehicleShadowTarget, 2>::Resize(uint32_t newSize, const VehicleShadowTarget &fillVal) {
    if (newSize < m_size) {
        DestroyRange(Data() + newSize, Data() + m_size);
    } else if (newSize > m_size) {
        FillCopy(fillVal, Data() + m_size, Data() + newSize);
        m_size = newSize;
        return;
    }
    m_size = newSize;
}

// FUNCTION: DRIVER 0x00536510
VehicleShadowManager *VehicleShadowManager::ScalarDeletingDtor(uint8_t flags) {
    this->VehicleShadowManager::~VehicleShadowManager();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00536530
VehicleShadowManager * __cdecl VehicleShadowManager_Create() {
    return new VehicleShadowManager();
}

// =========================================================================
// SimWorldSession
// =========================================================================

// FUNCTION: DRIVER 0x00536E30
SimWorldSession::SimWorldSession() {
    LARGE_INTEGER qpc;
    QueryPerformanceCounter(&qpc);
    m_sessionStartQpc = qpc.QuadPart;
    m_trafficSettingsTable = NULL;
    Engine::GetSingleton()->m_shiftRenderOwner->ResetSectorStateStorage();
}

// =========================================================================
// Pool Destruct & Free Helpers (ScriptedBufferPool & PlayerControlMgr)
// =========================================================================

// FUNCTION: DRIVER 0x00539190
__declspec(noinline) void __cdecl EngineSlot0x654_PoolDestructAndFree(ScriptedBufferPool *obj, uint32_t classId) {
    obj->~ScriptedBufferPool();
    ClassFactory_FreeObject(classId, obj);
}

// FUNCTION: DRIVER 0x005391D0
__declspec(noinline) void __cdecl PlayerController_PoolDestructAndFree(PlayerControlMgr *obj, uint32_t classId) {
    obj->~PlayerControlMgr();
    ClassFactory_FreeObject(classId, obj);
}

// FUNCTION: DRIVER 0x00539210
void __stdcall EngineSlot0x654_Destroy(ScriptedBufferPool *obj) {
    uint32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        EngineSlot0x654_PoolDestructAndFree(obj, classId);
    } else {
        delete obj;
    }
}

// FUNCTION: DRIVER 0x00539270
void __stdcall PlayerController_Destroy(PlayerControlMgr *obj) {
    uint32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        PlayerController_PoolDestructAndFree(obj, classId);
    } else {
        delete obj;
    }
}

// =========================================================================
// Engine Service Slot Destroyers (30 functions)
// =========================================================================

template <typename T>
static __forceinline void ReleaseEngineServiceSlotImpl(int32_t slotIndex) {
    // Both paths call the concrete service destructor directly, including for AssistManager.
    T *obj = static_cast<T *>(Engine::GetSingleton()->m_serviceSlots[slotIndex]);
    uint32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->T::~T();
        ClassFactory_FreeObject(classId, obj);
    } else {
        if (obj != NULL) {
            obj->T::~T();
            operator delete(obj);
        }
    }
    Engine::GetSingleton()->m_serviceSlots[slotIndex] = NULL;
}

// FUNCTION: DRIVER 0x005392D0
void __cdecl Engine_DestroySlot_RoadSpawnSearchManager(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<RoadSpawnSearchManager>(slotIndex);
}

// FUNCTION: DRIVER 0x00539350
void __cdecl Engine_DestroySlot_Garages(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<Garages>(slotIndex);
}

// FUNCTION: DRIVER 0x005393D0
void __cdecl Engine_DestroySlot_AssistManager(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<AssistManager>(slotIndex);
}

// FUNCTION: DRIVER 0x00539450
void __cdecl Engine_DestroySlot_0x6C4(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<FollowVehicleController>(slotIndex);
}

// FUNCTION: DRIVER 0x005394D0
void __cdecl Engine_DestroySlot_FelonyVehicleSpawnMgr(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<FelonyVehicleSpawnManager>(slotIndex);
}

// FUNCTION: DRIVER 0x00539550
void __cdecl Engine_DestroySlot_RouteArrowsManager(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<RouteArrowsManager>(slotIndex);
}

// FUNCTION: DRIVER 0x005395D0
void __cdecl Engine_DestroySlot_RaceManager(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<RaceManager>(slotIndex);
}

// FUNCTION: DRIVER 0x00539650
void __cdecl Engine_DestroySlot_OnlineRaceManager(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<OnlineRaceManager>(slotIndex);
}

// FUNCTION: DRIVER 0x005396D0
void __cdecl Engine_DestroySlot_CheckpointTracker(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<CheckpointTracker>(slotIndex);
}

// FUNCTION: DRIVER 0x00539750
void __cdecl Engine_DestroySlot_ZapShieldZoneMgr(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<ZapShieldZoneMgr>(slotIndex);
}

// FUNCTION: DRIVER 0x005397D0
void __cdecl Engine_DestroySlot_0x69C(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<PauseMenuInputController>(slotIndex);
}

// FUNCTION: DRIVER 0x00539850
void __cdecl Engine_DestroySlot_CityLockManager(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<CityLockManager>(slotIndex);
}

// FUNCTION: DRIVER 0x005398D0
void __cdecl Engine_DestroySlot_0x67C(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<ZapAutoPilot>(slotIndex);
}

// FUNCTION: DRIVER 0x00539950
void __cdecl Engine_DestroySlot_GameplayTracking(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<GameplayTracking>(slotIndex);
}

// FUNCTION: DRIVER 0x005399D0
void __cdecl Engine_DestroySlot_Orphanage(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<AISessionService>(slotIndex);
}

// FUNCTION: DRIVER 0x00539A50
void __cdecl Engine_DestroySlot_NetworkTrafficNoMansLand(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<NetworkTrafficNoMansLand>(slotIndex);
}

// FUNCTION: DRIVER 0x00539AD0
void __cdecl Engine_DestroyServiceSlot_Vt0C(int32_t slotIndex) {
    IVirtualServiceVt0C *obj = static_cast<IVirtualServiceVt0C *>(Engine::GetSingleton()->m_serviceSlots[slotIndex]);
    uint32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->~IVirtualServiceVt0C();
        ClassFactory_FreeObject(classId, obj);
    } else {
        delete obj;
    }
    Engine::GetSingleton()->m_serviceSlots[slotIndex] = NULL;
}

// FUNCTION: DRIVER 0x00539B50
void __cdecl Engine_DestroySlot_0x7C8(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<SNVEventSyncComponentMgr>(slotIndex);
}

// FUNCTION: DRIVER 0x00539BD0
void __cdecl Engine_DestroySlot_0x7C4(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<SNVPhysicsSyncComponentMgr>(slotIndex);
}

// FUNCTION: DRIVER 0x00539C50
void __cdecl Engine_DestroyTrivialServiceSlot(int32_t slotIndex) {
    uint8_t *obj = static_cast<uint8_t *>(Engine::GetSingleton()->m_serviceSlots[slotIndex]);
    uint32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        ClassFactory_FreeObject(classId, obj);
    } else {
        delete obj;
    }
    Engine::GetSingleton()->m_serviceSlots[slotIndex] = NULL;
}

// FUNCTION: DRIVER 0x00539CB0
void __cdecl Engine_DestroySlot_0x2F4(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<EngineSlot2F4Service>(slotIndex);
}

// FUNCTION: DRIVER 0x00539D30
void __cdecl Engine_DestroySlot_0x7DC(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<OutdoorAudioManager>(slotIndex);
}

// FUNCTION: DRIVER 0x00539DB0
void __cdecl Engine_DestroySlot_BillboardManager(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<OutdoorAtrdSpawner>(slotIndex);
}

// FUNCTION: DRIVER 0x00539E30
void __cdecl Engine_DestroySlot_BillboardManager7D8(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<BillboardManager>(slotIndex);
}

// FUNCTION: DRIVER 0x00539EB0
void __cdecl Engine_DestroySlot_SoundLoadingScreenService(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<GameMusicManager>(slotIndex);
}

// FUNCTION: DRIVER 0x00539F30
void __cdecl Engine_DestroySlot_SoundEnvironmentOverrideService(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<SoundEnvironmentOverrideService>(slotIndex);
}

// FUNCTION: DRIVER 0x00539FB0
void __cdecl Engine_DestroySlot_SoundAmbienceOverrideService(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<SoundAmbienceOverrideService>(slotIndex);
}

// FUNCTION: DRIVER 0x0053A030
void __cdecl Engine_DestroySlot_0x734(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<VoiceAudioStream>(slotIndex);
}

// FUNCTION: DRIVER 0x0053A0B0
void __cdecl Engine_DestroySlot_ZapController(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<ZapController>(slotIndex);
}

// FUNCTION: DRIVER 0x0053A130
void __cdecl Engine_DestroySlot_PlayerVehicleMgr(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<PlayerVehicleMgr>(slotIndex);
}

// =========================================================================
// Consolidated from 000F07F0/resume30 (Garages: 0x007F65D0, 0x007F66B0, 0x007F66F0, 0x007F6780)
// =========================================================================

// FUNCTION: DRIVER 0x007F65D0 SIZE 0x4F
void Garages::ResetTimers() {
    for (GarageEntry *it = m_entries; it != m_entries + m_garageCount; ++it) {
        it->m_stayInGarageTimer = 0.0f;
        it->m_repairCooldownTimer = m_repairCooldownDuration;
    }
    m_activeGarage = 0;
}

// FUNCTION: DRIVER 0x007F66B0
int32_t Garages::GetOwnedCount() const {
    int32_t count = 0;
    const GarageEntry *end = m_entries + m_garageCount;
    for (const GarageEntry *it = m_entries; it != end; ++it) {
        if (it->m_ownershipState == 2) {
            ++count;
        }
    }
    return count;
}

// FUNCTION: DRIVER 0x007F66F0
void Garages::AddGarage(int32_t garageId, Vec4f position, int32_t price, bool owned) {
    GarageEntry entry;
    entry.m_garageId = garageId;
    entry.m_position = position;
    entry.m_ownershipState = owned ? 1 : 0;
    entry.m_stayInGarageTimer = 0.0f;
    entry.m_repairCooldownTimer = m_repairCooldownDuration;
    entry.m_price = price;
    GarageEntry *dst = m_entries + m_garageCount;
    if (dst != 0) {
        new (dst) GarageEntry(entry);
    }
    ++m_garageCount;
}

// FUNCTION: DRIVER 0x007F6780
int32_t Garages::GetPriceById(int32_t garageId) const {
    for (const GarageEntry *it = m_entries; it != m_entries + m_garageCount; ++it) {
        if (it->m_garageId == garageId) {
            return it->m_price;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x007F65C0
int32_t Garages::GetCount() const {
    return m_garageCount;
}

// FUNCTION: DRIVER 0x0081D830
BillboardManager::BillboardManager() {
    candidate_count = 0;
    in_range_lua_ref = -2;
    out_of_range_lua_ref = -2;
    field150 = 0;
    update_frame_countdown = 4;
    is_enabled = 1;
    active_count = 0;
    blend_state.hash = 0;
    blend_state.subId = 0;
    blend_state.delay = 0;
    blend_state.duration = 0;
    blend_state.elapsed = 0;
    blend_state.direction = 0;
    blend_state.active = 0;
}

// Empty intrusive callback list in .data at 0x00F0507C.
RenderListSentinel g_VehicleShadowManager_ListHead = {
    &g_VehicleShadowManager_ListHead, &g_VehicleShadowManager_ListHead
};

// FUNCTION: DRIVER 0x007F63E0
void Garages::SetRewards(float interval, float perGarage, float perTenPercent) {
    reward_time_interval = interval;
    willpower_per_garage_rate = perGarage;
    willpower_per_10pct_vehicles_rate = perTenPercent;
}

// FUNCTION: DRIVER 0x007F6410
void Garages::SetMoneyBags(float level1, float level2, float level3) {
    money_bags_mult_level1 = level1;
    money_bags_mult_level2 = level2;
    money_bags_mult_level3 = level3;
}

// FUNCTION: DRIVER 0x007E4730
void HeliCam::SetMaxTimeInVehicle(float seconds) {
    max_time_in_vehicle_ticks = static_cast<uint32_t>(seconds * 120.0f);
}

// FUNCTION: DRIVER 0x007E4770
void HeliCam::SetMaxTimeBeforeLosingVehicle(float seconds) {
    max_time_before_losing_vehicle_ticks = static_cast<uint32_t>(seconds * 120.0f);
}

// FUNCTION: DRIVER 0x0081D590
void BillboardManager::TickBlendTimer() {
    if (blend_state.active) {
        float next = blend_state.elapsed + 1.0f / 120.0f;
        float limit = blend_state.duration + blend_state.delay;
        if (!(limit > next)) next = limit;
        blend_state.elapsed = next;
    } else {
        blend_state.elapsed = 0.0f;
    }
}

// FUNCTION: DRIVER 0x0081D930
void BillboardManager::BlendBillBoardIn(int32_t id, float delay, float duration) {
    BillboardEntry *entry = candidate_billboards;
    BillboardEntry *end = candidate_billboards + candidate_count;
    for (; entry != end; ++entry) {
        if (entry->id == id) {
            blend_state.delay = delay;
            blend_state.duration = duration;
            blend_state.elapsed = 0.0f;
            blend_state.direction = 1;
            blend_state.active = 1;
            blend_state.hash = entry->hash;
            blend_state.subId = entry->subId;
            return;
        }
    }
}

// FUNCTION: DRIVER 0x0081D9B0
void BillboardManager::BlendBillBoardOut(int32_t id, float delay, float duration) {
    BillboardEntry *entry = candidate_billboards;
    BillboardEntry *end = candidate_billboards + candidate_count;
    for (; entry != end; ++entry) {
        if (entry->id == id) {
            blend_state.delay = delay;
            blend_state.duration = duration;
            blend_state.elapsed = 0.0f;
            blend_state.direction = 0;
            blend_state.active = 1;
            blend_state.hash = entry->hash;
            blend_state.subId = entry->subId;
            return;
        }
    }
}

// PC 1.04 0x00FE7228. The engine is installed on the first service lookup.
Engine *g_Engine = 0;

// FUNCTION: DRIVER 0x007E4690 SIZE 0x8
void HeliCam::SoundStarted() {
    in_vehicle_timer_paused = 1;
}

// FUNCTION: DRIVER 0x007E46A0 SIZE 0x8
void HeliCam::SoundStopped() {
    in_vehicle_timer_paused = 0;
}

// FUNCTION: DRIVER 0x007E46B0 SIZE 0x11
void HeliCam::SetScanSpeed(float value) {
    scan_rate_per_tick = value;
}

// FUNCTION: DRIVER 0x007E46D0 SIZE 0x11
void HeliCam::SetCursorAcceleration(float value) {
    cursor_accel_scale = value;
}

// FUNCTION: DRIVER 0x007E46F0 SIZE 0x11
void HeliCam::SetCursorFriction(float value) {
    cursor_friction = value;
}

// FUNCTION: DRIVER 0x007E4710 SIZE 0x11
void HeliCam::SetCursorMaxVelocity(float value) {
    cursor_max_step = value;
}

// FUNCTION: DRIVER 0x007E48F0 SIZE 0xB
void HeliCam::DisableUserControl() {
    state = 12;
}

float g_BillboardCallbackRange = 70.0f; // 0x00F3061C

// FUNCTION: DRIVER 0x0081D710 SIZE 0x11
void BillboardManager::SetCallbackRange(float range) {
    g_BillboardCallbackRange = range;
}

// FUNCTION: DRIVER 0x0081DA30 SIZE 0xF
void BillboardManager::Clear() {
    active_count = 0;
    candidate_count = 0;
}

// FUNCTION: DRIVER 0x007E48D0 SIZE 0x1B
void HeliCam::BlockScan(bool8_t locked) {
    scan_locked_out = locked;
    if (locked) state = 0;
}

// FUNCTION: DRIVER 0x007E4940
void HeliCam::TickInVehicleTimer() {
    ++in_vehicle_ticks;
    if (!in_vehicle_timer_paused && in_vehicle_ticks >= max_time_in_vehicle_ticks) {
        in_vehicle_ticks = 0;
        state = 11;
    }
}

// FUNCTION: DRIVER 0x007E4C40
void HeliCam::ResetCursorState() {
    cursor_accel = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    cursor_vel = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    cursor_screen_pos = Vec4fInit(0.5f, 0.5f, 0.0f, 1.0f);
}

// FUNCTION: DRIVER 0x0081DF20
BillboardEntryIter BillboardEntryArray::Erase(BillboardEntryIter pos) {
    BillboardEntry *it = pos.m_ptr;
    BillboardEntry *src = it + 1;
    BillboardEntry *end = m_data + m_count;
    if (src != end) {
        BillboardEntry *dst = it;
        do {
            *dst = *src;
            ++src;
            ++dst;
        } while (src != end);
    }
    --m_count;
    return pos;
}
