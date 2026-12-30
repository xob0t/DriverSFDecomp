#ifndef DSF_RENDERSMALLLEAVES_H
#define DSF_RENDERSMALLLEAVES_H

#include "render/D3D9BufferViews.h"
#include "common/dsf_integer_types.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

extern void *g_VehicleShadowMeshDesc_Vtable[];

class VehicleShadowMeshDesc {
public:
    void    *m_vtable;   // +0x00
    uint16_t m_gridCols; // +0x04
    uint16_t m_gridRows; // +0x06

    VehicleShadowMeshDesc(uint16_t cols, uint16_t rows);
    uint32_t GetVertexCount() const;
    uint32_t GetIndexCount() const;
};

struct RenderView {
    uint8_t m_pad_00[0x10]; // +0x00..+0x0F
    float   m_width;        // +0x10
    float   m_height;       // +0x14

    void SetDimensions(float w, float h);
};

struct DrspStreamer {
    uint8_t m_pad_00000[0x66921]; // +0x00000..+0x66920
    bool    m_syncMode;           // +0x66921

    void SetSyncMode(bool enable_sync);
};

DSF_LAYOUT_ASSERT(sizeof(VehicleShadowMeshDesc) == 0x08, VehicleShadowMeshDesc_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleShadowMeshDesc, m_vtable) == 0x00, VehicleShadowMeshDesc_vtable);
DSF_LAYOUT_ASSERT(offsetof(VehicleShadowMeshDesc, m_gridCols) == 0x04, VehicleShadowMeshDesc_cols);
DSF_LAYOUT_ASSERT(offsetof(VehicleShadowMeshDesc, m_gridRows) == 0x06, VehicleShadowMeshDesc_rows);
DSF_LAYOUT_ASSERT(offsetof(RenderView, m_width) == 0x10, RenderView_width);
DSF_LAYOUT_ASSERT(offsetof(RenderView, m_height) == 0x14, RenderView_height);
DSF_LAYOUT_ASSERT(offsetof(D3DIndexBuffer, staging_buffer) == 0x14, D3DIndexBuffer_staging);
DSF_LAYOUT_ASSERT(offsetof(D3DIndexBuffer, locked_ptr) == 0x18, D3DIndexBuffer_locked);
DSF_LAYOUT_ASSERT(offsetof(D3DVertexBuffer, is_dynamic) == 0x0C, D3DVertexBuffer_dynamic);
DSF_LAYOUT_ASSERT(offsetof(D3DVertexBuffer, staging_buffer) == 0x14, D3DVertexBuffer_staging);
DSF_LAYOUT_ASSERT(offsetof(D3DVertexBuffer, locked_ptr) == 0x18, D3DVertexBuffer_locked);
DSF_LAYOUT_ASSERT(offsetof(DrspStreamer, m_syncMode) == 0x66921, DrspStreamer_syncMode);
DSF_LAYOUT_ASSERT(offsetof(D3DSurfaceView, locked_pitch) == 0x24, D3DSurfaceView_lockedPitch);

struct ShadowSplitParams {
    uint32_t m_words[0x42];
};

struct ShadowCascadePass {
    uint8_t m_pad00[0xB8];
    ShadowSplitParams m_splitParams;
    uint8_t m_pad1C0[0x200];

    ShadowSplitParams *GetSplitParams();
};
DSF_LAYOUT_ASSERT(sizeof(ShadowSplitParams) == 0x108, ShadowSplitParams_size);
DSF_LAYOUT_ASSERT(offsetof(ShadowCascadePass, m_splitParams) == 0xB8, ShadowCascadePass_splitParams);
DSF_LAYOUT_ASSERT(sizeof(ShadowCascadePass) == 0x3C0, ShadowCascadePass_size);

#endif // DSF_RENDERSMALLLEAVES_H
