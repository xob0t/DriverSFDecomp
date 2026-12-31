#ifndef DSF_IMPOSTER_VIEWPORT_H
#define DSF_IMPOSTER_VIEWPORT_H

#include "common/dsf_base.h"

struct ImposterView {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void SetFov(float); virtual void v13(); virtual void SetAspect(float); virtual void v15();
    virtual void SetNear(float); virtual void v17(); virtual void SetFar(float); virtual void SetOrtho(int);
    virtual void v20(); virtual void SetMatrix(const Mat44f *);
};

struct ImposterCard {
    void *vftable;
    uint8_t pad04[8];
    ImposterView *view;
    uint8_t pad10[0x88];
    Mat44f matrix;
    uint8_t padD8[0xC8];
    float card_half_height;
    float card_half_width;
    uint8_t pad1A8[2];
    bool8_t matrices_dirty;
    uint8_t pad1AB[0x15];
    uint32_t textureWidth;
    uint32_t textureHeight;
    float nearClip, farClip, fov, aspect;
    uint8_t pad1D8[0x18];

    void ApplyCamera();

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

struct ImposterRing {
    uint8_t pad00[0x22D8];
    ImposterCard *slice_render_targets;
    uint8_t pad22DC[0x10];
    float sliceScale;
    uint8_t pad22F0[0x40];

    float GetSliceScale() const;
    uint32_t GetTextureWidth() const;
    uint32_t GetTextureHeight() const;
};

DSF_LAYOUT_ASSERT(sizeof(ImposterRing) == 0x2330, imposter_ring_stride);
DSF_LAYOUT_ASSERT(offsetof(ImposterRing, slice_render_targets) == 0x22D8, ImposterRing_slice_render_targets);
DSF_LAYOUT_ASSERT(offsetof(ImposterRing, sliceScale) == 0x22EC, ImposterRing_sliceScale);
DSF_LAYOUT_ASSERT(offsetof(ImposterCard, textureWidth) == 0x1C0, ImposterCard_textureWidth);
DSF_LAYOUT_ASSERT(offsetof(ImposterCard, textureHeight) == 0x1C4, ImposterCard_textureHeight);

struct ImposterViewport {
    uint8_t pad00[0xD0];
    ImposterCard cards[16];
    ImposterRing ring;
    ImposterQuadVBGen quad_vb_gen;
    uint8_t pad4318[0x80];
    uint64_t blend_material_uid;
    uint8_t pad43A0[0x18];
    bool8_t is_enabled;
    bool8_t is_initialized;
    uint8_t pad43BA[6];
    uint32_t ring_reset_mask;
    uint8_t pad43C4[0x2C];

    void Disable();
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

void __stdcall ImposterSliceQueue_RemoveByValue(int16_t value, ImposterSliceQueue *queue);

DSF_LAYOUT_ASSERT(offsetof(ImposterCard, view) == 0xC, ImposterCard_view);
DSF_LAYOUT_ASSERT(offsetof(ImposterCard, matrix) == 0x98, ImposterCard_matrix);
DSF_LAYOUT_ASSERT(offsetof(ImposterCard, nearClip) == 0x1C8, ImposterCard_nearClip);
DSF_LAYOUT_ASSERT(offsetof(ImposterCard, farClip) == 0x1CC, ImposterCard_farClip);
DSF_LAYOUT_ASSERT(offsetof(ImposterCard, fov) == 0x1D0, ImposterCard_fov);
DSF_LAYOUT_ASSERT(offsetof(ImposterCard, aspect) == 0x1D4, ImposterCard_aspect);

DSF_LAYOUT_ASSERT(offsetof(ImposterViewport, ring) == 0x1FD0, ImposterViewport_ring);

#endif
