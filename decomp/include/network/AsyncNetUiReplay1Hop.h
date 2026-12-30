#ifndef DSF_SPIKE_000F07D2_ASYNC_NET_UI_REPLAY_1HOP_H
#define DSF_SPIKE_000F07D2_ASYNC_NET_UI_REPLAY_1HOP_H

#include "dsf_decomp.h"
#include "network/NetBitStream.h"
#include <stddef.h>
#include <string.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// ============================================================================
// Callee declarations (canonical Wave 7/8 COFF signatures)
// ============================================================================

// 0x00903BB0 (000F07C2): ?Game_StrncpySafe@@YAHPADIPBDI@Z
extern int32_t __cdecl Game_StrncpySafe(char *dst, uint32_t dstSize, const char *src, uint32_t maxCount);

// 0x0083B170 (000F07C3): ?AllocNode@BlockedLanePool144@@QAEPAU?$IntrusiveNode@UBlockedLaneEntry@@@@ABUBlockedLaneEntry@@@Z
// MSVC COMDAT-folded 12-byte payload pool allocator shared by AsyncSpoolTaskQueue & ReplayClientKeyMap.
struct BlockedLaneEntry {
    uint32_t m_words[3];
};

struct BlockedLanePool144 {
    void     *m_poolFreeHead; // +0x000
    uint32_t  m_freeCount;    // +0x004
    uint32_t  m_activeCount;  // +0x008

    IntrusiveNode<BlockedLaneEntry> *AllocNode(const BlockedLaneEntry &entry);
};

// 0x0084CDC0 (000F07C6): ?PostEventSimple@AudioEmitter@@QAEII@Z
class AudioEmitter {
public:
    uint32_t PostEventSimple(uint32_t eventId);
};

// ============================================================================
// AsyncSpoolTaskQueue (0x00869040, 0x00868FF0)
// ============================================================================

class IAsyncSpoolTask;

template <typename T>
struct ObjectHandle {
    T *m_ptr;
};

struct SystemEventListenerPtr {
    void *m_ptr;
};

struct AsyncSpoolTaskEntry {
    IAsyncSpoolTask       *m_task;     // +0x00
    SystemEventListenerPtr m_listener; // +0x04
    int32_t                m_mode;     // +0x08
};

class AsyncSpoolTaskQueue : public BlockedLanePool144 {
public:
    IntrusiveNode<BlockedLaneEntry>         m_nodes[100]; // +0x00C..+0x7DB
    IntrusiveListSentinel<BlockedLaneEntry> m_sentinel;   // +0x7DC..+0x7E3

    void EnqueueTask(ObjectHandle<IAsyncSpoolTask> task);
    void EnqueueCallback(SystemEventListenerPtr listener, int32_t mode);
};

// ============================================================================
// ReplayClientKeyMap (0x007471A0)
// ============================================================================

struct ReplayClientKeyValue : public BlockedLaneEntry {
};

typedef IntrusiveNode<BlockedLaneEntry> ReplayClientKeyNode;

struct ReplayClientKeyInsertResult {
    ReplayClientKeyNode *m_node;     // +0x00
    bool                 m_inserted; // +0x04
    uint8_t              m_pad[3];

    __forceinline ReplayClientKeyInsertResult(ReplayClientKeyNode *n, bool ins)
        : m_node(n), m_inserted(ins) {}
};

class ReplayClientKeyMap : public BlockedLanePool144 {
public:
    struct Index {
        ReplayClientKeyNode *m_buckets[13]; // +0x00..+0x33
        ReplayClientKeyNode *m_iterHead;    // +0x34..+0x37
    };

    ReplayClientKeyNode m_nodes[12]; // +0x00C..+0x0FB
    Index               m_index;     // +0x0FC..+0x133

    ReplayClientKeyInsertResult Insert(const ReplayClientKeyValue &val);
};

// ============================================================================
// ProfileStatsDisplay (0x006DC050)
// ============================================================================

struct ProfileStatsDisplay {
    char    m_entries[0x47][0x2D]; // +0x000..+0xC7A (71 * 45 = 0xC7B)
    bool8_t m_isInitialized;       // +0xC7B

    ProfileStatsDisplay();
};

// ============================================================================
// ScriptedBuffer (0x004EE970)
// ============================================================================

class ScriptedBuffer {
public:
    uint32_t     m_field00;        // +0x00
    uint32_t     m_isReading;      // +0x04
    uint32_t     m_field08;        // +0x08
    uint32_t     m_field0C;        // +0x0C
    NetBitStream m_stream;         // +0x10..+0xA3 (0x94-byte embedded NetBitStream)
    void        *m_ownerContainer; // +0xA4
    uint8_t      m_pad_A8[0x40];   // +0xA8..+0xE7

    void StopReading();
};

// ============================================================================
// SoundProgressionService (0x0054BA60)
// ============================================================================

class SoundProgressionService {
public:
    uint8_t       m_pad_00[0x2C];
    AudioEmitter *m_emitter; // +0x2C

    void PlayBoundaryPushbackEvent();
};

DSF_LAYOUT_ASSERT(sizeof(BlockedLaneEntry) == 0x0C, ble_size);
DSF_LAYOUT_ASSERT(sizeof(AsyncSpoolTaskEntry) == 0x0C, aste_size);
DSF_LAYOUT_ASSERT(offsetof(AsyncSpoolTaskQueue, m_nodes) == 0x0C, astq_nodes);
DSF_LAYOUT_ASSERT(offsetof(AsyncSpoolTaskQueue, m_sentinel) == 0x7DC, astq_sent);
DSF_LAYOUT_ASSERT(sizeof(ReplayClientKeyNode) == 0x14, rckn_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayClientKeyInsertResult) == 0x08, rckir_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayClientKeyMap::Index) == 0x38, rckmi_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayClientKeyMap, m_nodes) == 0x0C, rckm_nodes);
DSF_LAYOUT_ASSERT(offsetof(ReplayClientKeyMap, m_index) == 0xFC, rckm_idx);
DSF_LAYOUT_ASSERT(sizeof(ReplayClientKeyMap) == 0x134, rckm_size);
DSF_LAYOUT_ASSERT(sizeof(ProfileStatsDisplay) == 0xC7C, psd_size);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatsDisplay, m_isInitialized) == 0xC7B, psd_init);
DSF_LAYOUT_ASSERT(offsetof(ScriptedBuffer, m_isReading) == 0x04, sb_read);
DSF_LAYOUT_ASSERT(offsetof(ScriptedBuffer, m_stream) == 0x10, sb_bs);
DSF_LAYOUT_ASSERT(offsetof(ScriptedBuffer, m_ownerContainer) == 0xA4, sb_owner);
DSF_LAYOUT_ASSERT(sizeof(ScriptedBuffer) == 0xE8, sb_size);
DSF_LAYOUT_ASSERT(offsetof(SoundProgressionService, m_emitter) == 0x2C, sps_emit);

#endif // DSF_SPIKE_000F07D2_ASYNC_NET_UI_REPLAY_1HOP_H
