#ifndef DSF_SPIKE_SCENE_RENDER_VIEW_H
#define DSF_SPIKE_SCENE_RENDER_VIEW_H

#include "render/LodThresholdTable.h"
#include "common/dsf_base.h"
#include "render/SkyCloudsRenderer.h"
#include "render/GraphicsManagerService.h"
#include <new>
#include <string.h>

// ============================================================================
// Math extensions
// ============================================================================

#include "common/ReadWriteBarrier.h"

#include "common/Vec4fInit.h"

struct Vec4fUnion {
    union {
        struct {
            float x;
            float y;
            float z;
            float w;
        };
        float f[4];
    };
};

struct Mat44fOps : public Mat44f {
    Mat44fOps Multiply(const Mat44f &rhs) const;
    void InvertRigidAffine(const Mat44f &src);
    Vec4fUnion TransformVec4Union(const Vec4f &v) const;
    Vec4f TransformVec4(const Vec4f &v) const;
};

// ============================================================================
// External engine / runtime helpers
// ============================================================================

extern "C" void __cdecl _aligned_free(void *memblock);

#include "common/PlatformHost.h"

struct VertexDeclPosOnly {
    uint8_t m_data[184];
};

extern void __cdecl VertexDecl_GetPosOnly(VertexDeclPosOnly *outDecl);

class ScreenQuadRenderer;

struct DynamicMeshOwnerRef {
    ScreenQuadRenderer *m_ptr;

    DynamicMeshOwnerRef(ScreenQuadRenderer *p) : m_ptr(p) {}
    DynamicMeshOwnerRef(const DynamicMeshOwnerRef &other) : m_ptr(other.m_ptr) {}
};

#include "common/SplitScreenManager.h"

struct SceneEngineDirectory {
    uint8_t                     m_pad_000[0x0C];        // +0x000..+0x00B
    GraphicsManager * volatile  m_graphicsManager;      // +0x00C
    uint8_t                     m_pad_010[0x0C];        // +0x010..+0x01B
    PlatformHost               *m_platformHost;         // +0x01C
    uint8_t                     m_pad_020[0x390];       // +0x020..+0x3AF
    SplitScreenManager         *m_splitScreenManager;   // +0x3B0
};

extern SceneEngineDirectory *g_Engine;
extern SceneEngineDirectory * __cdecl Engine_GetSingleton();

#include "common/ServiceProxy.h"

static __forceinline SceneEngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

static inline ServiceProxy<GraphicsManager> GetGraphicsManager() {
    return ServiceProxy<GraphicsManager>(GetEngine()->m_graphicsManager);
}

// ============================================================================
// Base interfaces
// ============================================================================

#include "common/IActiveLifeBehaviour.h"

#include "camera/CameraRegistry.h"

extern CameraRegistry g_CameraRegistry;

// ============================================================================
// SceneRenderCamera (size 0x114) & SceneRenderCameraView
// ============================================================================

class SceneRenderCamera {
public:
    Mat44fOps m_viewMatrix;      // +0x000
    Mat44fOps m_projMatrix;      // +0x040
    Mat44fOps m_viewProjMatrix;  // +0x080
    Mat44fOps m_worldMatrix;     // +0x0C0
    float     m_nearClip;        // +0x100
    float     m_farClip;         // +0x104
    float     m_fovXRad;         // +0x108
    float     m_aspectRatio;     // +0x10C
    bool8_t   m_dirtyFlag;       // +0x110
    bool8_t   m_scaleNearByFov;  // +0x111
    uint8_t   m_pad_112[2];      // +0x112

    SceneRenderCamera();

    void UpdateMatrices();
    Vec4f GetForwardVector() const;
    void SetProjectionMatrix(const Mat44f &proj);
    void SetWorldAndProjectionMatrices(const Mat44f &view, const Mat44f &proj);
    void SetWorldMatrix(const Mat44f &world);
    const Mat44f &GetProjectionMatrix();
    const Mat44f &GetViewProjMatrix();
    const Mat44f &FlushDirtyMatrices();
    void ProjectWorldToScreenUV(Vec4f *out, Vec4f worldPos);
};

