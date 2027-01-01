#ifndef DSF_UIDL_MANAGER_H
#define DSF_UIDL_MANAGER_H
#include "common/dsf_base.h"
#include "world/ResourceRegistry.h"
#include "world/ChunkResourceInterfaces.h"
class UidlResourceWrapper : public IResourceWrapper {
public:
    void *m_payload;
    UidlResourceWrapper() : m_payload(NULL) {}
};

struct NameHash;
struct UidlHashNode {
    UidlHashNode *m_next;   // +0x00
    uint32_t      m_pad04;  // +0x04
    uint32_t      m_hash;   // +0x08
    uint32_t      m_pad0C;  // +0x0C
    uint64_t      m_uid;    // +0x10
};

struct UidlHashTable {
    static const uint32_t kBucketCount = 2411;

    uint8_t       m_pad_0000[0xE110];
    UidlHashNode *m_buckets[kBucketCount]; // +0xE110

    __forceinline UidlHashNode *Find(uint32_t hash) const {
        UidlHashNode *node = m_buckets[hash % kBucketCount];
        while (node != 0 && node->m_hash != hash) {
            node = node->m_next;
        }
        return node;
    }
};

struct UidlTableSlot {
    uint32_t       m_key;   // +0x00
    UidlHashTable *m_table; // +0x04
};

class UidlManager {
public:
    void *m_vftable;
    FixedArray<ProviderListenerPair, 1> m_listeners;
    UidlTableSlot m_tables[26];  // +0x10..+0xDF
    uint32_t      m_tableCount;  // +0xE0
    FixedArray<UidlResourceWrapper *, 26> m_freeList; // +0xE4

    void DispatchRemove(ObjectHandle<UidlResourceWrapper> wrapper);
    ObjectHandle<UidlResourceWrapper> Acquire();
    void Release(const ObjectHandle<UidlResourceWrapper> &wrapper);
    uint64_t LookupUidByHash(const uint32_t *hash);
    uint64_t LookupUidByHash(const NameHash *hash);
};

DSF_LAYOUT_ASSERT(offsetof(UidlHashNode, m_hash) == 0x08, uidl_node_hash);
DSF_LAYOUT_ASSERT(offsetof(UidlHashNode, m_uid) == 0x10, uidl_node_uid);
DSF_LAYOUT_ASSERT(offsetof(UidlHashTable, m_buckets) == 0xE110, uidl_table_buckets);
DSF_LAYOUT_ASSERT(sizeof(UidlTableSlot) == 0x08, uidl_slot_size);
DSF_LAYOUT_ASSERT(offsetof(UidlManager, m_tables) == 0x10, uidl_mgr_tables);
DSF_LAYOUT_ASSERT(offsetof(UidlManager, m_tableCount) == 0xE0, uidl_mgr_count);

DSF_LAYOUT_ASSERT(offsetof(UidlResourceWrapper, m_payload) == 4, uidl_wrapper_payload);
DSF_LAYOUT_ASSERT(offsetof(UidlManager, m_freeList) == 0xE4, uidl_mgr_free);
DSF_LAYOUT_ASSERT(sizeof(UidlManager) == 0x150, uidl_mgr_size);
#endif
