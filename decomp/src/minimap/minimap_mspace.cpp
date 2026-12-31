#include "minimap/MinimapMspace.h"

// =========================================================================
// MspaceTable (9 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0075A190
bool MspaceTable::CreateSlot(uint32_t capacity, int32_t slot, bool threadSafe) {
    void *mspace = Mspace_Create(0, capacity, threadSafe);
    m_mspaces[slot] = mspace;
    return mspace != 0;
}

// FUNCTION: DRIVER 0x0075A1C0
void MspaceTable::DestroySlot(int32_t slot) {
    Mspace_Destroy(&m_mspaces[slot]);
}

// FUNCTION: DRIVER 0x0075A1E0
void MspaceTable::SetSlotThreadSafe(int32_t slot, bool threadSafe) {
    Mspace_SetThreadSafe(m_mspaces[slot], threadSafe);
}

// FUNCTION: DRIVER 0x0075A200
void *MspaceTable::Alloc(uint32_t size, int32_t slot) {
    return Mspace_Malloc(m_mspaces[slot], size);
}

// FUNCTION: DRIVER 0x0075A220
void *MspaceTable::Memalign(uint32_t alignment, uint32_t size, int32_t slot) {
    return Mspace_Memalign(m_mspaces[slot], alignment, size);
}

// FUNCTION: DRIVER 0x0075A240
void *MspaceTable::Realloc(void *ptr, uint32_t size, int32_t slot) {
    return Mspace_Realloc(m_mspaces[slot], ptr, size);
}

// FUNCTION: DRIVER 0x0075A290
void MspaceTable::Free(void *ptr, int32_t slot) {
    Mspace_FreeAndNull(m_mspaces[slot], &ptr);
}

// FUNCTION: DRIVER 0x0075A2B0
void MspaceTable::GetSlotStats(int32_t slot, uint32_t *outA, uint32_t *outB, uint32_t *outC) {
    if (m_mspaces[slot] != 0) {
        Mspace_GetUsageStats(m_mspaces[slot], outA, outB, outC);
    } else {
        *outA = 0;
        *outB = 0;
        *outC = 0;
    }
}

// FUNCTION: DRIVER 0x0075A300
void MspaceTable::DestroyAll() {
    for (int32_t i = 0; i < 7; ++i) {
        if (m_mspaces[i] != 0) {
            Mspace_Destroy(&m_mspaces[i]);
        }
    }
}

// =========================================================================
// MinimapManager simple setters / getters
// =========================================================================

// FUNCTION: DRIVER 0x0075A510
void MinimapManager::SetRoadColour(const uint32_t *colour, int32_t viewportIdx) {
    m_viewports[viewportIdx].m_roadColour = *colour;
}

// FUNCTION: DRIVER 0x0075A550
void MinimapManager::SetRoadOutlineColour(const uint32_t *colour, int32_t viewportIdx) {
    m_viewports[viewportIdx].m_roadOutlineColour = *colour;
}

// FUNCTION: DRIVER 0x0075A670
void MinimapManager::SetPauseMapOverride(bool8_t overrideFlag, int32_t viewportIdx) {
    m_viewports[viewportIdx].m_isPauseMapOverride = overrideFlag;
}

// FUNCTION: DRIVER 0x0075A790
void MinimapManager::SetViewportFOV(float fov, int32_t viewportIdx) {
    m_viewports[viewportIdx].m_viewportFov = fov;
}

// FUNCTION: DRIVER 0x0075A7B0
float MinimapManager::GetViewportFOV(int32_t viewportIdx) {
    return m_viewports[viewportIdx].m_viewportFov;
}

// FUNCTION: DRIVER 0x0075A7D0
void MinimapManager::SetCameraHeight(float height, int32_t viewportIdx) {
    m_viewports[viewportIdx].m_cameraHeight = height;
}

// FUNCTION: DRIVER 0x0075A7F0
void MinimapManager::SetCameraDistanceBehind(float dist, int32_t viewportIdx) {
    m_viewports[viewportIdx].m_cameraDistanceBehind = dist;
}