class PrimaryRenderViewBase : public IActiveLifeBehaviour {
public:
    uint32_t          m_field04;         // +0x004
    uint32_t          m_field08;         // +0x008
    SceneRenderCamera m_camera;          // +0x00C
    uint8_t           m_pad_120[0x0C];   // +0x120..+0x12B
};

class SceneRenderCameraView : public PrimaryRenderViewBase, public ICameraRenderListener {
public:
    RenderView *m_renderTargets[4];      // +0x130..+0x13F
    void *m_defaultShaderParamBlock;     // +0x140
    void *m_defaultStateBlockA;          // +0x144
    void *m_defaultStateBlockB;          // +0x148

    virtual ~SceneRenderCameraView();
    virtual void OnResolutionChanged(uint32_t width, uint32_t height) {}

    SceneRenderCameraView *ScalarDeletingDtor(uint32_t flags);
};

// ============================================================================
// ScreenQuadRenderer
// ============================================================================

struct ScreenQuadBlendState {
    uint32_t m_field00;     // +0x00
    uint32_t m_field04;     // +0x04
    uint8_t  m_enableFlag;  // +0x08
    uint8_t  m_pad09;       // +0x09
    uint16_t m_field0A;     // +0x0A
    uint16_t m_field0C;     // +0x0C
    uint16_t m_field0E;     // +0x0E
    uint16_t m_field10;     // +0x10
    uint8_t  m_field12;     // +0x12
    uint8_t  m_pad13;       // +0x13

    ScreenQuadBlendState() {
        m_field10 = 0;
        m_field0A = 0;
        m_field0C = 0;
        m_field0E = 0;
        m_field12 = 0;
        m_field00 = 0;
        m_field04 = 0;
        m_enableFlag = 1;
    }
};

class ScreenQuadRenderer : public IActiveLifeBehaviour {
public:
    uint32_t m_pad04;       // +0x04
    uint64_t m_meshHandle;  // +0x08

    ScreenQuadRenderer();
    virtual ~ScreenQuadRenderer();
    void SubmitQuad(
        void *p1,
        int32_t p2,
        const void *p3,
        float p4,
        void *p5,
        int32_t p6,
        const ScreenQuadBlendState *state,
        void *p8);
    void DrawTintedQuad(void *p1, const void *p2, float p3, void *p4, void *p5);
    void DrawFullscreenClearQuad(void *p1, void *p2, void *p3);
    void RecreateGeometry();
    ScreenQuadRenderer *ScalarDeletingDtor(uint32_t flags);
};

// ============================================================================
// RenderDrawJobBuffer, RenderDrawJobHeader, AlignedVec4Span, RenderSortKey
// ============================================================================

struct SharedParamSlot {
    int32_t  m_count;
    uint32_t m_values[9];
};

struct SharedParamSlotBankEntry {
    SharedParamSlot m_slots[2];
    uint32_t        m_pad50;
};

extern SharedParamSlotBankEntry g_MainPassSharedParamBank[2];
extern SharedParamSlotBankEntry g_ShadowPassSharedParamBank[2];
extern uint32_t g_SkinningBatchCountA;
extern uint32_t g_SkinningBatchCountB;

void __cdecl RenderDrawJob_PushMainPassParamSlots(const SharedParamSlot *srcSlots);
void __cdecl RenderDrawJob_PushShadowPassParamSlots(const SharedParamSlot *srcSlots);

union RenderRelocEntry {
    uint32_t m_resolvedPtr;
    struct {
        uint16_t m_relOffset;
        uint16_t m_nextOffset;
    } m_offsets;
};
DSF_LAYOUT_ASSERT(sizeof(RenderRelocEntry) == 4, render_reloc_entry_size);

