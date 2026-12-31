#ifndef DSF_RENDER_SHADER_PARAM_BLOCK_H
#define DSF_RENDER_SHADER_PARAM_BLOCK_H

#include "common/dsf_base.h"

struct Mat44Ex;
struct Vec4Ex;

struct ShaderParamAllocator {
    virtual void Free(void *ptr);
    virtual void *Alloc(uint32_t size, uint32_t align);
};

#include "render/ShaderParamKey.h"

struct ShaderParamValue {
    union {
        struct {
            uint32_t d0;
            uint32_t d1;
        };
        bool     boolean;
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

    void AddBool(const uint32_t *param_id, bool value);
    void AddScalar(const uint32_t *param_id, float value);
    void UnregisterTextureRefs();
    void AddMatrixPtr(const uint32_t *param_id, const Mat44Ex *mat);
    void AddMatrixCopy(const uint32_t *param_id, const Mat44Ex *mat);
    void AddMatrixArrayCopy(const uint32_t *param_id, const Mat44Ex *mats, int count);
    void AddNamedMatrixCopy(const uint32_t *param_id, int index, ShaderViewId view_id, const Mat44Ex *mat);
    void AddNamedMatrixArrayCopy(const uint32_t *param_id, int index, ShaderViewId view_id, const Mat44Ex *mats, int count);
    void AddNamedVec4Copy(const uint32_t *param_id, int index, ShaderViewId view_id, Vec4Ex vec);

    void     AddVec4ArrayCopy(const uint32_t *param_id, const Vec4Ex *vecs, int32_t vec_count);
    void     AddFloatArrayCopy(const uint32_t *param_id, const float *values, int32_t val_count);
    uint32_t FindParamIndex(const uint32_t *param_id) const;
    void     DeepCopy(const ShaderParamBlock *src);
    void     AddTextureRef(const uint32_t *param_id, const uint64_t *tex_uid);
    void     AddSamplerState(const uint32_t *state_key, const uint32_t *stage_or_hash, uint32_t value);
    void     AddRenderState(const uint32_t *state_hash, uint32_t value);
};
DSF_LAYOUT_ASSERT(sizeof(ShaderParamBlock) == 0x24, shader_param_block_size);
DSF_LAYOUT_ASSERT(sizeof(ShaderParamKey) == 8, shader_param_key_size);
DSF_LAYOUT_ASSERT(__alignof(ShaderParamBlock) == 4, shader_param_block_align);
DSF_LAYOUT_ASSERT(offsetof(ShaderParamBlock, capacity) == 0x00, shader_param_block_capacity);
DSF_LAYOUT_ASSERT(offsetof(ShaderParamBlock, count) == 0x04, shader_param_block_count);
DSF_LAYOUT_ASSERT(offsetof(ShaderParamBlock, values_array) == 0x08, shader_param_block_values_array);
DSF_LAYOUT_ASSERT(offsetof(ShaderParamBlock, keys_array) == 0x0C, shader_param_block_keys_array);
DSF_LAYOUT_ASSERT(offsetof(ShaderParamBlock, aux_array) == 0x10, shader_param_block_aux_array);
DSF_LAYOUT_ASSERT(offsetof(ShaderParamBlock, field_14) == 0x14, shader_param_block_field_14);
DSF_LAYOUT_ASSERT(offsetof(ShaderParamBlock, field_18) == 0x18, shader_param_block_field_18);
DSF_LAYOUT_ASSERT(offsetof(ShaderParamBlock, field_1c) == 0x1C, shader_param_block_field_1c);
DSF_LAYOUT_ASSERT(offsetof(ShaderParamBlock, pad_1d) == 0x1D, shader_param_block_pad_1d);
DSF_LAYOUT_ASSERT(offsetof(ShaderParamBlock, allocator) == 0x20, shader_param_block_allocator);

static inline uint32_t AlignShaderSize(uint32_t bytes) {
    return (bytes + 15u) & ~15u;
}

template <typename T>
static inline T *AlignShaderArray(void *start) {
    return reinterpret_cast<T *>(AlignShaderSize(reinterpret_cast<uint32_t>(start)));
}

#define DSF_SHADER_PARAM_BLOCK_STATIC_ASSERT(cond, name) typedef char dsf_shader_param_block_sa_##name[(cond) ? 1 : -1]
DSF_SHADER_PARAM_BLOCK_STATIC_ASSERT(sizeof(ShaderParamBlock) == 0x24, ShaderParamBlock_size);
DSF_SHADER_PARAM_BLOCK_STATIC_ASSERT(offsetof(ShaderParamBlock, capacity) == 0, ShaderParamBlock_capacity);
DSF_SHADER_PARAM_BLOCK_STATIC_ASSERT(offsetof(ShaderParamBlock, count) == 4, ShaderParamBlock_count);
DSF_SHADER_PARAM_BLOCK_STATIC_ASSERT(offsetof(ShaderParamBlock, values_array) == 8, ShaderParamBlock_values_array);
DSF_SHADER_PARAM_BLOCK_STATIC_ASSERT(offsetof(ShaderParamBlock, allocator) == 0x20, ShaderParamBlock_allocator);
#undef DSF_SHADER_PARAM_BLOCK_STATIC_ASSERT

#endif // DSF_RENDER_SHADER_PARAM_BLOCK_H
