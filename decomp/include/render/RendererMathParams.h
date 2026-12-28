#ifndef RENDERER_MATH_PARAMS_H
#define RENDERER_MATH_PARAMS_H

#include "common/dsf_base.h"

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

struct ShaderParamAllocator {
    virtual void Free(void *ptr);
    virtual void *Alloc(uint32_t size, uint32_t align);
};

struct ShaderParamKey {
    uint32_t type;
    uint32_t id;
};

struct ShaderParamValue {
    union {
        struct {
            uint32_t d0;
            uint32_t d1;
        };
        float    scalar;      // type 2
        uint64_t texture_uid; // type 5
    };
    uint32_t d2;
    uint32_t d3;
};
DSF_LAYOUT_ASSERT(sizeof(ShaderParamValue) == 0x10, shader_param_value_size);

struct ShaderViewId {
    uint32_t id;
};

struct ShaderParamBlock {
    uint32_t              capacity;     // +0x00
    uint32_t              count;        // +0x04
    ShaderParamValue     *values_array; // +0x08
    ShaderParamKey       *keys_array;   // +0x0C
    void                 *aux_array;    // +0x10
    uint32_t              field_14;     // +0x14
    uint32_t              field_18;     // +0x18
    uint8_t               field_1c;     // +0x1C
    uint8_t               pad_1d[3];    // +0x1D
    ShaderParamAllocator *allocator;    // +0x20

    void AddScalar(const uint32_t *param_id, float value);
    void UnregisterTextureRefs();
    void AddMatrixPtr(const uint32_t *param_id, const Mat44Ex *mat);
    void AddMatrixCopy(const uint32_t *param_id, const Mat44Ex *mat);
    void AddMatrixArrayCopy(const uint32_t *param_id, const Mat44Ex *mats, int count);
    void AddNamedMatrixCopy(const uint32_t *param_id, int index, ShaderViewId view_id, const Mat44Ex *mat);
    void AddNamedMatrixArrayCopy(const uint32_t *param_id, int index, ShaderViewId view_id, const Mat44Ex *mats, int count);
    void AddNamedVec4Copy(const uint32_t *param_id, int index, ShaderViewId view_id, Vec4Ex vec);
};
DSF_LAYOUT_ASSERT(sizeof(ShaderParamBlock) == 0x24, shader_param_block_size);

static inline uint32_t AlignShaderSize(uint32_t bytes) {
    return (bytes + 15u) & ~15u;
}

template <typename T>
static inline T *AlignShaderArray(void *start) {
    return reinterpret_cast<T *>(AlignShaderSize(reinterpret_cast<uint32_t>(start)));
}

struct ResourceObjectPoolOwner {
    uint8_t pad[0x284C];

    void SelectActivePool(int32_t set_index, uint8_t flag, uint32_t slot_index, uint32_t arg4);
};

struct ResourceManager {
    uint8_t pad[0x10];

    void UnregisterRef(void *ref_ptr);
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

#endif // RENDERER_MATH_PARAMS_H