struct RenderRelocList {
    uint16_t m_field00;
    uint16_t m_headOffset;

    void PatchOffsets(uint32_t baseAddr);

    inline void Reset() {
        m_headOffset = 0;
        m_field00 = 0;
    }

    inline void PushReloc(RenderRelocEntry *entry, void *basePtr) {
        uint32_t offset = entry->m_resolvedPtr - reinterpret_cast<uint32_t>(basePtr);
        uint16_t relative = static_cast<uint16_t>(offset);
        uint8_t *slot = reinterpret_cast<uint8_t *>(&entry->m_resolvedPtr);
        memcpy(slot, &relative, sizeof(relative));
        memcpy(slot + offsetof(RenderRelocEntry, m_offsets.m_nextOffset), &m_headOffset, sizeof(m_headOffset));
        m_headOffset = static_cast<uint16_t>(
            reinterpret_cast<uint32_t>(entry) - reinterpret_cast<uint32_t>(this));
    }
};

class RenderDrawJobHeader;

class RenderDrawJobParamWriter {
public:
    RenderDrawJobHeader *m_header;

    RenderDrawJobParamWriter(RenderDrawJobHeader *header) : m_header(header) {}
    virtual void VSlot0() {}
};

struct RenderParamBlockHeader {
    int32_t                   m_maxParams;   // +0x00
    int32_t                   m_count;       // +0x04
    uint32_t                  m_dataPtr;     // +0x08
    uint32_t                  m_metaPtr;     // +0x0C
    uint32_t                  m_field10;     // +0x10
    uint32_t                  m_field14;     // +0x14
    uint32_t                  m_field18;     // +0x18
    uint8_t                   m_flag1C;      // +0x1C
    uint8_t                   m_pad1D[3];    // +0x1D
    RenderDrawJobParamWriter *m_writer;      // +0x20
};

struct RenderDrawRecord {
    Mat44f m_matrices[2];
    uint8_t m_field80;
    uint8_t m_pad81[3];
    uint32_t m_words[8];
    uint8_t m_fieldA4;
    uint8_t m_padA5;
    uint16_t m_indices[4];
    uint8_t m_fieldAE;
    uint8_t m_padAF;
    RenderRelocEntry m_paramBlock;  // +0xB0..+0xB3
    uint32_t         m_fieldB4;     // +0xB4..+0xB7

    void CopyFrom(const RenderDrawRecord &src);
};
DSF_LAYOUT_ASSERT(offsetof(RenderDrawRecord, m_paramBlock) == 0xB0, draw_record_param_block);
DSF_LAYOUT_ASSERT(sizeof(RenderDrawRecord) == 0xB8, draw_record_size);

struct RenderScratchHeader {
    uint8_t                *m_relocBlock;      // +0x00
    void                   *m_paramWriterSlot; // +0x04
    RenderRelocList        *m_relocListA;      // +0x08
    RenderRelocList        *m_relocListB;      // +0x0C
    uint8_t                *m_drawRecordCursor;// +0x10
    RenderParamBlockHeader *m_paramBlockCursor;// +0x14
    uint8_t                *m_extraDataCursor; // +0x18
    uint8_t                *m_drawRecordsBegin;// +0x1C
    uint8_t                *m_paramBlocksBegin;// +0x20
    uint8_t                *m_extraDataBegin;  // +0x24
};

static __forceinline uint32_t Align16(uint32_t v) {
    return (v + 15u) & ~15u;
}

class RenderDrawJobHeader {
public:
    int32_t                   m_maxItems;          // +0x00
    int32_t                   m_maxParams;         // +0x04
    int32_t                   m_extraQwords;       // +0x08
    uint32_t                  m_drawRecordsOffset; // +0x0C
    uint8_t                   m_pad_010[0x70];     // +0x10..+0x7F
    RenderDrawJobParamWriter *m_activeParamWriter; // +0x80
    uint32_t                  m_pad_084;           // +0x84
    RenderScratchHeader      *m_scratchHeader;     // +0x88

