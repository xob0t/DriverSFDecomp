#ifndef DSF_DECOMP_GRAPHICS_MANAGER_SERVICE_H
#define DSF_DECOMP_GRAPHICS_MANAGER_SERVICE_H

#include "common/dsf_integer_types.h"
#include "render/DynamicMeshFillCallbackRef.h"

struct DynamicMeshOwnerRef;
struct MeshGenPtr;
struct RenderTarget;
struct RenderView;
struct VertexDeclPosOnly;

// Pointer-only service view. Keep the scene and minimap mesh arguments distinct.
class __declspec(align(8)) GraphicsManager {
public:
    void **m_vftable; // +0x00
    void DestroyRenderTarget(RenderTarget **targetPtr);
    void DestroyRenderView(RenderView **renderTargetSlot);
    uint64_t CreateDynamicMesh(const VertexDeclPosOnly *decl, int32_t vertCount, int32_t indexCount, int32_t flags, DynamicMeshOwnerRef owner);
    uint64_t CreateDynamicMesh(const void *vertexDecl, uint32_t numVerts, uint32_t numIndices, uint32_t flags, MeshGenPtr generator);
    void ReleaseDynamicMesh(uint64_t meshHandle);
    void UpdateDynamicMeshBuffers(const uint64_t *meshHandle, uint32_t vertCount, uint32_t indexCount, DynamicMeshFillCallbackRef owner);
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(offsetof(GraphicsManager, m_vftable) == 0, gfx_mgr_svc_vftable);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif // DSF_DECOMP_GRAPHICS_MANAGER_SERVICE_H
