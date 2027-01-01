#include "render/PlaneSet6.h"
#include "render/RendererMathParams.h"
#include "world/WorldLightmap.h"
#include <new>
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
    block = new (block) ShaderParamBlock;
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
            g_ResourceManager.UnregisterRef(static_cast<void *>(&values_array[i]));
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

// ============================================================================
// Render Math Leaves (000F07E7)
// ============================================================================

static __forceinline int32_t ClampToInt16(int32_t v) {
    int32_t r = (v > 32767) ? 32767 : v;
    return (r < -32768) ? -32768 : r;
}

// FUNCTION: DRIVER 0x00BA1EA0
int16_t * __cdecl PackedInt16Vec8_ClampAndStore(
    int16_t *out,
    int32_t v0, int32_t v1, int32_t v2, int32_t v3,
    int32_t v4, int32_t v5, int32_t v6, int32_t v7)
{
    out[0] = static_cast<int16_t>(ClampToInt16(v0));
    out[1] = static_cast<int16_t>(ClampToInt16(v1));
    out[2] = static_cast<int16_t>(ClampToInt16(v2));
    out[3] = static_cast<int16_t>(ClampToInt16(v3));
    out[4] = static_cast<int16_t>(ClampToInt16(v4));
    out[5] = static_cast<int16_t>(ClampToInt16(v5));
    out[6] = static_cast<int16_t>(ClampToInt16(v6));
    out[7] = static_cast<int16_t>(ClampToInt16(v7));
    return out;
}

static __forceinline Vec4Ex Vec4Ex_Min(const Vec4Ex &a, const Vec4Ex &b) {
    Vec4Ex r;
    r.x = (a.x < b.x) ? a.x : b.x;
    r.y = (a.y < b.y) ? a.y : b.y;
    r.z = (a.z < b.z) ? a.z : b.z;
    r.w = (a.w < b.w) ? a.w : b.w;
    return r;
}

static __forceinline Vec4Ex Vec4Ex_Max(const Vec4Ex &a, const Vec4Ex &b) {
    Vec4Ex r;
    r.x = (a.x > b.x) ? a.x : b.x;
    r.y = (a.y > b.y) ? a.y : b.y;
    r.z = (a.z > b.z) ? a.z : b.z;
    r.w = (a.w > b.w) ? a.w : b.w;
    return r;
}

// FUNCTION: DRIVER 0x00BA4780
void AABB::Union(const AABB *a, const AABB *b) {
    min = Vec4Ex_Min(a->min, b->min);
    max = Vec4Ex_Max(a->max, b->max);
}

static __forceinline Vec4Ex V4_Make(float x, float y, float z, float w) {
    Vec4Ex r;
    r.x = x;
    r.y = y;
    r.z = z;
    r.w = w;
    return r;
}

static __forceinline Vec4Ex V4_YZX(const Vec4Ex &v) {
    return V4_Make(v.y, v.z, v.x, v.w);
}

static __forceinline Vec4Ex V4_Mul(const Vec4Ex &a, const Vec4Ex &b) {
    return V4_Make(a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w);
}

static __forceinline Vec4Ex V4_Nmsub(const Vec4Ex &a, const Vec4Ex &b, const Vec4Ex &c) {
    return V4_Make(
        -(a.x * b.x - c.x),
        -(a.y * b.y - c.y),
        -(a.z * b.z - c.z),
        -(a.w * b.w - c.w));
}

static __forceinline Vec4Ex V4_Cross3(const Vec4Ex &a, const Vec4Ex &b) {
    Vec4Ex a_yzx = V4_YZX(a);
    Vec4Ex b_yzx = V4_YZX(b);
    return V4_YZX(V4_Nmsub(b, a_yzx, V4_Mul(a, b_yzx)));
}

static __forceinline Vec4Ex V4_Dot3_xyz(const Vec4Ex &a, const Vec4Ex &b) {
    float d = a.x * b.x + a.y * b.y + a.z * b.z;
    return V4_Make(d, d, d, d);
}

// FUNCTION: DRIVER 0x00BA61E0
float __cdecl Mat4_DeterminantUpper3x3(const Mat44Ex *mat) {
    Vec4Ex c = V4_Cross3(mat->row1, mat->row2);
    return V4_Dot3_xyz(mat->row0, c).x;
}