// FUNCTION: DRIVER 0x0075A810
void MinimapManager::SetCameraPitch(float pitch, int32_t viewportIdx) {
    m_viewports[viewportIdx].m_cameraPitch = pitch;
}

// FUNCTION: DRIVER 0x0075A8B0
void MinimapManager::SetViewportScreenRect(
    float width,
    float height,
    float centerX,
    float centerY,
    float radius,
    float param7,
    float param8,
    int32_t viewportIdx
) {
    MinimapViewport &vp = m_viewports[viewportIdx];
    vp.m_viewportWidth = width;
    vp.m_viewportHeight = height;
    vp.m_viewportCenterX = centerX;
    vp.m_viewportCenterY = centerY;
    vp.m_viewportTopY = centerY - height * 0.5f;
    vp.m_viewportRadius = radius;
    vp.m_viewportRadiusSq = radius * radius;
    vp.m_viewportParam7 = param7;
    vp.m_viewportParam8 = param8;
    vp.m_viewportScaleFactor = width * 0.00078125f;
    vp.m_viewportAspectRatio = width / height;
}

// FUNCTION: DRIVER 0x0075AF40
void MinimapManager::AddHighlightedVehicleModelUID(uint32_t modelUid, bool flag, int32_t viewportIdx) {
    MinimapViewport &vp = m_viewports[viewportIdx];
    MinimapHighlightEntry entry;
    entry.modelUid = modelUid;
    entry.flag = flag;
    if (vp.m_highlightedVehicleModels.Size() < 64) {
        vp.m_highlightedVehicleModels.PushBack(entry);
    }
}

// =========================================================================
// MinimapUnderTrailerArrows & Listeners
// =========================================================================

// FUNCTION: DRIVER 0x0075B110
void MinimapUnderTrailerArrows::ExcludeVehicle(GameVehicle *vehicle) {
    IntrusiveNode<GameVehicle *> *it = m_excludedVehicles.Begin();
    while (it != m_excludedVehicles.EndPtr() && it->value != vehicle) {
        it = it->next;
    }
    if (it == m_excludedVehicles.EndPtr()) {
        if (!m_excludedVehicles.IsFull()) {
            m_excludedVehicles.PushFront(vehicle);
        }
    }
}

// FUNCTION: DRIVER 0x0075B1A0
void MinimapManager::UnderTrailerArrowsExcludeGameVehicle(GameVehicle *vehicle, int32_t viewportIdx) {
    MinimapViewport *vp = &m_viewports[viewportIdx];
    if (vp != 0) {
        vp->m_underTrailerArrows.ExcludeVehicle(vehicle);
    }
}

// FUNCTION: DRIVER 0x0075B1D0
void MinimapManager::RegisterVehicleDeletionListener(GameVehicleHandle vehicle) {
    GameVehicle *veh = vehicle.ptr;
    if (veh != 0) {
        GameVehicle **end = m_deletionListenerVehicles.End();
        GameVehicle **it = FindLinear(m_deletionListenerVehicles.Begin(), end, veh);
        if (it == m_deletionListenerVehicles.End() && m_deletionListenerVehicles.Size() != 64) {
            vehicle.ptr->RegisterDeletionListener(PointerArgHandle(static_cast<IVehicleDeletionListener *>(this)), 1);
            m_deletionListenerVehicles.PushBack(veh);
        }
    }
}

// FUNCTION: DRIVER 0x0075B240
void MinimapManager::UnregisterVehicleDeletionListener(GameVehicleHandle vehicle) {
    if (vehicle.ptr != 0) {
        GameVehicle **end = m_deletionListenerVehicles.End();
        GameVehicle **it = FindLinear(m_deletionListenerVehicles.Begin(), end, vehicle.ptr);
        if (it != m_deletionListenerVehicles.End()) {
            m_deletionListenerVehicles.Erase(FixedVector<GameVehicle *, 64>::Iterator(it));
            vehicle.ptr->UnregisterDeletionListener(DeletionListenerPtr(this), false);
        }
    }
}

// =========================================================================
// MinimapManager camera / RT / overlay / update / destroy
// =========================================================================

