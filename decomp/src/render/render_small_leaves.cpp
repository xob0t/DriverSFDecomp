#include <string.h>
#pragma intrinsic(memset)
#include "render/MeshSubmission.h"
#include "render/ShiftBuildScheduler.h"
#include "render/LodThresholdTable.h"
#include "render/ViewportAndShiftQueries.h"
#include "render/ShiftRenderState.h"
#include "render/ImposterViewport.h"
#include "render/SkidmarkRibbon.h"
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

// FUNCTION: DRIVER 0x005310B0
void SkidmarkRibbon::GetAABB(dsf_vec4f *out_min, dsf_vec4f *out_max) const
{
    *out_min = aabb_min;
    *out_max = aabb_max;
}

// FUNCTION: DRIVER 0x00BB8FD0
D3DIndexBuffer::D3DIndexBuffer() {
    staging_buffer = 0;
    locked_ptr = 0;
    is_locked = 0;
    is_uploaded = 0;
}

// FUNCTION: DRIVER 0x00BB8FF0
D3DIndexBuffer::~D3DIndexBuffer() {}

// FUNCTION: DRIVER 0x00BB90B0
D3DVertexBuffer::D3DVertexBuffer() {
    staging_buffer = 0;
    locked_ptr = 0;
    is_locked = 0;
    is_uploaded = 0;
}

// FUNCTION: DRIVER 0x00BB90D0
D3DVertexBuffer::~D3DVertexBuffer() {}

// FUNCTION: DRIVER 0x00BB9160
void *D3DVertexBuffer::GetDeclInfo() {
    return vertex_decl_info;
}

// FUNCTION: DRIVER 0x00BB8BD0
uint32_t D3DSurfaceView::GetWidth() const {
    return width;
}

// FUNCTION: DRIVER 0x00BB8BE0
uint32_t D3DSurfaceView::GetHeight() const {
    return height;
}

// FUNCTION: DRIVER 0x0049CC70
uint8_t __cdecl RenderPass_GetLayerIndexFromFlag(bool highLayer) {
    return (highLayer != 0) * 4 + 3;
}

// FUNCTION: DRIVER 0x006AFC10
void ImposterCard::SetHalfExtents(float width, float height) {
    card_half_width = width;
    card_half_height = height;
    matrices_dirty = 1;
}

// FUNCTION: DRIVER 0x006B24F0
ImposterViewport *ImposterManager::GetViewport(int index) {
    return &viewports[index];
}

// FUNCTION: DRIVER 0x006B2500
bool8_t ImposterManager::IsViewportInitialized(uint32_t index) const {
    if (static_cast<int32_t>(index) >= 2) return 0;
    return viewports[index].is_initialized;
}

// FUNCTION: DRIVER 0x006B2580
void ImposterQuadVBGen::SetDimensions(float w, float h) {
    width = w;
    height = h;
    is_dirty = 1;
}

// FUNCTION: DRIVER 0x006B2940
void ImposterViewport::Enable() {
    is_enabled = 1;
    ring_reset_mask = 0xFFFFFFFF;
}

// FUNCTION: DRIVER 0x006B2C30
uint64_t ImposterViewport::GetBlendMaterialUid(int) const {
    return blend_material_uid;
}

// FUNCTION: DRIVER 0x006B5B30
void ImposterSliceList::PushBack(const int16_t *value) {
    ImposterSliceNode *node = free_head;
    if (free_count) {
        ImposterSliceNode *next = static_cast<ImposterSliceNode *>(node->prev);
        if (&node->value) node->value = *value;
        --free_count;
        free_head = next;
    } else {
        if (&node->value) node->value = *value;
        ++free_head;
    }
    ++count;
    node->prev = sentinel.prev;
    node->next = &sentinel;
    sentinel.prev->next = node;
    sentinel.prev = node;
}

// FUNCTION: DRIVER 0x006B5B90
void ImposterSliceQueue::PushBack(const int16_t *value) {
    ImposterSliceNode *node = free_head;
    if (free_count) {
        ImposterSliceNode *next = static_cast<ImposterSliceNode *>(node->prev);
        if (&node->value) node->value = *value;
        --free_count;
        free_head = next;
    } else {
        if (&node->value) node->value = *value;
        ++free_head;
    }
    ++count;
    node->prev = sentinel.prev;
    node->next = &sentinel;
    sentinel.prev->next = node;
    sentinel.prev = node;
}

