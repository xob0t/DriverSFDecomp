#include "ui/GarageVehiclesScreen.h"
#include "ui/GarageFrontend.h"

// =========================================================================
// SkyCloudsRenderer (5 functions)
// =========================================================================

// FUNCTION: DRIVER 0x006C3360
void SkyCloudsRenderer::RequestSpoolPackage() {
    if (!m_isRequested) {
        SpoolSystem *spool = Engine::Get()->m_spoolSystem;
        uint32_t count = spool->GetPackageBucketCapacity(0xC, 0);
        for (uint16_t i = 0; i < count; ++i) {
            spool->RequestEntityChecked(0xC, i, 0, 1);
        }
        m_isRequested = 1;
    }
}

// FUNCTION: DRIVER 0x006C33C0
void SkyCloudsRenderer::UnrequestSpoolPackage() {
    if (m_isRequested) {
        SpoolSystem *spool = Engine::Get()->m_spoolSystem;
        uint32_t count = spool->GetPackageBucketCapacity(0xC, 0);
        for (uint16_t i = 0; i < count; ++i) {
            spool->UnrequestEntityWrapper(0xC, i, 0, 1);
        }
        Engine::Get();
        m_unrequestFrame = g_RenderFrameCounter64;
        m_isRequested = 0;
    }
}

// FUNCTION: DRIVER 0x006C3440
bool SkyCloudsRenderer::IsTransitionPending() {
    SpoolSystem *spool = Engine::Get()->m_spoolSystem;
    uint32_t count = spool->GetPackageBucketCapacity(0xC, 0);
    bool pending = false;
    if (m_isRequested) {
        for (uint16_t i = 0; i < count; ++i) {
            if (!spool->IsLoaded(0xC, i)) {
                pending = true;
                break;
            }
        }
    } else {
        for (uint16_t i = 0; i < count; ++i) {
            if (spool->IsLoaded(0xC, i) || spool->IsEntityBeingEvicted(0xC, i)) {
                pending = true;
                break;
            }
        }
        if (!pending) {
            Engine::Get();
            if (g_RenderFrameCounter64 - m_unrequestFrame < 10) {
                pending = true;
            }
        }
    }
    return pending;
}

// FUNCTION: DRIVER 0x006C3710
void SkyCloudsRenderer::UpdateSpooling() {
    if (!m_isPackageReady) {
        if (Engine::Get()->GetSpoolSystemRef().ptr->IsPackageReadyForRequests(0xC)) {
            m_isPackageReady = 1;
            RequestSpoolPackage();
        }
    }
}

// FUNCTION: DRIVER 0x006C3750
void SkyCloudsRenderer::RenderWithCamera(void *renderCtx, void *paramStack, Camera *camera, void *arg5) {
    const Mat44f &viewProj = camera->GetViewProjMatrix();
    SubmitDraw(renderCtx, paramStack, viewProj, arg5);
}

// =========================================================================
// WorldMapUv, WorldShaderParams & EnvironmentClouds (7 functions)
// =========================================================================

struct Vec4Init : public Vec4Precise {
    __forceinline Vec4Init(float ix, float iy, float iz, float iw) {
        x = ix; y = iy; z = iz; w = iw;
    }
};

// FUNCTION: DRIVER 0x006C37B0
__declspec(noinline) Vec4f * __cdecl WorldMapUv_ComputeScaleOffset(
    Vec4f *out, float worldW, float worldH, float texW, float texH, float borderX, float borderY) {
    float invTexW = 1.0f / texW;
    float scaleX = (texW - borderX * 2.0f) * invTexW;
    float invTexH = 1.0f / texH;
    float scaleY = (texH - borderY * 2.0f) * invTexH;
    float offX = (invTexW * borderX) / scaleX;
    float offY = (invTexH * borderY) / scaleY;
    Vec4Init tmp(
        worldW / (scaleX * 2.0f) - offX,
        -(worldH / (scaleY * 2.0f) - offY),
        scaleX / worldW,
        scaleY / worldH);
    Vec4Precise rect = tmp;
    ShiftSceneSnapshot_BuildCellUvTransform(out, &rect);
    return out;
}

// FUNCTION: DRIVER 0x006C38B0
void __cdecl WorldShaderParams_BindLowResMapUv(ShaderParamBlock *block) {
    Vec4f uv;
    WorldMapUv_ComputeScaleOffset(&uv, 10752.0f, 10752.0f, 512.0f, 512.0f, 0.0f, 0.0f);
    ShaderParamKey *key = &block->m_keysArray[block->m_count];
    block->m_valuesArray[block->m_count] = uv;
    key->type = 3;
    key->id = g_ShaderConstId_LowResMapUv;
    ++block->m_count;
}

