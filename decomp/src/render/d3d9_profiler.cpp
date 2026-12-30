#include "render/D3D9Profiler.h"

// FUNCTION: DRIVER 0x00BBECC0
void ProfilerMetricMap::CopyFrom(const ProfilerMetricMap *src_map) {
    ProfilerMetricNode *prev_iter = 0;
    ProfilerMetricNode **dst_b = buckets;
    ProfilerMetricNode *const *src_b = src_map->buckets;
    ProfilerMetricNode *const *src_end = src_b + 17;
    for (; src_b != src_end; ++src_b, ++dst_b) {
        for (ProfilerMetricNode *src_node = *src_b; src_node != 0; src_node = src_node->bucket_next) {
            ProfilerMetricNode *node = AllocNodeInline(&src_node->kv);
            node->bucket_next = *dst_b;
            node->iter_next = prev_iter;
            *dst_b = node;
            prev_iter = node;
        }
    }
    iter_head = prev_iter;
}

// FUNCTION: DRIVER 0x00BC4E20
void RenderQueueProfiler::AccumulatePacketStats(
    const RenderPacket *packet,
    RenderProfileEntry *stats) {
    const RenderPacket *p = packet;
    while (p != 0) {
        if (p->type != 0) {
            if (p->type == -2 && p->instance_params == 0) {
                p = 0;
            } else {
                ++p;
            }
        } else {
            const RenderPacketParamBlock *mat_params = p->material_ref->shader_params;
            const RenderPacketSubmodelGeom *geom = &p->submesh->geometry;
            const RenderPacketInstanceList *inst = p->instance_params;
            stats->material_param_count += mat_params->param_count;
            for (uint32_t i = 0; i < inst->count; ++i) {
                stats->instance_param_count += inst->blocks[i]->param_count;
            }
            stats->vertex_count += geom->vertex_buffer->vertex_count;
            stats->primitive_count += geom->primitive_count;
            ++p;
        }
    }
}

// FUNCTION: DRIVER 0x00BC5160 SIZE 0x45
RenderProfileIter RenderQueueProfiler::FindNode(const uint32_t *hash_key) {
    uint32_t key = *hash_key;
    uint32_t bucket_idx = key - (key / 37u) * 37u;
    RenderProfileNode *node = buckets[bucket_idx];
    while (node != 0) {
        if (node->kv.key == key) {
            break;
        }
        node = node->bucket_next;
    }
    return RenderProfileIter(node);
}

// FUNCTION: DRIVER 0x00BC51B0
RenderProfileNode *RenderQueueProfiler::AllocNode(const RenderProfileKeyVal *entry_data) {
    RenderProfileNode *node = free_head;
    RenderProfileKeyVal *dst = &node->kv;
    if (free_count != 0) {
        RenderProfileNode *next = node->bucket_next;
        if (dst != 0) {
            *dst = *entry_data;
        }
        --free_count;
        ++active_count;
        free_head = next;
        return node;
    }
    if (dst != 0) {
        *dst = *entry_data;
    }
    ++free_head;
    ++active_count;
    return node;
}
