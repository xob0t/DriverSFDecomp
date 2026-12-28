#include "fx/DynamicLightPool.h"

// ============================================================================
// 1. SIMD & STL Helpers (UInt16)
// ============================================================================

// FUNCTION: DRIVER 0x0050C9A0
float __cdecl SimdVec4_MinScalarX(Vec4f a, Vec4f b) {
    int32_t mx = (b.x > a.x) ? -1 : 0;
    int32_t my = (b.y > a.y) ? -1 : 0;
    int32_t mz = (b.z > a.z) ? -1 : 0;
    int32_t mw = (b.w > a.w) ? -1 : 0;
    const Vec4f *res = (mx && my && mz && mw) ? &a : &b;
    return res->x;
}

// FUNCTION: DRIVER 0x0050CA10
void *__cdecl Stl_IdentityReturnParam(void *p) {
    return p;
}

// FUNCTION: DRIVER 0x0050CA20
__declspec(noinline)
void __cdecl Std_PushHeap_UInt16(uint16_t *first, int32_t hole, int32_t top, uint16_t val) {
    for (int32_t idx = (hole - 1) / 2; top < hole && first[idx] < val; idx = (hole - 1) / 2) {
        first[hole] = first[idx];
        hole = idx;
    }
    first[hole] = val;
}

// FUNCTION: DRIVER 0x0050CA70
EmptyIterCatTag __cdecl Std_EmptyTag_ReturnIteratorCat() {
    EmptyIterCatTag tag;
    return tag;
}

// FUNCTION: DRIVER 0x0050CA80
uint16_t *__cdecl Std_CopyBackward_UInt16(const uint16_t *first, const uint16_t *last, uint16_t *dest) {
    int32_t count = static_cast<int32_t>(last - first);
    uint16_t *result = dest - count;
    if (count > 0) {
        memmove_s(result, count * sizeof(uint16_t), first, count * sizeof(uint16_t));
    }
    return result;
}

// FUNCTION: DRIVER 0x0050CB00
__declspec(noinline)
void __cdecl Std_Med3_UInt16(uint16_t *first, uint16_t *mid, uint16_t *last) {
    if (*mid < *first && mid != first) {
        uint16_t tmp = *mid;
        *mid = *first;
        *first = tmp;
    }
    if (*last < *mid && last != mid) {
        uint16_t tmp = *last;
        *last = *mid;
        *mid = tmp;
    }
    if (*mid < *first && mid != first) {
        uint16_t tmp = *mid;
        *mid = *first;
        *first = tmp;
    }
}

// FUNCTION: DRIVER 0x0050CB60
__declspec(noinline)
void __cdecl Std_AdjustHeap_UInt16(uint16_t *first, int32_t hole, int32_t bottom, uint16_t val) {
    int32_t top = hole;
    int32_t idx = 2 * hole + 2;
    for (; idx < bottom; idx = 2 * idx + 2) {
        if (first[idx] < first[idx - 1]) {
            --idx;
        }
        first[hole] = first[idx];
        hole = idx;
    }
    if (idx == bottom) {
        first[hole] = first[bottom - 1];
        hole = bottom - 1;
    }
    Std_PushHeap_UInt16(first, hole, top, val);
}

