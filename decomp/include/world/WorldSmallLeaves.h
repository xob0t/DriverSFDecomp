#ifndef DSF_WORLDSMALLLEAVES_H
#define DSF_WORLDSMALLLEAVES_H

#include "common/dsf_integer_types.h"
#include "world/AnimatedPropManager.h"
#include "render/EnvironmentLightingState.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class ChunkReader;

struct SpoolPackageHeader {
    uint8_t m_pad_00[0x18];
    uint8_t m_bucketMaxCounts[4];
};

struct SpoolEvictionLink {
    SpoolEvictionLink *m_prev;
    SpoolEvictionLink *m_next;
};

struct SpoolEvictionNode : SpoolEvictionLink {
    uint16_t m_incomingId;
    uint16_t m_victimId;
};

struct SpoolEvictionSwapMap {
    SpoolEvictionNode *m_freeHead;
    uint32_t m_freeCount;
    uint32_t m_activeCount;
    SpoolEvictionNode m_nodes[64];
    SpoolEvictionLink m_sentinel;
    uint8_t m_trailing[4];
};

struct SpoolFreeStack {
    uint32_t m_slots[64];
    uint32_t m_count;
};

struct SpoolPackageSlot {
    uint8_t m_pad_00[0x10];    // +0x00..+0x0F
    int32_t m_state;           // +0x10 (+0xAF78 in SpoolSystem for package 0)
    uint8_t m_pad_14[0x5720];
    SpoolFreeStack m_freeStacks[4]; // +0x5734
    uint8_t m_pad_5B44[0xE60];
    SpoolEvictionSwapMap m_evictionSwapMap; // +0x69A4
    uint8_t m_pad_6CBC[0x630];
    void *m_handler; // +0x72EC
    uint8_t m_pad_72F0[8];
    SpoolPackageHeader *m_header; // +0x72F8
    uint8_t m_pad_72FC[0x50];

    bool8_t IsEntityBeingEvicted(uint16_t entityId) const;
    bool IsEntityEvictionVictim(int16_t entityId) const;
    uint32_t GetFreeSlotCount(int32_t bucket) const;
    uint32_t GetMaxSpooledVehicles(int32_t bucketIndex);
};

class SpoolSystem {
public:
    uint8_t          m_pad_0000[0xAF68]; // +0x0000..+0xAF67
    SpoolPackageSlot m_packages[14];     // +0xAF68..+0x6FD8F (14 x 0x734C = 413224 B)

    uint32_t m_state; // +0x6FD90

    void SetPackageHandler(int32_t id, void *handler);
    bool8_t IsEntityBeingEvicted(int32_t packageId, uint16_t entityId);
    uint32_t GetPackageBucketCapacity(int32_t packageId, int32_t bucketIndex);
    bool8_t IsPackageReadyForRequests(int32_t packageId);
};

class ChunkBatchLoader {
public:
    uint8_t      m_pad_0000[0x1010]; // +0x0000..+0x100F
    ChunkReader *m_callbackReader;   // +0x1010
    uint32_t     m_callbackFlags;    // +0x1014

    void SetCompletionCallback(ChunkReader *reader, uint32_t flags);
};

DSF_LAYOUT_ASSERT(sizeof(SpoolEvictionLink) == 0x08, SpoolEvictionLink_size);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionLink, m_next) == 0x04, SpoolEvictionLink_next);
DSF_LAYOUT_ASSERT(sizeof(SpoolEvictionNode) == 0x0C, SpoolEvictionNode_size);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionNode, m_incomingId) == 0x08, SpoolEvictionNode_incoming);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionNode, m_victimId) == 0x0A, SpoolEvictionNode_victim);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionSwapMap, m_freeHead) == 0x00, SpoolEvictionSwapMap_freeHead);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionSwapMap, m_freeCount) == 0x04, SpoolEvictionSwapMap_freeCount);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionSwapMap, m_activeCount) == 0x08, SpoolEvictionSwapMap_activeCount);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionSwapMap, m_nodes) == 0x0C, SpoolEvictionSwapMap_nodes);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionSwapMap, m_sentinel) == 0x30C, SpoolEvictionSwapMap_sentinel);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionSwapMap, m_trailing) == 0x314, SpoolEvictionSwapMap_trailing);
DSF_LAYOUT_ASSERT(sizeof(SpoolEvictionSwapMap) == 0x318, SpoolEvictionSwapMap_size);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageSlot, m_evictionSwapMap) == 0x69A4, SpoolPackageSlot_swapMap);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageHeader, m_bucketMaxCounts) == 0x18, SpoolPackageHeader_counts);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageSlot, m_header) == 0x72F8, SpoolPackageSlot_header);
DSF_LAYOUT_ASSERT(offsetof(SpoolSystem, m_state) == 0x6FD90, SpoolSystem_state);
DSF_LAYOUT_ASSERT(sizeof(SpoolPackageSlot) == 0x734C, SpoolPackageSlot_size);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageSlot, m_state) == 0x10, SpoolPackageSlot_state);
DSF_LAYOUT_ASSERT(offsetof(SpoolSystem, m_packages) == 0xAF68, SpoolSystem_packages);

DSF_LAYOUT_ASSERT(sizeof(SpoolFreeStack) == 0x104, SpoolFreeStack_size);
DSF_LAYOUT_ASSERT(offsetof(SpoolFreeStack, m_count) == 0x100, SpoolFreeStack_count);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageSlot, m_freeStacks) == 0x5734, SpoolPackageSlot_freeStacks);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageSlot, m_handler) == 0x72EC, SpoolPackageSlot_handler);

DSF_LAYOUT_ASSERT(offsetof(ChunkBatchLoader, m_callbackReader) == 0x1010, ChunkBatchLoader_reader);
DSF_LAYOUT_ASSERT(offsetof(ChunkBatchLoader, m_callbackFlags) == 0x1014, ChunkBatchLoader_flags);

struct AmbientPathObjectManager {
    void InitSelfRef(AmbientPathObjectManager **outSelf);
};

struct SpolUid {
    uint32_t lo;
    uint32_t hi;
};

struct SpolList {
    SpolUid m_entries[1100];
    uint32_t m_count;

    uint32_t FindUid(uint32_t lo, uint32_t hi);
};

DSF_LAYOUT_ASSERT(sizeof(SpolUid) == 8, spol_uid_size);
DSF_LAYOUT_ASSERT(offsetof(SpolList, m_entries) == 0, spol_entries);
DSF_LAYOUT_ASSERT(offsetof(SpolList, m_count) == 0x2260, spol_count);

#endif // DSF_WORLDSMALLLEAVES_H
