#ifndef DSF_DECOMP_RENDER_SKIDMARK_RIBBON_H
#define DSF_DECOMP_RENDER_SKIDMARK_RIBBON_H

#include "common/dsf_base.h"

typedef Vec4f dsf_vec4f;

struct SkidmarkRibbon {
    uint8_t m_pad_000[0x4FC];
    int32_t state;
    uint8_t m_pad_500[4];
    int32_t wheel_emitter_id;
    dsf_vec4f aabb_min; // +0x508
    dsf_vec4f aabb_max; // +0x518
    uint64_t render_mesh_handle; // +0x528
    int32_t node_count; // +0x530
    float half_width; // +0x534
    float elapsed_time; // +0x538
    uint8_t m_pad_53C[4];
    float fade_age; // +0x540
    float priority_score; // +0x544
    uint8_t m_pad_548[0x10];
    int32_t surface_type; // +0x558
    SkidmarkRibbon *list_next; // +0x55C
    SkidmarkRibbon *list_prev; // +0x560
    SkidmarkRibbon *chain_prev; // +0x564
    SkidmarkRibbon *chain_next; // +0x568
    bool8_t was_rendered; // +0x56C
    uint8_t m_pad_56D;
    bool8_t pending_mesh_release; // +0x56E
    uint8_t m_pad_56F;

    void RebuildGpuMesh();
    void Reset();
    void AppendFadeOutEndcap();
    bool ReleaseGpuMesh();
    bool ReleaseGpuMeshIfPending();
    void GetAABB(dsf_vec4f *out_min, dsf_vec4f *out_max) const;
};

DSF_LAYOUT_ASSERT(sizeof(dsf_vec4f) == 0x10, skidmark_vec_size);
DSF_LAYOUT_ASSERT(offsetof(SkidmarkRibbon, aabb_min) == 0x508, skidmark_aabb_min_offset);
DSF_LAYOUT_ASSERT(offsetof(SkidmarkRibbon, aabb_max) == 0x518, skidmark_aabb_max_offset);
DSF_LAYOUT_ASSERT(offsetof(SkidmarkRibbon, render_mesh_handle) == 0x528, skidmark_mesh_offset);
DSF_LAYOUT_ASSERT(offsetof(SkidmarkRibbon, pending_mesh_release) == 0x56E, skidmark_release_offset);
DSF_LAYOUT_ASSERT(sizeof(SkidmarkRibbon) == 0x570, skidmark_ribbon_size);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(SkidmarkRibbon) == 8, skidmark_ribbon_align);
#endif

struct SkidmarkManager {
    uint8_t pad00[0x10];
    SkidmarkRibbon ribbons[64];
    uint8_t pad15C10[0x14];
    SkidmarkRibbon *free_list_head;
    SkidmarkRibbon *active_list_head;
    SkidmarkRibbon *fading_list_head;

    SkidmarkRibbon *FindLowestPriorityVictim(SkidmarkRibbon **exclude);

    void RebuildAllGpuMeshes();
    void ResetAllRibbons();
    void RecycleRibbonToFree(SkidmarkRibbon **);
    void MoveRibbonActiveToFading(SkidmarkRibbon **);
    void FlushWheelRange(int32_t, int32_t);
    void MoveRibbonFreeToActive(SkidmarkRibbon **ribbon);
};

DSF_LAYOUT_ASSERT(offsetof(SkidmarkRibbon, state) == 0x4FC, SkidmarkRibbon_state);
DSF_LAYOUT_ASSERT(offsetof(SkidmarkRibbon, list_next) == 0x55C, SkidmarkRibbon_list_next);
DSF_LAYOUT_ASSERT(offsetof(SkidmarkRibbon, list_prev) == 0x560, SkidmarkRibbon_list_prev);
DSF_LAYOUT_ASSERT(offsetof(SkidmarkManager, free_list_head) == 0x15C24, SkidmarkManager_free_list_head);
DSF_LAYOUT_ASSERT(offsetof(SkidmarkManager, active_list_head) == 0x15C28, SkidmarkManager_active_list_head);

DSF_LAYOUT_ASSERT(offsetof(SkidmarkManager, fading_list_head) == 0x15C2C, SkidmarkManager_fading_list_head);
DSF_LAYOUT_ASSERT(offsetof(SkidmarkRibbon, priority_score) == 0x544, SkidmarkRibbon_priority_score);
DSF_LAYOUT_ASSERT(offsetof(SkidmarkRibbon, chain_prev) == 0x564, SkidmarkRibbon_chain_prev);

#endif
