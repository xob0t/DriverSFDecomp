#ifndef RENDERER_MATH_PARAMS_H
#define RENDERER_MATH_PARAMS_H

#include "common/dsf_base.h"
#include "render/ResourceManagerService.h"
#include "render/ShaderParamBlock.h"

struct Vec2f {
    float x;
    float y;
};

#include "common/Vec3f.h"

struct Vec4u {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t w;
};

#include "render/Vec4Ex.h"

struct Mat44Ex {
    Vec4Ex row0;
    Vec4Ex row1;
    Vec4Ex row2;
    Vec4Ex row3;

    Mat44Ex();
    Mat44Ex(float m00, float m01, float m02, float m03,
            float m10, float m11, float m12, float m13,
            float m20, float m21, float m22, float m23,
            float m30, float m31, float m32, float m33, ...);

    Vec4Ex TransformVec4(const Vec4Ex &v) const;
    void SetIdentity();
};

struct RenderBoundsBox {
    Vec4Ex origin;
    Vec4Ex axis_extents[3];

    void TransformByMatrix(const Mat44Ex *mat);
    bool ContainsPointAxisAligned(const Vec4Ex *pt) const;
};

struct MathQuat4f {
    float c[4];
};

struct AABB {
    Vec4Ex min;
    Vec4Ex max;

    void FromRenderBoundsBox(Vec4Ex origin, Vec4Ex e0, Vec4Ex e1, Vec4Ex e2);
    void FromRenderBoundsBoxPtr(const RenderBoundsBox *box);
    void Union(const AABB *a, const AABB *b);
};

struct QuantizedBoundsBox16 {
    uint8_t data[0x20];
};

struct FrustumCuller {
    uint8_t  polyhedron[0x84];
    float    soa_vertices[60];
    uint32_t padded_vertex_count;

    bool     TestRenderBoundsBox(Vec4Ex origin, Vec4Ex e0, Vec4Ex e1, Vec4Ex e2) const;
    bool     TestRenderBoundsBoxPtr(const RenderBoundsBox *box) const;
    uint8_t  TestQuantizedBoundsBox16(const QuantizedBoundsBox16 *box) const;
    void     BuildLeafMask(const QuantizedBoundsBox16 *nodes, uint32_t model_count, uint8_t *output_mask, uint32_t flag);
};

struct FrameArena {
    uint8_t *base;
    uint32_t size;
    uint32_t low_cursor;
    uint8_t  in_use_flag;
    uint8_t  pad_0d[3];
    uint32_t high_cursor;
};

struct GraphicsRangeNode {
    int32_t prev_addr; // +0x00
    int32_t next_addr; // +0x04
    int32_t prev_free; // +0x08
    int32_t next_free; // +0x0C
};

struct PointerFreeList {
    uint32_t          capacity;   // +0x00
    void            **free_head;  // +0x04
    void            **slots_base; // +0x08
    volatile uint32_t used_count; // +0x0C
};

struct GraphicsRangePool {
    uint32_t           arena_base;        // +0x00
    uint32_t           max_nodes;         // +0x04
    PointerFreeList    slot_freelist;     // +0x08..+0x17
    uint32_t           total_bytes;       // +0x18
    uint32_t           used_bytes;        // +0x1C
    int32_t            head_sentinel_idx; // +0x20
    int32_t            tail_sentinel_idx; // +0x24
    GraphicsRangeNode *links;             // +0x28

    int32_t FindFirstFit(uint32_t size, uint32_t alignment);
    int32_t AcquireNode(int32_t prev_node_idx, uint32_t split_addr);
};

struct GraphicsPoolSlot {
    GraphicsRangePool sys_pool;       // +0x00..+0x2B
    GraphicsRangePool gpu_pool;       // +0x2C..+0x57
    uint32_t          sys_slot_bytes; // +0x58
    uint32_t          gpu_slot_bytes; // +0x5C
};

struct GraphicsPoolSet {
    GraphicsPoolSlot *slots;        // +0x00
    uint32_t          slot_count;   // +0x04
    uint8_t           pad_08[0x54]; // +0x08..+0x5B
};

struct ResourceObjectPoolOwner {
    uint8_t          pad_00[0x0C];    // +0x00..+0x0B
    GraphicsPoolSet  pool_sets[21];   // +0x0C..+0x797 (21 * 0x5C = 0x78C)
    uint8_t          pad_798[0x20B0]; // +0x798..+0x2847
    PointerFreeList *aux_handle_pool; // +0x2848

    void SelectActivePool(int32_t set_index, uint8_t flag, uint32_t slot_index, uint32_t arg4);
    void LocateHandle(void * const *handle_addr, uint32_t *out_set, uint32_t *out_slot, uint32_t *out_lane);
    void **AcquireAuxHandle(void *ptr, void *unused_owner);
    void ReleaseAuxHandle(void **handle);
};

struct RenderViewTable {
    uint32_t FindMatrixHandle(ShaderViewId view_id, int index);
};

// External engine helpers
extern "C" {
    void __cdecl Vec4_BitwiseSelect(Vec4u *out, const Vec4u *mask, const Vec4u *a, const Vec4u *b);
    void __stdcall ShiftHierarchy_PrefilterLeafMask(const QuantizedBoundsBox16 *nodes, uint32_t model_count, uint8_t *output_mask, uint32_t flag);
    float __cdecl Math_Atan2Approx(float y, float x);
}

