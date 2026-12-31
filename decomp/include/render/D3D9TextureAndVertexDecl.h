#ifndef DSF_RENDER_D3D9_TEXTURE_AND_VERTEX_DECL_H
#define DSF_RENDER_D3D9_TEXTURE_AND_VERTEX_DECL_H

#include "common/dsf_base.h"
#include <stddef.h>

// ============================================================================
// Vertex Declaration & Engine Vertex Layout (0x00BBFDE0, 0x00BC1F60, 0x00BC1F90)
// ============================================================================

struct VertexElementDesc {
    uint32_t usage;            // +0x00
    uint32_t usage_index;      // +0x04
    uint32_t type;             // +0x08
    uint32_t stream_or_offset; // +0x0C
};

struct VertexElementDescSpan {
    const VertexElementDesc *elements; // +0x00
    uint32_t                 count;    // +0x04
};

struct D3D9VertexDeclaration {
    virtual ~D3D9VertexDeclaration();    // +0x000 (vftable 0x00E9850C)
    VertexElementDesc element_descs[16]; // +0x004..+0x103
    uint32_t          element_count;     // +0x104
    uint32_t          vertex_stride;     // +0x108
    void             *d3d_decl;          // +0x10C

    void GetElement(int32_t index, VertexElementDesc *out_desc) const;
    bool Equals(const D3D9VertexDeclaration *other) const;
    D3D9VertexDeclaration *ScalarDeletingDtor(uint8_t flags);
};

struct VertexDeclarationCache {
    D3D9VertexDeclaration *GetOrCreate(const VertexElementDescSpan *desc_list);
};

extern VertexDeclarationCache g_VertexDeclarationCache;

struct Shader {
    uint8_t                pad_000[0x198]; // +0x000..+0x197
    D3D9VertexDeclaration *pVertexDecl;    // +0x198

    void SetVertexDeclaration(const VertexElementDescSpan *desc_list);
};

struct EngineVertexElement {
    uint32_t usage;       // +0x00
    uint32_t usage_index; // +0x04
    uint32_t type;        // +0x08
};

struct EngineVertexLayout {
    EngineVertexElement elements[15]; // +0x00..+0xB3
    uint32_t            count;        // +0xB4
};

struct VertexElementDescList {
    VertexElementDesc elements[16]; // +0x000..+0x0FF
    uint32_t          count;        // +0x100

    __forceinline void PushBack(const VertexElementDesc &desc) {
        VertexElementDesc *slot = elements + count;
        if (slot != 0) {
            *slot = desc;
        }
        ++count;
    }
};

void __cdecl VertexElementList_ConvertEngineToDeclDesc(
    const EngineVertexLayout *src,
    VertexElementDescList *dst);

// ============================================================================
// DDS Texture Codec (0x00BC04E0, 0x00BC3BE0)
// ============================================================================

struct DdsPixelFormat {
    uint32_t size;          // +0x00
    uint32_t flags;         // +0x04
    uint32_t fourcc;        // +0x08
    uint32_t rgb_bit_count; // +0x0C
    uint32_t r_bit_mask;    // +0x10
    uint32_t g_bit_mask;    // +0x14
    uint32_t b_bit_mask;    // +0x18
    uint32_t a_bit_mask;    // +0x1C
};

struct DdsSurfaceDesc {
    uint32_t       size;          // +0x00
    uint32_t       flags;         // +0x04
    uint32_t       height;        // +0x08
    uint32_t       width;         // +0x0C
    uint32_t       pitch_or_size; // +0x10
    uint32_t       depth;         // +0x14
    uint32_t       mip_map_count; // +0x18
    uint32_t       reserved1[11]; // +0x1C..+0x47
    DdsPixelFormat pixel_format;  // +0x48..+0x67
    uint32_t       caps;          // +0x68
    uint32_t       caps2;         // +0x6C
    uint32_t       caps3;         // +0x70
    uint32_t       caps4;         // +0x74
    uint32_t       reserved2;     // +0x78
};

struct D3DFormatInfo {
    uint32_t d3d_format;     // +0x00
    uint32_t bytes_per_unit; // +0x04
    uint8_t  is_compressed;  // +0x08
    uint8_t  pad_09[3];      // +0x09..+0x0B
};

