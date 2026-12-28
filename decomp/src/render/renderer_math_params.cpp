#include "render/RendererMathParams.h"
#include <math.h>
#include <string.h>

static inline Vec4Ex Vec4_Sub(const Vec4Ex &a, const Vec4Ex &b) {
    Vec4Ex r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    r.w = a.w - b.w;
    return r;
}

static inline Vec4Ex Vec4_Mul(const Vec4Ex &a, const Vec4Ex &b) {
    Vec4Ex r;
    r.x = a.x * b.x;
    r.y = a.y * b.y;
    r.z = a.z * b.z;
    r.w = a.w * b.w;
    return r;
}

static inline Vec4Ex Vec4_Rsqrt(const Vec4Ex &v) {
    Vec4Ex r;
    r.x = 1.0f / sqrtf(v.x);
    r.y = 1.0f / sqrtf(v.y);
    r.z = 1.0f / sqrtf(v.z);
    r.w = 1.0f / sqrtf(v.w);
    return r;
}

static inline Vec4Ex Vec4_Dot3Vec(const Vec4Ex &a, const Vec4Ex &b) {
    float d = a.x * b.x + a.y * b.y + a.z * b.z;
    Vec4Ex r;
    r.x = d;
    r.y = d;
    r.z = d;
    r.w = d;
    return r;
}

// FUNCTION: DRIVER 0x00BA13B0
void RenderBoundsBox::TransformByMatrix(const Mat44Ex *mat) {
    origin = mat->TransformVec4(origin);
    axis_extents[0] = mat->TransformVec4(axis_extents[0]);
    axis_extents[1] = mat->TransformVec4(axis_extents[1]);
    axis_extents[2] = mat->TransformVec4(axis_extents[2]);
}

