#ifndef DSF_RENDERD3DLEAVES_H
#define DSF_RENDERD3DLEAVES_H

#include "render/D3D9BufferViews.h"
#include "common/dsf_base.h"
#include "render/ResourceSlotNode.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

struct MdxnInnerObj {
    virtual void OnRenderStateStub() {} // +0x00 vftable (PC 1.04 0x00E984A4)
    uint8_t m_pad_04[0x24];             // +0x04..+0x27 (total 0x28)

    MdxnInnerObj();
    ~MdxnInnerObj();
};

DSF_LAYOUT_ASSERT(sizeof(MdxnInnerObj) == 0x28, MdxnInnerObj_size);

#include "render/D3D9Device.h"

struct ResourceHashNode {
    uint64_t          uid;  // +0x00
    ResourceHashNode *next; // +0x08
    ResourceSlotNode  slot; // +0x0C..+0x17 (12 bytes)
};

DSF_LAYOUT_ASSERT(sizeof(ResourceHashNode) == 0x18, ResourceHashNode_size);
DSF_LAYOUT_ASSERT(offsetof(ResourceHashNode, uid) == 0x00, ResourceHashNode_uid);
DSF_LAYOUT_ASSERT(offsetof(ResourceHashNode, next) == 0x08, ResourceHashNode_next);
DSF_LAYOUT_ASSERT(offsetof(ResourceHashNode, slot) == 0x0C, ResourceHashNode_slot);

struct ResourceHashMap {
    ResourceHashNode *buckets[32768]; // +0x000000..+0x01FFFF
    ResourceHashNode  nodes[45000];   // +0x020000..+0x127ABF
    ResourceHashNode *free_head;      // +0x127AC0
    ResourceHashNode *bump_cursor;    // +0x127AC4

    void Initialize();
    ResourceSlotNode *Find(uint64_t uid);
    ResourceHashNode *Acquire(uint64_t uid, const ResourceSlotNode *init_slot);
    void Remove(uint64_t uid);
};

DSF_LAYOUT_ASSERT(offsetof(ResourceHashMap, buckets) == 0x000000, ResourceHashMap_buckets);
DSF_LAYOUT_ASSERT(offsetof(ResourceHashMap, nodes) == 0x020000, ResourceHashMap_nodes);
DSF_LAYOUT_ASSERT(offsetof(ResourceHashMap, free_head) == 0x127AC0, ResourceHashMap_free_head);
DSF_LAYOUT_ASSERT(offsetof(ResourceHashMap, bump_cursor) == 0x127AC4, ResourceHashMap_bump_cursor);

struct RenderViewport;

struct RenderViewSlot {
    uint32_t        m_key;      // +0x00
    RenderViewport *m_viewport; // +0x04
};

DSF_LAYOUT_ASSERT(sizeof(RenderViewSlot) == 0x08, RenderViewSlot_size);
DSF_LAYOUT_ASSERT(offsetof(RenderViewSlot, m_viewport) == 0x04, RenderViewSlot_m_viewport);

struct RenderQueueFacade {
    RenderViewSlot m_slots[128]; // +0x000..+0x3FF
    uint32_t       m_slotCount;  // +0x400

    RenderViewport *GetSlotValue(int32_t slot_index);
};

DSF_LAYOUT_ASSERT(offsetof(RenderQueueFacade, m_slots) == 0x000, RenderQueueFacade_m_slots);
DSF_LAYOUT_ASSERT(offsetof(RenderQueueFacade, m_slotCount) == 0x400, RenderQueueFacade_m_slotCount);

struct GraphicsResourceBase {
    virtual ~GraphicsResourceBase() {} // +0x00 (4B implicit align pad at +0x04 for uint64_t)
    int32_t  m_refCount;               // +0x08
    uint32_t m_pad_0C;                 // +0x0C
    uint64_t m_uid;                    // +0x10
    uint64_t m_lastUsedFrame;          // +0x18
};

DSF_LAYOUT_ASSERT(sizeof(GraphicsResourceBase) == 0x20, GraphicsResourceBase_size);

struct MaterialTextureSlot {
    uint8_t  m_pad_00[0x08]; // +0x00..+0x07
    uint64_t m_uid;          // +0x08
    uint32_t m_passId;       // +0x10
    uint32_t m_paramValue;   // +0x14
};

DSF_LAYOUT_ASSERT(offsetof(MaterialTextureSlot, m_passId) == 0x10, MaterialTextureSlot_m_passId);