    __declspec(noinline) void Reset(int32_t maxItems, int32_t maxParams, int32_t extraQwords);
    int32_t CalcScratchSize() const;
    void BindScratchBuffer(void *scratch);
    void BeginParamBlock();
    void AppendDrawRecord(const RenderDrawRecord &record);
    void CommitParamBlock();
};

class RenderDrawJobBuffer {
public:
    void                *m_alignedBuffer; // +0x00
    uint8_t              m_pad_004[0x0C]; // +0x04..+0x0F
    RenderDrawJobHeader *m_jobHeader;     // +0x10
    uint8_t              m_pad_014[0x0C]; // +0x14..+0x1F
    int32_t              m_maxItems;      // +0x20
    int32_t              m_maxParams;     // +0x24
    int32_t              m_extraQwords;   // +0x28
    uint32_t             m_bufferByteSize;// +0x2C

    ~RenderDrawJobBuffer();
    void Reset();
};

struct AlignedVec4Span {
    Vec4f   *m_data;     // +0x00
    uint32_t m_capacity; // +0x04
    uint32_t m_count;    // +0x08

    AlignedVec4Span(const AlignedVec4Span &other);
};

struct RenderSortKey {
    uint32_t m_field00;  // +0x00
    uint32_t m_field04;  // +0x04
    uint16_t m_field08;  // +0x08
    uint16_t m_field0A;  // +0x0A
    uint16_t m_field0C;  // +0x0C
    uint16_t m_field0E;  // +0x0E
    uint16_t m_field10;  // +0x10
    uint8_t  m_field12;  // +0x12
    uint8_t  m_pad13;    // +0x13

    uint64_t Pack64() const;
};

struct RenderPassHash {
    uint32_t m_hash;

    RenderPassHash() {}
    RenderPassHash(uint32_t h) : m_hash(h) {}
    RenderPassHash(const RenderPassHash &other) : m_hash(other.m_hash) {}
};

struct RenderPassContext {
    uint32_t m_field00;     // +0x00
    uint32_t m_field04;     // +0x04
    uint32_t m_passHash;    // +0x08
    int32_t  m_litSubPassEn;// +0x0C
    int32_t  m_skyOverride; // +0x10
};

extern RenderPassHash g_RenderPassLitSubPass1;      // DAT_00f401cc
extern RenderPassHash g_RenderPassLitSubPass2;      // DAT_00f401d0
extern RenderPassHash g_RenderPassLodFallbackOut;   // DAT_00f401f4
extern uint32_t       g_RenderPassSkipLodRecordB;
extern uint32_t       g_RenderPassLodFallbackHash;
extern RenderPassHash g_RenderPassSkyDome;

__declspec(noinline) RenderPassHash __cdecl RenderPass_MapLitSubPass(const RenderPassContext *ctx, const RenderPassHash *inHash, int32_t subPass);
RenderPassHash __cdecl RenderPass_ResolveJobPassHash(const RenderPassContext *ctx, const RenderPassHash *inHash, int32_t subPass);

// ============================================================================
// CityRenderView, SplitScreenViewport, CityRenderViewPair
// ============================================================================

#include "common/ClassFactoryHandle.h"

extern void __cdecl ClassFactory_MakeObject(void **outObj, uint32_t classId);
extern const char * __cdecl ClassFactory_GetClassInfo(uint32_t classId);
extern uint32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(uint32_t poolId, void *obj);

struct TextureHandle {
    void *m_ptr;
    TextureHandle() {}
    TextureHandle(const TextureHandle &other) : m_ptr(other.m_ptr) {}
};

class ViewportPostProcessContext {
public:
    uint8_t m_data[0x2E40];

