#ifndef DSF_RENDER_D3D_GEOMETRY_H
#define DSF_RENDER_D3D_GEOMETRY_H

#include "common/dsf_base.h"
#include "common/HashCrc32.h"
#include "render/ShaderParamBlock.h"
#include <stddef.h>

// ============================================================================
// VertexUsageMap (32-byte lookup table)
// ============================================================================

struct VertexUsageMap {
    uint8_t table[32];

    VertexUsageMap();
};

// ============================================================================
// SubmodelGeomDesc & SubmodelGeometryFull
// ============================================================================

struct SubmodelGeomDesc {
    uint32_t stream_vertex_offsets[2]; // +0x00
    uint32_t start_index;              // +0x08
    uint32_t vertex_count;             // +0x0C
    uint32_t base_vertex_index;        // +0x10
    uint32_t prim_count;               // +0x14
    uint32_t field_18;                 // +0x18
    uint8_t  stream_present[2];        // +0x1C
    uint8_t  pad_1e[2];                // +0x1E
};

struct SubmodelGeometryFull {
    uint32_t stream_vertex_offsets[2]; // +0x00
    uint32_t base_vertex_index;        // +0x08
    uint16_t start_index;              // +0x0C
    uint16_t vertex_count;             // +0x0E
    uint16_t prim_count;               // +0x10
    uint16_t required_stream_mask;     // +0x12
    void    *vertex_buffers[2];        // +0x14
    void    *index_buffer;             // +0x1C
    void    *vertex_declaration;       // +0x20
    void    *field_24;                 // +0x24

    bool Initialize(const SubmodelGeomDesc *desc);
    bool HasAllVertexStreams() const;
    uint32_t IsComplete() const;
};

// ============================================================================
// D3DTextureWrapper & D3DSurfaceView
// ============================================================================

struct TextureDesc48Local {
    uint32_t words[12];
};

struct D3DTextureWrapperFull {
    TextureDesc48Local desc; // +0x00..+0x2F

    void SetDesc(const TextureDesc48Local *in_desc);
};

uint32_t __cdecl D3D9_MapEngineTextureFormat(uint32_t engine_format);

struct D3DSurfaceViewFull {
    uint32_t format;       // +0x00 (D3DSURFACE_DESC::Format)
    uint8_t  pad_04[0x1C]; // +0x04..+0x1F
    void    *d3d_surface;  // +0x20
    int32_t  locked_pitch; // +0x24
    void    *locked_bits;  // +0x28

    uint32_t GetBytesPerPixel() const;
};

// ============================================================================
// SubmodelHeader (SBBH)
// ============================================================================

struct SbbhHeader {
    uint64_t submodel_id;       // +0x00
    uint64_t material_id;       // +0x08
    uint64_t vb_ids[2];         // +0x10
    uint32_t stream_offsets[2]; // +0x20
    uint32_t pad_28[2];         // +0x28
    uint64_t ib_id;             // +0x30
    uint32_t base_vertex_index; // +0x38
    uint32_t index_count;       // +0x3C
    uint32_t start_index;       // +0x40
};

struct DrspSubmodelParser {
    void ParseV4(
        SubmodelGeomDesc *out_geom_desc,
        uint64_t *out_submodel_id,
        uint64_t *out_material_id,
        uint64_t *out_vb_ids,
        uint64_t *out_ib_id,
        const SbbhHeader *sbbh);
};

// ============================================================================
// MaterialParamChunk
// ============================================================================

struct MaterialParamChunk {
    char     name[0x20]; // +0x00
    union {
        float    f[4];
        uint32_t u[4];
    } value;             // +0x20
    uint32_t type;       // +0x30
};

struct ShaderParamPoolEntryGeom {
    const ShaderParamBlock *block;
};