// FUNCTION: DRIVER 0x00BA1460
bool RenderBoundsBox::ContainsPointAxisAligned(const Vec4Ex *pt) const {
    Vec4Ex d = Vec4_Sub(*pt, origin);
    if (d.x >= 0.0f && d.x <= axis_extents[0].x &&
        d.y >= 0.0f && d.y <= axis_extents[1].y &&
        d.z >= 0.0f && d.z <= axis_extents[2].SplatComponent(2).x) {
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x00BA1FD0
void Vec4_CopySign(Vec4u *out, const Vec4u *mag, const Vec4u *sign) {
    Vec4u a = *mag;
    Vec4u b = *sign;
    Vec4u mask;
    mask.x = 0x80000000u;
    mask.y = 0x80000000u;
    mask.z = 0x80000000u;
    mask.w = 0x80000000u;
    Vec4u res;
    Vec4_BitwiseSelect(&res, &mask, &a, &b);
    *out = res;
}

// FUNCTION: DRIVER 0x00BA4580
void AABB::FromRenderBoundsBoxPtr(const RenderBoundsBox *box) {
    FromRenderBoundsBox(box->origin, box->axis_extents[0], box->axis_extents[1], box->axis_extents[2]);
}

// FUNCTION: DRIVER 0x00BA5E90
bool FrustumCuller::TestRenderBoundsBoxPtr(const RenderBoundsBox *box) const {
    if (padded_vertex_count == 0) {
        return true;
    }
    return TestRenderBoundsBox(box->origin, box->axis_extents[0], box->axis_extents[1], box->axis_extents[2]);
}

// FUNCTION: DRIVER 0x00BA60C0
void FrustumCuller::BuildLeafMask(const QuantizedBoundsBox16 *nodes, uint32_t model_count, uint8_t *output_mask, uint32_t flag) {
    ShiftHierarchy_PrefilterLeafMask(nodes, model_count, output_mask, flag);
    for (uint32_t i = 0; i < model_count; ++i) {
        if (output_mask[i] != 0) {
            output_mask[i] = TestQuantizedBoundsBox16(&nodes[i]);
        }
    }
}

// FUNCTION: DRIVER 0x00BA6B50
void WorldSectorPool_DebugHookA() {
}

// FUNCTION: DRIVER 0x00BA6B60
void WorldSectorPool_DebugHookB() {
}

// FUNCTION: DRIVER 0x00BA6B70
bool GeometryDebug_ReturnFalse() {
    return false;
}

// FUNCTION: DRIVER 0x00BA6B80
void WorldSectorPool_DebugHookC() {
}

// FUNCTION: DRIVER 0x00BA6BA0
float FastRand_NextFloat01() {
    g_FastRandState = g_FastRandState * 0x19660Du + 0x3C6EF35Fu;
    uint32_t bits = (g_FastRandState & g_FastRandFloatMantissaMask) | g_FastRandFloatExpMask;
    float value;
    memcpy(&value, &bits, sizeof(value));
    return value - 1.0f;
}

// FUNCTION: DRIVER 0x00BA6D40
float Math_LerpFloat(float a, float b, float t) {
    return (1.0f - t) * a + b * t;
}

// FUNCTION: DRIVER 0x00BA6D60
float Math_LerpAngleRadians(float a, float b, float t) {
    if (b - a > 3.1415927f) {
        a += 6.2831855f;
    } else if (a - b > 3.1415927f) {
        b += 6.2831855f;
    }
    return (1.0f - t) * a + b * t;
}

// FUNCTION: DRIVER 0x00BA6DE0
uint32_t Hash_ComputeCrc32(const uint8_t *data, uint32_t len, uint32_t crc) {
    uint32_t h = *reinterpret_cast<const volatile uint32_t *>(&crc);
    const uint8_t *p = *reinterpret_cast<const uint8_t * const volatile *>(&data);
    while (len > 0) {
        h = (h >> 8) ^ g_Crc32LookupTable[*p ^ static_cast<uint8_t>(h)];
        ++p;
        --len;
    }
    return h;
}

// FUNCTION: DRIVER 0x00BA6E10
uint32_t Hash_ComputeCrc32Folded16(const uint8_t *data, uint32_t len, uint32_t crc) {
    uint32_t h = *reinterpret_cast<const volatile uint32_t *>(&crc);
    const uint8_t *p = *reinterpret_cast<const uint8_t * const volatile *>(&data);
    while (len > 0) {
        h = (h >> 8) ^ g_Crc32LookupTable[*p ^ static_cast<uint8_t>(h)];
        ++p;
        --len;
    }
    return (h >> 16) ^ h;
}

// FUNCTION: DRIVER 0x00BA6FE0
uint32_t Vec3_Pack10_10_10(const Vec3f *v) {
    const volatile Vec3f *vf = v;
    float x = vf->x;
    float y = vf->y;
    float z = vf->z;
    float fx = x * 511.0f;
    float fy = y * 511.0f;
    float fz = z * 511.0f;
    uint32_t ix = static_cast<uint32_t>(static_cast<int>(fx + 511.0f)) & 0x3FF;
    uint32_t iy = static_cast<uint32_t>(static_cast<int>(fy + 511.0f)) & 0x3FF;
    uint32_t iz = static_cast<uint32_t>(static_cast<int>(fz + 511.0f)) & 0x3FF;
    return iz | ((ix << 10) | iy) << 10;
}

// FUNCTION: DRIVER 0x00BA7080
void Quat_FromRotationY(Vec4Ex *out, float angle) {
    float half = angle * 0.5f;
    Vec4Ex q;
    q.x = 0.0f;
    q.y = Math_FastSin(half);
    q.z = 0.0f;
    q.w = Math_FastSin(half + 1.5707964f);
    *out = q;
}

// FUNCTION: DRIVER 0x00BA7100
__declspec(noinline)
void Quat_FromYawPitch(Vec4Ex *out, float yaw, float pitch) {
    float halfP = pitch * 0.5f;
    float halfY = yaw * 0.5f;
    float sp = Math_FastSin(halfP);
    float cp = Math_FastSin(halfP + 1.5707964f);
    float sy = Math_FastSin(halfY);
    float cy = Math_FastSin(halfY + 1.5707964f);
    Vec4Ex q;
    q.x = cy * sp;
    q.y = sy * cp;
    q.z = -(sy * sp);
    q.w = cp * cy;
    *out = q;
}

// FUNCTION: DRIVER 0x00BA74D0
bool Vec2_AreParallel(const Vec2f *a, const Vec2f *b) {
    if (fabsf(b->y * a->x - a->y * b->x) > 1e-5f) {
        return false;
    }
    return true;
}

// FUNCTION: DRIVER 0x00BA75A0
void Plane_Normalize(Vec4Ex *out, const Vec4Ex *in) {
    Vec4Ex lenSq = Vec4_Dot3Vec(*in, *in);
    Vec4Ex invLen = Vec4_Rsqrt(lenSq);
    *out = Vec4_Mul(*in, invLen);
}

// FUNCTION: DRIVER 0x00BA7640
Mat44Ex Mat4_BuildPerspectiveFovX(float nearZ, float farZ, float fovX, float aspect) {
    float s = Math_FastSin(fovX * 0.5f);
    float c = Math_FastSin(fovX * 0.5f + 1.5707964f);
    float cot = 1.0f / (s / c);
    return Mat44Ex(
        cot, 0.0f, 0.0f, 0.0f,
        0.0f, cot * aspect, 0.0f, 0.0f,
        0.0f, 0.0f, farZ / (nearZ - farZ), (nearZ * farZ) / (nearZ - farZ),
        0.0f, 0.0f, -1.0f, 0.0f);
}

// FUNCTION: DRIVER 0x00BA7720
Mat44Ex Mat4_BuildPerspectiveFovY(float nearZ, float farZ, float fovY, float aspect) {
    float s = Math_FastSin(fovY * 0.5f);
    float c = Math_FastSin(fovY * 0.5f + 1.5707964f);
    float cot = 1.0f / (s / c);
    return Mat44Ex(
        cot / aspect, 0.0f, 0.0f, 0.0f,
        0.0f, cot, 0.0f, 0.0f,
        0.0f, 0.0f, farZ / (nearZ - farZ), (nearZ * farZ) / (nearZ - farZ),
        0.0f, 0.0f, -1.0f, 0.0f);
}

// FUNCTION: DRIVER 0x00BA7800
Mat44Ex Mat4_BuildPerspectiveWidthHeight(float nearZ, float farZ, float width, float height) {
    float q = farZ / (nearZ - farZ);
    return Mat44Ex(
        nearZ / width, 0.0f, 0.0f, 0.0f,
        0.0f, nearZ / height, 0.0f, 0.0f,
        0.0f, 0.0f, q, q * nearZ,
        0.0f, 0.0f, -1.0f, 0.0f);
}

// FUNCTION: DRIVER 0x00BA78A0
Mat44Ex Mat4_BuildOrthoRH(float width, float height, float nearZ, float farZ) {
    float invRange = 1.0f / (nearZ - farZ);
    return Mat44Ex(
        2.0f / width, 0.0f, 0.0f, 0.0f,
        0.0f, 2.0f / height, 0.0f, 0.0f,
        0.0f, 0.0f, invRange, invRange * nearZ,
        0.0f, 0.0f, 0.0f, 1.0f);
}

// FUNCTION: DRIVER 0x00BA8B80
void Vec3_Unpack10_10_10(Vec4Ex *out, uint32_t packed) {
    float x = static_cast<float>(((packed >> 20) & 0x3FF) - 0x1FFu);
    float y = static_cast<float>(((packed >> 10) & 0x3FF) - 0x1FFu);
    float z = static_cast<float>((packed & 0x3FF) - 0x1FFu);
    Vec4Ex tmp;
    tmp.x = x * 0.0019569471f;
    tmp.y = y * 0.0019569471f;
    tmp.z = z * 0.0019569471f;
    tmp.w = 0.0f;
    *out = tmp;
}

// FUNCTION: DRIVER 0x00BA8E50
Vec4Ex *Quat_FromYawPitchRoll(Vec4Ex *out, float yaw, float pitch, float roll) {
    float halfR = roll * 0.5f;
    Vec4Ex q;
    q.x = 0.0f;
    q.y = 0.0f;
    q.z = Math_FastSin(halfR);
    q.w = Math_FastSin(halfR + 1.5707964f);
    Vec4Ex qRoll = q;
    Quat_FromYawPitch(&q, yaw, pitch);
    q.QuatMultiply(out, &qRoll);
    return out;
}

// FUNCTION: DRIVER 0x00BA9560
uint8_t RenderStateStack_GetTopLayerA() {
    return g_RenderStateStack_LayerA[g_RenderStateStack_DepthA - 1];
}

// FUNCTION: DRIVER 0x00BA9570
uint8_t RenderStateStack_GetTopLayerB() {
    return g_RenderStateStack_LayerB[g_RenderStateStack_DepthB - 1];
}

// FUNCTION: DRIVER 0x00BA95A0
void RenderStateStack_PushLayerA(uint8_t val) {
    g_RenderStateStack_LayerA[g_RenderStateStack_DepthA] = val;
    g_RenderStateStack_DepthA += 1;
}

// FUNCTION: DRIVER 0x00BA95C0
void RenderStateStack_PushLayerB(uint8_t val) {
    g_RenderStateStack_LayerB[g_RenderStateStack_DepthB] = val;
    g_RenderStateStack_DepthB += 1;
}

// FUNCTION: DRIVER 0x00BA9600
void GraphicsPoolStack_Push(int32_t pool_id, uint8_t flag, uint32_t slot_index, uint32_t arg4) {
    g_GraphicsPoolStack_PoolIds[g_GraphicsPoolStack_Depth] = pool_id;
    g_GraphicsPoolStack_SlotIndices[g_GraphicsPoolStack_Depth] = slot_index;
    g_GraphicsPoolStack_Depth += 1;
    g_ResourceObjectPoolOwner.SelectActivePool(pool_id, flag, slot_index, arg4);
}

// FUNCTION: DRIVER 0x00BA9640
void RenderStateStack_PopLayerA() {
    g_RenderStateStack_DepthA -= 1;
}

// FUNCTION: DRIVER 0x00BA9650
void RenderStateStack_PopLayerB() {
    g_RenderStateStack_DepthB -= 1;
}

// FUNCTION: DRIVER 0x00BA9670
void GraphicsPoolStack_Pop() {
    g_GraphicsPoolStack_Depth -= 1;
    if (g_GraphicsPoolStack_Depth == 0) {
        g_ResourceObjectPoolOwner.SelectActivePool(-1, 0, 0, 0);
        return;
    }
    g_ResourceObjectPoolOwner.SelectActivePool(
        g_GraphicsPoolStack_PoolIds[g_GraphicsPoolStack_Depth - 1],
        0,
        g_GraphicsPoolStack_SlotIndices[g_GraphicsPoolStack_Depth - 1],
        0);
}

// FUNCTION: DRIVER 0x00BA96B0
ShaderParamBlock *ShaderParamBlock_AllocFromFrameArena_00BA96B0(uint32_t capacity) {
    uint32_t valuesSize = capacity * sizeof(ShaderParamValue);
    uint32_t alignedValues = AlignShaderSize(AlignShaderSize(sizeof(ShaderParamBlock)) + valuesSize);
    uint32_t totalSize = AlignShaderSize(alignedValues + capacity * sizeof(ShaderParamKey));
    uint32_t newCursor = (g_FrameArenaCurrent->high_cursor - totalSize) & ~0xFu;
    ShaderParamBlock *block = reinterpret_cast<ShaderParamBlock *>(g_FrameArenaCurrent->base + newCursor);
    (*reinterpret_cast<FrameArena * const volatile *>(&g_FrameArenaCurrent))->high_cursor = newCursor;
    ShaderParamValue *values = AlignShaderArray<ShaderParamValue>(block + 1);
    block->values_array = values;
    block->capacity = capacity;
    block->count = 0;
    block->field_14 = 0;
    block->field_1c = 0;
    block->field_18 = 0;
    block->aux_array = 0;
    block->allocator = &g_FrameArenaAllocatorSingleton;
    block->keys_array = AlignShaderArray<ShaderParamKey>(values + capacity);
    return block;
}

// FUNCTION: DRIVER 0x00BA9760
void ShaderParamBlock::AddScalar(const uint32_t *param_id, float value) {
    values_array[count].scalar = value;
    keys_array[count].type = 2;
    keys_array[count].id = *param_id;
    count += 1;
}

// FUNCTION: DRIVER 0x00BA97A0
void ShaderParamBlock::UnregisterTextureRefs() {
    for (uint32_t i = 0; i < count; ++i) {
        if (keys_array[i].type == 5) {
            g_ResourceManager.UnregisterRef(&values_array[i]);
        }
    }
}

// FUNCTION: DRIVER 0x00BA9870
void ShaderParamBlock::AddMatrixPtr(const uint32_t *param_id, const Mat44Ex *mat) {
    values_array[count].d0 = reinterpret_cast<uint32_t>(mat);
    values_array[count].d1 = 1;
    values_array[count].d2 = 0x40;
    keys_array[count].type = 8;
    keys_array[count].id = *param_id;
    count += 1;
}

// FUNCTION: DRIVER 0x00BA98D0
void ShaderParamBlock::AddMatrixCopy(const uint32_t *param_id, const Mat44Ex *mat) {
    Mat44Ex *dst = static_cast<Mat44Ex *>(allocator->Alloc(sizeof(Mat44Ex), 16));
    *dst = *mat;
    values_array[count].d0 = reinterpret_cast<uint32_t>(dst);
    values_array[count].d1 = 1;
    values_array[count].d2 = sizeof(Mat44Ex);
    keys_array[count].type = 8;
    keys_array[count].id = *param_id;
    count += 1;
}

// FUNCTION: DRIVER 0x00BA9950
void ShaderParamBlock::AddMatrixArrayCopy(const uint32_t *param_id, const Mat44Ex *mats, int mat_count) {
    uint32_t byteSize = static_cast<uint32_t>(mat_count) * sizeof(Mat44Ex);
    Mat44Ex *dst = static_cast<Mat44Ex *>(allocator->Alloc(byteSize, 16));
    for (int i = 0; i < mat_count; ++i) {
        dst[i] = mats[i];
    }
    values_array[count].d0 = reinterpret_cast<uint32_t>(dst);
    values_array[count].d1 = static_cast<uint32_t>(mat_count);
    values_array[count].d2 = byteSize;
    keys_array[count].type = 10;
    keys_array[count].id = *param_id;
    count += 1;
}

// FUNCTION: DRIVER 0x00BA99F0
void ShaderParamBlock::AddNamedMatrixCopy(const uint32_t *param_id, int index, ShaderViewId view_id, const Mat44Ex *mat) {
    uint32_t handle = g_RenderViewTable.FindMatrixHandle(view_id, index);
    Mat44Ex *dst = static_cast<Mat44Ex *>(allocator->Alloc(sizeof(Mat44Ex), 16));
    *dst = *mat;
    values_array[count].d0 = handle;
    values_array[count].d1 = reinterpret_cast<uint32_t>(dst);
    values_array[count].d2 = 1;
    values_array[count].d3 = sizeof(Mat44Ex);
    keys_array[count].type = 9;
    keys_array[count].id = *param_id;
    count += 1;
}

// FUNCTION: DRIVER 0x00BA9A90 SIZE 0xCF
void ShaderParamBlock::AddNamedMatrixArrayCopy(const uint32_t *param_id, int index, ShaderViewId view_id, const Mat44Ex *mats, int mat_count) {
    uint32_t handle = g_RenderViewTable.FindMatrixHandle(view_id, index);
    uint32_t byteSize = static_cast<uint32_t>(mat_count) * sizeof(Mat44Ex);
    Mat44Ex *dst = static_cast<Mat44Ex *>(allocator->Alloc(byteSize, 16));
    for (int i = 0; i < mat_count; ++i) {
        dst[i] = mats[i];
    }
    values_array[count].d0 = handle;
    values_array[count].d1 = reinterpret_cast<uint32_t>(dst);
    values_array[count].d2 = static_cast<uint32_t>(mat_count);
    values_array[count].d3 = byteSize;
    keys_array[count].type = 11;
    keys_array[count].id = *param_id;
    count += 1;
}

// FUNCTION: DRIVER 0x00BA9B60
void ShaderParamBlock::AddNamedVec4Copy(const uint32_t *param_id, int index, ShaderViewId view_id, Vec4Ex vec) {
    uint32_t handle = g_RenderViewTable.FindMatrixHandle(view_id, index);
    Vec4Ex *dst = static_cast<Vec4Ex *>(allocator->Alloc(sizeof(Vec4Ex), 16));
    *dst = vec;
    values_array[count].d0 = handle;
    values_array[count].d1 = reinterpret_cast<uint32_t>(dst);
    values_array[count].d2 = 1;
    values_array[count].d3 = sizeof(Vec4Ex);
    keys_array[count].type = 4;
    keys_array[count].id = *param_id;
    count += 1;
}
