#ifndef DSF_WORLD_BILLBOARD_MANAGER_H
#define DSF_WORLD_BILLBOARD_MANAGER_H

#include "common/dsf_base.h"

struct BillboardEntry {
    uint8_t pad00[0x18];
    uint32_t hash;
    uint16_t subId;
    uint8_t pad1E[2];
    int32_t id;
    uint8_t pad24[4];
};

struct BillboardBlendState {
    uint32_t hash;
    uint32_t subId;
    float delay;
    float duration;
    float elapsed;
    uint8_t direction;
    bool8_t active;
};

class BillboardManager {
public:
    BillboardEntry candidate_billboards[8];
    uint32_t candidate_count;
    uint8_t pad144[4];
    int32_t in_range_lua_ref;
    int32_t out_of_range_lua_ref;
    int32_t field150;
    uint8_t update_frame_countdown;
    bool8_t is_enabled;
    uint8_t pad156[2];
    BillboardEntry active_billboards[8];
    int32_t active_count;
    uint8_t pad29C[4];
    BillboardBlendState blend_state;

    BillboardManager();
    ~BillboardManager();
    void SetCallbackRange(float range);
    void Clear();
    void TickBlendTimer();
    void BlendBillBoardIn(int32_t id, float delay, float duration);
    void BlendBillBoardOut(int32_t id, float delay, float duration);
};

DSF_LAYOUT_ASSERT(sizeof(BillboardEntry) == 0x28, billboard_entry_size);
DSF_LAYOUT_ASSERT(offsetof(BillboardManager, candidate_count) == 0x140, BillboardManager_candidate_count);
DSF_LAYOUT_ASSERT(offsetof(BillboardManager, in_range_lua_ref) == 0x148, BillboardManager_in_range_lua_ref);
DSF_LAYOUT_ASSERT(offsetof(BillboardManager, out_of_range_lua_ref) == 0x14C, BillboardManager_out_of_range_lua_ref);
DSF_LAYOUT_ASSERT(offsetof(BillboardManager, field150) == 0x150, BillboardManager_field150);
DSF_LAYOUT_ASSERT(offsetof(BillboardManager, update_frame_countdown) == 0x154, BillboardManager_update_frame_countdown);
DSF_LAYOUT_ASSERT(offsetof(BillboardManager, is_enabled) == 0x155, BillboardManager_is_enabled);
DSF_LAYOUT_ASSERT(offsetof(BillboardManager, active_billboards) == 0x158, BillboardManager_active_billboards);
DSF_LAYOUT_ASSERT(offsetof(BillboardManager, active_count) == 0x298, BillboardManager_active_count);
DSF_LAYOUT_ASSERT(offsetof(BillboardManager, blend_state) == 0x2A0, BillboardManager_blend_state);
DSF_LAYOUT_ASSERT(offsetof(BillboardBlendState, hash) == 0x0, BillboardBlendState_hash);
DSF_LAYOUT_ASSERT(offsetof(BillboardBlendState, subId) == 0x4, BillboardBlendState_subId);
DSF_LAYOUT_ASSERT(offsetof(BillboardBlendState, delay) == 0x8, BillboardBlendState_delay);
DSF_LAYOUT_ASSERT(offsetof(BillboardBlendState, duration) == 0xC, BillboardBlendState_duration);
DSF_LAYOUT_ASSERT(offsetof(BillboardBlendState, elapsed) == 0x10, BillboardBlendState_elapsed);
DSF_LAYOUT_ASSERT(offsetof(BillboardBlendState, direction) == 0x14, BillboardBlendState_direction);
DSF_LAYOUT_ASSERT(offsetof(BillboardBlendState, active) == 0x15, BillboardBlendState_active);

DSF_LAYOUT_ASSERT(offsetof(BillboardEntry, hash) == 0x18, BillboardEntry_hash);
DSF_LAYOUT_ASSERT(offsetof(BillboardEntry, subId) == 0x1C, BillboardEntry_subId);
DSF_LAYOUT_ASSERT(offsetof(BillboardEntry, id) == 0x20, BillboardEntry_id);

struct BillboardEntryIter {
    BillboardEntry *m_ptr;

    BillboardEntryIter() {}
    BillboardEntryIter(BillboardEntry *p) : m_ptr(p) {}
};

struct BillboardEntryArray {
    BillboardEntry m_data[8];
    uint32_t       m_count;

    BillboardEntryIter Erase(BillboardEntryIter pos);
};
DSF_LAYOUT_ASSERT(offsetof(BillboardEntryArray, m_count) == 0x140, BillboardEntryArray_count);

#endif