    ViewportPostProcessContext();
    ~ViewportPostProcessContext();
    TextureHandle GetTextureObject(int32_t index);
    void ClearOwnedTargets();
};

#include "render/EnvironmentLightingState.h"

struct EnvironmentLightingPtr {
    EnvironmentLightingState *m_ptr;

    EnvironmentLightingPtr() {}
    EnvironmentLightingPtr(EnvironmentLightingState *p) : m_ptr(p) {}
    EnvironmentLightingPtr(const EnvironmentLightingPtr &other) : m_ptr(other.m_ptr) {}
};


class CityRenderView;

class SceneViewportLayer {
public:
    ~SceneViewportLayer();
    void Initialize(CityRenderView *owner);
};

struct AuxLayer0x96 {
    uint32_t m_dummy;

    ~AuxLayer0x96() {}
};

template <typename T>
static inline void ClassFactory_Destroy(T *obj) {
    uint32_t poolId = ClassFactory_ClassOf(obj);
    if (poolId != 0x5B) {
        obj->~T();
        ClassFactory_FreeObject(poolId, obj);
    } else {
        delete obj;
    }
}

struct PlayerRenderParams {
    uint32_t m_values[18];
};

extern LodThresholdTable *g_PrimaryCityViewportAuxObject;

struct SplitScreenViewportRect {
    float x;
    float y;
    float width;
    float height;
};

extern SplitScreenViewportRect g_SplitScreenViewportRects[];

float __cdecl SplitScreenViewport_GetX(int32_t viewportIndex);
float __cdecl SplitScreenViewport_GetY(int32_t viewportIndex);
float __cdecl SplitScreenViewport_GetWidth(int32_t viewportIndex);
float __cdecl SplitScreenViewport_GetHeight(int32_t viewportIndex);

class CityRenderView {
public:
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

    CityRenderView();
    ~CityRenderView();

    void SetPlayerRenderParams(uint32_t handle, const PlayerRenderParams &params);
    TextureHandle GetRenderTargetTexture(int32_t index);
    void DestroyEnvironmentLighting();
    EnvironmentLightingPtr CreateEnvironmentLighting();
    void Initialize(int32_t viewportIndex);
    void Shutdown();
    float GetViewportX() const;
    float GetViewportY() const;
    float GetViewportWidth() const;
    float GetViewportHeight() const;
    Vec4f GetViewportRect() const;
};

struct CityRenderViewPair {
    CityRenderView m_views[2];

    CityRenderViewPair();
};