// FUNCTION: DRIVER 0x006C3930
void __cdecl WorldShaderParams_BindHiResMapA(ShaderParamBlock *block) {
    Vec4f uv;
    WorldMapUv_ComputeScaleOffset(&uv, 10752.0f, 10752.0f, 2048.0f, 2048.0f, 0.0f, 0.0f);
    ShaderParamKey *key = &block->m_keysArray[block->m_count];
    block->m_valuesArray[block->m_count] = uv;
    key->type = 3;
    key->id = g_ShaderConstId_HiResMapAUv;
    ++block->m_count;
    block->AddTextureRef(&g_ShaderParam_HiResMapATexture, &g_HiResMapATextureUid);
}

// FUNCTION: DRIVER 0x006C39C0
void __cdecl WorldShaderParams_BindHiResMapB(ShaderParamBlock *block) {
    Vec4f uv;
    WorldMapUv_ComputeScaleOffset(&uv, 10752.0f, 10752.0f, 2048.0f, 2048.0f, 0.0f, 0.0f);
    ShaderParamKey *key = &block->m_keysArray[block->m_count];
    block->m_valuesArray[block->m_count] = uv;
    key->type = 3;
    key->id = g_ShaderConstId_ShiftShadowUvTransform;
    ++block->m_count;
    block->AddTextureRef(&g_ShaderParam_ShiftShadowTexture, &g_HiResMapBTextureUid);
}

// FUNCTION: DRIVER 0x006C3A50
MoodState * __cdecl EnvironmentClouds_GetActiveMoodState() {
    int32_t vp = Engine::Get()->m_shiftRenderOwner->GetActiveViewportIndexClamped();
    EnvironmentLightingState *env = Engine::Get()->m_cityState->m_viewports[vp].m_envLighting;
    if (env != 0) {
        return env->GetActiveMoodState();
    }
    return 0;
}

// FUNCTION: DRIVER 0x006C3AA0
float __cdecl EnvironmentClouds_GetScrollTimeSeconds(bool useRealtime) {
    float res;
    if (useRealtime) {
        SystemTimeInfo t;
        Engine::Get()->m_platformHost->GetSystemTime(&t);
        res = ((float)(t.second + (t.minute + t.hour * 60) * 60) + (float)t.millisecond * 0.001f) * 0.2f;
    } else {
        SimClock120Hz *clk = Engine::Get()->m_simClock120Hz;
        res = (float)clk->m_tickCount120Hz * (1.0f / 120.0f);
    }
    return res;
}

// FUNCTION: DRIVER 0x006C4010
void __cdecl WorldEnvironmentShaderBlock_BuildGlobalBlock() {
    g_WorldEnvironmentShaderParamBlock = ShaderParamBlock_AllocFromFrameArena_00BA96B0(0xB);
    WorldShaderParams_BindHiResMapB(g_WorldEnvironmentShaderParamBlock);
    WorldShaderParams_BindHiResMapA(g_WorldEnvironmentShaderParamBlock);
    WorldShaderParams_BindLowResMapUv(g_WorldEnvironmentShaderParamBlock);
    EnvironmentClouds_BindScrollAndCoverageParams(g_WorldEnvironmentShaderParamBlock);
    EnvironmentClouds_BindHorizonFadeParams(g_WorldEnvironmentShaderParamBlock);
}

// =========================================================================
// GarageManager, GarageVehicleGroup, GarageChallengeEntry (11 functions)
// =========================================================================

// FUNCTION: DRIVER 0x006C4060
GarageChallengeEntry &GarageChallengeEntry::operator=(const GarageChallengeEntry &rhs) {
    for (int i = 0; i < 8; ++i) {
        m_data[i] = rhs.m_data[i];
    }
    Str_CopySafe(m_strA, 0x10, rhs.m_strA);
    Str_CopySafe(m_strB, 0x10, rhs.m_strB);
    return *this;
}

// FUNCTION: DRIVER 0x006C4220
void VehicleInfoRecord::SetUnlockMission(const char *missionName) {
    m_unlockState = 1;
    Str_CopySafe(m_unlockMissionName, 0x40, missionName);
    CallLuaFunction("NetworkIDFromMissionName", "s>i", m_unlockMissionName, &m_missionNetworkId);
}

