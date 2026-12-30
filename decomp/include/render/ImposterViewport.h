#ifndef DSF_IMPOSTER_VIEWPORT_H
#define DSF_IMPOSTER_VIEWPORT_H

#include "common/dsf_base.h"

struct ImposterCard {
    void *vftable;
    uint8_t pad04[0x19C];
    float card_half_height;
    float card_half_width;
    uint8_t pad1A8[2];
    bool8_t matrices_dirty;
    uint8_t pad1AB[0x45];

    void SetHalfExtents(float width, float height);
};

DSF_LAYOUT_ASSERT(offsetof(ImposterCard, vftable) == 0x00, ImposterCard_vftable);
DSF_LAYOUT_ASSERT(offsetof(ImposterCard, card_half_height) == 0x1A0, ImposterCard_card_half_height);
DSF_LAYOUT_ASSERT(offsetof(ImposterCard, card_half_width) == 0x1A4, ImposterCard_card_half_width);
DSF_LAYOUT_ASSERT(offsetof(ImposterCard, matrices_dirty) == 0x1AA, ImposterCard_matrices_dirty);
DSF_LAYOUT_ASSERT(sizeof(ImposterCard) == 0x1F0, ImposterCard_size);

struct ImposterQuadVBGen {
    uint8_t pad00[4];
    bool8_t is_dirty;
    uint8_t pad05[3];
    uint64_t vb_handle;
    float width;
    float height;

    uint64_t GetVbHandle() const;
    void SetDimensions(float w, float h);
};

DSF_LAYOUT_ASSERT(offsetof(ImposterQuadVBGen, is_dirty) == 0x04, ImposterQuadVBGen_is_dirty);
DSF_LAYOUT_ASSERT(offsetof(ImposterQuadVBGen, vb_handle) == 0x08, ImposterQuadVBGen_vb_handle);
DSF_LAYOUT_ASSERT(offsetof(ImposterQuadVBGen, width) == 0x10, ImposterQuadVBGen_width);
DSF_LAYOUT_ASSERT(offsetof(ImposterQuadVBGen, height) == 0x14, ImposterQuadVBGen_height);
DSF_LAYOUT_ASSERT(sizeof(ImposterQuadVBGen) == 0x18, ImposterQuadVBGen_size);

struct ImposterViewport {
    uint8_t pad00[0xD0];
    ImposterCard cards[16];
    uint8_t pad1FD0[0x2330];
    ImposterQuadVBGen quad_vb_gen;
    uint8_t pad4318[0x80];
    uint64_t blend_material_uid;
    uint8_t pad43A0[0x18];
    bool8_t is_enabled;
    bool8_t is_initialized;
    uint8_t pad43BA[6];
    uint32_t ring_reset_mask;
    uint8_t pad43C4[0x2C];

    void Enable();
    uint64_t GetBlendMaterialUid(int cardIndex) const;
};

DSF_LAYOUT_ASSERT(offsetof(ImposterViewport, cards) == 0xD0, ImposterViewport_cards);
DSF_LAYOUT_ASSERT(offsetof(ImposterViewport, quad_vb_gen) == 0x4300, ImposterViewport_quad_vb_gen);
DSF_LAYOUT_ASSERT(offsetof(ImposterViewport, blend_material_uid) == 0x4398, ImposterViewport_blend_material_uid);
DSF_LAYOUT_ASSERT(offsetof(ImposterViewport, is_enabled) == 0x43B8, ImposterViewport_is_enabled);
DSF_LAYOUT_ASSERT(offsetof(ImposterViewport, is_initialized) == 0x43B9, ImposterViewport_is_initialized);
DSF_LAYOUT_ASSERT(offsetof(ImposterViewport, ring_reset_mask) == 0x43C0, ImposterViewport_ring_reset_mask);
DSF_LAYOUT_ASSERT(sizeof(ImposterViewport) == 0x43F0, ImposterViewport_size);

struct ImposterManager {
    ImposterViewport viewports[2];

    ImposterViewport *GetViewport(int index);
    bool8_t IsViewportInitialized(uint32_t index) const;
};

DSF_LAYOUT_ASSERT(offsetof(ImposterManager, viewports) == 0x00, ImposterManager_viewports);

struct ImposterSliceLink {
    ImposterSliceLink *prev;
    ImposterSliceLink *next;
};

DSF_LAYOUT_ASSERT(offsetof(ImposterSliceLink, prev) == 0x00, ImposterSliceLink_prev);
DSF_LAYOUT_ASSERT(offsetof(ImposterSliceLink, next) == 0x04, ImposterSliceLink_next);
DSF_LAYOUT_ASSERT(sizeof(ImposterSliceLink) == 0x8, ImposterSliceLink_size);

struct ImposterSliceNode : ImposterSliceLink {
    int16_t value;
};

DSF_LAYOUT_ASSERT(offsetof(ImposterSliceNode, value) == 8, ImposterSliceNode_value);
DSF_LAYOUT_ASSERT(sizeof(ImposterSliceNode) == 12, ImposterSliceNode_size);

struct ImposterSliceList {
    ImposterSliceNode *free_head;
    uint32_t free_count;
    uint32_t count;
    ImposterSliceNode nodes[180];
    ImposterSliceLink sentinel;

    void PushBack(const int16_t *value);
};

DSF_LAYOUT_ASSERT(offsetof(ImposterSliceList, free_head) == 0x00, ImposterSliceList_free_head);
DSF_LAYOUT_ASSERT(offsetof(ImposterSliceList, free_count) == 0x04, ImposterSliceList_free_count);
DSF_LAYOUT_ASSERT(offsetof(ImposterSliceList, count) == 0x08, ImposterSliceList_count);
DSF_LAYOUT_ASSERT(offsetof(ImposterSliceList, nodes) == 0x0C, ImposterSliceList_nodes);
DSF_LAYOUT_ASSERT(offsetof(ImposterSliceList, sentinel) == 0x87C, ImposterSliceList_sentinel);
DSF_LAYOUT_ASSERT(sizeof(ImposterSliceList) == 0x884, ImposterSliceList_size);

struct ImposterSliceQueue {
    ImposterSliceNode *free_head;
    uint32_t free_count;
    uint32_t count;
    ImposterSliceNode nodes[16];
    ImposterSliceLink sentinel;

    void PushBack(const int16_t *value);
    void PushFront(const int16_t *value);
};

DSF_LAYOUT_ASSERT(offsetof(ImposterSliceQueue, free_head) == 0x00, ImposterSliceQueue_free_head);
DSF_LAYOUT_ASSERT(offsetof(ImposterSliceQueue, free_count) == 0x04, ImposterSliceQueue_free_count);
DSF_LAYOUT_ASSERT(offsetof(ImposterSliceQueue, count) == 0x08, ImposterSliceQueue_count);
DSF_LAYOUT_ASSERT(offsetof(ImposterSliceQueue, nodes) == 0x0C, ImposterSliceQueue_nodes);
DSF_LAYOUT_ASSERT(offsetof(ImposterSliceQueue, sentinel) == 0xCC, ImposterSliceQueue_sentinel);
DSF_LAYOUT_ASSERT(sizeof(ImposterSliceQueue) == 0xD4, ImposterSliceQueue_size);

#endif