// FUNCTION: DRIVER 0x00BA6BE0
float __cdecl FastMath_Exp(float x) {
    if (x < -0.75f) {
        return 1.0f / FastMath_Exp(-x);
    }
    if (x < 1.0f) {
        return ((((0.00833333283662796f * x + 0.0416666716337204f) * x + 0.16666670143604279f) * x + 0.5f) * x + 1.0f) * x + 1.0f;
    }
    if (x < 2.0f) {
        return FastMath_Exp(x - 1.0f) * 2.7182817459106445f;
    }
    if (x < 4.0f) {
        return FastMath_Exp(x - 2.0f) * 7.389056205749512f;
    }
    if (x < 8.0f) {
        return FastMath_Exp(x - 4.0f) * 54.598148345947266f;
    }
    if (x < 16.0f) {
        return FastMath_Exp(x - 8.0f) * 2980.9580078125f;
    }
    if (x < 32.0f) {
        return FastMath_Exp(x - 16.0f) * 8886111.0f;
    }
    if (x < 64.0f) {
        return FastMath_Exp(x - 32.0f) * 78962956959744.0f;
    }
    return FastMath_Exp(x - 64.0f) * 6.235148841753849e+27f;
}

// FUNCTION: DRIVER 0x00BA7290
uint32_t __cdecl Math_IntersectRayCircle2D(
    const Vec2f *origin, const Vec2f *dir, float radius_sq, float *out_t0, float *out_t1)
{
    float a = dir->x * dir->x + dir->y * dir->y;
    float b = (origin->x * dir->x + origin->y * dir->y) * 2.0f;
    float c = (origin->x * origin->x + origin->y * origin->y) - radius_sq;
    float disc = b * b - 4.0f * a * c;
    if (disc < 0.0f || fabsf(a) <= 0.0f) {
        return 0;
    }
    float inv2a = 1.0f / (2.0f * a);
    if (fabsf(disc) <= 1.0e-5f) {
        *out_t0 = -(b * inv2a);
        return 1;
    }
    float s = sqrtf(disc);
    *out_t0 = (s - b) * inv2a;
    *out_t1 = (-s - b) * inv2a;
    if (*out_t0 > *out_t1) {
        float tmp = *out_t0;
        *out_t0 = *out_t1;
        *out_t1 = tmp;
    }
    return 2;
}

static __forceinline float MinFloat(float a, float b) {
    return (a > b) ? b : a;
}

static __forceinline float MaxFloat(float a, float b) {
    return (a < b) ? b : a;
}

// FUNCTION: DRIVER 0x00BA8900
uint32_t __cdecl Quat_PackSmallestThree32(MathQuat4f q) {
    uint32_t max_idx = 0;
    for (uint32_t i = 1; i != 4; ++i) {
        if (fabsf(q.c[max_idx]) < fabsf(q.c[i])) {
            max_idx = i;
        }
    }
    if (q.c[max_idx] < 0.0f) {
        q.c[0] = -q.c[0];
        q.c[1] = -q.c[1];
        q.c[2] = -q.c[2];
        q.c[3] = -q.c[3];
    }
    uint32_t second_idx = (max_idx == 0) ? 1u : 0u;
    for (uint32_t i = 0; i != 4; ++i) {
        if (i != max_idx && fabsf(q.c[second_idx]) < fabsf(q.c[i])) {
            second_idx = i;
        }
    }
    float f10 = MaxFloat(
        MinFloat(static_cast<float>(static_cast<int32_t>(q.c[second_idx] * 723.3709716796875f + 511.0f)), 1023.0f),
        0.0f);
    uint32_t packed = ((((max_idx << 2) | second_idx) << 10) | static_cast<uint32_t>(f10)) << 18;
    uint32_t shift = 9;
    for (uint32_t i = 0; i != 4; ++i) {
        if (i != max_idx && i != second_idx) {
            float f9 = MaxFloat(
                MinFloat(static_cast<float>(static_cast<int32_t>(q.c[i] * 442.5390930175781f + 255.0f)), 511.0f),
                0.0f);
            packed |= (static_cast<uint32_t>(f9) << shift);
            shift = 0;
        }
    }
    return packed;
}

// ============================================================================
// GraphicsRangePool & ResourceObjectPoolOwner Leaves (000F07E7)
// ============================================================================