struct MaterialResource : GraphicsResourceBase {
    uint16_t              pass_count;       // +0x20
    uint16_t              pad_22;           // +0x22
    MaterialTextureSlot ***pass_slots;      // +0x24
    uint64_t              cached_pass_pair; // +0x28 (lo32: pass_id, hi32: pass_index)

    uint32_t FindPassIndex(uint32_t pass_id);
};

DSF_LAYOUT_ASSERT(offsetof(MaterialResource, pass_count) == 0x20, MaterialResource_pass_count);
DSF_LAYOUT_ASSERT(offsetof(MaterialResource, pass_slots) == 0x24, MaterialResource_pass_slots);
DSF_LAYOUT_ASSERT(offsetof(MaterialResource, cached_pass_pair) == 0x28, MaterialResource_cached_pass_pair);

class LodThresholdTable {
public:
    uint8_t m_pad_00[0x54]; // +0x00..+0x53 (PC 1.04 SceneRenderView.h)

    LodThresholdTable();
    ~LodThresholdTable();
};

DSF_LAYOUT_ASSERT(sizeof(LodThresholdTable) == 0x54, LodThresholdTable_size);


// ============================================================================
// SubmodelDrawRecord (0x50 bytes, 000F07E7)
// ============================================================================

struct SubmodelDrawTail {
    uint32_t words[10]; // 0x28 bytes
};

struct SubmodelDrawRecord {
    uint32_t         field_00; // +0x00
    uint32_t         field_04; // +0x04
    uint32_t         field_08; // +0x08
    uint32_t         field_0c; // +0x0C
    uint32_t         field_10; // +0x10
    uint32_t         field_14; // +0x14
    uint32_t         field_18; // +0x18
    uint32_t         field_1c; // +0x1C
    uint32_t         field_20; // +0x20
    uint32_t         field_24; // +0x24
    SubmodelDrawTail tail;     // +0x28..+0x4F

    SubmodelDrawRecord &CopyFrom(const SubmodelDrawRecord *src);
};

DSF_LAYOUT_ASSERT(sizeof(SubmodelDrawTail) == 0x28, SubmodelDrawTail_size);
DSF_LAYOUT_ASSERT(sizeof(SubmodelDrawRecord) == 0x50, SubmodelDrawRecord_size);
DSF_LAYOUT_ASSERT(offsetof(SubmodelDrawRecord, field_08) == 0x08, SubmodelDrawRecord_field_08);
DSF_LAYOUT_ASSERT(offsetof(SubmodelDrawRecord, field_10) == 0x10, SubmodelDrawRecord_field_10);
DSF_LAYOUT_ASSERT(offsetof(SubmodelDrawRecord, tail) == 0x28, SubmodelDrawRecord_tail);

// ============================================================================
// D3D9 VertexDeclKey & ResourceHandle Vector STL Helpers (000F07E7)
// ============================================================================

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif
#include <vector>

struct D3D9ResourceHandle {
    uint32_t value;
};

struct D3D9VertexDeclKey {
    uint32_t words[32]; // 0x80 bytes
};

DSF_LAYOUT_ASSERT(sizeof(D3D9ResourceHandle) == 0x04, D3D9ResourceHandle_size);
DSF_LAYOUT_ASSERT(sizeof(D3D9VertexDeclKey) == 0x80, D3D9VertexDeclKey_size);

struct D3D9PtrVecMatch : public std::vector<D3D9ResourceHandle> {
    pointer UninitializedFillN(pointer ptr, size_type count, const D3D9ResourceHandle &val);
    pointer UninitializedCopy(pointer first, pointer last, pointer ptr);
};

struct D3D9VertexDeclKeyVecMatch : public std::vector<D3D9VertexDeclKey> {
    pointer UninitializedFillN(pointer ptr, size_type count, const D3D9VertexDeclKey &val);
    pointer UninitializedCopy(pointer first, pointer last, pointer ptr);
};

D3D9VertexDeclKey * __cdecl D3D9VertexDeclKeyVec_CopyBackward(
    D3D9VertexDeclKey *first, D3D9VertexDeclKey *last, D3D9VertexDeclKey *dest);
void __cdecl D3D9PtrVec_Fill(D3D9ResourceHandle *first, D3D9ResourceHandle *last, const D3D9ResourceHandle &val);
void __cdecl D3D9VertexDeclKeyVec_Fill(D3D9VertexDeclKey *first, D3D9VertexDeclKey *last, const D3D9VertexDeclKey &val);

#endif // DSF_RENDERD3DLEAVES_H