uint32_t __cdecl DDS_CalcTotalFileSize(const DdsSurfaceDesc *dds_header);
void __cdecl DDS_GetD3DFormatInfo(D3DFormatInfo *out_info, const DdsSurfaceDesc *dds_header);

// Layout assertions
DSF_LAYOUT_ASSERT(sizeof(VertexElementDesc) == 0x10, VertexElementDesc_size);
DSF_LAYOUT_ASSERT(sizeof(VertexElementDescSpan) == 0x08, VertexElementDescSpan_size);
DSF_LAYOUT_ASSERT(offsetof(VertexElementDescSpan, count) == 0x04, VertexElementDescSpan_count);
DSF_LAYOUT_ASSERT(sizeof(D3D9VertexDeclaration) == 0x110, D3D9VertexDeclaration_size);
DSF_LAYOUT_ASSERT(offsetof(Shader, pVertexDecl) == 0x198, Shader_pVertexDecl);
DSF_LAYOUT_ASSERT(offsetof(D3D9VertexDeclaration, element_descs) == 0x04, D3D9VertexDeclaration_elements);
DSF_LAYOUT_ASSERT(offsetof(D3D9VertexDeclaration, element_count) == 0x104, D3D9VertexDeclaration_count);
DSF_LAYOUT_ASSERT(offsetof(D3D9VertexDeclaration, vertex_stride) == 0x108, D3D9VertexDeclaration_stride);
DSF_LAYOUT_ASSERT(offsetof(D3D9VertexDeclaration, d3d_decl) == 0x10C, D3D9VertexDeclaration_d3d_decl);

DSF_LAYOUT_ASSERT(sizeof(EngineVertexElement) == 0x0C, EngineVertexElement_size);
DSF_LAYOUT_ASSERT(sizeof(EngineVertexLayout) == 0xB8, EngineVertexLayout_size);
DSF_LAYOUT_ASSERT(offsetof(EngineVertexLayout, count) == 0xB4, EngineVertexLayout_count);
DSF_LAYOUT_ASSERT(sizeof(VertexElementDescList) == 0x104, VertexElementDescList_size);
DSF_LAYOUT_ASSERT(offsetof(VertexElementDescList, count) == 0x100, VertexElementDescList_count);

DSF_LAYOUT_ASSERT(sizeof(DdsPixelFormat) == 0x20, DdsPixelFormat_size);
DSF_LAYOUT_ASSERT(sizeof(DdsSurfaceDesc) == 0x7C, DdsSurfaceDesc_size);
DSF_LAYOUT_ASSERT(offsetof(DdsSurfaceDesc, flags) == 0x04, DdsSurfaceDesc_flags);
DSF_LAYOUT_ASSERT(offsetof(DdsSurfaceDesc, height) == 0x08, DdsSurfaceDesc_height);
DSF_LAYOUT_ASSERT(offsetof(DdsSurfaceDesc, width) == 0x0C, DdsSurfaceDesc_width);
DSF_LAYOUT_ASSERT(offsetof(DdsSurfaceDesc, depth) == 0x14, DdsSurfaceDesc_depth);
DSF_LAYOUT_ASSERT(offsetof(DdsSurfaceDesc, mip_map_count) == 0x18, DdsSurfaceDesc_mips);
DSF_LAYOUT_ASSERT(offsetof(DdsSurfaceDesc, pixel_format) == 0x48, DdsSurfaceDesc_pf);
DSF_LAYOUT_ASSERT(offsetof(DdsSurfaceDesc, caps) == 0x68, DdsSurfaceDesc_caps);
DSF_LAYOUT_ASSERT(offsetof(DdsSurfaceDesc, caps2) == 0x6C, DdsSurfaceDesc_caps2);
DSF_LAYOUT_ASSERT(sizeof(D3DFormatInfo) == 0x0C, D3DFormatInfo_size);
DSF_LAYOUT_ASSERT(offsetof(D3DFormatInfo, d3d_format) == 0x00, D3DFormatInfo_fmt);
DSF_LAYOUT_ASSERT(offsetof(D3DFormatInfo, bytes_per_unit) == 0x04, D3DFormatInfo_bpu);
DSF_LAYOUT_ASSERT(offsetof(D3DFormatInfo, is_compressed) == 0x08, D3DFormatInfo_comp);

#endif // DSF_RENDER_D3D9_TEXTURE_AND_VERTEX_DECL_H