// FUNCTION: DRIVER 0x0075B4F0
void MinimapUnderTrailerArrows::ClearExcludedVehicles() {
    if (m_excludedVehicles.active_count != 0) {
        do {
            GameVehicle *veh = m_excludedVehicles.sentinel.prev->value;
            m_excludedVehicles.PopBackUnlink();

            const IntrusiveNode<GameVehicle *> *end = m_excludedVehicles.EndPtr();
            const IntrusiveNode<GameVehicle *> *it = m_excludedVehicles.Begin();
            while (it != end && it->value != veh) {
                it = it->next;
            }
            bool found = (it != end);
            if (!found) {
                veh->UnregisterDeletionListener(DeletionListenerPtr(this), false);
            }
        } while (m_excludedVehicles.active_count != 0);
    }
}

// FUNCTION: DRIVER 0x0075BB60
void MinimapManager::SetTargetMatrix(const Mat44f *mat, int32_t viewportIdx) {
    if (viewportIdx == 1) {
        LocalPlayerCountService *playerCount = LocalPlayerCountService::FromSlot(Engine::Get()->m_localPlayerCount);
        if (playerCount == 0 || playerCount->m_count <= 1) {
            return;
        }
    }
    MinimapViewport &vp = m_viewports[viewportIdx];
    if (vp.m_isEnabled && (vp.m_isVisible || g_PauseMenuActiveFlag)) {
        vp.m_targetMatrix = *mat;
        UpdateCameraMatrix(mat, viewportIdx);
    }
}

// FUNCTION: DRIVER 0x0075C9F0 SIZE 0x53
void MinimapManager::AllocateRenderTargets() {
    CreateRenderTarget(&m_sharedRenderHandles[0].handle, 0x400, 0x2D0, 1);
    for (int32_t i = 0; i < 2; ++i) {
        CreateRenderTarget(&m_viewports[i].m_renderTargetHandle.handle, 0x1B0, 0x130, 1);
    }
}

// FUNCTION: DRIVER 0x0075CE10
void MinimapManager::RenderHUDMarkerOverlay() {
    if (!m_initComplete) {
        return;
    }
    RenderStateStack_PushLayerB(12);
    RenderStateStack_PushLayerA(5);
    int32_t count = 1;
    if (Engine::Get()->m_localPlayerCount != 0) {
        count = LocalPlayerCountService::FromSlot(Engine::Get()->m_localPlayerCount)->m_count;
    }
    for (int32_t i = 0; i < count; ++i) {
        if (!m_viewports[i].m_isPauseMapOverride) {
            RenderClampedMarkers(i);
        }
    }
    RenderStateStack_PopLayerA();
    RenderStateStack_PopLayerB();
}

// FUNCTION: DRIVER 0x0075E1A0
void MinimapManager::SetHighlightedVehicleModelUID(uint32_t modelUid, bool flag, int32_t viewportIdx) {
    MinimapViewport &vp = m_viewports[viewportIdx];
    MinimapHighlightEntry entry;
    entry.modelUid = modelUid;
    entry.flag = flag;
    if (vp.m_highlightedVehicleModels.Size() != 1) {
        RemoveAllHighlightedVehicleModelUIDs(viewportIdx);
        vp.m_highlightedVehicleModels.PushBack(entry);
    } else {
        bool isDiff = (entry != vp.m_highlightedVehicleModels.data[0]);
        if (isDiff) {
            RemoveAllHighlightedVehicleModelUIDs(viewportIdx);
            vp.m_highlightedVehicleModels.PushBack(entry);
        }
    }
}

// FUNCTION: DRIVER 0x0075E730
__declspec(noinline) MinimapManager::~MinimapManager() {
    ShutdownHUD();
}