// FUNCTION: DRIVER 0x006C5740
void GarageManager::GroupAddCar(GarageVehicleGroup &group, int32_t vehicleId) {
    uint32_t *it = group.m_vehicles.m_ids;
    uint32_t *end = group.m_vehicles.m_ids + group.m_vehicles.m_count;
    while (it != end) {
        if (*it <= 0x12F && m_vehicleSortKeys[vehicleId] < m_vehicleSortKeys[*it]) {
            end = it;
            break;
        }
        ++it;
    }
    FixedVecIter<uint32_t> pos(end);
    group.InsertSlot(pos, vehicleId);
}

// FUNCTION: DRIVER 0x006C7410
GarageManager::~GarageManager() {
    Engine_DestroyServiceSlot(0x1C8);
}

// FUNCTION: DRIVER 0x006C7A60
GarageManager::GarageManager()
    : m_flag04(1),
      m_flag05(0),
      m_flag06(0),
      m_flag07(0),
      m_flag08(0),
      m_flag09(0),
      m_unk3260(0x255),
      m_unk3262(0) {
    ClassFactoryHandle h = ClassFactory_CreateService(0x1C8);
    ChallengeLeaderboardController *ctrl =
        static_cast<ChallengeLeaderboardController *>(h.m_ptr);
    Engine::Get()->m_challengeLeaderboardController = ctrl;
}

// FUNCTION: DRIVER 0x006C7AF0
GarageVehicleGroup::GarageVehicleGroup(const GarageVehicleGroup &rhs) {
    m_vehicles.m_count = 0;
    m_sortOrder = rhs.m_sortOrder;
    Str_CopySafe(m_groupCode, 2, rhs.m_groupCode);
    Str_CopySafe(m_groupName, 0x10, rhs.m_groupName);
    memcpy(&m_vehicles, &rhs.m_vehicles, sizeof(m_vehicles));
}

// FUNCTION: DRIVER 0x006C7B40
FixedVecIter<uint32_t> GarageVehicleGroup::InsertSlot(FixedVecIter<uint32_t> pos, const uint32_t &val) {
    uint32_t *end = m_vehicles.m_ids + m_vehicles.m_count;
    if (pos.m_ptr == end) {
        if (end != 0) {
            *end = val;
        }
        ++m_vehicles.m_count;
        return pos;
    }
    uint32_t *p = pos.m_ptr;
    if (end != 0) {
        *end = *(end - 1);
    }
    ++m_vehicles.m_count;
    uint32_t *dst = end - 1;
    uint32_t *src = dst - 1;
    uint32_t *stop = p - 1;
    for (; src != stop; --src, --dst) {
        *dst = *src;
    }
    *p = val;
    return pos;
}

// FUNCTION: DRIVER 0x006C7BB0
FixedVecIter<GarageVehicleGroup> GarageGroupVector::Insert(
    FixedVecIter<GarageVehicleGroup> pos, const GarageVehicleGroup &val) {
    if (pos.m_ptr == m_groups + m_count) {
        GarageVehicleGroup *e = m_groups + m_count;
        if (e != 0) {
            new (e) GarageVehicleGroup(val);
        }
        ++m_count;
        return pos;
    }
    GarageVehicleGroup *p = pos.m_ptr;
    GarageVehicleGroup *end = m_groups + m_count;
    if (end != 0) {
        new (end) GarageVehicleGroup(*(end - 1));
    }
    ++m_count;
    GarageVehicleGroup *dst = end - 1;
    GarageVehicleGroup *src = dst - 1;
    GarageVehicleGroup *stop = p - 1;
    for (; src != stop; --src, --dst) {
        *dst = *src;
    }
    *p = val;
    return pos;
}

// FUNCTION: DRIVER 0x006C7C50
void __cdecl GarageChallengeEntry_CopyRange(
    const GarageChallengeEntry *first,
    const GarageChallengeEntry *last,
    GarageChallengeEntry *dst) {
    for (; first != last; ++first, ++dst) {
        if (dst != 0) {
            new (dst) GarageChallengeEntry(*first);
        }
    }
}

// FUNCTION: DRIVER 0x006C7CC0
GarageChallengeEntryList &GarageChallengeEntryList::operator=(const GarageChallengeEntryList &rhs) {
    if (this != &rhs) {
        m_count = 0;
        GarageChallengeEntry_CopyRange(rhs.m_entries, rhs.m_entries + rhs.m_count, m_entries);
        m_count = rhs.m_count;
    }
    return *this;
}

// FUNCTION: DRIVER 0x006C7D50
GarageManager *GarageManager::ScalarDeletingDtor(uint8_t flags) {
    this->GarageManager::~GarageManager();
    if (flags & 1) {
        GameAllocator_Free(this);
    }
    return this;
}

