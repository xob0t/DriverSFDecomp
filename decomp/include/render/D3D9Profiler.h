#ifndef DSF_RENDER_D3D9_PROFILER_H
#define DSF_RENDER_D3D9_PROFILER_H

#include "common/dsf_base.h"
#include <stddef.h>

// ============================================================================
// Graphics Profiler Metric Map (0x00BBECC0)
// ============================================================================

struct ProfilerMetricValue {
    uint32_t words[8]; // +0x00..+0x1F (32-byte name/data)
    double   metric;   // +0x20..+0x27
};

struct ProfilerMetricKeyVal {
    uint32_t            key;    // +0x00
    uint32_t            pad_04; // +0x04
    ProfilerMetricValue value;  // +0x08..+0x2F (size 0x28)
};

struct ProfilerMetricNode {
    ProfilerMetricNode  *bucket_next; // +0x00
    ProfilerMetricNode  *iter_next;   // +0x04
    ProfilerMetricKeyVal kv;          // +0x08..+0x37
};

struct ProfilerMetricMap {
    ProfilerMetricNode *free_head;    // +0x000
    uint32_t            free_count;   // +0x004
    uint32_t            active_count; // +0x008
    uint32_t            pad_0c;       // +0x00C
    ProfilerMetricNode  nodes[16];    // +0x010..+0x38F
    ProfilerMetricNode *buckets[17];  // +0x390..+0x3D3
    ProfilerMetricNode *iter_head;    // +0x3D4

    __forceinline ProfilerMetricNode *AllocNodeInline(const ProfilerMetricKeyVal *kv) {
        ProfilerMetricNode *node = free_head;
        ProfilerMetricKeyVal *dst = &node->kv;
        if (free_count != 0) {
            ProfilerMetricNode *next = node->bucket_next;
            if (dst != 0) {
                *dst = *kv;
            }
            --free_count;
            free_head = next;
        } else {
            if (dst != 0) {
                *dst = *kv;
            }
            ++free_head;
        }
        ++active_count;
        return node;
    }

    void CopyFrom(const ProfilerMetricMap *src_map);
};

// ============================================================================
// Render Queue Profiler (0x00BC4E20, 0x00BC5160, 0x00BC51B0)
// ============================================================================

struct RenderPacketParamBlock {
    uint32_t pad_00;
    uint32_t param_count; // +0x04
};

struct RenderPacketMaterialRef {
    const RenderPacketParamBlock *shader_params; // +0x00
};

struct RenderPacketInstanceList {
    uint32_t                      count;     // +0x00
    const RenderPacketParamBlock *blocks[1]; // +0x04
};

struct RenderPacketVertexBuffer {
    uint32_t vertex_count; // +0x00
};

struct RenderPacketSubmodelGeom {
    uint8_t                         pad_00[0x10];
    uint16_t                        primitive_count; // +0x10
    uint16_t                        pad_12;          // +0x12
    const RenderPacketVertexBuffer *vertex_buffer;   // +0x14
};

struct RenderPacketSubMesh {
    uint8_t                  pad_00[0x28];
    RenderPacketSubmodelGeom geometry; // +0x28
};

struct RenderPacket {
    uint32_t                        pad_00;          // +0x00
    uint32_t                        pad_04;          // +0x04
    int32_t                         type;            // +0x08
    const RenderPacketSubMesh      *submesh;         // +0x0C
    const RenderPacketInstanceList *instance_params; // +0x10
    uint32_t                        pad_14;          // +0x14
    uint32_t                        pad_18;          // +0x18
    const RenderPacketMaterialRef  *material_ref;    // +0x1C
};

struct RenderProfileEntry {
    uint32_t pad_00;               // +0x00
    uint32_t pad_04;               // +0x04
    uint32_t instance_param_count; // +0x08
    uint32_t material_param_count; // +0x0C
    uint32_t vertex_count;         // +0x10
    uint32_t primitive_count;      // +0x14
};

struct RenderProfileKeyVal {
    uint32_t key;        // +0x00
    uint32_t words[267]; // +0x04..+0x42F (total 0x10C dwords = 0x430 bytes)
};

struct RenderProfileNode {
    RenderProfileNode  *bucket_next; // +0x00
    RenderProfileNode  *iter_next;   // +0x04
    RenderProfileKeyVal kv;          // +0x08..+0x437
};

struct RenderProfileIter {
    RenderProfileNode *node;
    RenderProfileIter(RenderProfileNode *n) : node(n) {}
};

struct RenderQueueProfiler {
    RenderProfileNode *free_head;    // +0x0000
    uint32_t           free_count;   // +0x0004
    uint32_t           active_count; // +0x0008
    uint32_t           pad_0c;       // +0x000C
    RenderProfileNode  nodes[32];    // +0x0010..+0x870F
    RenderProfileNode *buckets[37];  // +0x8710..+0x87A3

    void AccumulatePacketStats(const RenderPacket *packet, RenderProfileEntry *stats);
    RenderProfileIter FindNode(const uint32_t *hash_key);
    RenderProfileNode *AllocNode(const RenderProfileKeyVal *entry_data);
    static RenderQueueProfiler *GetInstance();
    void ResetFrame();
    void BeginSection(const char *name, const RenderPacket *packet);
    void EndSection();
};

