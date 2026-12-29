#ifndef DSF_DECOMP_FX_PROJECTED_QUAD_POOL_H
#define DSF_DECOMP_FX_PROJECTED_QUAD_POOL_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

template <typename T> struct PtrHandle;
struct QuadDrawOptions;
struct RenderView;
struct ShaderParamBlock;
struct VehicleLightFlareRenderer;

// 4-byte POD view pointer wrapper (no copy ctor -> pushed directly by value, not enregistered on ->)
struct RenderViewPtr {
    RenderView *ptr;
    RenderView *operator->() const { return ptr; }
};

// 40-byte render parameter stack snapshot
struct RenderParamStack {
    int32_t count;
    ShaderParamBlock *blocks[9];
};

// QuadBatchRenderer64 base (0x2870 bytes)
struct QuadBatchRenderer64 {
    void    *vftable;       // +0x0000
    uint32_t read_idx;      // +0x0004
    uint32_t write_idx;     // +0x0008
    int32_t  active_count;  // +0x000C
    uint32_t flush_cap;     // +0x0010
    uint8_t  pad_14[0x5C];  // +0x0014..+0x006F
    uint8_t  quads[64][0xA0]; // +0x0070..+0x286F

    QuadBatchRenderer64();
    ~QuadBatchRenderer64();
    void Reset();
    void SubmitDraw(RenderView *view, uint64_t textureUid, uint32_t rtHandle, RenderParamStack *paramStack, QuadDrawOptions *opts, uint8_t flag);
};

// ProjectedQuadPool (0x2908 bytes)
struct ProjectedQuadPool : public QuadBatchRenderer64 {
    uint16_t priority_keys[64]; // +0x2870 (0x80 bytes)
    uint64_t texture_uid;       // +0x28F0
    uint64_t last_reset_frame;  // +0x28F8
    float    shader_param_a;    // +0x2900
    float    shader_param_b;    // +0x2904

    ProjectedQuadPool(uint64_t texUid);
    void AddOrientedQuad(const float *quadParams, float priority);
    void Draw(RenderViewPtr view, RenderParamStack *paramStack);
    void ResetIfNewFrame();
};

// VehicleEffectsRenderManager (0x170 bytes)
struct VehicleEffectsRenderManager {
    ProjectedQuadPool         *quad_pool_0;             // +0x0000
    ProjectedQuadPool         *quad_pool_1;             // +0x0004
    VehicleLightFlareRenderer *light_flare_renderer;    // +0x0008
    uint32_t                   pending_view_count;      // +0x000C
    RenderViewPtr              pending_views[8];        // +0x0010
    RenderParamStack           pending_param_stacks[8]; // +0x0030

    // 0x00535A50 forwards through quad_pool_1 on the manager in engine slot 0xBC.
    void AddOrientedQuadSecondary(const float *quadParams, float priority);
    void QueueViewAndDrawFlares(PtrHandle<RenderView> view, uint32_t param3, RenderParamStack *paramStack, uint8_t flags);
    void FlushQueuedQuadPools();
    void Shutdown();
    void BeginViewportFrame(uint32_t param2, uint32_t param3, uint8_t flags);
};

#define QUAD_POOL_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
QUAD_POOL_STATIC_ASSERT(sizeof(QuadBatchRenderer64) == 0x2870, assert_quad_batch_size);
QUAD_POOL_STATIC_ASSERT(sizeof(ProjectedQuadPool) == 0x2908, assert_projected_quad_pool_size);
QUAD_POOL_STATIC_ASSERT(sizeof(VehicleEffectsRenderManager) == 0x170, assert_vehicle_effects_manager_size);
QUAD_POOL_STATIC_ASSERT(offsetof(VehicleEffectsRenderManager, quad_pool_0) == 0x00, assert_primary_quad_pool);
QUAD_POOL_STATIC_ASSERT(offsetof(VehicleEffectsRenderManager, quad_pool_1) == 0x04, assert_secondary_quad_pool);
QUAD_POOL_STATIC_ASSERT(offsetof(VehicleEffectsRenderManager, light_flare_renderer) == 0x08, assert_vehicle_flare_renderer);
#undef QUAD_POOL_STATIC_ASSERT

#endif // DSF_DECOMP_FX_PROJECTED_QUAD_POOL_H