// =========================================================================
// FrontendMenuManager & MenuChunkLoader (16 functions)
// =========================================================================

// FUNCTION: DRIVER 0x006C7DE0
void __cdecl MmDk_SetGlobalDisplayFlag(uint32_t flag) {
    g_MmDkGlobalDisplayFlag = flag;
}

static __forceinline float GetQpcFreqFloat() {
    LargeInteger freq;
    QueryPerformanceFrequency(&freq);
    return (float)freq.QuadPart;
}

static __forceinline uint32_t ReadVolatileU32(const volatile uint32_t &v) {
    return v;
}

static __forceinline int32_t ReadVolatileI32(const volatile int32_t &v) {
    return v;
}

// FUNCTION: DRIVER 0x006C7EF0
void FrontendMenuManager::UpdateTimers() {
    LargeInteger now;
    QueryPerformanceCounter(&now.Ticks);
    LargeInteger cur, prev;
    cur.LowPart = ReadVolatileU32(now.LowPart);
    prev.LowPart = ReadVolatileU32(m_lastQpcCounter.LowPart);
    cur.HighPart = ReadVolatileI32(now.HighPart);
    prev.HighPart = ReadVolatileI32(m_lastQpcCounter.HighPart);
    now.QuadPart = cur.QuadPart - prev.QuadPart;
    if (!(g_QpcFreqInitGuard & 1)) {
        g_QpcFreqInitGuard |= 1;
        g_QpcFreqFloat = GetQpcFreqFloat();
    }
    float dt = (float)now.QuadPart / g_QpcFreqFloat;
    if (!m_isTimerPaused) {
        m_pausableElapsedSec += dt;
    }
    m_realtimeElapsedSec += dt;
    m_lastQpcCounter = cur;
}

// FUNCTION: DRIVER 0x006C7FB0
uint32_t FrontendMenuManager::GetPausableTimeMs() {
    return (uint32_t)(m_pausableElapsedSec * 1000.0f);
}

// FUNCTION: DRIVER 0x006C7FF0
uint32_t FrontendMenuManager::GetRealtimeMs() {
    return (uint32_t)(m_realtimeElapsedSec * 1000.0f);
}

// FUNCTION: DRIVER 0x006C8130
void FrontendMenuManager::DispatchCharInput(uint32_t ch, uint32_t flags) {
    for (int32_t i = 0; i < 0xD; ++i) {
        MenuController *ctrl = MenuRegistry_GetControllerById(i);
        if (ctrl != 0 && ctrl->m_isActive) {
            m_mmdkInputDriver->HandleCharInput(ctrl->m_mmdkMenu, ch, flags, 1);
        }
    }
}

// FUNCTION: DRIVER 0x006C8180
void FrontendMenuManager::DispatchKeyInput(uint32_t vk, uint32_t a3, uint32_t a4) {
    for (int32_t i = 0; i < 0xD; ++i) {
        MenuController *ctrl = MenuRegistry_GetControllerById(i);
        if (ctrl != 0 && ctrl->m_isActive) {
            m_mmdkInputDriver->HandleVirtualKey(ctrl->m_mmdkMenu, vk, a3, a4);
        }
    }
}

// FUNCTION: DRIVER 0x006C81D0 SIZE 0x3F
void FrontendMenuManager::DispatchMouseWheelInput(int32_t delta) {
    for (int32_t i = 0; i < 0xD; ++i) {
        MenuController *ctrl = MenuRegistry_GetControllerById(i);
        if (ctrl != 0 && ctrl->m_isActive) {
            m_mmdkInputDriver->HandleMouseWheel(ctrl->m_mmdkMenu, delta);
        }
    }
}

// FUNCTION: DRIVER 0x006C8220
void MenuChunkLoader::OnChunkLoaded(ChunkReader *reader, uint32_t chunkIdx) {
    char name[32];
    reader->GetName(chunkIdx, name);
    for (int32_t i = 0; i < 0xD; ++i) {
        MenuDescriptor *desc = MenuRegistry_GetDescriptorById(i);
        if (desc != 0 && _stricmp(name, desc->m_name) == 0) {
            m_controller = desc->CreateController();
            if (m_controller->LoadFromChunk(reader->GetPtr(chunkIdx), reader->GetSize(chunkIdx))) {
                m_controller->SetUserParam(m_menuManager->m_defaultMenuUserParam);
                if (m_menuManager->m_loadedMenuCount == 2) {
                    MmDkMenu *menu = m_controller->m_mmdkMenu;
                    menu->m_unk1D8 = 0;
                    menu->SetInputState(0);
                }
                ++m_menuManager->m_loadedMenuCount;
            }
            return;
        }
    }
}