// FUNCTION: DRIVER 0x00760B50
void MinimapManager::UpdateAllViewports() {
    if (m_initComplete) {
        int32_t count = 1;
        if (Engine::Get()->m_localPlayerCount != 0) {
            count = LocalPlayerCountService::FromSlot(Engine::Get()->m_localPlayerCount)->m_count;
        }
        bool8_t mapOpen = Engine::Get()->m_worldMap3DRenderer->m_isMapOpen;
        for (int32_t i = 0; i < count; ++i) {
            MinimapViewport &vp = m_viewports[i];
            if (!vp.m_isPauseMapOverride || g_PauseMapExitFlag || mapOpen) {
                uint32_t viewHandle = vp.m_renderViewHandle;
                UpdatePlayerMarkerAndFrustum(viewHandle, &vp, i);
                UpdateMarkers(viewHandle, &vp, i);
            }
        }
    }
}

// =========================================================================
// Containers & Helpers
// =========================================================================

// FUNCTION: DRIVER 0x00760EE0
void MinimapViewport::AppendVehicleMatrix(const Mat44f &mat) {
    Mat44f *dst = m_regularVehicleMatrices + m_regularVehicleCount;
    if (dst != 0) {
        *dst = mat;
    }
    m_regularVehicleCount++;
}

// FUNCTION: DRIVER 0x00760F10
template <>
__declspec(noinline) FixedVector<GameVehicle *, 64>::Iterator FixedVector<GameVehicle *, 64>::Erase(Iterator pos) {
    GameVehicle **dst = pos.ptr;
    GameVehicle **src = dst + 1;
    GameVehicle **end = data + count;
    while (src != end) {
        *dst = *src;
        ++src;
        ++dst;
    }
    count--;
    return pos;
}

// FUNCTION: DRIVER 0x00760F50
FixedPoolListEx<UnderTrailerArrowEntry, 32>::FixedPoolListEx(const FixedPoolListEx<UnderTrailerArrowEntry, 32> &other)
    : MinimapPoolNodes<UnderTrailerArrowEntry, 32, IntrusiveNode<UnderTrailerArrowEntry> >()
    , dsf::PoolListLink<UnderTrailerArrowEntry>(other) {
    Link *end = this;
    this->next = end;
    this->prev = end;
    Link *tail = end;
    const Link *it = other.next;
    const Link *otherEnd = &other;
    for (; it != otherEnd; it = it->next) {
        Node *node = AllocAndCopy(static_cast<const Node *>(it)->value);
        node->prev = tail;
        node->next = end;
        tail->next = node;
        this->prev = node;
        tail = node;
    }
}

// FUNCTION: DRIVER 0x00760FD0
void FixedPoolListEx<HighlightTrackerEntry, 64>::PushBack(const HighlightTrackerEntry &val) {
    Node *node = pool_free_head;
    if (free_count != 0) {
        Node *nextFree = node->nextFree;
        HighlightTrackerEntry *dst = &node->value;
        if (dst != 0) {
            *dst = val;
        }
        free_count--;
        pool_free_head = nextFree;
    } else {
        HighlightTrackerEntry *dst = &node->value;
        if (dst != 0) {
            *dst = val;
        }
        ++pool_free_head;
    }
    active_count++;
    Link *end = &sentinel;
    node->prev = end->prev;
    node->next = end;
    end->prev->next = node;
    end->prev = node;
}

// FUNCTION: DRIVER 0x00761030
void FixedPoolListEx<float, 32>::PushBack(const float &val) {
    Node *node = pool_free_head;
    if (free_count != 0) {
        Node *nextFree = node->nextFree;
        float *dst = &node->value;
        if (dst != 0) {
            *dst = val;
        }
        free_count--;
        pool_free_head = nextFree;
    } else {
        float *dst = &node->value;
        if (dst != 0) {
            *dst = val;
        }
        ++pool_free_head;
    }
    active_count++;
    Link *end = &sentinel;
    node->prev = end->prev;
    node->next = end;
    end->prev->next = node;
    end->prev = node;
}

// FUNCTION: DRIVER 0x00761240
MinimapUnderTrailerArrows::MinimapUnderTrailerArrows()
    : m_viewportIndex(-1),
      m_unk0C(0.0f) {
}

MinimapUnderTrailerArrows::~MinimapUnderTrailerArrows() {
    ClearActiveArrows();
}