// FUNCTION: DRIVER 0x006B5BF0
void ImposterSliceQueue::PushFront(const int16_t *value) {
    ImposterSliceNode *node = free_head;
    if (free_count) {
        ImposterSliceNode *next = static_cast<ImposterSliceNode *>(node->prev);
        if (&node->value) node->value = *value;
        --free_count;
        free_head = next;
    } else {
        if (&node->value) node->value = *value;
        ++free_head;
    }
    ++count;
    node->prev = &sentinel;
    node->next = sentinel.next;
    sentinel.next->prev = node;
    sentinel.next = node;
}

// FUNCTION: DRIVER 0x006B9880
void FixedByteVector1000::Resize(uint32_t newSize, const uint8_t *value) {
    if (newSize >= size && newSize > size) {
        uint8_t *it = data + size;
        uint8_t *end = data + newSize;
        while (it != end) {
            if (it) *it = *value;
            ++it;
        }
    }
    size = newSize;
}

// FUNCTION: DRIVER 0x006BDEB0
void LightmapVolumeManager::Reset() {
    debug_flag = 0;
    state = 0;
}

// FUNCTION: DRIVER 0x006B2570
uint64_t ImposterQuadVBGen::GetVbHandle() const {
    return vb_handle;
}

// FUNCTION: DRIVER 0x006A6920
ShadowSplitParams *ShadowCascadePass::GetSplitParams() {
    return &m_splitParams;
}

// FUNCTION: DRIVER 0x0052FE80
void SkidmarkManager::MoveRibbonFreeToActive(SkidmarkRibbon **ribbon) {
    SkidmarkRibbon *prev = (*ribbon)->list_prev;
    SkidmarkRibbon *next = (*ribbon)->list_next;
    if (!prev) free_list_head = next;
    else prev->list_next = next;
    if ((*ribbon)->list_next) (*ribbon)->list_next->list_prev = (*ribbon)->list_prev;
    (*ribbon)->state = 1;
    if (active_list_head) active_list_head->list_prev = *ribbon;
    (*ribbon)->list_next = active_list_head;
    (*ribbon)->list_prev = 0;
    active_list_head = *ribbon;
}

// FUNCTION: DRIVER 0x00609F70
ViewportIndex::Link **ViewportIndex::Find(Link **out, const uint32_t *key) {
    Link *first = sentinel.next;
    while (first != &sentinel && static_cast<Node *>(first)->key < *key) first = first->next;
    Link *last = first;
    while (last != &sentinel && *key >= static_cast<Node *>(last)->key) last = last->next;
    *out = first != last ? first : &sentinel;
    return out;
}

// FUNCTION: DRIVER 0x006A5B20
void PedImpostorRenderer::SetScale(float width, float height) {
    Vec4f dimensions = { width, height, 0, 0 };
    sprite_scale = dimensions;
}

// FUNCTION: DRIVER 0x006B6BE0
void ShiftSubmissionStorage::BindSubmissionStreamPointers() {
    payloadStream.begin = payload;
    payloadStream.end = payload;
    maskStream.begin = masks;
    maskStream.end = masks;
    boundsStream.begin = bounds;
    boundsStream.end = bounds;
    groupStream.begin = groups;
    groupStream.end = groups;
}

// FUNCTION: DRIVER 0x00697D80
bool __cdecl RenderViewport_ComparePrePassPriority(ViewportPassSource *const *a, ViewportPassSource *const *b) {
    uint32_t left = 10, right = 10;
    ViewportPassCallback *first, *second;
    (*a)->GetCallback(&first);
    (*b)->GetCallback(&second);
    if (first) left = first->PrePriority();
    if (second) right = second->PrePriority();
    return left < right;
}

// FUNCTION: DRIVER 0x00697DE0
bool __cdecl RenderViewport_ComparePostPassPriority(ViewportPassSource *const *a, ViewportPassSource *const *b) {
    uint32_t left = 10, right = 10;
    ViewportPassCallback *first, *second;
    (*a)->GetCallback(&first);
    (*b)->GetCallback(&second);
    if (first) left = first->PostPriority();
    if (second) right = second->PostPriority();
    return left < right;
}