// FUNCTION: DRIVER 0x006C8460 SIZE 0x68
void FrontendMenuManager::ClearMasterVariables() {
    for (int32_t i = 0; i < 0x100; ++i) {
        m_masterVarTable[i].m_key = 0;
    }
    m_masterVarCount = 0;
    if (g_lua_State != 0) {
        lua_getfield(g_lua_State, -10002, "clearMenusMasterVariables");
        if (lua_type(g_lua_State, -1) == 6) {
            Lua_PCall(g_lua_State, 0, 0, 1);
        }
    }
}

// FUNCTION: DRIVER 0x006C84F0
void FrontendMenuManager::SetLayerInputBlocked(int32_t layer, bool8_t blocked) {
    if (layer <= 0xD) {
        uint8_t ref = m_inputBlockLayerRefcounts[layer];
        if (blocked) {
            if (ref == 0xFF) {
                return;
            }
            m_inputBlockLayerRefcounts[layer] = ref + 1;
            if ((uint8_t)(ref + 1) != 1) {
                return;
            }
            m_inputBlockLayerMask |= (1u << layer);
        } else {
            if (ref <= 0) {
                return;
            }
            m_inputBlockLayerRefcounts[layer] = ref - 1;
            if ((uint8_t)(ref - 1) != 0) {
                return;
            }
            m_inputBlockLayerMask &= ~(1u << layer);
        }
        for (uint32_t i = 0; i < 0xD; ++i) {
            MenuController *ctrl = MenuRegistry_GetControllerById(i);
            if (ctrl != 0) {
                ctrl->SetInputEnabled(ctrl->m_wantsInputEnabled);
            }
        }
    }
}

// FUNCTION: DRIVER 0x006C8820
FrontendMenuManager::~FrontendMenuManager() {
    for (int32_t i = 0; i < 0xD; ++i) {
        MenuDescriptor *desc = MenuRegistry_GetDescriptorById(i);
        if (desc != 0) {
            desc->DestroyController();
        }
    }
    g_MmDkActiveRenderContext->SetActive(0);
    MmDk_GetSecondaryContext2()->Release();
    g_MmDkActiveRenderContext = 0;
    MmDk_SetSecondaryContext2(0);
    g_MmDkResourceBridge = 0;
    m_asyncTaskGroup->m_handle->Wait();
    AsyncTaskGroupHolder *grp = m_asyncTaskGroup;
    if (grp != 0) {
        grp->~AsyncTaskGroupHolder();
        GameAllocator_Free(grp);
    }
    m_field128A0 = 0;
    _ReadWriteBarrier();
    delete m_mmdkDisplayDriver;
    delete m_mmdkInputDriver;
    delete m_mmdkFsAdapter;
    delete m_mmdkResourceBridge;
}

// FUNCTION: DRIVER 0x006C8A90
void FrontendMenuManager::RenderPreOverlayPass(void *renderCtx) {
    if (Engine::Get()->m_transitionsManager != 0) {
        Engine::Get()->m_transitionsManager->RenderLayer(renderCtx, 0);
    }
    if (!g_PauseMenuActiveFlag) {
        if (Engine::Get()->m_worldRenderController != 0 &&
            Engine::Get()->m_worldMarkerRenderer != 0) {
            Engine::Get()->m_gamerTagManager->RenderPass1E8();
            Engine::Get()->m_gamerTagManager->RenderPass1D8();
            Engine::Get()->m_worldMarkerRenderer->RenderWorldPass();
        }
    }
}

// FUNCTION: DRIVER 0x006C8B40
void FrontendMenuManager::RenderPostOverlayPass(void * volatile renderCtx) {
    if (Engine::Get()->m_worldRenderController != 0) {
        if (Engine::Get()->m_minimapManager != 0) {
            Engine::Get()->m_minimapManager->RenderHUDMarkerOverlay();
        }
        if (Engine::Get()->m_worldMarkerRenderer != 0) {
            Engine::Get()->m_worldMarkerRenderer->RenderHudOverlayPass();
        }
    }
    TransitionsManager *tm = Engine::Get()->m_transitionsManager;
    if (tm != 0) {
        tm->RenderLayer(renderCtx, 1);
    }
    SubtitleManager *sm = Engine::Get()->GetSubtitleManagerRef().ptr;
    if (sm != 0) {
        sm->Render(renderCtx);
    }
    _ReadWriteBarrier();
}