struct ShaderParamPoolHandleGeom {
    const ShaderParamPoolEntryGeom *entry;
    ShaderParamPoolHandleGeom(const ShaderParamPoolEntryGeom *e) : entry(e) {}
    ShaderParamPoolHandleGeom(const ShaderParamPoolHandleGeom &o) : entry(o.entry) {}
};

bool __cdecl MaterialParam_MatchesDefault(
    const MaterialParamChunk *param,
    ShaderParamPoolHandleGeom shader_defaults);

// ============================================================================
// Layout Assertions
// ============================================================================

DSF_LAYOUT_ASSERT(sizeof(VertexUsageMap) == 0x20, VertexUsageMap_size);
DSF_LAYOUT_ASSERT(sizeof(SubmodelGeomDesc) == 0x20, SubmodelGeomDesc_size);
DSF_LAYOUT_ASSERT(offsetof(SubmodelGeomDesc, start_index) == 0x08, SubmodelGeomDesc_start_index);
DSF_LAYOUT_ASSERT(offsetof(SubmodelGeomDesc, base_vertex_index) == 0x10, SubmodelGeomDesc_base_vertex);
DSF_LAYOUT_ASSERT(offsetof(SubmodelGeomDesc, prim_count) == 0x14, SubmodelGeomDesc_prim_count);
DSF_LAYOUT_ASSERT(offsetof(SubmodelGeomDesc, stream_present) == 0x1C, SubmodelGeomDesc_stream_present);

DSF_LAYOUT_ASSERT(sizeof(SubmodelGeometryFull) == 0x28, SubmodelGeometryFull_size);
DSF_LAYOUT_ASSERT(offsetof(SubmodelGeometryFull, base_vertex_index) == 0x08, SubmodelGeometryFull_base);
DSF_LAYOUT_ASSERT(offsetof(SubmodelGeometryFull, required_stream_mask) == 0x12, SubmodelGeometryFull_mask);
DSF_LAYOUT_ASSERT(offsetof(SubmodelGeometryFull, vertex_buffers) == 0x14, SubmodelGeometryFull_vbs);
DSF_LAYOUT_ASSERT(offsetof(SubmodelGeometryFull, index_buffer) == 0x1C, SubmodelGeometryFull_ib);
DSF_LAYOUT_ASSERT(offsetof(SubmodelGeometryFull, vertex_declaration) == 0x20, SubmodelGeometryFull_vdecl);
DSF_LAYOUT_ASSERT(offsetof(SubmodelGeometryFull, field_24) == 0x24, SubmodelGeometryFull_f24);

DSF_LAYOUT_ASSERT(sizeof(TextureDesc48Local) == 0x30, TextureDesc48Local_size);
DSF_LAYOUT_ASSERT(sizeof(D3DSurfaceViewFull) == 0x2C, D3DSurfaceViewFull_size);
DSF_LAYOUT_ASSERT(sizeof(D3DTextureWrapperFull) == 0x30, D3DTextureWrapperFull_size);
DSF_LAYOUT_ASSERT(sizeof(SbbhHeader) == 0x48, SbbhHeader_size);
DSF_LAYOUT_ASSERT(offsetof(SbbhHeader, ib_id) == 0x30, SbbhHeader_ib_id);
DSF_LAYOUT_ASSERT(offsetof(SbbhHeader, start_index) == 0x40, SbbhHeader_start_index);
DSF_LAYOUT_ASSERT(sizeof(ShaderParamPoolEntryGeom) == 4, ShaderParamPoolEntryGeom_size);
DSF_LAYOUT_ASSERT(sizeof(ShaderParamPoolHandleGeom) == 4, ShaderParamPoolHandleGeom_size);
DSF_LAYOUT_ASSERT(offsetof(MaterialParamChunk, value) == 0x20, MaterialParamChunk_value);
DSF_LAYOUT_ASSERT(offsetof(MaterialParamChunk, type) == 0x30, MaterialParamChunk_type);

#endif // DSF_RENDER_D3D_GEOMETRY_H
