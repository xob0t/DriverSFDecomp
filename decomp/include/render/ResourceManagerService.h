#ifndef DSF_RENDER_RESOURCE_MANAGER_SERVICE_H
#define DSF_RENDER_RESOURCE_MANAGER_SERVICE_H

#include "render/ResourceSlotNode.h"

struct ResourceHashNode {
    uint64_t uid;          // +0x00
    ResourceHashNode *next;// +0x08
    ResourceSlotNode slot; // +0x0C (12 bytes)
};

struct ResourceRefSlot {
    ResourceRefSlot *next_free; // +0x00 (in free list)
    void *next_ref;             // +0x04 (in ref chain)
};

struct ResourceHashMap {
    ResourceHashNode *buckets[32768]; // +0x000000
    ResourceHashNode nodes[45000];    // +0x020000 (45000 * 24 = 0x107AC0)
    ResourceHashNode *free_head;      // +0x127AC0
    ResourceHashNode *bump_cursor;    // +0x127AC4

    void Initialize();
    ResourceSlotNode *Find(uint64_t uid);
    ResourceHashNode *Acquire(uint64_t uid, const ResourceSlotNode *init_slot);
    void Remove(uint64_t uid);
};

struct ResourceHandlePtr {
    const void *holder; // Address of a tagged UID or a pointer slot.
    ResourceHandlePtr() : holder(0) {}
    ResourceHandlePtr(const void *h) : holder(h) {}
};

struct ResourceReleaseList {
    typedef ResourceSlotNode::Holder Holder;
    Holder items[32768];             // +0x00000
    uint32_t count;                  // +0x20000

    void PushBack(Holder const &holder);
    Holder *Begin() { return items; }
    Holder *End() { return items + count; }
};

typedef char assert_resource_holder_size[sizeof(ResourceHandlePtr) == 4 ? 1 : -1];
typedef char assert_resource_slot_size[sizeof(ResourceSlotNode) == 12 ? 1 : -1];
typedef char assert_resource_queue_count[offsetof(ResourceReleaseList, count) == 0x20000 ? 1 : -1];

struct ResourceManager {
    ResourceHashMap hash_map;               // +0x000000..+0x127AC7
    void *deferred_ptrs[16384];             // +0x127AC8
    uint64_t pending_uids[16384];           // +0x137AC8
    uint32_t pending_ref_count;             // +0x157AC8
    uint16_t transient_id_links[13024];     // +0x157ACC (0x32E0 entries)
    uint16_t transient_id_free_head;        // +0x15E08C
    uint16_t pad_15e08e;                    // +0x15E08E
    ResourceReleaseList release_list;       // +0x15E090..+0x17E093
    ResourceRefSlot ref_slots[131072];      // +0x17E094 (0x20000 * 8 = 0x100000)
    ResourceRefSlot *ref_slot_free_head;    // +0x27E094

    ResourceManager *InitializeArenas();
    uint64_t AllocTransientId();
    __declspec(noinline) bool IsTransientId(uint64_t uid);
    __declspec(noinline) void DrainReleaseQueue();
    __declspec(noinline) ResourceSlotNode *FindTyped(uint64_t uid, uint32_t fourcc_tag);
    __declspec(noinline) ResourceHandlePtr ResolveHandlePtr(uint64_t *uid_ptr, uint32_t fourcc_tag);
    void ResolveInPlaceAny(void *handle_pair);
    void AddRef(uint64_t uid);
    void UnregisterRef(void *ref_ptr);
    void UnregisterRef(uint64_t *ref_slot);
    void Register(uint32_t type_tag, void **holder);
    void Replace(uint32_t type_tag, void **holder);
    __declspec(noinline) void ReleaseHandlePair(uint64_t uid);
};

DSF_LAYOUT_ASSERT(sizeof(ResourceHashMap) == 0x127AC8, ResourceHashMap_size);
DSF_LAYOUT_ASSERT(offsetof(ResourceHashMap, buckets) == 0, ResourceHashMap_buckets);
DSF_LAYOUT_ASSERT(offsetof(ResourceHashMap, nodes) == 0x20000, ResourceHashMap_nodes);
DSF_LAYOUT_ASSERT(offsetof(ResourceHashMap, free_head) == 0x127AC0, ResourceHashMap_free_head);
DSF_LAYOUT_ASSERT(offsetof(ResourceHashMap, bump_cursor) == 0x127AC4, ResourceHashMap_bump_cursor);
DSF_LAYOUT_ASSERT(sizeof(ResourceReleaseList) == 0x20004, ResourceReleaseList_size);
DSF_LAYOUT_ASSERT(offsetof(ResourceReleaseList, items) == 0, ResourceReleaseList_items);
DSF_LAYOUT_ASSERT(offsetof(ResourceReleaseList, count) == 0x20000, ResourceReleaseList_count);
DSF_LAYOUT_ASSERT(sizeof(ResourceManager) == 0x27E098, ResourceManager_size);
DSF_LAYOUT_ASSERT(offsetof(ResourceManager, hash_map) == 0, ResourceManager_hash_map);
DSF_LAYOUT_ASSERT(offsetof(ResourceManager, deferred_ptrs) == 0x127AC8, ResourceManager_deferred_ptrs);
DSF_LAYOUT_ASSERT(offsetof(ResourceManager, pending_uids) == 0x137AC8, ResourceManager_pending_uids);
DSF_LAYOUT_ASSERT(offsetof(ResourceManager, pending_ref_count) == 0x157AC8, ResourceManager_pending_ref_count);
DSF_LAYOUT_ASSERT(offsetof(ResourceManager, transient_id_links) == 0x157ACC, ResourceManager_transient_id_links);
DSF_LAYOUT_ASSERT(offsetof(ResourceManager, transient_id_free_head) == 0x15E08C, ResourceManager_transient_id_free_head);
DSF_LAYOUT_ASSERT(offsetof(ResourceManager, release_list) == 0x15E090, ResourceManager_release_list);
DSF_LAYOUT_ASSERT(offsetof(ResourceManager, ref_slots) == 0x17E094, ResourceManager_ref_slots);
DSF_LAYOUT_ASSERT(offsetof(ResourceManager, ref_slot_free_head) == 0x27E094, ResourceManager_ref_slot_free_head);

extern ResourceManager g_ResourceManager;

#endif
