#include "render/RenderSmallLeaves.h"
#include "render/RenderD3DGeometry.h"
#include <string.h>

// FUNCTION: DRIVER 0x00532710
uint32_t VehicleShadowMeshDesc::GetVertexCount() const {
    return static_cast<uint32_t>(m_gridRows * m_gridCols);
}

// FUNCTION: DRIVER 0x00532720
uint32_t VehicleShadowMeshDesc::GetIndexCount() const {
    uint32_t quads = static_cast<uint32_t>(m_gridRows - 1) * static_cast<uint32_t>(m_gridCols - 1);
    return quads * 6u;
}

// FUNCTION: DRIVER 0x00BAF160
void RenderView::SetDimensions(float w, float h) {
    m_width = w;
    m_height = h;
}

// FUNCTION: DRIVER 0x00BB9030
void *D3DIndexBuffer::GetWritePtr() {
    void *ptr = locked_ptr;
    if (staging_buffer != 0) {
        ptr = staging_buffer;
    }
    return ptr;
}

// FUNCTION: DRIVER 0x00BB9110
void *D3DVertexBuffer::GetWritePtr() {
    void *ptr = locked_ptr;
    if (is_dynamic != 0) {
        ptr = staging_buffer;
    }
    return ptr;
}

// FUNCTION: DRIVER 0x00BB9B60
void DrspStreamer::SetSyncMode(bool enable_sync) {
    m_syncMode = enable_sync;
}

// FUNCTION: DRIVER 0x00BB8BF0
int32_t D3DSurfaceView::GetLockedPitch() const {
    return locked_pitch;
}

#pragma intrinsic(memset)
#pragma intrinsic(strlen)

// ============================================================================
// VertexUsageMap
// ============================================================================

// FUNCTION: DRIVER 0x00BB87A0
VertexUsageMap::VertexUsageMap() {
    memset(table, 0xFF, sizeof(table));
    table[0x1F] = 0;
    table[0x05] = 1;
    table[0x13] = 2;
    table[0x1C] = 3;
    table[0x0F] = 5;
    table[0x09] = 6;
    table[0x1A] = 7;
    table[0x03] = 4;
    table[0x19] = 9;
    table[0x01] = 10;
}

// ============================================================================
// SubmodelGeometryFull
// ============================================================================

// FUNCTION: DRIVER 0x00BB87F0
bool SubmodelGeometryFull::Initialize(const SubmodelGeomDesc *desc) {
    start_index = static_cast<uint16_t>(desc->start_index);
    vertex_count = static_cast<uint16_t>(desc->vertex_count);
    base_vertex_index = desc->base_vertex_index;
    prim_count = static_cast<uint16_t>(desc->prim_count);
    required_stream_mask = 0;
    for (uint32_t i = 0; i < 2; ++i) {
        vertex_buffers[i] = 0;
        stream_vertex_offsets[i] = desc->stream_vertex_offsets[i];
        if (desc->stream_present[i] != 0) {
            required_stream_mask |= static_cast<uint16_t>(1u << i);
        }
    }
    index_buffer = 0;
    field_24 = 0;
    vertex_declaration = 0;
    return true;
}

// FUNCTION: DRIVER 0x00BB89E0 SIZE 0x35
bool SubmodelGeometryFull::HasAllVertexStreams() const {
    for (uint32_t i = 0; i < 2; ++i) {
        if ((required_stream_mask & (1u << i)) != 0) {
            if (vertex_buffers[i] == 0) {
                return false;
            }
        }
    }
    return true;
}

// ============================================================================
// D3DTextureWrapperFull & D3D9 Formats & D3DSurfaceViewFull
// ============================================================================

// FUNCTION: DRIVER 0x00BB8AC0
void D3DTextureWrapperFull::SetDesc(const TextureDesc48Local *in_desc) {
    desc = *in_desc;
}