// PC 1.04 .data at 0x00F104E8. Each row contains five levels.
LodLevelEntry g_DefaultLodThresholdTable[10][5] = {
    {
        { 2e-05f, 5e-06f, 0x1F, 2, 0 },
        { 2e-05f, 5e-06f, 0x0F, 1, 0 },
        { 2e-05f, 5e-06f, 0x07, 0, 0 },
        { 0.0f, 2.0002f, 0x03, 0, 0 },
        { 2.001f, 2.0001f, 0x01, 0, 0 }
    },
    {
        { 2.1f, 0.01f, 0x1E, 0, 0 },
        { 2.05f, 0.005f, 0x0E, 0, 0 },
        { 2.02f, 0.002f, 0x06, 0, 0 },
        { 0.6002f, 0.0002f, 0x02, 0, 0 },
        { 0.001f, 0.0001f, 0x01, 0, 0 }
    },
    {
        { 0.26697f, 0.01f, 0x04, 0, 0 },
        { 0.0643125f, 0.005f, 0x08, 0, 1 },
        { 0.00511777f, 0.0005f, 0x10, 0, 1 },
        { 6.8e-05f, 1e-05f, 0x01, 0, 2 },
        { 0.0f, 1e-06f, 0x00, 0, 2 }
    },
    {
        { 0.03f, 0.01f, 0x04, 0, 0 },
        { 0.01f, 0.005f, 0x08, 0, 0 },
        { 0.00025f, 0.0001f, 0x01, 0, 0 },
        { 0.0f, 1e-06f, 0x00, 0, 0 },
        { 0.0f, 1e-06f, 0x00, 0, 0 }
    },
    {
        { 0.03f, 0.01f, 0x100, 0, 0 },
        { 0.01f, 0.005f, 0x08, 0, 0 },
        { 0.0005f, 0.0001f, 0x01, 0, 0 },
        { 0.0f, 1e-06f, 0x00, 0, 0 },
        { 0.0f, 1e-06f, 0x00, 0, 0 }
    },
    {
        { 0.05f, 0.001f, 0x04, 0, 0 },
        { 0.001f, 0.0005f, 0x08, 0, 0 },
        { 1e-07f, 1e-07f, 0x01, 0, 0 },
        { 0.0f, 1e-06f, 0x00, 0, 0 },
        { 0.0f, 1e-06f, 0x00, 0, 0 }
    },
    {
        { 1e-05f, 2.0002f, 0x02, 2, 0 },
        { 1e-05f, 0.004f, 0x02, 1, 0 },
        { 1e-05f, 0.002f, 0x02, 0, 0 },
        { 0.0001f, 2.0002f, 0x02, 0, 0 },
        { 2.001f, 2.0001f, 0x01, 0, 0 }
    },
    {
        { 2e-05f, 0.0002f, 0x02, 0, 0 },
        { 0.005f, 0.005f, 0x02, 0, 0 },
        { 0.002f, 0.002f, 0x02, 0, 0 },
        { 0.002f, 0.0002f, 0x02, 0, 0 },
        { 0.0001f, 0.0001f, 0x01, 0, 0 }
    },
    {
        { 0.02f, 0.01f, 0x02, 0, 0 },
        { 0.005f, 0.005f, 0x04, 0, 1 },
        { 0.001f, 0.0005f, 0x08, 0, 1 },
        { 0.0002f, 1e-05f, 0x10, 0, 2 },
        { 0.0f, 1e-06f, 0x01, 0, 2 }
    },
    {
        { 0.02f, 0.02f, 0x1E, 3, 0 },
        { 0.004f, 0.004f, 0x0E, 2, 0 },
        { 0.002f, 0.002f, 0x06, 1, 0 },
        { 0.0005f, 2.0002f, 0x02, 0, 0 },
        { 2.001f, 2.0001f, 0x01, 0, 0 }
    }
};

// FUNCTION: DRIVER 0x006A4DE0
LodThresholdTable::LodThresholdTable() {
    memcpy(categories, g_DefaultLodThresholdTable, sizeof(categories));
}

// FUNCTION: DRIVER 0x00530EF0
void SkidmarkSample::Copy(const SkidmarkSample *src) {
    words[0] = src->words[0];
    words[1] = src->words[1];
    words[2] = src->words[2];
    words[3] = src->words[3];
    words[4] = src->words[4];
    words[5] = src->words[5];
    words[6] = src->words[6];
    words[7] = src->words[7];
    words[8] = src->words[8];
    words[9] = src->words[9];
    words[10] = src->words[10];
    words[11] = src->words[11];
    alpha = src->alpha;
    parameter = src->parameter;
    timestamp = src->timestamp;
}

// FUNCTION: DRIVER 0x006430E0
void RenderVector4::RotateLeftYZWX(RenderVector4 *out) const {
    RenderVector4 rotated = { y, z, w, x };
    *out = rotated;
}