// Layout assertions
DSF_LAYOUT_ASSERT(sizeof(ProfilerMetricValue) == 0x28, ProfilerMetricValue_size);
DSF_LAYOUT_ASSERT(sizeof(ProfilerMetricKeyVal) == 0x30, ProfilerMetricKeyVal_size);
DSF_LAYOUT_ASSERT(offsetof(ProfilerMetricKeyVal, value) == 0x08, ProfilerMetricKeyVal_value);
DSF_LAYOUT_ASSERT(sizeof(ProfilerMetricNode) == 0x38, ProfilerMetricNode_size);
DSF_LAYOUT_ASSERT(offsetof(ProfilerMetricNode, kv) == 0x08, ProfilerMetricNode_kv);
DSF_LAYOUT_ASSERT(offsetof(ProfilerMetricMap, free_head) == 0x000, ProfilerMetricMap_free_head);
DSF_LAYOUT_ASSERT(offsetof(ProfilerMetricMap, free_count) == 0x004, ProfilerMetricMap_free_count);
DSF_LAYOUT_ASSERT(offsetof(ProfilerMetricMap, active_count) == 0x008, ProfilerMetricMap_active_count);
DSF_LAYOUT_ASSERT(offsetof(ProfilerMetricMap, nodes) == 0x010, ProfilerMetricMap_nodes);
DSF_LAYOUT_ASSERT(offsetof(ProfilerMetricMap, buckets) == 0x390, ProfilerMetricMap_buckets);
DSF_LAYOUT_ASSERT(offsetof(ProfilerMetricMap, iter_head) == 0x3D4, ProfilerMetricMap_iter_head);

DSF_LAYOUT_ASSERT(sizeof(RenderPacketParamBlock) == 0x08, RenderPacketParamBlock_size);
DSF_LAYOUT_ASSERT(offsetof(RenderPacketParamBlock, param_count) == 0x04, RenderPacketParamBlock_param_count);
DSF_LAYOUT_ASSERT(sizeof(RenderPacketMaterialRef) == 0x04, RenderPacketMaterialRef_size);
DSF_LAYOUT_ASSERT(sizeof(RenderPacketInstanceList) == 0x08, RenderPacketInstanceList_size);
DSF_LAYOUT_ASSERT(offsetof(RenderPacketInstanceList, blocks) == 0x04, RenderPacketInstanceList_blocks);
DSF_LAYOUT_ASSERT(sizeof(RenderPacketVertexBuffer) == 0x04, RenderPacketVertexBuffer_size);
DSF_LAYOUT_ASSERT(sizeof(RenderPacketSubmodelGeom) == 0x18, RenderPacketSubmodelGeom_size);
DSF_LAYOUT_ASSERT(offsetof(RenderPacketSubmodelGeom, primitive_count) == 0x10, RenderPacketSubmodelGeom_prim);
DSF_LAYOUT_ASSERT(offsetof(RenderPacketSubmodelGeom, vertex_buffer) == 0x14, RenderPacketSubmodelGeom_vb);
DSF_LAYOUT_ASSERT(sizeof(RenderPacketSubMesh) == 0x40, RenderPacketSubMesh_size);
DSF_LAYOUT_ASSERT(offsetof(RenderPacketSubMesh, geometry) == 0x28, RenderPacketSubMesh_geom);
DSF_LAYOUT_ASSERT(sizeof(RenderPacket) == 0x20, RenderPacket_size);
DSF_LAYOUT_ASSERT(offsetof(RenderPacket, type) == 0x08, RenderPacket_type);
DSF_LAYOUT_ASSERT(offsetof(RenderPacket, submesh) == 0x0C, RenderPacket_submesh);
DSF_LAYOUT_ASSERT(offsetof(RenderPacket, instance_params) == 0x10, RenderPacket_instance_params);
DSF_LAYOUT_ASSERT(offsetof(RenderPacket, material_ref) == 0x1C, RenderPacket_material_ref);
DSF_LAYOUT_ASSERT(sizeof(RenderProfileEntry) == 0x18, RenderProfileEntry_size);
DSF_LAYOUT_ASSERT(offsetof(RenderProfileEntry, instance_param_count) == 0x08, RenderProfileEntry_inst);
DSF_LAYOUT_ASSERT(offsetof(RenderProfileEntry, material_param_count) == 0x0C, RenderProfileEntry_mat);
DSF_LAYOUT_ASSERT(offsetof(RenderProfileEntry, vertex_count) == 0x10, RenderProfileEntry_vert);
DSF_LAYOUT_ASSERT(offsetof(RenderProfileEntry, primitive_count) == 0x14, RenderProfileEntry_prim);

DSF_LAYOUT_ASSERT(sizeof(RenderProfileKeyVal) == 0x430, RenderProfileKeyVal_size);
DSF_LAYOUT_ASSERT(sizeof(RenderProfileNode) == 0x438, RenderProfileNode_size);
DSF_LAYOUT_ASSERT(offsetof(RenderProfileNode, kv) == 0x08, RenderProfileNode_kv);
DSF_LAYOUT_ASSERT(sizeof(RenderProfileIter) == 0x04, RenderProfileIter_size);
DSF_LAYOUT_ASSERT(offsetof(RenderQueueProfiler, free_head) == 0x0000, RenderQueueProfiler_free_head);
DSF_LAYOUT_ASSERT(offsetof(RenderQueueProfiler, free_count) == 0x0004, RenderQueueProfiler_free_count);
DSF_LAYOUT_ASSERT(offsetof(RenderQueueProfiler, active_count) == 0x0008, RenderQueueProfiler_active_count);
DSF_LAYOUT_ASSERT(offsetof(RenderQueueProfiler, buckets) == 0x8710, RenderQueueProfiler_buckets);

#endif // DSF_RENDER_D3D9_PROFILER_H
