#ifndef DSF_RENDER_D3D9_RECYCLE_POOL_OPS_H
#define DSF_RENDER_D3D9_RECYCLE_POOL_OPS_H

#include "common/dsf_base.h"
#include <stddef.h>

// ============================================================================
// Deferred Recycle Cache Buckets (0x00BBDD70..0x00BBE161)
// ============================================================================

struct RecycleUidPair {
    uint32_t lo;
    uint32_t hi;
};

struct RecycleEntry {
    RecycleUidPair uid;       // +0x00
    int64_t        timestamp; // +0x08
};

template <uint32_t Capacity>
struct ExpiredRecycleUidList {
    RecycleUidPair items[Capacity];
    uint32_t       count;

    void PushBack(const RecycleUidPair &val) {
        RecycleUidPair *dst = items + count;
        if (dst != 0) {
            *dst = val;
        }
        ++count;
    }
};

template <uint32_t Capacity>
struct RecycleBucket {
    RecycleEntry entries[Capacity];
    uint32_t     count;

    RecycleEntry *Begin() { return entries; }
    RecycleEntry *End() { return entries + count; }

    __forceinline void Erase(RecycleEntry *pos) {
        RecycleEntry *src = pos + 1;
        RecycleEntry *end = entries + count;
        for (; src != end; ++src) {
            *(src - 1) = *src;
        }
        --count;
    }
};

typedef ExpiredRecycleUidList<6144>  ExpiredTextureRecycleList;
typedef ExpiredRecycleUidList<25600> ExpiredBufferRecycleList;
typedef RecycleBucket<192>           TextureRecycleBucket;
typedef RecycleBucket<320>           BufferRecycleBucket;

struct TextureRecyclePoolOps {
    bool     EvictOldest(ExpiredTextureRecycleList *evict_list, TextureRecycleBucket *bucket, int64_t cur_frame);
    uint32_t EvictAllExpired(ExpiredTextureRecycleList *evict_list, TextureRecycleBucket *bucket, int64_t cur_frame);
};

struct BufferRecyclePoolOps {
    bool     EvictOldest(ExpiredBufferRecycleList *evict_list, BufferRecycleBucket *bucket, int64_t cur_frame);
    uint32_t EvictAllExpired(ExpiredBufferRecycleList *evict_list, BufferRecycleBucket *bucket, int64_t cur_frame);
};

// Layout assertions
DSF_LAYOUT_ASSERT(sizeof(RecycleUidPair) == 0x08, RecycleUidPair_size);
DSF_LAYOUT_ASSERT(sizeof(RecycleEntry) == 0x10, RecycleEntry_size);
DSF_LAYOUT_ASSERT(offsetof(RecycleEntry, uid) == 0x00, RecycleEntry_uid);
DSF_LAYOUT_ASSERT(offsetof(RecycleEntry, timestamp) == 0x08, RecycleEntry_timestamp);
DSF_LAYOUT_ASSERT(offsetof(ExpiredTextureRecycleList, count) == 0xC000, ExpiredTextureRecycleList_count);
DSF_LAYOUT_ASSERT(offsetof(ExpiredBufferRecycleList, count) == 0x32000, ExpiredBufferRecycleList_count);
DSF_LAYOUT_ASSERT(offsetof(TextureRecycleBucket, count) == 0xC00, TextureRecycleBucket_count);
DSF_LAYOUT_ASSERT(offsetof(BufferRecycleBucket, count) == 0x1400, BufferRecycleBucket_count);
DSF_LAYOUT_ASSERT(sizeof(TextureRecyclePoolOps) == 1, TextureRecyclePoolOps_size);
DSF_LAYOUT_ASSERT(sizeof(BufferRecyclePoolOps) == 1, BufferRecyclePoolOps_size);

#endif // DSF_RENDER_D3D9_RECYCLE_POOL_OPS_H
