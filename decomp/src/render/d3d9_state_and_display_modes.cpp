#define _HAS_EXCEPTIONS 0
#include "render/D3D9StateAndDisplayModes.h"
#include <algorithm>
#include <memory>

#ifdef __clang__
namespace stdext {
template <class InIt, class FwdIt>
inline FwdIt unchecked_uninitialized_copy(InIt first, InIt last, FwdIt dest) {
    for (; first != last; ++first, ++dest) {
        *dest = *first;
    }
    return dest;
}
}
#endif

// FUNCTION: DRIVER 0x00BC07B0
int32_t DisplayModeList::GetModeCount(int32_t *out_count) {
    int32_t count = static_cast<int32_t>(entriesEnd - entriesBegin);
    *out_count = count;
    return (count != 0) ? 0 : static_cast<int32_t>(0x80004005u);
}

// FUNCTION: DRIVER 0x00BC1020
void __cdecl DisplayModeVec_FillRange(
    DisplayModeEntry *first,
    DisplayModeEntry *last,
    const DisplayModeEntry *val) {
    for (; first != last; ++first) {
        *first = *val;
    }
}

// FUNCTION: DRIVER 0x00BC1320
DisplayModeEntry *DisplayModeList::UninitializedCopy(
    const DisplayModeEntry *src_first,
    const DisplayModeEntry *src_last,
    DisplayModeEntry *dest) {
    return stdext::unchecked_uninitialized_copy(src_first, src_last, dest);
}

// FUNCTION: DRIVER 0x00BC21A0
D3D9RenderStateCache::D3D9RenderStateCache() {
    for (int i = 0; i < 34; ++i) {
        slots[i].dirty = 0;
    }
    slots[3].value = 0;
    slots[2].value = 7;
    slots[5].value = 1;
    slots[6].value = 0;
    slots[26].value = 1;
    slots[27].value = 0;
    slots[9].value = 0;
    slots[10].value = 0;
    slots[11].value = 0;
    slots[13].value = 0;
    slots[14].value = 0xFFFFFFFFu;
    slots[12].value = 7;
}

// FUNCTION: DRIVER 0x00BC2850
void D3D9RenderStateCache::SetViewportRect(int32_t x, int32_t y, uint32_t width, uint32_t height) {
    viewport_x = x;
    viewport_y = y;
    viewport_width = width;
    viewport_height = height;
    slots[29].dirty = 1;
    slots[30].dirty = 1;
    slots[31].dirty = 1;
    slots[32].dirty = 1;
}

// FUNCTION: DRIVER 0x00BC2960
Mat44f *TransformMatrixPool::GetEntry(uint32_t packed_handle) const {
    return &entries[(packed_handle & 0xFFFFu) + (packed_handle >> 16) * 12u];
}

// FUNCTION: DRIVER 0x00BC2980
int32_t __stdcall ShaderMetadata_CountTextureParams(
    const ShaderParamDesc64 *params,
    const ShaderParamHeader *hdr) {
    int32_t count = 0;
    for (int32_t i = 0; i < hdr->count; ++i) {
        if (params[i].kind == 12u) {
            ++count;
        }
    }
    return count;
}

// FUNCTION: DRIVER 0x00BC3750
ResourceHandlePtr __cdecl ResourceHandle_ValidatePointer(const uint64_t *handle_pair) {
    if (*handle_pair == 0xFFFFFFFFFFFFFFFFULL) {
        return ResourceHandlePtr(0);
    }
    if ((*handle_pair >> 63) != 1ULL) {
        return ResourceHandlePtr(0);
    }
    return ResourceHandlePtr(handle_pair);
}

// FUNCTION: DRIVER 0x00BC3880
D3D9SamplerStateCache::D3D9SamplerStateCache(bool is_vertex) {
    is_vertex_sampler = is_vertex;
    sampler_count = is_vertex ? 4u : 16u;
    dirty_samplers_mask = 0;
    for (uint32_t i = 0; i < sampler_count; ++i) {
        per_sampler_dirty_mask[i] = 0;
    }
    srgb_dirty_mask = 0xFFFFu;
    srgb_enable_mask = 0;
}

// FUNCTION: DRIVER 0x00BC4150
D3D9DeviceSubState::D3D9DeviceSubState()
    : field_00(0), field_04(0), field_08(0), field_0c(0),
      field_10(0), field_14(0), field_18(0), field_1c(0),
      field_20(0), field_24(0), field_28(0),
      field_30(0), field_34(0) {
}

// FUNCTION: DRIVER 0x00BC5A40
uint32_t D3D9AdapterInfo::GetModeCount(int32_t *out_count) {
    if (!initialized) {
        return 0x80004005u;
    }
    *out_count = static_cast<int32_t>(modes_last - modes_first);
    return 0;
}

// FUNCTION: DRIVER 0x00BC5E10
D3DDisplayMode * __cdecl D3DDisplayModeVec_CopyForward(
    const D3DDisplayMode *first,
    const D3DDisplayMode *last,
    D3DDisplayMode *dest) {
    D3DDisplayMode *result = dest + (last - first);
    std::_Copy_opt(first, last, dest,
        std::forward_iterator_tag(),
        std::_Nonscalar_ptr_iterator_tag(),
        std::_Range_checked_iterator_tag());
    return result;
}

// FUNCTION: DRIVER 0x00BC5E60
D3DDisplayMode * __cdecl D3DDisplayModeVec_CopyBackward(
    const D3DDisplayMode *first,
    const D3DDisplayMode *last,
    D3DDisplayMode *dest_end) {
    D3DDisplayMode *result = dest_end - (last - first);
    std::_Copy_backward_opt(first, last, dest_end,
        std::forward_iterator_tag(),
        std::_Nonscalar_ptr_iterator_tag(),
        std::_Range_checked_iterator_tag());
    return result;
}

// FUNCTION: DRIVER 0x00BC5EB0
D3DDisplayMode * __cdecl D3DDisplayModeVec_UninitializedCopy(
    const D3DDisplayMode *first,
    const D3DDisplayMode *last,
    D3DDisplayMode *dest) {
    for (; first != last; ++first, ++dest) {
        if (dest != 0) {
            *dest = *first;
        }
    }
    return dest;
}

// FUNCTION: DRIVER 0x00BC5EF0
void __cdecl D3DDisplayModeVec_FillRange(
    D3DDisplayMode *first,
    D3DDisplayMode *last,
    const D3DDisplayMode *val) {
    for (; first != last; ++first) {
        *first = *val;
    }
}

// FUNCTION: DRIVER 0x00BC5F20
void __cdecl D3DDisplayModeVec_UninitializedFillN(
    D3DDisplayMode *dest,
    uint32_t count,
    const D3DDisplayMode *val) {
    for (; count > 0; --count, ++dest) {
        if (dest != 0) {
            *dest = *val;
        }
    }
}

// FUNCTION: DRIVER 0x00BC5F90
uint32_t * __cdecl D3DFormatVec_CopyBackward(
    const uint32_t *first,
    const uint32_t *last,
    uint32_t *dest_end) {
    uint32_t *result = dest_end - (last - first);
    std::_Copy_backward_opt(first, last, dest_end,
        std::forward_iterator_tag(),
        std::_Nonscalar_ptr_iterator_tag(),
        std::_Range_checked_iterator_tag());
    return result;
}