// FUNCTION: DRIVER 0x00BB4750 SIZE 0x72
int32_t GraphicsRangePool::FindFirstFit(uint32_t size, uint32_t alignment) {
    int32_t cur = links[head_sentinel_idx].next_free;
    while (cur != tail_sentinel_idx) {
        uint32_t end = reinterpret_cast<uint32_t>(slot_freelist.slots_base[links[cur].next_addr]);
        uint32_t aligned = (reinterpret_cast<uint32_t>(slot_freelist.slots_base[cur]) + alignment - 1u) & ~(alignment - 1u);
        if (end - aligned >= size && aligned < end) {
            return cur;
        }
        cur = links[cur].next_free;
    }
    return -1;
}

// FUNCTION: DRIVER 0x00BB47D0
int32_t GraphicsRangePool::AcquireNode(int32_t prev_node_idx, uint32_t split_addr) {
    int32_t next_addr = links[prev_node_idx].next_addr;
    int32_t next_free = links[prev_node_idx].next_free;
    void **slot = slot_freelist.free_head;
    slot_freelist.free_head = static_cast<void **>(*slot);
    *slot = reinterpret_cast<void *>(split_addr);
    ++slot_freelist.used_count;
    int32_t new_idx = static_cast<int32_t>(slot - slot_freelist.slots_base);
    links[prev_node_idx].next_addr = new_idx;
    links[prev_node_idx].next_free = new_idx;
    links[new_idx].prev_addr = prev_node_idx;
    links[new_idx].next_addr = next_addr;
    links[new_idx].prev_free = prev_node_idx;
    links[new_idx].next_free = next_free;
    links[next_addr].prev_addr = new_idx;
    links[next_free].prev_free = new_idx;
    return new_idx;
}

// FUNCTION: DRIVER 0x00BB4E30
void ResourceObjectPoolOwner::LocateHandle(
    void * const *handle_addr,
    uint32_t *out_set,
    uint32_t *out_slot,
    uint32_t *out_lane)
{
    *out_slot = 0xFFFFFFFFu;
    *out_lane = 0xFFFFFFFFu;
    for (uint32_t set_idx = 0; set_idx < 21u; ++set_idx) {
        for (uint32_t slot_idx = 0; slot_idx < pool_sets[set_idx].slot_count; ++slot_idx) {
            const GraphicsRangePool *lanes = &pool_sets[set_idx].slots[slot_idx].sys_pool;
            for (uint32_t lane_idx = 0; lane_idx < 2u; ++lane_idx) {
                const GraphicsRangePool &pool = lanes[lane_idx];
                if (handle_addr >= pool.slot_freelist.slots_base &&
                    (handle_addr - pool.slot_freelist.slots_base) < static_cast<int32_t>(pool.slot_freelist.capacity)) {
                    *out_set = set_idx;
                    *out_slot = slot_idx;
                    *out_lane = lane_idx;
                    return;
                }
            }
        }
    }
}

// FUNCTION: DRIVER 0x00BB4F40
void **ResourceObjectPoolOwner::AcquireAuxHandle(void *ptr, void *unused_owner) {
    (void)unused_owner;
    PointerFreeList *pool = aux_handle_pool;
    void **slot = pool->free_head;
    pool->free_head = static_cast<void **>(*slot);
    *slot = ptr;
    ++pool->used_count;
    return slot;
}

// FUNCTION: DRIVER 0x00BB4F60
void ResourceObjectPoolOwner::ReleaseAuxHandle(void **handle) {
    PointerFreeList *pool = aux_handle_pool;
    *handle = pool->free_head;
    --pool->used_count;
    pool->free_head = handle;
}

// FUNCTION: DRIVER 0x006A26E0
void PlaneSet6::Copy(PlaneSet6 *dst) const {
    dst->planes[0] = planes[0];
    dst->planes[1] = planes[1];
    dst->planes[2] = planes[2];
    dst->planes[3] = planes[3];
    dst->planes[4] = planes[4];
    dst->planes[5] = planes[5];
}

// FUNCTION: DRIVER 0x006A2D40
void __cdecl Vec4_Min(Vec4f *out, const Vec4f *a, const Vec4f *b) {
    Vec4f result;
    result.x = a->x < b->x ? a->x : b->x;
    result.y = a->y < b->y ? a->y : b->y;
    result.z = a->z < b->z ? a->z : b->z;
    result.w = a->w < b->w ? a->w : b->w;
    *out = result;
}

// FUNCTION: DRIVER 0x0055FA20
void __cdecl Vec4Array_FillRange(const Vec4f *value, Vec4f *begin, Vec4f *end) {
    while (begin != end) {
        if (begin) *begin = *value;
        ++begin;
    }
}