float __cdecl Math_FastSin(float angle);
int16_t * __cdecl PackedInt16Vec8_ClampAndStore(
    int16_t *out,
    int32_t v0, int32_t v1, int32_t v2, int32_t v3,
    int32_t v4, int32_t v5, int32_t v6, int32_t v7);
float __cdecl Mat4_DeterminantUpper3x3(const Mat44Ex *mat);
float __cdecl FastMath_Exp(float x);
uint32_t __cdecl Math_IntersectRayCircle2D(
    const Vec2f *origin, const Vec2f *dir, float radius_sq, float *out_t0, float *out_t1);
uint32_t __cdecl Quat_PackSmallestThree32(MathQuat4f q);

// External globals
extern uint32_t g_FastRandState;
extern uint32_t g_FastRandFloatExpMask;
extern uint32_t g_FastRandFloatMantissaMask;
extern uint32_t g_Crc32LookupTable[256];
extern uint8_t  g_RenderStateStack_LayerA[12];
extern uint8_t  g_RenderStateStack_LayerB[12];
extern int32_t  g_RenderStateStack_DepthA;
extern int32_t  g_RenderStateStack_DepthB;
extern int32_t  g_GraphicsPoolStack_PoolIds[10];
extern uint32_t g_GraphicsPoolStack_SlotIndices[10];
extern int32_t  g_GraphicsPoolStack_Depth;
extern ResourceObjectPoolOwner g_ResourceObjectPoolOwner;
extern ResourceManager g_ResourceManager;
extern FrameArena *g_FrameArenaCurrent;
extern ShaderParamAllocator g_FrameArenaAllocatorSingleton;
extern RenderViewTable g_RenderViewTable;

#define DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(cond, name) typedef char dsf_renderer_math_params_sa_##name[(cond) ? 1 : -1]
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(sizeof(Mat44Ex) == 0x40, Mat44Ex_size);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(Mat44Ex, row0) == 0, Mat44Ex_row0);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(Mat44Ex, row1) == 0x10, Mat44Ex_row1);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(Mat44Ex, row2) == 0x20, Mat44Ex_row2);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(Mat44Ex, row3) == 0x30, Mat44Ex_row3);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(sizeof(RenderBoundsBox) == 0x40, RenderBoundsBox_size);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(RenderBoundsBox, origin) == 0, RenderBoundsBox_origin);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(RenderBoundsBox, axis_extents) == 0x10, RenderBoundsBox_axis_extents);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(sizeof(AABB) == 0x20, AABB_size);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(AABB, min) == 0, AABB_min);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(AABB, max) == 0x10, AABB_max);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(sizeof(FrustumCuller) == 0x178, FrustumCuller_size);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(FrustumCuller, polyhedron) == 0, FrustumCuller_polyhedron);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(FrustumCuller, soa_vertices) == 0x84, FrustumCuller_soa_vertices);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(FrustumCuller, padded_vertex_count) == 0x174, FrustumCuller_padded_vertex_count);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(sizeof(FrameArena) == 0x14, FrameArena_size);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(FrameArena, base) == 0, FrameArena_base);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(FrameArena, size) == 4, FrameArena_size_field);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(FrameArena, low_cursor) == 8, FrameArena_low_cursor);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(FrameArena, in_use_flag) == 0xC, FrameArena_in_use_flag);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(FrameArena, high_cursor) == 0x10, FrameArena_high_cursor);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(sizeof(MathQuat4f) == 0x10, MathQuat4f_size);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(MathQuat4f, c) == 0x00, MathQuat4f_c);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(sizeof(GraphicsRangeNode) == 0x10, GraphicsRangeNode_size);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(sizeof(PointerFreeList) == 0x10, PointerFreeList_size);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(PointerFreeList, free_head) == 0x04, PointerFreeList_free_head);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(PointerFreeList, slots_base) == 0x08, PointerFreeList_slots_base);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(PointerFreeList, used_count) == 0x0C, PointerFreeList_used_count);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(sizeof(GraphicsRangePool) == 0x2C, GraphicsRangePool_size);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(GraphicsRangePool, slot_freelist) == 0x08, GraphicsRangePool_slot_freelist);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(GraphicsRangePool, head_sentinel_idx) == 0x20, GraphicsRangePool_head_sentinel_idx);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(GraphicsRangePool, tail_sentinel_idx) == 0x24, GraphicsRangePool_tail_sentinel_idx);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(GraphicsRangePool, links) == 0x28, GraphicsRangePool_links);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(sizeof(GraphicsPoolSlot) == 0x60, GraphicsPoolSlot_size);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(GraphicsPoolSlot, sys_pool) == 0x00, GraphicsPoolSlot_sys_pool);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(GraphicsPoolSlot, gpu_pool) == 0x2C, GraphicsPoolSlot_gpu_pool);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(sizeof(GraphicsPoolSet) == 0x5C, GraphicsPoolSet_size);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(sizeof(ResourceObjectPoolOwner) == 0x284C, ResourceObjectPoolOwner_size);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(ResourceObjectPoolOwner, pool_sets) == 0x0C, ResourceObjectPoolOwner_pool_sets);
DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT(offsetof(ResourceObjectPoolOwner, aux_handle_pool) == 0x2848, ResourceObjectPoolOwner_aux_handle_pool);
#undef DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT

#endif // RENDERER_MATH_PARAMS_H