// FUNCTION: DRIVER 0x006C8BF0
void MenuChunkLoader::UnloadMenu() {
    if (m_controller != 0) {
        if (m_controller->m_menuId != 9) {
            Engine::Get()->m_frontendOverlayManager->OnMenuUnloading();
        }
        m_controller->Unload();
        m_controller->m_screenListProvider->Release();
        m_controller = 0;
    }
    if (m_menuManager->m_mmdkResourceBridge != 0) {
        m_menuManager->m_mmdkResourceBridge->ClearTextCache();
    }
}

// FUNCTION: DRIVER 0x006C9140
FrontendMenuManager *FrontendMenuManager::ScalarDeletingDtor(uint8_t flags) {
    this->FrontendMenuManager::~FrontendMenuManager();
    if (flags & 1) {
        GameAllocator_Free(this);
    }
    return this;
}

// =========================================================================
// MmDk Small Helpers (9 functions)
// =========================================================================

// FUNCTION: DRIVER 0x006C9190
MmDkPair &MmDkPair::Set(uint32_t a, uint32_t b) {
    m_first = a;
    m_second = b;
    return *this;
}

// FUNCTION: DRIVER 0x006C91B0
void *MmDkVarTable::GetSlot(int32_t idx) {
    return GetSlotInline(idx);
}

// FUNCTION: DRIVER 0x006C91E0
void *MmDkObject::GetResourcePtr() {
    return m_resourcePtr;
}

// FUNCTION: DRIVER 0x006C91F0
uint16_t MmDkObject::GetFlags16() {
    return m_flags16;
}

// FUNCTION: DRIVER 0x006C9200
uint16_t MmDkNode::GetTypeId16() {
    return m_typeId16;
}

// FUNCTION: DRIVER 0x006C9210
MmDkResourceManager *MmDkMenu::GetResourceManager() {
    return m_resourceManager;
}

// FUNCTION: DRIVER 0x006C9220
MmDkVarTable *MmDkMenu::GetVariableTable() {
    return m_varTable;
}

// FUNCTION: DRIVER 0x006C9230
MmDkScriptContext *MmDkMenu::GetScriptContext() {
    return m_scriptContext;
}

// FUNCTION: DRIVER 0x006C9240
void MmDkScriptContext::SetActiveFlag(uint32_t flag) {
    m_activeFlag = flag;
}

// FUNCTION: DRIVER 0x006C9250
void *MmDkNode::GetParentOrData() {
    return m_parentOrData;
}

// FUNCTION: DRIVER 0x0080CC40
void WorldMarkerRenderer::SetUiVisible(bool8_t value) {
    ui_visible = value;
}

// FUNCTION: DRIVER 0x0080CD20
void WorldMarkerRenderer::SetTargetBufferSteps(int32_t value) {
    target_buffer_steps = value;
}

// FUNCTION: DRIVER 0x0080CD30
void WorldMarkerRenderer::SetTagMinHeightOffset(float value) {
    tag_min_height_offset = value;
}

// FUNCTION: DRIVER 0x0080CD40
void WorldMarkerRenderer::SetTagMaxHeightOffset(float value) {
    tag_max_height_offset = value;
}

// FUNCTION: DRIVER 0x0080CD50
void WorldMarkerRenderer::SetTagOffsetScaleBeginDist(float value) {
    tag_offset_scale_begin_dist = value;
}

// FUNCTION: DRIVER 0x0080CD60
void WorldMarkerRenderer::SetTagOffsetScaleEndDist(float value) {
    tag_offset_scale_end_dist = value;
}

// FUNCTION: DRIVER 0x00710D90
int32_t GarageVehiclesScreen::GetVehicleIdAtIndex(int32_t index) {
    return vehicle_ids[index];
}

// Zero-filled .data in PC 1.04.
uint32_t g_MmDkGlobalDisplayFlag = 0; // 0x016E5324

// PC 1.04 zero-filled storage.
ShaderParamBlock *g_WorldEnvironmentShaderParamBlock = 0; // 0x012452F0
MmDkRenderContext *g_MmDkActiveRenderContext = 0; // 0x016E52FC

// FUNCTION: DRIVER 0x0049A6C0
MmDkRenderContext *MmDk_GetActiveRenderContext() {
    return g_MmDkActiveRenderContext;
}

MmDkResourceBridge *g_MmDkResourceBridge = 0; // 0x016E5354

const uint64_t g_HiResMapATextureUid = 0x2AC6B99EF4491250ui64; // 0x00E186B8
const uint64_t g_HiResMapBTextureUid = 0x2AC6B924F2491250ui64; // 0x00E186A0

