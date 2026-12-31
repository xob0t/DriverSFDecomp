#define _HAS_EXCEPTIONS 0
#include "render/RenderD3dLeaves.h"
#include <algorithm>
#include <new>

// FUNCTION: DRIVER 0x00BB8B90
D3DSurfaceView::D3DSurfaceView()
    : d3d_surface(0), locked_pitch(0) {
}

// FUNCTION: DRIVER 0x00BAFD90
void D3D9Device::GetDisplaySettings(DisplaySettings *out_settings) {
    *out_settings = current_settings;
}

// FUNCTION: DRIVER 0x00BAFDF0
void D3D9Device::NoOpStub_00BAFDF0(void *) {
}

// FUNCTION: DRIVER 0x00BAEE00
ResourceSlotNode *ResourceHashMap::Find(uint64_t uid) {
    uint32_t h = static_cast<uint32_t>(uid >> 32) ^ static_cast<uint32_t>(uid);
    ResourceHashNode *node = buckets[(h ^ (h >> 16)) & 0x7FFFu];
    while (node != 0) {
        if (node->uid == uid) {
            return &node->slot;
        }
        node = node->next;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00BB8370
RenderViewport *RenderQueueFacade::GetSlotValue(int32_t slot_index) {
    return m_slots[slot_index].m_viewport;
}

// FUNCTION: DRIVER 0x006BBAD0
uint32_t MaterialResource::FindPassIndex(uint32_t pass_id) {
    uint64_t cached = cached_pass_pair;
    if (pass_id == static_cast<uint32_t>(cached)) {
        return static_cast<uint32_t>(cached >> 32);
    }
    for (uint32_t i = 0; i < pass_count; ++i) {
        if ((*pass_slots[i])->m_passId == pass_id) {
            cached_pass_pair = (static_cast<uint64_t>(i) << 32) | static_cast<uint64_t>(pass_id);
            return i;
        }
    }
    cached_pass_pair = static_cast<uint64_t>(pass_id);
    return 0;
}

// FUNCTION: DRIVER 0x006A4E00
LodThresholdTable::~LodThresholdTable() {
}

// ============================================================================
// ResourceHashMap::Acquire, SubmodelDrawRecord & D3D9 Vector Helpers (000F07E7)
// ============================================================================

// FUNCTION: DRIVER 0x00BAED90
ResourceHashNode *ResourceHashMap::Acquire(uint64_t uid, const ResourceSlotNode *init_slot) {
    uint32_t hi = static_cast<uint32_t>(uid >> 32);
    uint32_t lo = static_cast<uint32_t>(uid);
    uint32_t x = hi ^ lo;
    uint32_t bucket = ((x >> 16) ^ x) & 0x7FFFu;
    ResourceHashNode *node = free_head;
    if (node == 0) {
        node = bump_cursor;
        bump_cursor = node + 1;
    } else {
        free_head = node->next;
    }
    node->uid = uid;
    node->slot = *init_slot;
    node->next = buckets[bucket];
    buckets[bucket] = node;
    return node;
}

// FUNCTION: DRIVER 0x00BB4500
SubmodelDrawRecord &SubmodelDrawRecord::CopyFrom(const SubmodelDrawRecord *src) {
    field_08 = src->field_08;
    field_10 = src->field_10;
    field_14 = src->field_14;
    field_18 = src->field_18;
    field_1c = src->field_1c;
    field_20 = src->field_20;
    field_24 = src->field_24;
    tail = src->tail;
    return *this;
}

namespace stdext {
    template<class In, class Out>
    inline Out __cdecl unchecked_copy(In, In, Out);
}

// FUNCTION: DRIVER 0x00BB3110 SIZE 0x48
D3D9VertexDeclKey * __cdecl D3D9VertexDeclKeyVec_CopyBackward(
    D3D9VertexDeclKey *first,
    D3D9VertexDeclKey *last,
    D3D9VertexDeclKey *dest)
{
    D3D9VertexDeclKey *result = dest - (last - first);
    std::_Copy_backward_opt(first, last, _CHECKED_BASE(dest),
        std::forward_iterator_tag(), std::_Nonscalar_ptr_iterator_tag(), std::_Range_checked_iterator_tag());
    return result;
}

// FUNCTION: DRIVER 0x00BB31F0
template <>
D3D9VertexDeclKey * __cdecl stdext::unchecked_copy(
    D3D9VertexDeclKey *first,
    D3D9VertexDeclKey *last,
    D3D9VertexDeclKey *dest)
{
    D3D9VertexDeclKey *result = dest + (last - first);
    std::_Copy_opt(first, last, _CHECKED_BASE(dest),
        std::forward_iterator_tag(), std::_Nonscalar_ptr_iterator_tag(), std::_Range_checked_iterator_tag());
    return result;
}

// FUNCTION: DRIVER 0x00BB3230
void __cdecl D3D9PtrVec_Fill(D3D9ResourceHandle *first, D3D9ResourceHandle *last, const D3D9ResourceHandle &val) {
    for (; first != last; ++first) {
        *first = val;
    }
}

// FUNCTION: DRIVER 0x00BB3250
void __cdecl D3D9VertexDeclKeyVec_Fill(D3D9VertexDeclKey *first, D3D9VertexDeclKey *last, const D3D9VertexDeclKey &val) {
    for (; first != last; ++first) {
        *first = val;
    }
}

// FUNCTION: DRIVER 0x00BB3300
D3D9PtrVecMatch::pointer D3D9PtrVecMatch::UninitializedFillN(
    pointer ptr, size_type count, const D3D9ResourceHandle &val)
{
    stdext::unchecked_uninitialized_fill_n(ptr, count, val, this->_Alval);
    return ptr + count;
}

// FUNCTION: DRIVER 0x00BB3330
D3D9VertexDeclKeyVecMatch::pointer D3D9VertexDeclKeyVecMatch::UninitializedFillN(
    pointer ptr, size_type count, const D3D9VertexDeclKey &val)
{
    stdext::unchecked_uninitialized_fill_n(ptr, count, val, this->_Alval);
    return ptr + count;
}

// FUNCTION: DRIVER 0x00BB33F0
D3D9PtrVecMatch::pointer D3D9PtrVecMatch::UninitializedCopy(
    pointer first, pointer last, pointer ptr)
{
    return stdext::_Unchecked_uninitialized_move(first, last, ptr, this->_Alval);
}

// FUNCTION: DRIVER 0x00BB3420
D3D9VertexDeclKeyVecMatch::pointer D3D9VertexDeclKeyVecMatch::UninitializedCopy(
    pointer first, pointer last, pointer ptr)
{
    return stdext::_Unchecked_uninitialized_move(first, last, ptr, this->_Alval);
}

// FUNCTION: DRIVER 0x00BAEEA0
void ResourceHashMap::Remove(uint64_t uid) {
    uint32_t h = static_cast<uint32_t>(uid >> 32) ^ static_cast<uint32_t>(uid);
    uint32_t bucket = ((h >> 16) ^ h) & 0x7FFFu;
    ResourceHashNode *node = buckets[bucket];
    ResourceHashNode *prev = 0;
    while (node != 0) {
        if (node->uid == uid) {
            if (prev == 0) {
                buckets[bucket] = node->next;
            } else {
                prev->next = node->next;
            }
            node->next = free_head;
            free_head = node;
            return;
        }
        prev = node;
        node = node->next;
    }
}

// FUNCTION: DRIVER 0x006A4FC0
void LodThresholdTable::CopyTo(LodThresholdTable *dst) const {
    *dst = *this;
}

// FUNCTION: DRIVER 0x00BAFF90 SIZE 12
bool D3D9Device::CanTakeScreenshot() const {
    return !screenshot_pending;
}
