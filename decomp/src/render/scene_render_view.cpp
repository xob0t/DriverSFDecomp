#include "render/SceneRenderView.h"

// ============================================================================
// SceneRenderCameraView and SceneRenderCamera
// ============================================================================

// FUNCTION: DRIVER 0x006C0490
SceneRenderCameraView::~SceneRenderCameraView() {
    m_field08 = 0;
    GetGraphicsManager()->DestroyRenderView(&m_renderTargets[0]);
    m_renderTargets[0] = 0;
    GetGraphicsManager()->DestroyRenderView(&m_renderTargets[3]);
    m_renderTargets[3] = 0;
    GetGraphicsManager()->DestroyRenderView(&m_renderTargets[1]);
    m_renderTargets[1] = 0;
    GetGraphicsManager()->DestroyRenderView(&m_renderTargets[2]);
    m_renderTargets[2] = 0;
    g_CameraRegistry.Remove(static_cast<ICameraRenderListener *>(this));
}

// FUNCTION: DRIVER 0x006C08B0
SceneRenderCameraView *SceneRenderCameraView::ScalarDeletingDtor(uint32_t flags) {
    this->SceneRenderCameraView::~SceneRenderCameraView();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x006C08D0 SIZE 7
const Mat44f &SceneRenderCamera::GetRenderWorldMatrix() const {
    return m_worldMatrix;
}

// FUNCTION: DRIVER 0x006C0950
Vec4f SceneRenderCamera::GetForwardVector() const {
    return Vec4fInit(
        -m_worldMatrix.row2.x,
        -m_worldMatrix.row2.y,
        -m_worldMatrix.row2.z,
        -m_worldMatrix.row2.w);
}

// FUNCTION: DRIVER 0x006C09D0
void SceneRenderCamera::SetProjectionMatrix(const Mat44f &proj) {
    m_projMatrix = static_cast<const Mat44fOps &>(proj);
    m_viewProjMatrix = m_projMatrix.Multiply(m_viewMatrix);
}

// FUNCTION: DRIVER 0x006C0A10
void SceneRenderCamera::SetWorldAndProjectionMatrices(const Mat44f &view, const Mat44f &proj) {
    m_viewMatrix = static_cast<const Mat44fOps &>(view);
    m_worldMatrix.InvertRigidAffine(m_viewMatrix);
    m_projMatrix = static_cast<const Mat44fOps &>(proj);
    m_viewProjMatrix = m_projMatrix.Multiply(m_viewMatrix);
}

// FUNCTION: DRIVER 0x006C0C20
void SceneRenderCamera::SetWorldMatrix(const Mat44f &world) {
    m_worldMatrix = static_cast<const Mat44fOps &>(world);
    m_dirtyFlag = 1;
    UpdateMatrices();
}

// FUNCTION: DRIVER 0x006C0C50
const Mat44f &SceneRenderCamera::GetProjectionMatrix() {
    UpdateMatrices();
    return m_projMatrix;
}

// FUNCTION: DRIVER 0x006C0C60
const Mat44f &SceneRenderCamera::GetViewProjMatrix() {
    UpdateMatrices();
    return m_viewProjMatrix;
}

// FUNCTION: DRIVER 0x006C0C70
const Mat44f &SceneRenderCamera::FlushDirtyMatrices() {
    UpdateMatrices();
    return m_viewMatrix;
}

// FUNCTION: DRIVER 0x006C0D20
SceneRenderCamera::SceneRenderCamera() {
    m_nearClip = 0.02f;
    m_farClip = 20000.0f;
    m_fovXRad = 1.308f;
    float aspect;
    if (GetEngine()->m_platformHost->IsWidescreen() != 0) {
        aspect = 1.7777778f;
    } else {
        aspect = 1.3333334f;
    }
    m_dirtyFlag = 1;
    m_scaleNearByFov = 1;
    m_aspectRatio = aspect;
}

// ============================================================================
// ScreenQuadRenderer (4/6 EXACT MATCH; 0x006C10B0 & 0x006C1110 in wip.cpp)
// ============================================================================

// FUNCTION: DRIVER 0x006C11B0
ScreenQuadRenderer::ScreenQuadRenderer() {
    VertexDeclPosOnly decl;
    GraphicsManager *gm = GetEngine()->m_graphicsManager;
    VertexDecl_GetPosOnly(&decl);
    m_meshHandle = gm->CreateDynamicMesh(&decl, 4, 6, 0, DynamicMeshOwnerRef(this));
}

// FUNCTION: DRIVER 0x006C1210
ScreenQuadRenderer::~ScreenQuadRenderer() {
    GetGraphicsManager()->ReleaseDynamicMesh(m_meshHandle);
}

// FUNCTION: DRIVER 0x006C1250
void ScreenQuadRenderer::RecreateGeometry() {
    VertexDeclPosOnly decl;
    GraphicsManager *gm = GetEngine()->m_graphicsManager;
    VertexDecl_GetPosOnly(&decl);
    gm->UpdateDynamicMeshBuffers(&m_meshHandle, 4, 6, DynamicMeshFillCallbackRef(this));
}

// FUNCTION: DRIVER 0x006C12A0
ScreenQuadRenderer *ScreenQuadRenderer::ScalarDeletingDtor(uint32_t flags) {
    this->ScreenQuadRenderer::~ScreenQuadRenderer();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// ============================================================================
// RenderDrawJobBuffer, RenderDrawJobHeader, AlignedVec4Span, RenderSortKey,
// RenderPass (12/14 EXACT MATCH; 0x006C18C0 & 0x006C1E50 in wip.cpp)
// ============================================================================

// FUNCTION: DRIVER 0x006C1320
RenderDrawJobBuffer::~RenderDrawJobBuffer() {
    _aligned_free(m_alignedBuffer);
}

// FUNCTION: DRIVER 0x006C1330
void __cdecl RenderDrawJob_PushMainPassParamSlots(const SharedParamSlot *srcSlots) {
    for (int32_t i = 0; i < 2; ++i) {
        SharedParamSlot *dst = &g_MainPassSharedParamBank[g_SkinningBatchCountA].m_slots[i];
        dst->m_count = 0;
        int32_t count = srcSlots[i].m_count;
        for (int32_t j = 0; j < count; ++j) {
            uint32_t val = srcSlots[i].m_values[j];
            if (val != 0) {
                dst->m_values[dst->m_count] = val;
                dst->m_count = dst->m_count + 1;
            }
        }
    }
    g_SkinningBatchCountA = g_SkinningBatchCountA + 1;
}

// FUNCTION: DRIVER 0x006C1390
void __cdecl RenderDrawJob_PushShadowPassParamSlots(const SharedParamSlot *srcSlots) {
    for (int32_t i = 0; i < 2; ++i) {
        SharedParamSlot *dst = &g_ShadowPassSharedParamBank[g_SkinningBatchCountB].m_slots[i];
        dst->m_count = 0;
        int32_t count = srcSlots[i].m_count;
        for (int32_t j = 0; j < count; ++j) {
            uint32_t val = srcSlots[i].m_values[j];
            if (val != 0) {
                dst->m_values[dst->m_count] = val;
                dst->m_count = dst->m_count + 1;
            }
        }
    }
    g_SkinningBatchCountB = g_SkinningBatchCountB + 1;
}

// FUNCTION: DRIVER 0x006C13F0
void RenderDrawJobBuffer::Reset() {
    m_jobHeader->Reset(m_maxItems, m_maxParams, m_extraQwords);
}

// FUNCTION: DRIVER 0x006C1720
AlignedVec4Span::AlignedVec4Span(const AlignedVec4Span &other) {
    m_data = other.m_data;
    m_capacity = other.m_capacity;
    Vec4f *dst = m_data;
    const Vec4f *src = other.m_data;
    for (uint32_t i = 0; i != other.m_count; ++i) {
        new (dst++) Vec4f(*src++);
    }
    m_count = other.m_count;
}

// FUNCTION: DRIVER 0x006C1780
uint64_t RenderSortKey::Pack64() const {
    uint64_t key = static_cast<int32_t>(static_cast<uint16_t>(m_field0E & 0x7Fu));
    key = (key << 2) | static_cast<int32_t>(static_cast<uint8_t>(m_field12 & 3u));
    key = (key << 5) | (m_field00 & 0x1Fu);
    key = (key << 15) | (m_field04 & 0x7FFFu);
    key = (key << 15) | static_cast<int32_t>(static_cast<uint16_t>(m_field10 & 0x7FFFu));
    key = (key << 16) | static_cast<int32_t>(m_field0A);
    key = (key << 4) | static_cast<int32_t>(static_cast<uint16_t>(m_field0C & 0xFu));
    return key;
}

// FUNCTION: DRIVER 0x006C1820
void RenderRelocList::PatchOffsets(uint32_t baseAddr) {
    while (m_headOffset != 0) {
        uint8_t *slot(
            reinterpret_cast<uint8_t *>(this) + m_headOffset);
        memcpy(&m_headOffset, slot + offsetof(RenderRelocEntry, m_offsets.m_nextOffset), sizeof(m_headOffset));
        uint32_t packed;
        memcpy(&packed, slot, sizeof(packed));
        uint32_t resolved = baseAddr + static_cast<uint16_t>(packed);
        memcpy(slot, &resolved, sizeof(resolved));
    }
}

// FUNCTION: DRIVER 0x006C1860
void RenderDrawJobHeader::Reset(int32_t maxItems, int32_t maxParams, int32_t extraQwords) {
    m_maxItems = maxItems;
    m_maxParams = maxParams;
    m_extraQwords = extraQwords;
    m_drawRecordsOffset = 0x90;
    m_activeParamWriter = 0;
}

// FUNCTION: DRIVER 0x006C1890
int32_t RenderDrawJobHeader::CalcScratchSize() const {
    uint32_t paramDataBytes = Align16(static_cast<uint32_t>(m_maxParams) * 16u + 0x30u);
    uint32_t paramBlockQwords = (paramDataBytes + static_cast<uint32_t>(m_maxParams) * 8u + 15u) >> 4;
    return static_cast<int32_t>(((paramBlockQwords + 12u) * static_cast<uint32_t>(m_maxItems) + 5u + static_cast<uint32_t>(m_extraQwords)) << 4);
}

// FUNCTION: DRIVER 0x006C1B50
RenderPassHash __cdecl RenderPass_MapLitSubPass(const RenderPassContext *ctx, const RenderPassHash *inHash, int32_t subPass) {
    if (ctx->m_litSubPassEn == 0) {
        return *inHash;
    }
    switch (subPass) {
    case 0:
        return *inHash;
    case 1:
        return g_RenderPassLitSubPass1;
    case 2:
        return g_RenderPassLitSubPass2;
    default:
        return *inHash;
    }
}

struct RenderPassJobContext {
    uint32_t       m_field00;     // +0x00
    uint32_t       m_field04;     // +0x04
    RenderPassHash m_passHash;    // +0x08
    int32_t        m_litSubPassEn;// +0x0C
    int32_t        m_skyOverride; // +0x10
};

// FUNCTION: DRIVER 0x006C1BB0
RenderPassHash __cdecl RenderPass_ResolveJobPassHashImpl(const RenderPassJobContext *ctx, const RenderPassHash *inHash, int32_t subPass) {
    switch (ctx->m_passHash.m_hash) {
    default:
        return ctx->m_passHash;
    case 0x4E7019C2u:
        if (inHash->m_hash == 0xAF357C52u && ctx->m_skyOverride == 0) {
            return RenderPass_MapLitSubPass(reinterpret_cast<const RenderPassContext *>(ctx), &g_RenderPassSkyDome, subPass);
        }
        return RenderPass_MapLitSubPass(reinterpret_cast<const RenderPassContext *>(ctx), inHash, subPass);
    case 0x13DC0D80u:
        if (inHash->m_hash == g_RenderPassLodFallbackHash) {
            return g_RenderPassLodFallbackOut;
        }
        return ctx->m_passHash;
    case 0x55B3FEFDu:
        if (inHash->m_hash == g_RenderPassSkipLodRecordB) {
            return *inHash;
        }
        return ctx->m_passHash;
    case 0x370B0F1Fu:
    case 0x81A34B93u:
        return *inHash;
    case 0xC41D2DA4u:
        return ctx->m_passHash;
    }
}

// FUNCTION: DRIVER 0x006C2000
void RenderDrawJobHeader::AppendDrawRecord(const RenderDrawRecord &record) {
    RenderDrawRecord *dst = new (m_scratchHeader->m_drawRecordCursor) RenderDrawRecord;
    dst->CopyFrom(record);
    m_scratchHeader->m_drawRecordCursor += sizeof(RenderDrawRecord);
    dst->m_paramBlock.m_resolvedPtr = reinterpret_cast<uint32_t>(m_scratchHeader->m_paramBlockCursor);
    m_scratchHeader->m_relocListA->PushReloc(&dst->m_paramBlock, m_scratchHeader->m_paramBlocksBegin);
    CommitParamBlock();
}

// ============================================================================
// CityRenderView, SplitScreenViewport, CityRenderViewPair, SkyCloudsRenderer
// (17/17 EXACT MATCH)
// ============================================================================

// FUNCTION: DRIVER 0x006C2BF0
void CityRenderView::SetPlayerRenderParams(uint32_t handle, const PlayerRenderParams &params) {
    m_playerRenderHandle = handle;
    m_playerRenderParams = params;
}

// FUNCTION: DRIVER 0x006C2C20
TextureHandle CityRenderView::GetRenderTargetTexture(int32_t index) {
    return m_postProcess.GetTextureObject(index);
}

// FUNCTION: DRIVER 0x006C2C40
CityRenderView::CityRenderView() {
    m_lodThresholdTable = 0;
    m_playerRenderHandle = 0;
    m_viewportIndex = -1;
    _ReadWriteBarrier();
    m_environmentLighting = 0;
    m_viewportLayer = 0;
    m_auxLayer0x96 = 0;
    m_flag2EA8 = 0;
}

// FUNCTION: DRIVER 0x006C2C70
void CityRenderView::DestroyEnvironmentLighting() {
    delete m_environmentLighting;
    m_environmentLighting = 0;
}

// FUNCTION: DRIVER 0x006C2C90
EnvironmentLightingPtr CityRenderView::CreateEnvironmentLighting() {
    m_environmentLighting = new EnvironmentLightingState();
    m_environmentLighting->ResetThunk();
    return EnvironmentLightingPtr(m_environmentLighting);
}

// FUNCTION: DRIVER 0x006C2CD0
void CityRenderView::Initialize(int32_t viewportIndex) {
    m_viewportIndex = viewportIndex;
    if (viewportIndex == 0) {
        if (g_PrimaryCityViewportAuxObject == 0) {
            g_PrimaryCityViewportAuxObject = new LodThresholdTable();
        }
        m_lodThresholdTable = g_PrimaryCityViewportAuxObject;
    }
    if (m_lodThresholdTable == 0) {
        m_lodThresholdTable = new LodThresholdTable();
    }
    {
        ClassFactoryHandle factoryHandle = ClassFactory_MakeObject(0x95);
        void *obj = static_cast<void *>(factoryHandle.m_ptr);
        SceneViewportLayer *layer = static_cast<SceneViewportLayer *>(obj);
        ClassFactory_GetClassInfo(0x95);
        m_viewportLayer = layer;
        layer->Initialize(this);
    }
    {
        ClassFactoryHandle factoryHandle2 = ClassFactory_MakeObject(0x96);
        AuxLayer0x96 *aux = static_cast<AuxLayer0x96 *>(factoryHandle2.m_ptr);
        ClassFactory_GetClassInfo(0x96);
        m_auxLayer0x96 = aux;
    }
}

// FUNCTION: DRIVER 0x006C2D90
void CityRenderView::Shutdown() {
    m_postProcess.ClearOwnedTargets();
    if (m_viewportLayer != 0) {
        ClassFactory_Destroy(m_viewportLayer);
        m_viewportLayer = 0;
    }
    if (m_auxLayer0x96 != 0) {
        ClassFactory_Destroy(m_auxLayer0x96);
        m_auxLayer0x96 = 0;
    }
    m_viewportIndex = -1;
}

// FUNCTION: DRIVER 0x006C2E60
CityRenderView::~CityRenderView() {
    if (m_viewportIndex != 0 && m_lodThresholdTable != 0) {
        delete m_lodThresholdTable;
    }
    Shutdown();
}

// FUNCTION: DRIVER 0x006C2EA0
float CityRenderView::GetViewportX() const {
    return SplitScreenViewport_GetX(m_viewportIndex);
}

// FUNCTION: DRIVER 0x006C2EB0
float CityRenderView::GetViewportY() const {
    return SplitScreenViewport_GetY(m_viewportIndex);
}

// FUNCTION: DRIVER 0x006C2EC0
float CityRenderView::GetViewportWidth() const {
    return SplitScreenViewport_GetWidth(m_viewportIndex);
}

// FUNCTION: DRIVER 0x006C2ED0
float CityRenderView::GetViewportHeight() const {
    return SplitScreenViewport_GetHeight(m_viewportIndex);
}

// FUNCTION: DRIVER 0x006C2EE0
Vec4f CityRenderView::GetViewportRect() const {
    Vec4f rect;
    rect.x = SplitScreenViewport_GetX(m_viewportIndex);
    rect.y = SplitScreenViewport_GetY(m_viewportIndex);
    rect.z = SplitScreenViewport_GetWidth(m_viewportIndex);
    rect.w = SplitScreenViewport_GetHeight(m_viewportIndex);
    return rect;
}

// FUNCTION: DRIVER 0x006C2F20
float __cdecl SplitScreenViewport_GetWidth(int32_t viewportIndex) {
    bool isSplit = false;
    SplitScreenManager *mgr = GetEngine()->m_splitScreenManager;
    if (mgr != 0) {
        isSplit = mgr->IsSplitScreenActive();
    }
    if (!isSplit) {
        GetEngine()->m_platformHost->IsWidescreen();
        return 1.0f;
    }
    float w = g_SplitScreenViewportRects[viewportIndex].width;
    GetEngine()->m_platformHost->IsWidescreen();
    return w;
}

// FUNCTION: DRIVER 0x006C3090
float __cdecl SplitScreenViewport_GetX(int32_t viewportIndex) {
    bool isSplit = false;
    SplitScreenManager *mgr = GetEngine()->m_splitScreenManager;
    if (mgr != 0) {
        isSplit = mgr->IsSplitScreenActive();
    }
    if (!isSplit) {
        GetEngine()->m_platformHost->IsWidescreen();
        return 0.0f;
    }
    float x = g_SplitScreenViewportRects[viewportIndex].x;
    GetEngine()->m_platformHost->IsWidescreen();
    GetEngine()->m_platformHost->IsWidescreen();
    return x;
}

struct CityRenderViewPairSlot {
    int32_t                    m_viewportIndex;       // +0x0000
    EnvironmentLightingState  *m_environmentLighting; // +0x0004
    SceneViewportLayer        *m_viewportLayer;       // +0x0008
    AuxLayer0x96              *m_auxLayer0x96;        // +0x000C
    LodThresholdTable         *m_lodThresholdTable;   // +0x0010
    uint32_t                   m_pad_0014;            // +0x0014
    ViewportPostProcessContext m_postProcess;         // +0x0018..+0x2E57
    uint32_t                   m_playerRenderHandle;  // +0x2E58
    uint32_t                   m_pad_2E5C;            // +0x2E5C
    PlayerRenderParams         m_playerRenderParams;  // +0x2E60..+0x2EA7
    bool8_t                    m_flag2EA8;            // +0x2EA8
    uint8_t                    m_pad_2EA9[7];         // +0x2EA9..+0x2EAF

    CityRenderViewPairSlot() {
        m_lodThresholdTable = 0;
        m_viewportIndex = -1;
        m_playerRenderHandle = 0;
        m_environmentLighting = 0;
        m_viewportLayer = 0;
        m_auxLayer0x96 = 0;
        m_flag2EA8 = 0;
    }
};

struct CityRenderViewPairAnchor {
    CityRenderViewPairSlot m_views[2];

    CityRenderViewPairAnchor();
};

// FUNCTION: DRIVER 0x006C3250
CityRenderViewPairAnchor::CityRenderViewPairAnchor() {
}

// FUNCTION: DRIVER 0x006C32D0
SkyCloudsRenderer::~SkyCloudsRenderer() {
}

// PC 1.04 zero-filled storage.
LodThresholdTable *g_PrimaryCityViewportAuxObject = 0; // 0x0123EDF0
SharedParamSlotBankEntry g_MainPassSharedParamBank[2] = {}; // 0x012450A8
SharedParamSlotBankEntry g_ShadowPassSharedParamBank[2] = {}; // 0x01245150

uint32_t g_SkinningBatchCountA = 0; // 0x01245018
uint32_t g_SkinningBatchCountB = 0; // 0x0124501C

// FUNCTION: DRIVER 0x006C27F0
void RenderDrawRecord::CopyFrom(const RenderDrawRecord &src) {
    // The destination retains its final word and padding.
    m_matrices[0] = src.m_matrices[0];
    m_matrices[1] = src.m_matrices[1];
    m_field80 = src.m_field80;
    m_words[0] = src.m_words[0];
    m_words[1] = src.m_words[1];
    m_words[2] = src.m_words[2];
    m_words[3] = src.m_words[3];
    m_words[4] = src.m_words[4];
    m_words[5] = src.m_words[5];
    m_words[6] = src.m_words[6];
    m_words[7] = src.m_words[7];
    m_fieldA4 = src.m_fieldA4;
    m_indices[0] = src.m_indices[0];
    m_indices[1] = src.m_indices[1];
    m_indices[2] = src.m_indices[2];
    m_indices[3] = src.m_indices[3];
    m_fieldAE = src.m_fieldAE;
    m_paramBlock = src.m_paramBlock;
}

// PC 1.04 initial values in .data.
uint32_t g_RenderPassSkipLodRecordB = 0xC41D2DA4u; // 0x00F3FFF4
uint32_t g_RenderPassLodFallbackHash = 0xF59DDF6Du; // 0x00F4069C

SplitScreenViewportRect g_SplitScreenViewportRects[2] = { // 0x00F08624
    { 0.0f, 0.0f, 0.5f, 1.0f },
    { 0.5f, 0.0f, 0.5f, 1.0f }
};

// Initialized writable pass hashes at 0x00F401CC, 0x00F401D0 and 0x00F401F4.
RenderPassHash g_RenderPassLitSubPass1(0x903058BCu);
RenderPassHash g_RenderPassLitSubPass2(0x09390906u);
RenderPassHash g_RenderPassLodFallbackOut(0x71240C6Eu);