// PC 1.04 initial values in .data.
uint32_t g_ShaderConstId_ShiftShadowUvTransform = 0x7011EF1Bu; // 0x00F404AC
uint32_t g_ShaderParam_ShiftShadowTexture = 0x9C8DB674u; // 0x00F404B4
uint32_t g_ShaderConstId_HiResMapAUv = 0xB76799ABu; // 0x00F404C4
uint32_t g_ShaderParam_HiResMapATexture = 0x3029BE22u; // 0x00F404C8
uint32_t g_ShaderConstId_LowResMapUv = 0x97DEA85Au; // 0x00F40588

// FUNCTION: DRIVER 0x006C4F50 SIZE 18
void GarageManager::ResetVehicleStates() {
    for (int i = 0; i < 305; ++i) m_vehicleStates[i] = 1;
}

// FUNCTION: DRIVER 0x006C4F70 SIZE 11
uint32_t GarageManager::GetVehicleState(uint32_t index) const {
    return m_vehicleStates[index];
}

// FUNCTION: DRIVER 0x006C7D40 SIZE 7
int32_t GarageManager::GetVehicleGroupCount() const {
    return m_vehicleGroups.m_count;
}

// FUNCTION: DRIVER 0x006C55A0 SIZE 21
uint32_t GarageManager::GetGroupCar(int32_t group, int32_t car) const {
    return m_vehicleGroups.m_entries[group].m_vehicles.m_ids[car];
}

// FUNCTION: DRIVER 0x006C55C0 SIZE 32
void GarageManager::CopyGroup(int32_t group, GarageVehicleGroupRecord *out) const {
    *out = m_vehicleGroups.m_entries[group];
}

// FUNCTION: DRIVER 0x006C55E0 SIZE 55
bool8_t GarageManager::CopyChallenge(GarageChallengeRecord *out, const uint32_t *index) const {
    if (*index >= 40 || !m_challenges.m_count) return 0;
    *out = m_challenges.m_entries[*index];
    return 1;
}