// FUNCTION: DRIVER 0x006B4160
void __stdcall ImposterSliceQueue_RemoveByValue(int16_t value, ImposterSliceQueue *queue) {
    ImposterSliceLink *link = queue->sentinel.next;
    int32_t count = queue->count;
    for (int32_t i = 0; i < count; ++i, link = link->next) {
        ImposterSliceNode *node = static_cast<ImposterSliceNode *>(link);
        if (node->value == value) {
            ImposterSliceLink *prev = node->prev;
            ImposterSliceLink *next = node->next;
            prev->next = next;
            next->prev = prev;
            node->prev = queue->free_head;
            ++queue->free_count;
            --queue->count;
            queue->free_head = node;
            break;
        }
    }
}

// FUNCTION: DRIVER 0x006A5010
uint32_t __cdecl LodThresholdTable_EvaluateCategory(const LodThresholdTable *table, int category,
        float metric, float *fade, int32_t *sub, const LodScaleContext *scale) {
    unsigned i = 0;
    *sub = 2;
    const LodLevelEntry *entry = table->categories[category];
    for (; i < 5; ++i, ++entry) {
        float value = metric;
        if (scale)
            value *= scale->scales[entry->scale_slot];
        if (entry->threshold <= value) {
            float f = (value - entry->threshold) / entry->fade_range;
            if (f > 1.0f)
                f = 1.0f;
            *fade = f;
            *sub = entry->sub_lod_id;
            return entry->lod_mask;
        }
    }
    *fade = 0;
    return 0;
}

// FUNCTION: DRIVER 0x006B0920
void ImposterCard::ApplyCamera() {
    view->SetAspect(aspect);
    view->SetFov(fov);
    view->SetNear(nearClip);
    view->SetFar(farClip);
    view->SetOrtho(0);
    view->SetMatrix(&matrix);
}

// FUNCTION: DRIVER 0x0052FE00
SkidmarkRibbon *SkidmarkManager::FindLowestPriorityVictim(SkidmarkRibbon **exclude) {
    float best = 1.0f;
    SkidmarkRibbon *victim = 0;
    for (SkidmarkRibbon *p = fading_list_head; p; p = p->list_next) {
        if (!p->chain_prev && p->priority_score < best) {
            victim = p;
            best = p->priority_score;
        }
    }
    if (victim)
        return victim;
    best = 1.0f;
    for (SkidmarkRibbon *p = active_list_head; p; p = p->list_next) {
        if (p != *exclude && p->priority_score < best) {
            victim = p;
            best = p->priority_score;
        }
    }
    return victim;
}

// FUNCTION: DRIVER 0x006B94B0
void ShiftBuildScheduler::StoreActiveRenderConfig(uint32_t direction, Mat44f viewProjection, Mat44f cameraWorld,
                                                  bool8_t flagA, bool8_t dirty, bool8_t flagB, uint32_t viewport,
                                                  bool8_t flagC, bool8_t extra) {
    cursor = (cursor + 1) % 40;
    ShiftBuildRecord &record = records[cursor];
    record.direction = direction;
    record.viewProjection = viewProjection;
    record.cameraWorld = cameraWorld;
    record.flags[0] = flagA;
    record.flags[1] = dirty;
    record.flags[2] = flagB;
    record.viewport = viewport;
    record.flags[3] = flagC;
    record.extra = extra;
}

// FUNCTION: DRIVER 0x00697F70
void __cdecl RenderContext_SubmitMeshInstance(MeshRenderContext *context, void *mesh, const Mat44f *world,
                                             uint32_t arg3, uint32_t arg4, ShaderParamBlock *params,
                                             RenderParamStack *stack, uint32_t arg7, uint32_t arg8,
                                             uint32_t arg9, uint32_t arg10) {
    if (params)
        stack->blocks[stack->count++] = params;
    context->Submit(mesh, world, arg3, arg4, stack, arg7, arg8, 0, arg9, arg10);
    if (params)
        --stack->count;
}

// FUNCTION: DRIVER 0x006A5AC0
void PedImpostorRenderer::SetSpriteGrid(int32_t x, int32_t y, int32_t z) {
    Vec4f grid = {static_cast<float>(x), static_cast<float>(y), static_cast<float>(z), 1.0f};
    atlas_grid_dims = grid;
}

