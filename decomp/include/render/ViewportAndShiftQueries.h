#ifndef DSF_RENDER_VIEWPORTANDSHIFTQUERIES_H
#define DSF_RENDER_VIEWPORTANDSHIFTQUERIES_H

#include "common/dsf_base.h"

struct ViewportPassCallback {
    virtual void Slot00() = 0;
    virtual void Slot04() = 0;
    virtual void Slot08() = 0;
    virtual uint32_t PrePriority() = 0;
    virtual uint32_t PostPriority() = 0;
};

struct ViewportPassSource {
    virtual void Slot00() = 0;
    virtual void Slot04() = 0;
    virtual void Slot08() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot10() = 0;
    virtual void Slot14() = 0;
    virtual void Slot18() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot20() = 0;
    virtual void Slot24() = 0;
    virtual void Slot28() = 0;
    virtual void Slot2C() = 0;
    virtual void Slot30() = 0;
    virtual void Slot34() = 0;
    virtual void Slot38() = 0;
    virtual void Slot3C() = 0;
    virtual void Slot40() = 0;
    virtual void Slot44() = 0;
    virtual void Slot48() = 0;
    virtual void Slot4C() = 0;
    virtual void Slot50() = 0;
    virtual void Slot54() = 0;
    virtual void Slot58() = 0;
    virtual void Slot5C() = 0;
    virtual void Slot60() = 0;
    virtual void Slot64() = 0;
    virtual void Slot68() = 0;
    virtual void GetCallback(ViewportPassCallback **out) = 0;
};

struct PedImpostorRenderer {
    uint8_t pad_00[0x64];
    Vec4f sprite_scale;
    Vec4f atlas_grid_dims;
    void SetSpriteGrid(int32_t x, int32_t y, int32_t z);
    void SetScale(float width, float height);
};

struct ShiftSubmissionStream {
    void *begin;
    uint32_t count;
    void *end;
    uint32_t reserved;
};

struct ShiftSubmissionStorage {
    uint8_t bounds[0xFA10];
    ShiftSubmissionStream boundsStream;
    uint8_t payload[0xFB0];
    ShiftSubmissionStream payloadStream;
    uint8_t masks[0xFB0];
    ShiftSubmissionStream maskStream;
    uint8_t groups[0x3F0];
    ShiftSubmissionStream groupStream;

    void BindSubmissionStreamPointers();
};

struct ViewportIndex {
    struct Link { Link *prev; Link *next; };
    struct Node : Link { uint32_t key; };
    uint8_t pad_00[0x5C];
    Link sentinel;
    Link **Find(Link **out, const uint32_t *key);
};

DSF_LAYOUT_ASSERT(sizeof(ViewportPassCallback) == 4, viewport_pass_callback);
DSF_LAYOUT_ASSERT(sizeof(ViewportPassSource) == 4, viewport_pass_source);
DSF_LAYOUT_ASSERT(sizeof(ShiftSubmissionStream) == 0x10, shift_stream_size);
DSF_LAYOUT_ASSERT(sizeof(ViewportIndex::Link) == 8, viewport_link_size);
DSF_LAYOUT_ASSERT(offsetof(ViewportIndex::Node, key) == 8, viewport_key);
DSF_LAYOUT_ASSERT(offsetof(PedImpostorRenderer, sprite_scale) == 0x64, PedImpostorRenderer_scale);
DSF_LAYOUT_ASSERT(offsetof(ViewportIndex, sentinel) == 0x5C, ViewportIndex_sentinel);
DSF_LAYOUT_ASSERT(offsetof(ShiftSubmissionStorage, boundsStream) == 0xFA10, ShiftSubmissionStorage_boundsStream);
DSF_LAYOUT_ASSERT(offsetof(ShiftSubmissionStorage, payloadStream) == 0x109D0, ShiftSubmissionStorage_payloadStream);
DSF_LAYOUT_ASSERT(offsetof(ShiftSubmissionStorage, maskStream) == 0x11990, ShiftSubmissionStorage_maskStream);
DSF_LAYOUT_ASSERT(offsetof(ShiftSubmissionStorage, groupStream) == 0x11D90, ShiftSubmissionStorage_groupStream);

struct SkidmarkSample {
    uint32_t words[12];
    float alpha;
    float parameter;
    float timestamp;
    uint32_t padding;

    void Copy(const SkidmarkSample *src);
};

struct RenderVector4 {
    float x, y, z, w;
    void RotateLeftYZWX(RenderVector4 *out) const;
};

DSF_LAYOUT_ASSERT(sizeof(SkidmarkSample) == 0x40, skidmark_sample_size);
DSF_LAYOUT_ASSERT(offsetof(SkidmarkSample, alpha) == 0x30, skidmark_sample_alpha);
DSF_LAYOUT_ASSERT(offsetof(SkidmarkSample, timestamp) == 0x38, skidmark_sample_timestamp);
DSF_LAYOUT_ASSERT(sizeof(RenderVector4) == 16, render_vector_size);

DSF_LAYOUT_ASSERT(offsetof(PedImpostorRenderer, atlas_grid_dims) == 0x74, PedImpostorRenderer_sprite_grid);

struct ShiftHierarchyData {
    uint8_t pad00[0xA2A8];
    uint32_t nodeCount;
};

struct ShiftHierarchy {
    uint8_t pad00[0x17C];
    ShiftHierarchyData *data;
    uint8_t pad180[8];
    const uint8_t *visibilityBits;

    void SkipSubtreeVisibilityBits(uint32_t node, int32_t *cursor) const;
};

DSF_LAYOUT_ASSERT(offsetof(ShiftHierarchyData, nodeCount) == 0xA2A8, shift_hierarchy_node_count);
DSF_LAYOUT_ASSERT(offsetof(ShiftHierarchy, data) == 0x17C, shift_hierarchy_data);
DSF_LAYOUT_ASSERT(offsetof(ShiftHierarchy, visibilityBits) == 0x188, shift_hierarchy_bits);

#endif
