#ifndef DSF_RESOURCE_OBJECT_POOL_OWNER_H
#define DSF_RESOURCE_OBJECT_POOL_OWNER_H

#include "common/dsf_base.h"

struct PointerFreeList;
struct GraphicsPoolSlot;

struct GraphicsPoolSet {
    GraphicsPoolSlot *slots;        // +0x00
    uint32_t          slot_count;   // +0x04
    uint8_t           pad_08[0x54]; // +0x08..+0x5B
};

struct ResourceObjectPoolOwner {
    uint8_t          pad_00[0x0C];    // +0x00..+0x0B
    GraphicsPoolSet  pool_sets[21];   // +0x0C..+0x797 (21 * 0x5C = 0x78C)
    uint8_t          pad_798[0xA8];   // +0x798..+0x83F
    int32_t          active_high_bank; // +0x840
    uint8_t          pad_844[0x2000]; // +0x844..+0x2843
    int32_t          high_handle_count; // +0x2844
    PointerFreeList *aux_handle_pool; // +0x2848

    void Free(void *holder);
    void FrameHighHandleBank_Reset();
    void Shutdown();
    void SelectActivePool(int32_t set_index, uint8_t flag, uint32_t slot_index, uint32_t arg4);
    void LocateHandle(void * const *handle_addr, uint32_t *out_set, uint32_t *out_slot, uint32_t *out_lane);
    void **AcquireAuxHandle(void *ptr, void *unused_owner);
    void ReleaseAuxHandle(void **handle);
};

DSF_LAYOUT_ASSERT(sizeof(GraphicsPoolSet) == 0x5C, graphics_pool_set_stride);
DSF_LAYOUT_ASSERT(sizeof(ResourceObjectPoolOwner) == 0x284C, graphics_owner_size);
DSF_LAYOUT_ASSERT(offsetof(ResourceObjectPoolOwner, pool_sets) == 0xC, ResourceObjectPoolOwner_pool_sets);
DSF_LAYOUT_ASSERT(offsetof(ResourceObjectPoolOwner, active_high_bank) == 0x840, ResourceObjectPoolOwner_active_high_bank);
DSF_LAYOUT_ASSERT(offsetof(ResourceObjectPoolOwner, high_handle_count) == 0x2844, ResourceObjectPoolOwner_high_handle_count);
DSF_LAYOUT_ASSERT(offsetof(ResourceObjectPoolOwner, aux_handle_pool) == 0x2848, ResourceObjectPoolOwner_aux_handle_pool);

extern ResourceObjectPoolOwner g_ResourceObjectPoolOwner;

#endif
