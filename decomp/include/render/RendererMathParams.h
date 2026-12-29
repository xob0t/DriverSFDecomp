#ifndef RENDERER_MATH_PARAMS_H
#define RENDERER_MATH_PARAMS_H

#include "common/dsf_base.h"
#include "render/ResourceManagerService.h"
#include "render/ShaderParamBlock.h"

struct Vec2f {
    float x;
    float y;
};

struct Vec3f {
    float x;
    float y;
    float z;
};

struct Vec4u {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t w;
};

struct Vec4Ex {
    float x;
    float y;
    float z;
    float w;

    Vec4Ex SplatComponent(int idx) const;
    void QuatMultiply(Vec4Ex *out, const Vec4Ex *rhs) const;
};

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

struct AABB {
    Vec4Ex min;
    Vec4Ex max;

    void FromRenderBoundsBox(Vec4Ex origin, Vec4Ex e0, Vec4Ex e1, Vec4Ex e2);
    void FromRenderBoundsBoxPtr(const RenderBoundsBox *box);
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

struct ResourceObjectPoolOwner {
    uint8_t pad[0x284C];

    void SelectActivePool(int32_t set_index, uint8_t flag, uint32_t slot_index, uint32_t arg4);
};

struct RenderViewTable {
    uint32_t FindMatrixHandle(ShaderViewId view_id, int index);
};

// External engine helpers
extern "C" {
    void __cdecl Vec4_BitwiseSelect(Vec4u *out, const Vec4u *mask, const Vec4u *a, const Vec4u *b);
    void __stdcall ShiftHierarchy_PrefilterLeafMask(const QuantizedBoundsBox16 *nodes, uint32_t model_count, uint8_t *output_mask, uint32_t flag);
    float __cdecl Math_FastSin(float angle);
    float __cdecl Math_Atan2Approx(float y, float x);
}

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
#undef DSF_RENDERER_MATH_PARAMS_STATIC_ASSERT

#endif // RENDERER_MATH_PARAMS_H