// FUNCTION: DRIVER 0x007615F0
void *MinimapUnderTrailerArrows::ScalarDeletingDtor(uint8_t flags) {
    this->MinimapUnderTrailerArrows::~MinimapUnderTrailerArrows();
    if (flags & 1) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00761640
void *MinimapManager::ScalarDeletingDtor(uint8_t flags) {
    this->MinimapManager::~MinimapManager();
    if (flags & 1) {
        GameAllocator_Free(this);
    }
    return this;
}

// =========================================================================
// WorldMap3DRenderer
// =========================================================================

// FUNCTION: DRIVER 0x00761F90
WorldMap3DRenderer::~WorldMap3DRenderer() {
    g_ResourceObjectPoolOwner.Free(m_shaderConstBlock);
    Engine::Get()->m_shiftRenderOwner->DestroyViewportAndRenderTarget(&m_renderViewPtr);
    m_renderViewPtr = 0;
}

// FUNCTION: DRIVER 0x00762950
void WorldMap3DRenderer::Deactivate() {
    if (m_isActive) {
        m_isActive = 0;
        m_cameraHook->SetActive(false);
        m_cameraHook = 0;
        uint32_t handle = m_dedicatedCamera->GetHandle();
        m_dedicatedCamera = 0;
        Engine::GetCameraSystemProxy()->DeleteCamera(handle);
    }
}

// FUNCTION: DRIVER 0x00762E20
void WorldMap3DRenderer::Render(void * volatile renderCtx) {
    if (m_isActive) {
        if (m_showRoadGrid) {
            m_roadTileGrid.RenderVisibleTiles(
                renderCtx,
                0,
                10000.0f,
                10000.0f,
                m_currentCameraMatrix.row3,
                g_WorldMap3D_RoadParam,
                5.0f
            );
        }
        RenderMarkers(renderCtx, m_renderViewPtr);
    }
}

// FUNCTION: DRIVER 0x00762EA0
void WorldMap3DRenderer::UpdateZoomAudio(float zoomDelta, float altitude) {
    int32_t newState = 0;
    if (zoomDelta > 0.01f && altitude < 5200.0f) {
        newState = 2;
    } else if (zoomDelta < -0.01f && altitude > 3100.0f) {
        newState = 1;
    }
    if (m_zoomAudioState != newState) {
        OneShotSoundManager *soundMgr = Engine::Get()->m_oneShotSoundManager;
        if (m_zoomAudioState != 0) {
            soundMgr->PlayGUIByEventId(0x879BB6E3u, false);
        }
        if (newState != 0) {
            soundMgr->PlayGUIByEventId(0x352D3865u, false);
        }
        m_zoomAudioState = newState;
    }
}

// FUNCTION: DRIVER 0x00763440
void *WorldMap3DRenderer::ScalarDeletingDtor(uint8_t flags) {
    this->WorldMap3DRenderer::~WorldMap3DRenderer();
    if (flags & 1) {
        GameAllocator_Free(this);
    }
    return this;
}

// =========================================================================
// MinimapViewport & MinimapPlayerMarker
// =========================================================================

// FUNCTION: DRIVER 0x007646E0
uint64_t __cdecl MinimapViewport::CreateVehicleQuadMesh() {
    MinimapVehicleQuadGenImpl gen;
    uint8_t vertexDecl[184];
    VertexDecl_GetMinimapVehicleQuad(vertexDecl);
    return Engine::Get()->m_graphicsManager->CreateDynamicMesh(vertexDecl, 4, 6, 0, MeshGenPtr(&gen));
}

// FUNCTION: DRIVER 0x00765120
void MinimapPlayerMarker::BindViewport(int32_t viewportId) {
    Engine::GetMinimapMarkerManagerProxy()->SetMinimapMarkerViewportId(m_markerHandle, viewportId);
}

// FUNCTION: DRIVER 0x0075A340 SIZE 0x18
void MinimapManager::SetMarkerFadeAlphaValue(uint8_t value, int32_t idx) {
    m_viewports[idx].m_markerFadeAlpha = value;
}

// FUNCTION: DRIVER 0x0075A360 SIZE 0x1c
void MinimapManager::SetMarkerFadeDistance(float value, int32_t idx) {
    m_viewports[idx].m_markerFadeDistance = value;
}

// FUNCTION: DRIVER 0x0075A380 SIZE 0x18
void MinimapManager::SetOn(bool value, int32_t idx) {
    m_viewports[idx].m_isVisible = value;
}

// FUNCTION: DRIVER 0x0075A3C0 SIZE 0x18
void MinimapManager::SetRotationState(bool value, int32_t idx) {
    m_viewports[idx].m_rotationState = value;
}

// FUNCTION: DRIVER 0x0075A3E0 SIZE 0x18
void MinimapManager::SetRoadDensityColoursEnabled(bool value, int32_t idx) {
    m_viewports[idx].m_densityColours = value;
}

// FUNCTION: DRIVER 0x0075A420 SIZE 0x18
void MinimapManager::SetRoadOutlinesEnabled(bool value, int32_t idx) {
    m_viewports[idx].m_roadOutlines = value;
}

// FUNCTION: DRIVER 0x0075A460 SIZE 0x1c
void MinimapManager::SetRoadOutlineWidthInLanes(float value, int32_t idx) {
    m_viewports[idx].m_outlineWidth = value;
}

// FUNCTION: DRIVER 0x0075A480 SIZE 0x18
void MinimapManager::SetRotationDampeningState(bool value, int32_t idx) {
    m_viewports[idx].m_rotationDampening = value;
}

// FUNCTION: DRIVER 0x0075A570 SIZE 0x1c
void MinimapManager::SetDensityColourRoadMultiplier(float value, int32_t idx) {
    m_viewports[idx].m_densityMultiplier = value;
}

// FUNCTION: DRIVER 0x0075A590 SIZE 0x18
void MinimapManager::SetAtlasModelMode(int32_t value, int32_t idx) {
    m_viewports[idx].m_atlasMode = value;
}

// FUNCTION: DRIVER 0x0075A5B0 SIZE 0x18
void MinimapManager::SetVehicles(bool value, int32_t idx) {
    m_viewports[idx].m_vehicles = value;
}

// FUNCTION: DRIVER 0x0075A690 SIZE 0x1c
void MinimapManager::SetCameraHeightUnexpanded(float value, int32_t idx) {
    m_viewports[idx].m_cameraHeightUnexpanded = value;
}

// FUNCTION: DRIVER 0x0075A6B0 SIZE 0x1c
void MinimapManager::SetCameraHeightExpanded(float value, int32_t idx) {
    m_viewports[idx].m_cameraHeightExpanded = value;
}

// FUNCTION: DRIVER 0x0075A6D0 SIZE 0x1c
void MinimapManager::SetCameraPitchUnexpanded(float value, int32_t idx) {
    m_viewports[idx].m_cameraPitchUnexpanded = value;
}

// FUNCTION: DRIVER 0x0075A6F0 SIZE 0x1c
void MinimapManager::SetCameraPitchExpanded(float value, int32_t idx) {
    m_viewports[idx].m_cameraPitchExpanded = value;
}

// FUNCTION: DRIVER 0x0075A710 SIZE 0x1c
void MinimapManager::SetCameraDistanceBehindUnexpanded(float value, int32_t idx) {
    m_viewports[idx].m_cameraDistanceUnexpanded = value;
}

// FUNCTION: DRIVER 0x0075A730 SIZE 0x1c
void MinimapManager::SetCameraDistanceBehindExpanded(float value, int32_t idx) {
    m_viewports[idx].m_cameraDistanceExpanded = value;
}

// FUNCTION: DRIVER 0x0075A770 SIZE 0x1c
void MinimapManager::SetViewportAspectRatio(float value, int32_t idx) {
    m_viewports[idx].m_viewportAspectRatio = value;
}

// FUNCTION: DRIVER 0x0075A830 SIZE 0x1c
void MinimapManager::SetSpriteWidth(float value, int32_t idx) {
    m_viewports[idx].m_spriteWidth = value;
}

// FUNCTION: DRIVER 0x0075A850 SIZE 0x1c
void MinimapManager::SetSpriteHeight(float value, int32_t idx) {
    m_viewports[idx].m_spriteHeight = value;
}

// FUNCTION: DRIVER 0x0075A870 SIZE 0x18
void MinimapManager::SetDrawJunctionExitDensityIndicator(bool value, int32_t idx) {
    m_viewports[idx].m_drawJunctionDensity = value;
}

// FUNCTION: DRIVER 0x0075A890 SIZE 0x1c
void MinimapManager::SetSpriteYPosition(float value, int32_t idx) {
    m_viewports[idx].m_spriteY = value;
}

// FUNCTION: DRIVER 0x0075A400 SIZE 0x14
bool MinimapManager::GetRoadOutlinesEnabled(int32_t idx) {
    return m_viewports[idx].m_roadOutlines;
}

// FUNCTION: DRIVER 0x0075A440 SIZE 0x14
float MinimapManager::GetRoadOutlineWidthInLanes(int32_t idx) {
    return m_viewports[idx].m_outlineWidth;
}

bool8_t g_PauseMapExitFlag = 0; // 0x0124A404

uint32_t g_WorldMap3D_RoadParam = 0x3ADC7F7Du;

// FUNCTION: DRIVER 0x0075A610 SIZE 0x18
void MinimapManager::SetHighlightedVehicleGadgetID(const uint64_t &uid) {
    m_iconUidAE = uid;
}

// FUNCTION: DRIVER 0x0075A630 SIZE 0x11
void MinimapManager::SetHighlightedVehicleMarkerIconScale(float scale) {
    m_highlightedIconScale = scale;
}

// FUNCTION: DRIVER 0x0075A650 SIZE 0x11
void MinimapManager::SetHighlightedVehicleMarkerIconYOffset(float offset) {
    m_highlightedIconYOffset = offset;
}

// FUNCTION: DRIVER 0x0075A530 SIZE 0x14
uint32_t *MinimapManager::GetRoadOutlineColour(int viewportIdx) {
    return &m_viewports[viewportIdx].m_roadOutlineColour;
}

// FUNCTION: DRIVER 0x0075B0B0 SIZE 0x18
void MinimapManager::RemoveAllExcludedFromHighlights(int viewportIdx) {
    m_viewports[viewportIdx].m_excludedHighlightVehicleCount = 0;
}

// FUNCTION: DRIVER 0x0075AB00 SIZE 0x1C
void MinimapManager::SetRotationDampeningFactor(float value, int viewportIdx) {
    m_viewports[viewportIdx].m_rotationDampeningFactor = value;
}

// FUNCTION: DRIVER 0x0075A5D0 SIZE 26
void MinimapManager::SetVehicleColour(const uint32_t *colour, int32_t viewportIdx) {
    m_viewports[viewportIdx].m_vehicleColours.vehicle = *colour;
}

// FUNCTION: DRIVER 0x0075A5F0 SIZE 26
void MinimapManager::SetHighlightedVehicleColour(const uint32_t *colour, int32_t viewportIdx) {
    m_viewports[viewportIdx].m_vehicleColours.highlighted = *colour;
}

// FUNCTION: DRIVER 0x0075A750 SIZE 28
void MinimapManager::SetValue19FAC(float value, int32_t viewportIdx) {
    m_viewports[viewportIdx].m_value19FAC = value;
}

// FUNCTION: DRIVER 0x0075A9A0 SIZE 28
void MinimapManager::SetValue1A044(float value, int32_t viewportIdx) {
    m_viewports[viewportIdx].m_value1A044 = value;
}

// FUNCTION: DRIVER 0x0075A9C0 SIZE 28
void MinimapManager::SetValue1A048(float value, int32_t viewportIdx) {
    m_viewports[viewportIdx].m_value1A048 = value;
}

// FUNCTION: DRIVER 0x0049D220
void WorldRenderController::SetRenderModeAllViewports(int32_t renderMode) {
    for (int32_t i = 0; i < 2; ++i) {
        if (m_viewports[i] != 0) {
            m_viewports[i]->m_renderMode = renderMode;
        }
    }
}