// FUNCTION: DRIVER 0x006A2780
void PlaneSet8::Copy(PlaneSet8 *dst) const {
    dst->planes[0] = planes[0];
    dst->planes[1] = planes[1];
    dst->planes[2] = planes[2];
    dst->planes[3] = planes[3];
    dst->planes[4] = planes[4];
    dst->planes[5] = planes[5];
    dst->planes[6] = planes[6];
    dst->planes[7] = planes[7];
}

// FUNCTION: DRIVER 0x006AD1E0
void ShadowPolyhedron::Copy6Planes(Vec4f *dst) const {
    dst[0] = planes[0];
    dst[1] = planes[1];
    dst[2] = planes[2];
    dst[3] = planes[3];
    dst[4] = planes[4];
    dst[5] = planes[5];
}

// Zero-filled .data in PC 1.04.
int32_t g_RenderStateStack_DepthA = 0; // 0x016EC884
int32_t g_RenderStateStack_DepthB = 0; // 0x016EC888
int32_t g_GraphicsPoolStack_Depth = 0; // 0x016EC890

bool8_t g_TerrainLightmapEnabled;              // 0x0123FE00
bool8_t g_BuildingLightmapEnabled;             // 0x0123FE01
FrameArena *g_FrameArenaCurrent;              // 0x019B0CC4
FrameArena *g_TempRenderArenaCurrent;         // 0x019B0CCC
uint32_t g_ShiftPeakSectorDescriptorsPerFrame; // 0x0123FD64
uint32_t g_ShiftCappedSectorDescriptorCount;   // 0x0123FD68
uint32_t g_ShiftTotalSectorDescriptorCount;    // 0x0123FD6C

// FUNCTION: DRIVER 0x006BCA40
void __cdecl WorldLightmap_SetChannelEnabled(bool8_t terrainEnabled, bool8_t buildingEnabled) {
    g_TerrainLightmapEnabled = terrainEnabled;
    g_BuildingLightmapEnabled = buildingEnabled;
}

// FUNCTION: DRIVER 0x006BA6B0
uint32_t __cdecl FrameArena_GetCurrentOffset() {
    FrameArena *arena = g_TempRenderArenaCurrent ? g_TempRenderArenaCurrent : g_FrameArenaCurrent;
    return arena->low_cursor;
}

// FUNCTION: DRIVER 0x006BA6D0
void __cdecl ShiftDrawStats_ResetFrameCounters() {
    uint32_t count = g_ShiftTotalSectorDescriptorCount;
    g_ShiftCappedSectorDescriptorCount = 0;
    g_ShiftTotalSectorDescriptorCount = 0;
    if (g_ShiftPeakSectorDescriptorsPerFrame <= count) g_ShiftPeakSectorDescriptorsPerFrame = count;
}

// PC 1.04 initial values in .data.
uint32_t g_FastRandFloatExpMask = 0x3F800000u; // 0x00FD249C
uint32_t g_FastRandFloatMantissaMask = 0x007FFFFFu; // 0x00FD24A0
uint32_t g_FastRandState = 0x00000000u; // 0x016EC804

// PC 1.04, 0x019B3BE0 through 0x019B642B, initially zero.
ResourceObjectPoolOwner g_ResourceObjectPoolOwner;

// Each stack is indexed by its own depth, except the paired pool ID and slot stacks.
uint32_t g_GraphicsPoolStack_SlotIndices[10]; // 0x016EC808
int32_t g_GraphicsPoolStack_PoolIds[10];      // 0x016EC830
uint8_t g_RenderStateStack_LayerB[12];        // 0x016EC86C
uint8_t g_RenderStateStack_LayerA[12];        // 0x016EC878

extern "C" {
    void __cdecl free(void *ptr);
    void __cdecl FrameArena_Shutdown();
}

FrameArena g_FrameArenaBuffers[2];                  // 0x019B0C9C

// FUNCTION: DRIVER 0x00BAEF60
extern "C" void __cdecl FrameArena_Shutdown() {
    for (uint32_t i = 0; i < 2u; ++i) {
        free(g_FrameArenaBuffers[i].base);
    }
}

// FUNCTION: DRIVER 0x00BB4730
GraphicsRangePool::~GraphicsRangePool() {
    free(slot_freelist.slots_base);
    free(links);
}
