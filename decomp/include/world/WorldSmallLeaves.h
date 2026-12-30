#ifndef DSF_WORLDSMALLLEAVES_H
#define DSF_WORLDSMALLLEAVES_H

#include "common/dsf_integer_types.h"
#include "world/AnimatedPropManager.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class ChunkReader;
struct MoodState {
    uint8_t m_opaque[0x04];
};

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

struct SpoolPackageSlot {
    uint8_t m_pad_00[0x10];    // +0x00..+0x0F
    int32_t m_state;           // +0x10 (+0xAF78 in SpoolSystem for package 0)
    uint8_t m_pad_14[0x6990];
    SpoolEvictionSwapMap m_evictionSwapMap; // +0x69A4
    uint8_t m_pad_6CBC[0x63C];
    SpoolPackageHeader *m_header; // +0x72F8
    uint8_t m_pad_72FC[0x50];

    bool8_t IsEntityBeingEvicted(uint16_t entityId) const;
    uint32_t GetMaxSpooledVehicles(int32_t bucketIndex);
};

class SpoolSystem {
public:
    uint8_t          m_pad_0000[0xAF68]; // +0x0000..+0xAF67
    SpoolPackageSlot m_packages[14];     // +0xAF68..+0x6FD8F (14 x 0x734C = 413224 B)

    uint32_t m_state; // +0x6FD90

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

class EnvironmentLightingState {
public:
    uint8_t   m_pad_000[0x498];  // +0x000..+0x497
    MoodState m_activeMoodState; // +0x498

    MoodState *GetActiveMoodState();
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
DSF_LAYOUT_ASSERT(offsetof(ChunkBatchLoader, m_callbackReader) == 0x1010, ChunkBatchLoader_reader);
DSF_LAYOUT_ASSERT(offsetof(ChunkBatchLoader, m_callbackFlags) == 0x1014, ChunkBatchLoader_flags);
DSF_LAYOUT_ASSERT(offsetof(EnvironmentLightingState, m_activeMoodState) == 0x498, EnvironmentLightingState_mood);

#endif // DSF_WORLDSMALLLEAVES_H