// FUNCTION: DRIVER 0x006BBBF0 SIZE 227
void ShiftHierarchy::SkipSubtreeVisibilityBits(uint32_t node, int32_t *cursor) const {
    uint32_t firstChild = node * 4 + 1;
    if (firstChild < data->nodeCount) {
        uint8_t visible[4];
        for (int i = 0; i < 4; ++i) {
            int bit = (*cursor)++;
            visible[i] = (visibilityBits[bit >> 3] >> (7 - (bit & 7))) & 1;
        }
        for (int i = 0; i < 4; ++i)
            if (visible[i])
                SkipSubtreeVisibilityBits(firstChild + i, cursor);
    }
}

// FUNCTION: DRIVER 0x006B3DB0 SIZE 7
float ImposterRing::GetSliceScale() const {
    return sliceScale;
}

// FUNCTION: DRIVER 0x006B3DC0 SIZE 13
uint32_t ImposterRing::GetTextureWidth() const {
    return slice_render_targets->textureWidth;
}

// FUNCTION: DRIVER 0x006B3DD0 SIZE 13
uint32_t ImposterRing::GetTextureHeight() const {
    return slice_render_targets->textureHeight;
}

// FUNCTION: DRIVER 0x006B2960 SIZE 0x8
void ImposterViewport::Disable() {
    is_enabled = 0;
}

// FUNCTION: DRIVER 0x006999A0
dsf::ObjectHandle<ViewportPassCallback> RenderViewport::GetRenderCallback() const {
    return dsf::ObjectHandle<ViewportPassCallback>(m_renderCallback);
}

// FUNCTION: DRIVER 0x006A51B0
void RenderQueueTextureParamRegistry::RegisterTextureParamSlot(const uint64_t *tex_uid_slot) {
    *(m_pendingTextureUids + m_pendingCount) = *tex_uid_slot;
    *(m_pendingSlotPtrs + m_pendingCount) = tex_uid_slot;
    ++m_pendingCount;
}

// FUNCTION: DRIVER 0x006AE140
void DecalCompositeProvider::ClearWrappers() {
    m_wrapperCount = 0;
    memset(m_slotFreeFlags, 1, sizeof(m_slotFreeFlags));
}

// FUNCTION: DRIVER 0x006B62B0
uint32_t ShiftAvailabilityMask::TestSingle(const uint32_t *mask) const {
    uint32_t m = *mask;
    uint32_t excl = ~((m_excludeMask & m) - 1u);
    uint32_t incl = (m_includeMask & m) - 1u;
    return ~(excl | incl) >> 31;
}

// FUNCTION: DRIVER 0x006B6C70
ShiftSectorRenderState *ShiftRequestManager::AcquireSectorState() {
    uint32_t count = m_sectorStateCount;
    uint32_t i = 0;
    if (count > 0) {
        ShiftSectorRenderState *slot = m_sectorRenderStates;
        do {
            if (!slot->m_isActive) {
                return slot;
            }
            ++i;
            ++slot;
        } while (i < count);
    }
    return 0;
}

template <class FwdIt, class T>
static __forceinline void RenderFillUninitializedRange(FwdIt first, FwdIt last, const T &val) {
    for (; first != last; ++first) {
        new (static_cast<void *>(first)) T(val);
    }
}

// FUNCTION: DRIVER 0x006B9800
void __cdecl ArrayFill_Mat44f(const Mat44f *value, Mat44f *begin, Mat44f *end) {
    RenderFillUninitializedRange(begin, end, *value);
}

// FUNCTION: DRIVER 0x006B9D70
void ShiftCallbackFlagSlotA::SetFlag(uint8_t enabled, int32_t generation_index) {
    m_flags[generation_index] = enabled;
}

// FUNCTION: DRIVER 0x006B9DD0
void ShiftCallbackFlagSlotB::SetFlag(uint8_t enabled, int32_t generation_index) {
    m_flags[generation_index] = enabled;
}

// FUNCTION: DRIVER 0x006BCA70
LightmapIntensityPair __cdecl WorldLightmap_GetDefaultIntensityPair() {
    LightmapIntensityPair pair;
    pair.ambient = 0.9f;
    pair.sun = 0.4f;
    return pair;
}

// FUNCTION: DRIVER 0x006BDED0
void LightmapVolumeManager::SetDebugFlag(uint8_t enabled) {
    debug_flag = enabled;
}

// FUNCTION: DRIVER 0x006BEA60
void __cdecl ArrayFill_Uint64(const uint64_t *value, uint64_t *begin, uint64_t *end) {
    RenderFillUninitializedRange(begin, end, *value);
}

// FUNCTION: DRIVER 0x00BB8A50
uint32_t SubmodelGeometryFull::IsComplete() const {
    if (HasAllVertexStreams() && index_buffer != 0) {
        return 1;
    }
    return 0;
}