// FUNCTION: DRIVER 0x006C5620 SIZE 69
bool8_t GarageManager::FindChallenge(GarageChallengeRecord *out, const uint32_t *id) const {
    const GarageChallengeRecord *begin = m_challenges.m_entries;
    const GarageChallengeRecord *end = begin + m_challenges.m_count;
    for (const GarageChallengeRecord *it = begin; it != end; ++it) {
        if (it->m_data[1] == *id) {
            *out = *it;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006C5670 SIZE 84
bool8_t GarageManager::CopyGroupedChallenge(GarageChallengeRecord *out, const uint32_t *group, const uint32_t *index) const {
    if (*group >= 9 || !m_challengeGroups.m_count ||
        *index >= 8 || !m_challengeGroups.m_entries[*group].m_count) return 0;
    *out = m_challengeGroups.m_entries[*group].m_entries[*index];
    return 1;
}

// FUNCTION: DRIVER 0x006C83E0 SIZE 23
void FrontendMenuManager::SetVarFloat(float **slot, float value) {
    if (slot) **slot = value;
}

// FUNCTION: DRIVER 0x006C8400 SIZE 20
float FrontendMenuManager::GetVarFloat(float **slot) {
    if (slot) return **slot;
    return 0.0f;
}

// FUNCTION: DRIVER 0x006C8420 SIZE 19
void FrontendMenuManager::SetVarInt(int32_t **slot, int32_t value) {
    if (slot) **slot = value;
}

// FUNCTION: DRIVER 0x006C8440 SIZE 20
int32_t FrontendMenuManager::GetVarInt(int32_t **slot) {
    return slot ? **slot : 0;
}

// FUNCTION: DRIVER 0x006C90B0 SIZE 7
bool8_t FrontendMenuManager::IsSuspended() {
    return m_isSuspended;
}

// FUNCTION: DRIVER 0x006C90C0 SIZE 13
void FrontendMenuManager::SetSuspended(bool8_t value) {
    m_isSuspended = value;
}

// FUNCTION: DRIVER 0x006C90D0 SIZE 8
void FrontendMenuManager::PauseTimer() {
    m_isTimerPaused = 1;
}

// FUNCTION: DRIVER 0x006C90E0 SIZE 8
void FrontendMenuManager::ResumeTimer() {
    m_isTimerPaused = 0;
}

// FUNCTION: DRIVER 0x006C90F0 SIZE 7
bool8_t FrontendMenuManager::IsUpdateDisabled() {
    return m_isUpdateDisabled;
}

// FUNCTION: DRIVER 0x006C9100 SIZE 7
MmDkResourceBridge *FrontendMenuManager::GetResourceBridge() {
    return m_mmdkResourceBridge;
}

// FUNCTION: DRIVER 0x006C90A0 SIZE 7
MmDkInputDriver *FrontendMenuManager::GetInputDriver() {
    return m_mmdkInputDriver;
}

// FUNCTION: DRIVER 0x0080CB80 SIZE 0x4
float WorldMarkerRenderer::GetTargetShowDistance() const {
    return target_show_distance;
}

// FUNCTION: DRIVER 0x0080CB90 SIZE 0xE
void WorldMarkerRenderer::SetTargetShowDistance(float value) {
    target_show_distance = value;
}

// FUNCTION: DRIVER 0x0080CBA0 SIZE 0x4
float WorldMarkerRenderer::GetTargetHideDistance() const {
    return target_hide_distance;
}

// FUNCTION: DRIVER 0x0080CBB0 SIZE 0xE
void WorldMarkerRenderer::SetTargetHideDistance(float value) {
    target_hide_distance = value;
}

// FUNCTION: DRIVER 0x0080CBC0 SIZE 0x4
float WorldMarkerRenderer::GetTargetHideBehindDistance() const {
    return target_hide_behind_distance;
}

// FUNCTION: DRIVER 0x0080CBD0 SIZE 0xE
void WorldMarkerRenderer::SetTargetHideBehindDistance(float value) {
    target_hide_behind_distance = value;
}

// FUNCTION: DRIVER 0x0080CBE0 SIZE 0x4
float WorldMarkerRenderer::GetTargetOpponentShowBehindDistance() const {
    return target_opponent_show_behind_distance;
}

// FUNCTION: DRIVER 0x0080CBF0 SIZE 0xE
void WorldMarkerRenderer::SetTargetOpponentShowBehindDistance(float value) {
    target_opponent_show_behind_distance = value;
}

// FUNCTION: DRIVER 0x0080CC00 SIZE 0x4
float WorldMarkerRenderer::GetTargetFlashDistance() const {
    return target_flash_distance;
}

// FUNCTION: DRIVER 0x0080CC10 SIZE 0xE
void WorldMarkerRenderer::SetTargetFlashDistance(float value) {
    target_flash_distance = value;
}

// FUNCTION: DRIVER 0x0080CC50 SIZE 0x4
uint32_t WorldMarkerRenderer::GetPriorityFadeAlpha() const {
    return priority_fade_alpha_u8;
}

// FUNCTION: DRIVER 0x0080CC60 SIZE 0xA
void WorldMarkerRenderer::SetPriorityFadeAlpha(uint32_t value) {
    priority_fade_alpha_u8 = value;
}

// FUNCTION: DRIVER 0x0080CC90 SIZE 0x4
bool8_t WorldMarkerRenderer::GetWillpowerTagsEnabled() const {
    return willpower_tags_enabled;
}

// FUNCTION: DRIVER 0x0080CCA0 SIZE 0xA
void WorldMarkerRenderer::SetWillpowerTagsEnabled(bool8_t value) {
    willpower_tags_enabled = value;
}

// FUNCTION: DRIVER 0x0080CCB0 SIZE 0x4
bool8_t WorldMarkerRenderer::GetTargetPriorityEnabled() const {
    return target_priority_enabled;
}

// FUNCTION: DRIVER 0x0080CCC0 SIZE 0xA
void WorldMarkerRenderer::SetTargetPriorityEnabled(bool8_t value) {
    target_priority_enabled = value;
}

// FUNCTION: DRIVER 0x0080CD10 SIZE 0x4
int32_t WorldMarkerRenderer::GetTargetBufferSteps() const {
    return target_buffer_steps;
}

// FUNCTION: DRIVER 0x006C7D00 SIZE 0x4
uint8_t GarageManager::GetFlag04() const {
    return m_flag04;
}

// FUNCTION: DRIVER 0x006C7D10 SIZE 0x4
uint8_t GarageManager::GetFlag05() const {
    return m_flag05;
}

// FUNCTION: DRIVER 0x006C5150 SIZE 0x4
uint8_t GarageManager::GetFlag09() const {
    return m_flag09;
}

// FUNCTION: DRIVER 0x006C5160 SIZE 0xA
void GarageManager::SetFlag09(uint8_t value) {
    m_flag09 = value;
}

// FUNCTION: DRIVER 0x006C52D0 SIZE 0x7
uint16_t * GarageManager::GetWord3260() {
    return &m_unk3260;
}

// FUNCTION: DRIVER 0x0071A8D0
MmDkPair::MmDkPair() {
    m_second = 0;
    m_first = 0;
}