// FUNCTION: DRIVER 0x0050CBF0
uint16_t *__cdecl Std_LowerBound_UInt16(uint16_t *first, uint16_t *last, const uint16_t &val) {
    int32_t count = static_cast<int32_t>(last - first);
    while (count > 0) {
        int32_t count2 = count / 2;
        uint16_t *mid = first + count2;
        if (*mid < val) {
            first = mid + 1;
            count -= count2 + 1;
        } else {
            count = count2;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x0050CC40
void __cdecl Std_Median_UInt16(uint16_t *first, uint16_t *mid, uint16_t *last) {
    if (last - first > 40) {
        int32_t step = static_cast<int32_t>(last - first + 1) / 8;
        Std_Med3_UInt16(first, first + step, first + 2 * step);
        Std_Med3_UInt16(mid - step, mid, mid + step);
        Std_Med3_UInt16(last - 2 * step, last - step, last);
        Std_Med3_UInt16(first + step, mid, last - step);
    } else {
        Std_Med3_UInt16(first, mid, last);
    }
}

// FUNCTION: DRIVER 0x0050CCD0
__declspec(noinline)
void __cdecl Std_MakeHeap_UInt16(uint16_t *first, uint16_t *last, int32_t *, uint16_t *) {
    int32_t bottom = static_cast<int32_t>(last - first);
    for (int32_t hole = bottom / 2; hole > 0; ) {
        --hole;
        Std_AdjustHeap_UInt16(first, hole, bottom, first[hole]);
    }
}

// FUNCTION: DRIVER 0x0050CD10
__declspec(noinline)
void __cdecl Std_InsertionSort_UInt16(uint16_t *first, uint16_t *last, uint16_t *) {
    if (first != last) {
        for (uint16_t *next = first; ++next != last; ) {
            uint16_t *next1 = next;
            uint16_t val = *next;
            if (val < *first) {
                int32_t count = static_cast<int32_t>(next - first);
                if (count > 0) {
                    memmove_s(next + 1 - count, count * sizeof(uint16_t), first, count * sizeof(uint16_t));
                }
                *first = val;
            } else {
                for (uint16_t *first1 = next1; val < *--first1; next1 = first1) {
                    *next1 = *first1;
                }
                *next1 = val;
            }
        }
    }
}

static inline void PopHeap_UInt16(uint16_t *first, uint16_t *last) {
    if (1 < last - first) {
        uint16_t val = *(last - 1);
        *(last - 1) = *first;
        Std_AdjustHeap_UInt16(first, 0, static_cast<int32_t>((last - 1) - first), val);
    }
}

// FUNCTION: DRIVER 0x0050CF30
__declspec(noinline)
void __cdecl Std_SortHeap_UInt16(uint16_t *first, uint16_t *last) {
    for (; 1 < static_cast<int32_t>(last - first); --last) {
        PopHeap_UInt16(first, last);
    }
}

// Helper defined in same TU so VC9 intra-TU register-usage analysis matches 0x0050CF80
__declspec(noinline)
std::pair<uint16_t *, uint16_t *> __cdecl Local_UnguardedPartition_UInt16(uint16_t *first, uint16_t *last) {
    uint16_t *mid = first + (last - first) / 2;
    Std_Median_UInt16(first, mid, last - 1);
    uint16_t *pfirst = mid;
    uint16_t *plast = pfirst + 1;
    while (first < pfirst && !(*(pfirst - 1) < *pfirst) && !(*pfirst < *(pfirst - 1))) --pfirst;
    while (plast < last && !(*plast < *pfirst) && !(*pfirst < *plast)) ++plast;
    uint16_t *gfirst = plast;
    uint16_t *glast = pfirst;
    for (;;) {
        for (; gfirst < last; ++gfirst) {
            if (*pfirst < *gfirst) ;
            else if (*gfirst < *pfirst) break;
            else { uint16_t t = *plast; *plast = *gfirst; *gfirst = t; ++plast; }
        }
        for (; first < glast; --glast) {
            if (*(glast - 1) < *pfirst) ;
            else if (*pfirst < *(glast - 1)) break;
            else { --pfirst; uint16_t t = *pfirst; *pfirst = *(glast - 1); *(glast - 1) = t; }
        }
        if (glast == first && gfirst == last) return std::pair<uint16_t *, uint16_t *>(pfirst, plast);
        if (glast == first) {
            if (plast != gfirst) { uint16_t t = *pfirst; *pfirst = *plast; *plast = t; }
            ++plast;
            uint16_t t = *pfirst; *pfirst = *gfirst; *gfirst = t;
            ++pfirst; ++gfirst;
        } else if (gfirst == last) {
            if (--glast != --pfirst) { uint16_t t = *glast; *glast = *pfirst; *pfirst = t; }
            --plast;
            uint16_t t = *pfirst; *pfirst = *plast; *plast = t;
        } else {
            --glast;
            uint16_t t = *gfirst; *gfirst = *glast; *glast = t;
            ++gfirst;
        }
    }
}

// FUNCTION: DRIVER 0x0050CF80
__declspec(noinline)
void __cdecl Std_SortIntro_UInt16(uint16_t *first, uint16_t *last, int32_t ideal) {
    int32_t count;
    for (; 32 < (count = static_cast<int32_t>(last - first)) && 0 < ideal; ) {
        std::pair<uint16_t *, uint16_t *> mid = Local_UnguardedPartition_UInt16(first, last);
        ideal /= 2, ideal += ideal / 2;
        if (mid.first - first < last - mid.second) {
            Std_SortIntro_UInt16(first, mid.first, ideal);
            first = mid.second;
        } else {
            Std_SortIntro_UInt16(mid.second, last, ideal);
            last = mid.first;
        }
    }
    if (32 < count) {
        if (1 < last - first) {
            Std_MakeHeap_UInt16(first, last, 0, 0);
        }
        Std_SortHeap_UInt16(first, last);
    } else if (1 < count) {
        Std_InsertionSort_UInt16(first, last, 0);
    }
}

// FUNCTION: DRIVER 0x0050D050
void __cdecl Std_Sort_UInt16(uint16_t *first, uint16_t *last) {
    Std_SortIntro_UInt16(first, last, static_cast<int32_t>(last - first));
}

// ============================================================================
// 2. STL Helpers (DynamicLightEntry)
// ============================================================================

// FUNCTION: DRIVER 0x0050D0A0
__declspec(noinline)
void __cdecl Std_IterSwap_DynamicLightEntry(DynamicLightEntry &left, DynamicLightEntry &right) {
    if (&left != &right) {
        DynamicLightEntry tmp = left;
        left = right;
        right = tmp;
    }
}

// FUNCTION: DRIVER 0x0050D130
__declspec(noinline)
void __cdecl Std_PushHeap_DynamicLightEntry(DynamicLightIter first, int32_t hole, int32_t top, DynamicLightEntry val, DynamicLightEntryPred pred) {
    for (int32_t idx = (hole - 1) / 2; top < hole && pred(first.ptr[idx], val); idx = (hole - 1) / 2) {
        first.ptr[hole] = first.ptr[idx];
        hole = idx;
    }
    first.ptr[hole] = val;
}

// FUNCTION: DRIVER 0x0050D200
__declspec(noinline)
DynamicLightPodIter __cdecl Std_CopyBackward_DynamicLightEntry(DynamicLightPodIter first, DynamicLightPodIter last, DynamicLightPodIter dest, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag) {
    while (first != last) {
        *--dest = *--last;
    }
    return dest;
}

// FUNCTION: DRIVER 0x0050F390
__declspec(noinline)
void __cdecl Std_Med3_DynamicLightEntry(DynamicLightIter first, DynamicLightIter mid, DynamicLightIter last, DynamicLightEntryPred pred) {
    if (pred(*mid, *first)) {
        Std_IterSwap_DynamicLightEntry(*mid, *first);
    }
    if (pred(*last, *mid)) {
        Std_IterSwap_DynamicLightEntry(*last, *mid);
    }
    if (pred(*mid, *first)) {
        Std_IterSwap_DynamicLightEntry(*mid, *first);
    }
}

// FUNCTION: DRIVER 0x0050F410 SIZE 0x104
__declspec(noinline)
void __cdecl Std_AdjustHeap_DynamicLightEntry(DynamicLightIter first, int32_t hole, int32_t bottom, DynamicLightEntry val, DynamicLightEntryPred pred) {
    int32_t top = hole;
    int32_t idx = 2 * hole + 2;
    for (; idx < bottom; idx = 2 * idx + 2) {
        if (pred(*(first + idx), *(first + (idx - 1)))) {
            --idx;
        }
        *(first + hole) = *(first + idx);
        hole = idx;
    }
    if (idx == bottom) {
        *(first + hole) = *(first + (bottom - 1));
        hole = bottom - 1;
    }
    Std_PushHeap_DynamicLightEntry(first, hole, top, val, pred);
}

// FUNCTION: DRIVER 0x0050F520
DynamicLightPodIter __cdecl Std_CopyBackwardWrapper_DynamicLightEntry(DynamicLightPodIter first, DynamicLightPodIter last, DynamicLightPodIter dest) {
    DynamicLightPodIter result = dest - (last - first);
    Std_CopyBackward_DynamicLightEntry(first, last, dest, std::forward_iterator_tag(), std::_Nonscalar_ptr_iterator_tag(), std::_Range_checked_iterator_tag());
    return result;
}

// FUNCTION: DRIVER 0x0050F580
__declspec(noinline)
void __cdecl Std_PopHeap0_DynamicLightEntry(DynamicLightIter first, DynamicLightIter last, DynamicLightIter dest, DynamicLightEntry val, DynamicLightEntryPred pred, int32_t *) {
    *dest = *first;
    Std_AdjustHeap_DynamicLightEntry(first, 0, last - first, val, pred);
}

// FUNCTION: DRIVER 0x0050F8D0
void __cdecl Std_Median_DynamicLightEntry(DynamicLightIter first, DynamicLightIter mid, DynamicLightIter last, DynamicLightEntryPred pred) {
    if (last - first > 40) {
        int32_t step = (last - first + 1) / 8;
        Std_Med3_DynamicLightEntry(first, first + step, first + 2 * step, pred);
        Std_Med3_DynamicLightEntry(mid - step, mid, mid + step, pred);
        Std_Med3_DynamicLightEntry(last - 2 * step, last - step, last, pred);
        Std_Med3_DynamicLightEntry(first + step, mid, last - step, pred);
    } else {
        Std_Med3_DynamicLightEntry(first, mid, last, pred);
    }
}

// FUNCTION: DRIVER 0x0050F980
void __cdecl Std_MakeHeap_DynamicLightEntry(DynamicLightIter first, DynamicLightIter last, DynamicLightEntryPred pred) {
    int32_t bottom = last - first;
    for (int32_t hole = bottom / 2; hole > 0; ) {
        --hole;
        Std_AdjustHeap_DynamicLightEntry(first, hole, bottom, *(first + hole), pred);
    }
}

// FUNCTION: DRIVER 0x0050FCE0
void __cdecl Std_SortHeap_DynamicLightEntry(DynamicLightIter first, DynamicLightIter last, DynamicLightEntryPred pred) {
    for (; 1 < last - first; --last) {
        if (1 < last - first) {
            DynamicLightIter prev = last - 1;
            Std_PopHeap0_DynamicLightEntry(first, prev, prev, *prev, pred, 0);
        }
    }
}

// ============================================================================
// 3. DynamicLightDesc / DynamicLightBucket / DynamicLightPoolManager / RenderBoundsBox
// ============================================================================

// FUNCTION: DRIVER 0x0050F800
__declspec(noinline)
DynamicLightDesc::DynamicLightDesc() {
    light_id = -1;
    local_position = Vec4Op(0.0f, 0.0f, 0.0f, 1.0f);
    color_rgba = Vec4Op(1.0f, 1.0f, 1.0f, 1.0f);
    direction_or_params = Vec4Op(0.0f, 0.0f, 0.0f, 0.0f);
    attached_vehicle = 0;
    intensity_or_radius = 1.0f;
    duration_seconds = 0.0f;
    bucket_index = 0;
}

// FUNCTION: DRIVER 0x0050E290
void DynamicLightPoolManager::AddPointLight(const Vec4f *pos, const Vec4f *color, int32_t lightId) {
    DynamicLightDesc desc;
    desc.light_id = lightId;
    desc.local_position = *pos;
    desc.color_rgba = *color;
    AddLight(&desc);
}

// FUNCTION: DRIVER 0x0050E300
void DynamicLightPoolManager::RebuildGeometry() {
    DynamicLightGeometryBuilder builder;
    GetGraphicsManager()->UpdateDynamicMeshBuffers(&gpu_geometry_handle, 0x40, 0x60, PtrHandle<DynamicLightGeometryBuilder>(&builder));
}

// FUNCTION: DRIVER 0x0050F280
__declspec(noinline)
DynamicLightIter DynamicLightBucket::EraseRange(DynamicLightIter first, DynamicLightIter last) {
    DynamicLightEntry *end = entries + count;
    DynamicLightEntry *src = last.ptr;
    DynamicLightEntry *dst = first.ptr;
    while (src != end) {
        *dst++ = *src++;
    }
    count -= static_cast<uint32_t>(src - dst);
    return first;
}

// FUNCTION: DRIVER 0x0050EDB0
void DynamicLightPoolManager::PruneExpiredBucket(DynamicLightBucket *bucket) {
    if (bucket->needs_sort) {
        DynamicLightIter begin(bucket->entries);
        DynamicLightIter end(bucket->entries + bucket->count);
        Std_SortIntro_DynamicLightEntry(begin, end, end - begin, DynamicLightEntry_CompareRemainingTicks);
        bucket->needs_sort = 0;
    }
    DynamicLightEntry *end = bucket->entries + bucket->count;
    DynamicLightEntry *it = bucket->entries;
    for (; it != end && it->remaining_ticks > 0; ++it) {
    }
    for (DynamicLightEntry *cur = it; cur != end; ++cur) {
        if (cur->desc.attached_vehicle != 0) {
            cur->desc.attached_vehicle->UnregisterDeletionListener(ActiveLifeListenerArg<DeletionListenerPtr>(this), 0);
        }
    }
    bucket->EraseRange(DynamicLightIter(it), DynamicLightIter(end));
}

// FUNCTION: DRIVER 0x0050FD60
DynamicLightPoolManager *DynamicLightPoolManager::ScalarDeletingDestructor(uint8_t flags) {
    this->DynamicLightPoolManager::~DynamicLightPoolManager();
    if (flags & 1) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x0050F600
void RenderBoundsBox::InitFromMinMax(Vec4f minPt, Vec4f maxPt) {
    Vec4f diff = MakeVec4(maxPt.x - minPt.x, maxPt.y - minPt.y, maxPt.z - minPt.z, maxPt.w - minPt.w);
    origin = minPt;
    axis_extents[0] = MakeVec4(diff.x, diff.w, diff.w, diff.w);
    axis_extents[1] = MakeVec4(diff.w, diff.y, diff.w, diff.w);
    axis_extents[2] = MakeVec4(diff.w, diff.w, diff.z, diff.w);
}

// ============================================================================
// 4. ProjectedQuadPool / VehicleEffectsRenderManager / DebrisManager
// ============================================================================

// FUNCTION: DRIVER 0x0050FF20
ProjectedQuadPool::ProjectedQuadPool(uint64_t texUid) {
    last_reset_frame = 0;
    shader_param_a = 0.0f;
    shader_param_b = 1.0f;
    texture_uid = texUid;
    memset(priority_keys, 0, sizeof(priority_keys));
}

// FUNCTION: DRIVER 0x0050FFB0
void VehicleEffectsRenderManager::QueueViewAndDrawFlares(PtrHandle<RenderView> view, uint32_t param3, RenderParamStack *paramStack, uint8_t flags) {
    RenderStateStack_PushLayerB(0xB);
    pending_views[pending_view_count].ptr = view.ptr;
    pending_param_stacks[pending_view_count] = *paramStack;
    pending_view_count++;
    if (flags & 0x10) {
        light_flare_renderer->FlushAndDraw(view, param3, paramStack);
    }
    RenderStateStack_PopLayerB();
}

// FUNCTION: DRIVER 0x00510300
__declspec(noinline)
void ProjectedQuadPool::Draw(RenderViewPtr view, RenderParamStack *paramStack) {
    uint32_t rtHandle = view->GetRenderTargetHandle();
    view->vslot50();
    ShaderParamBlock *block = 0;
    QuadDrawOptions opts;
    opts.w0E = 0;
    opts.b12 = 0;
    opts.b08 = 0;
    opts.mode = 5;
    opts.flags = 0;
    opts.w10 = 0;
    opts.w0A = 0;
    opts.w0C = 0;
    bool hasParam = (shader_param_a != 0.0f);
    ShaderParamBlock *dummy = block;
    if (hasParam) {
        dummy = ShaderParamBlock_AllocFromFrameArena_00BA96B0(2);
        dummy->AddScalar(&g_ProjectedQuadShaderParamA_Handle, shader_param_a);
        dummy->AddScalar(&g_ProjectedQuadShaderParamB_Handle, shader_param_b);
        if (dummy != 0) {
            paramStack->blocks[paramStack->count] = dummy;
            paramStack->count++;
        }
    }
    SubmitDraw(view.ptr, texture_uid, rtHandle, paramStack, &opts, 1);
    if (hasParam && dummy != 0) {
        paramStack->count--;
    }
}

// FUNCTION: DRIVER 0x00510160
void VehicleEffectsRenderManager::FlushQueuedQuadPools() {
    RenderStateStack_PushLayerB(0xB);
    for (uint32_t i = 0; i < pending_view_count; ++i) {
        quad_pool_0->Draw(pending_views[i], &pending_param_stacks[i]);
        quad_pool_1->Draw(pending_views[i], &pending_param_stacks[i]);
    }
    pending_view_count = 0;
    RenderStateStack_PopLayerB();
}

// FUNCTION: DRIVER 0x005101C0
void VehicleEffectsRenderManager::Shutdown() {
    ProjectedQuadPool *p0 = quad_pool_0;
    if (p0 != 0) {
        p0->~ProjectedQuadPool();
        GameAllocator_Free(p0);
        quad_pool_0 = 0;
    }
    ProjectedQuadPool *p1 = quad_pool_1;
    if (p1 != 0) {
        p1->~ProjectedQuadPool();
        GameAllocator_Free(p1);
        quad_pool_1 = 0;
    }
    VehicleLightFlareRenderer *flare = light_flare_renderer;
    int32_t classId = ClassFactory_ClassOf(flare);
    if (classId != 0x5B) {
        flare->~VehicleLightFlareRenderer();
        ClassFactory_FreeObject(classId, flare);
    } else if (flare != 0) {
        flare->~VehicleLightFlareRenderer();
        GameAllocator_Free(flare);
    }
    Engine_DestroyServiceSlot(0xCA);
}

// FUNCTION: DRIVER 0x00510400
__declspec(noinline)
void ProjectedQuadPool::ResetIfNewFrame() {
    if (g_EngineSingleton == 0) {
        g_EngineSingleton = Engine_GetSingleton();
    }
    uint64_t frame = g_RenderFrameCounter64;
    if (last_reset_frame != frame) {
        Reset();
        last_reset_frame = frame;
    }
}

// FUNCTION: DRIVER 0x00510260
void VehicleEffectsRenderManager::BeginViewportFrame(uint32_t param2, uint32_t param3, uint8_t flags) {
    if (flags & 0x10) {
        light_flare_renderer->BeginViewportFrame(param2, param3);
    }
    if (quad_pool_0 != 0 && (flags & 1)) {
        quad_pool_0->ResetIfNewFrame();
    }
    if (quad_pool_1 != 0 && (flags & 2)) {
        quad_pool_1->ResetIfNewFrame();
    }
}

// FUNCTION: DRIVER 0x00510870
void DebrisManager::QueueSpawnBurst(const Vec4f *origin, const Vec4f *velBase, const Vec4f *velSpread, int32_t count, float speedScale) {
    int32_t idx = pending_spawn_queued;
    if (idx < 1) {
        pending_spawn_queued = idx + 1;
        pending_spawn_origin[idx] = *origin;
        pending_spawn_vel_base[idx] = *velBase;
        pending_spawn_vel_spread[idx] = *velSpread;
        if (count >= 0x34) {
            count = 0x34;
        }
        pending_spawn_count[idx] = count;
        pending_spawn_speed_scale[idx] = speedScale;
    }
}

// FUNCTION: DRIVER 0x00510930
void DebrisManager::RequestReset() {
    reset_requested = 1;
}

// FUNCTION: DRIVER 0x00511000
void DebrisManager::UpdateGroundRaycasts(void *param2, DebrisTransformBuffer **param3) {
    if (has_active_debris) {
        for (int32_t i = 0; i < 8; ++i) {
            if ((*param3)->cluster_counts[i] > 0) {
                RaycastClusterGround(i, param2, param3);
            }
        }
    }
}