#define DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(cond, name) typedef char dsf_scene_render_view_sa_##name[(cond) ? 1 : -1]
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(sizeof(PrimaryRenderViewBase) == 0x12C, PrimaryRenderViewBase_size);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(sizeof(SharedParamSlotBankEntry) == 0x54, SharedParamSlotBankEntry_size);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(SharedParamSlotBankEntry, m_slots) == 0, SharedParamSlotBankEntry_m_slots);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(sizeof(RenderDrawRecord) == 0xB8, RenderDrawRecord_size);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderDrawRecord, m_matrices) == 0, RenderDrawRecord_matrices);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderDrawRecord, m_paramBlock) == 0xB0, RenderDrawRecord_m_paramBlock);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderDrawRecord, m_fieldB4) == 0xB4, RenderDrawRecord_m_fieldB4);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(sizeof(CityRenderView) == 0x2EB0, CityRenderView_size);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(CityRenderView, m_viewportIndex) == 0, CityRenderView_m_viewportIndex);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(CityRenderView, m_playerRenderParams) == 0x2E60, CityRenderView_m_playerRenderParams);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(CityRenderView, m_flag2EA8) == 0x2EA8, CityRenderView_m_flag2EA8);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(SceneEngineDirectory, m_graphicsManager) == 0xC, SceneEngineDirectory_m_graphicsManager);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(SceneEngineDirectory, m_platformHost) == 0x1C, SceneEngineDirectory_m_platformHost);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(SceneEngineDirectory, m_splitScreenManager) == 0x3B0, SceneEngineDirectory_m_splitScreenManager);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(sizeof(CameraRegistry) == 0x204, CameraRegistry_size);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(CameraRegistry, m_entries) == 0, CameraRegistry_m_entries);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(CameraRegistry, m_count) == 0x200, CameraRegistry_m_count);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(sizeof(SceneRenderCamera) == 0x114, SceneRenderCamera_size);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(SceneRenderCamera, m_viewMatrix) == 0, SceneRenderCamera_m_viewMatrix);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(SceneRenderCamera, m_projMatrix) == 0x40, SceneRenderCamera_m_projMatrix);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(SceneRenderCamera, m_viewProjMatrix) == 0x80, SceneRenderCamera_m_viewProjMatrix);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(SceneRenderCamera, m_worldMatrix) == 0xC0, SceneRenderCamera_m_worldMatrix);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(SceneRenderCamera, m_nearClip) == 0x100, SceneRenderCamera_m_nearClip);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(SceneRenderCamera, m_farClip) == 0x104, SceneRenderCamera_m_farClip);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(SceneRenderCamera, m_fovXRad) == 0x108, SceneRenderCamera_m_fovXRad);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(SceneRenderCamera, m_aspectRatio) == 0x10C, SceneRenderCamera_m_aspectRatio);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(SceneRenderCamera, m_dirtyFlag) == 0x110, SceneRenderCamera_m_dirtyFlag);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(SceneRenderCamera, m_scaleNearByFov) == 0x111, SceneRenderCamera_m_scaleNearByFov);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(sizeof(SceneRenderCameraView) == 0x14C, SceneRenderCameraView_size);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(sizeof(ScreenQuadBlendState) == 0x14, ScreenQuadBlendState_size);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(ScreenQuadBlendState, m_field00) == 0, ScreenQuadBlendState_m_field00);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(ScreenQuadBlendState, m_field04) == 0x4, ScreenQuadBlendState_m_field04);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(ScreenQuadBlendState, m_enableFlag) == 0x8, ScreenQuadBlendState_m_enableFlag);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(ScreenQuadBlendState, m_field0A) == 0xA, ScreenQuadBlendState_m_field0A);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(ScreenQuadBlendState, m_field0C) == 0xC, ScreenQuadBlendState_m_field0C);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(ScreenQuadBlendState, m_field0E) == 0xE, ScreenQuadBlendState_m_field0E);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(ScreenQuadBlendState, m_field10) == 0x10, ScreenQuadBlendState_m_field10);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(ScreenQuadBlendState, m_field12) == 0x12, ScreenQuadBlendState_m_field12);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(sizeof(ScreenQuadRenderer) == 0x10, ScreenQuadRenderer_size);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(sizeof(RenderParamBlockHeader) == 0x24, RenderParamBlockHeader_size);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderParamBlockHeader, m_maxParams) == 0, RenderParamBlockHeader_m_maxParams);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderParamBlockHeader, m_count) == 0x4, RenderParamBlockHeader_m_count);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderParamBlockHeader, m_dataPtr) == 0x8, RenderParamBlockHeader_m_dataPtr);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderParamBlockHeader, m_metaPtr) == 0xC, RenderParamBlockHeader_m_metaPtr);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderParamBlockHeader, m_field10) == 0x10, RenderParamBlockHeader_m_field10);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderParamBlockHeader, m_field14) == 0x14, RenderParamBlockHeader_m_field14);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderParamBlockHeader, m_field18) == 0x18, RenderParamBlockHeader_m_field18);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderParamBlockHeader, m_flag1C) == 0x1C, RenderParamBlockHeader_m_flag1C);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderParamBlockHeader, m_writer) == 0x20, RenderParamBlockHeader_m_writer);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderScratchHeader, m_relocBlock) == 0, RenderScratchHeader_m_relocBlock);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderScratchHeader, m_paramWriterSlot) == 0x4, RenderScratchHeader_m_paramWriterSlot);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderScratchHeader, m_relocListA) == 0x8, RenderScratchHeader_m_relocListA);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderScratchHeader, m_relocListB) == 0xC, RenderScratchHeader_m_relocListB);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderScratchHeader, m_paramBlockCursor) == 0x14, RenderScratchHeader_m_paramBlockCursor);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderScratchHeader, m_drawRecordsBegin) == 0x1C, RenderScratchHeader_m_drawRecordsBegin);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderDrawJobHeader, m_maxItems) == 0, RenderDrawJobHeader_m_maxItems);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderDrawJobHeader, m_maxParams) == 0x4, RenderDrawJobHeader_m_maxParams);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderDrawJobHeader, m_extraQwords) == 0x8, RenderDrawJobHeader_m_extraQwords);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderDrawJobHeader, m_drawRecordsOffset) == 0xC, RenderDrawJobHeader_m_drawRecordsOffset);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderDrawJobHeader, m_activeParamWriter) == 0x80, RenderDrawJobHeader_m_activeParamWriter);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderDrawJobHeader, m_scratchHeader) == 0x88, RenderDrawJobHeader_m_scratchHeader);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderDrawJobBuffer, m_alignedBuffer) == 0, RenderDrawJobBuffer_m_alignedBuffer);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderDrawJobBuffer, m_jobHeader) == 0x10, RenderDrawJobBuffer_m_jobHeader);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderDrawJobBuffer, m_maxItems) == 0x20, RenderDrawJobBuffer_m_maxItems);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderDrawJobBuffer, m_maxParams) == 0x24, RenderDrawJobBuffer_m_maxParams);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderDrawJobBuffer, m_extraQwords) == 0x28, RenderDrawJobBuffer_m_extraQwords);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderDrawJobBuffer, m_bufferByteSize) == 0x2C, RenderDrawJobBuffer_m_bufferByteSize);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderSortKey, m_field00) == 0, RenderSortKey_m_field00);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderSortKey, m_field04) == 0x4, RenderSortKey_m_field04);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderSortKey, m_field0A) == 0xA, RenderSortKey_m_field0A);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderSortKey, m_field0C) == 0xC, RenderSortKey_m_field0C);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderSortKey, m_field0E) == 0xE, RenderSortKey_m_field0E);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderSortKey, m_field10) == 0x10, RenderSortKey_m_field10);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderSortKey, m_field12) == 0x12, RenderSortKey_m_field12);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderPassContext, m_passHash) == 0x8, RenderPassContext_m_passHash);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderPassContext, m_litSubPassEn) == 0xC, RenderPassContext_m_litSubPassEn);
DSF_SCENE_RENDER_VIEW_STATIC_ASSERT(offsetof(RenderPassContext, m_skyOverride) == 0x10, RenderPassContext_m_skyOverride);
#undef DSF_SCENE_RENDER_VIEW_STATIC_ASSERT

DSF_LAYOUT_ASSERT(offsetof(RenderDrawRecord, m_field80) == 0x80, RenderDrawRecord_m_field80);
DSF_LAYOUT_ASSERT(offsetof(RenderDrawRecord, m_words) == 0x84, RenderDrawRecord_m_words);
DSF_LAYOUT_ASSERT(offsetof(RenderDrawRecord, m_fieldA4) == 0xA4, RenderDrawRecord_m_fieldA4);
DSF_LAYOUT_ASSERT(offsetof(RenderDrawRecord, m_indices) == 0xA6, RenderDrawRecord_m_indices);
DSF_LAYOUT_ASSERT(offsetof(RenderDrawRecord, m_fieldAE) == 0xAE, RenderDrawRecord_m_fieldAE);

#endif // DSF_SPIKE_SCENE_RENDER_VIEW_H
