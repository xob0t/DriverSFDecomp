#include "render/D3D9RecyclePoolOps.h"

// FUNCTION: DRIVER 0x00BBDD70
bool TextureRecyclePoolOps::EvictOldest(
    ExpiredTextureRecycleList *evict_list,
    TextureRecycleBucket *bucket,
    int64_t cur_frame) {
    int64_t best_ts = 0x7FFFFFFFFFFFFFFFLL;
    RecycleEntry *it = bucket->Begin();
    RecycleEntry *best = bucket->End();
    for (; it != bucket->End(); ++it) {
        if (it->timestamp < best_ts) {
            best_ts = it->timestamp;
            best = it;
        }
    }
    if (best_ts + 3 < cur_frame) {
        evict_list->PushBack(best->uid);
        bucket->Erase(best);
        return true;
    }
    return false;
}

static __forceinline uint32_t BoolToRecycleResult(bool value) {
    if (value) {
        return 1u;
    }
    return 0u;
}

// FUNCTION: DRIVER 0x00BBDE50 SIZE 0xE1
uint32_t TextureRecyclePoolOps::EvictAllExpired(
    ExpiredTextureRecycleList *evict_list,
    TextureRecycleBucket *bucket,
    int64_t cur_frame) {
    bool all_evicted = true;
    for (RecycleEntry *it = bucket->Begin(); it != bucket->End(); ) {
        if (it->timestamp + 3 < cur_frame) {
            evict_list->PushBack(it->uid);
            bucket->Erase(it);
        } else {
            all_evicted = false;
            ++it;
        }
    }
    return BoolToRecycleResult(all_evicted);
}

// FUNCTION: DRIVER 0x00BBDFA0
bool BufferRecyclePoolOps::EvictOldest(
    ExpiredBufferRecycleList *evict_list,
    BufferRecycleBucket *bucket,
    int64_t cur_frame) {
    int64_t best_ts = 0x7FFFFFFFFFFFFFFFLL;
    RecycleEntry *it = bucket->Begin();
    RecycleEntry *best = bucket->End();
    for (; it != bucket->End(); ++it) {
        if (it->timestamp < best_ts) {
            best_ts = it->timestamp;
            best = it;
        }
    }
    if (best_ts + 3 < cur_frame) {
        evict_list->PushBack(best->uid);
        bucket->Erase(best);
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x00BBE080 SIZE 0xE1
uint32_t BufferRecyclePoolOps::EvictAllExpired(
    ExpiredBufferRecycleList *evict_list,
    BufferRecycleBucket *bucket,
    int64_t cur_frame) {
    bool all_evicted = true;
    for (RecycleEntry *it = bucket->Begin(); it != bucket->End(); ) {
        if (it->timestamp + 3 < cur_frame) {
            evict_list->PushBack(it->uid);
            bucket->Erase(it);
        } else {
            all_evicted = false;
            ++it;
        }
    }
    return BoolToRecycleResult(all_evicted);
}