// FUNCTION: DRIVER 0x00BB8AF0 SIZE 0x94
uint32_t __cdecl D3D9_MapEngineTextureFormat(uint32_t engine_format) {
    uint32_t result = 0u;
    switch (engine_format) {
    case 0:  result = 0x15u; break;
    case 1:  result = 0x71u; break;
    case 2:  result = 0x74u; break;
    case 3:  result = 0x31545844u; break;
    case 4:  result = 0x33545844u; break;
    case 5:  result = 0x35545844u; break;
    case 6:  result = 0x17u; break;
    case 7:  result = 0x72u; break;
    case 8:  result = 0x70u; break;
    case 11: result = 0x73u; break;
    case 9:  result = 0x32u; break;
    case 10: result = 0x4Bu; break;
    case 12: result = 0x53u; break;
    default: break;
    }
    return result;
}

// FUNCTION: DRIVER 0x00BB8C70 SIZE 0xA8
uint32_t D3DSurfaceViewFull::GetBytesPerPixel() const {
    switch (format) {
    case 0x15u:
    case 0x72u:
        return 4u;
    case 0x74u:
        return 16u;
    case 0x73u:
        return 8u;
    case 0x32u:
        return 1u;
    default:
        return 0u;
    }
}

// ============================================================================
// Submodel header
// ============================================================================

// FUNCTION: DRIVER 0x00BB9A60 SIZE 0xE4
void DrspSubmodelParser::ParseV4(
    SubmodelGeomDesc *out_geom_desc,
    uint64_t *out_submodel_id,
    uint64_t *out_material_id,
    uint64_t *out_vb_ids,
    uint64_t *out_ib_id,
    const SbbhHeader *sbbh)
{
    const SbbhHeader *s = *static_cast<const SbbhHeader *const volatile *>(&sbbh);
    *out_submodel_id = s->submodel_id;
    *out_material_id = s->material_id;
    uint32_t ic = *static_cast<const volatile uint32_t *>(&s->index_count);
    uint32_t pc = ic / 3u;
    SubmodelGeomDesc *g = *static_cast<SubmodelGeomDesc *const volatile *>(&out_geom_desc);
    g->prim_count = pc;
    g->start_index = s->start_index;
    g->vertex_count = 0;
    g->base_vertex_index = s->base_vertex_index;
    g->field_18 = 0;
    for (uint32_t i = 0; i < 2; ++i) {
        if (s->vb_ids[i] != 0xFFFFFFFFFFFFFFFFULL && s->vb_ids[i] != 0ULL) {
            g->stream_present[i] = 1;
            out_vb_ids[i] = s->vb_ids[i];
            g->stream_vertex_offsets[i] = s->stream_offsets[i];
        } else {
            g->stream_present[i] = 0;
            out_vb_ids[i] = 0xFFFFFFFFFFFFFFFFULL;
            g->stream_vertex_offsets[i] = 0;
        }
    }
    *out_ib_id = s->ib_id;
}

// ============================================================================
// MaterialParam_MatchesDefault
// ============================================================================

// FUNCTION: DRIVER 0x00BB9DB0 SIZE 0x14B
bool __cdecl MaterialParam_MatchesDefault(
    const MaterialParamChunk *param,
    ShaderParamPoolHandleGeom shader_defaults)
{
    uint32_t count = shader_defaults.entry->block->count;
    uint32_t hash = Hash_ComputeCrc32DefaultSeed(param->name, static_cast<uint32_t>(strlen(param->name)));
    uint32_t idx = 0;
    if (count > 0) {
        const ShaderParamBlock *block = shader_defaults.entry->block;
        const ShaderParamValue *def_val = block->values_array;
        const ShaderParamKey *key = block->keys_array;
        do {
            if (key->id == hash) {
                switch (param->type) {
                case 1:
                    return param->value.f[0] == def_val->scalar;
                case 3: {
                    Vec4f v;
                    memcpy(&v, def_val, sizeof(v));
                    return param->value.f[0] == v.x &&
                           param->value.f[1] == v.y &&
                           param->value.f[2] == v.z &&
                           param->value.f[3] == v.w;
                }
                case 9:
                    return def_val->d0 == param->value.u[0] && def_val->d1 == param->value.u[1];
                case 10:
                    return true;
                case 11:
                    return param->value.u[1] == def_val->d1;
                default:
                    return true;
                }
            }
            ++idx;
            ++def_val;
            ++key;
        } while (idx < count);
    }
    return false;
}
