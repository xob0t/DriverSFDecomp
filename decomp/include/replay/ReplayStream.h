#ifndef DSF_DECOMP_REPLAY_STREAM_H
#define DSF_DECOMP_REPLAY_STREAM_H

#include "dsf_decomp.h"
#include <stddef.h>
#include <string.h>

class ReplayPlatformHost {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual bool IsLoggingEnabled() = 0; // +0x10
};

class ReplayStreamEngine {
public:
    uint8_t             m_pad_00[0x1C];
    ReplayPlatformHost *m_platformHost; // +0x1C

    static ReplayStreamEngine *Get() {
        if (!s_instance) {
            s_instance = CreateSingleton();
        }
        return s_instance;
    }

    static ReplayStreamEngine *s_instance;
    static ReplayStreamEngine * __cdecl CreateSingleton();
};

extern void __cdecl ReplayLog_WriteError(const char *file, const char *fmt, ...);
extern uint32_t __cdecl Replay_Compress(const void *src, uint32_t srcSize, void *dst, uint32_t dstCap);

#include "replay/ReplayStreamHeader.h"

struct ReplayHeaderPage {
    uint32_t           m_endianFlag;           // +0x0000
    uint32_t           m_validStreamEndOffset; // +0x0004
    ReplayStreamHeader m_header;               // +0x0008..+0x7FFF
};

struct ReplayBlockHeader {
    uint32_t m_blockSize;        // +0x00
    uint32_t m_uncompressedSize; // +0x04
};

#include "replay/ReplayEventEnvelope.h"

struct ReplaySeekTrackEntry {
    uint32_t m_streamOffset; // +0x00
    bool8_t  m_isCommitted;  // +0x04
    uint8_t  m_pad[3];       // +0x05..+0x07
};

struct ReplaySeekTrackNode {
    ReplaySeekTrackNode *m_prev;  // +0x00
    ReplaySeekTrackNode *m_next;  // +0x04
    ReplaySeekTrackEntry m_value; // +0x08
};

struct ReplaySeekTrackSentinel {
    ReplaySeekTrackNode *m_prev; // +0x00
    ReplaySeekTrackNode *m_next; // +0x04
};

class ReplaySeekTrackList {
public:
    ReplaySeekTrackNode     *m_poolFreeHead; // +0x000
    uint32_t                 m_freeCount;    // +0x004
    uint32_t                 m_activeCount;  // +0x008
    ReplaySeekTrackNode      m_nodes[64];    // +0x00C..+0x40B
    ReplaySeekTrackSentinel  m_sentinel;     // +0x40C..+0x413

    void PushBack(const ReplaySeekTrackEntry &entry);
};

struct ReplayClientKeyValue {
    uint32_t             m_clientId; // +0x00
    ReplayEventEnvelope *m_head;     // +0x04
    ReplayEventEnvelope *m_tail;     // +0x08
};

struct ReplayClientKeyNode {
    ReplayClientKeyNode *m_bucketNext; // +0x00
    ReplayClientKeyNode *m_iterNext;   // +0x04
    uint32_t             m_clientId;   // +0x08
    ReplayEventEnvelope *m_head;       // +0x0C
    ReplayEventEnvelope *m_tail;       // +0x10
};

struct ReplayClientKeyInsertResult {
    ReplayClientKeyNode *m_node;
    bool8_t              m_inserted;
    uint8_t              m_pad[3];
};

class ReplayClientKeyMap {
public:
    struct Iterator {
        ReplayClientKeyNode *m_node;
        Iterator(ReplayClientKeyNode *n = 0) : m_node(n) {}
        bool operator==(const Iterator &other) const { return m_node == other.m_node; }
        bool operator!=(const Iterator &other) const { return m_node != other.m_node; }
    };

    struct Index {
        ReplayClientKeyNode *m_buckets[13]; // +0x00..+0x33
        ReplayClientKeyNode *m_iterHead;    // +0x34..+0x37
    };

    void                *m_poolPtr;      // +0x000
    uint32_t             m_freeCount;    // +0x004
    uint32_t             m_activeCount;  // +0x008
    ReplayClientKeyNode  m_nodes[12];    // +0x00C..+0x0FB
    Index                m_index;        // +0x0FC..+0x133

    ReplayClientKeyInsertResult Insert(const ReplayClientKeyValue &val);

    void Clear() {
        m_poolPtr = m_nodes;
        m_freeCount = 0;
        m_activeCount = 0;
        Index *index = &m_index;
        if (index != 0) {
            memset(index, 0, sizeof(*index));
        }
    }

    Iterator End() const {
        return Iterator(0);
    }

    __forceinline Iterator Find(uint32_t key) const {
        ReplayClientKeyNode *result = 0;
        for (ReplayClientKeyNode *node = m_index.m_buckets[key % 13]; node != 0; node = node->m_bucketNext) {
            if (node->m_clientId == key) {
                result = node;
                break;
            }
        }
        return Iterator(result);
    }
};

#define REPLAY_MAP_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
REPLAY_MAP_STATIC_ASSERT(sizeof(ReplayClientKeyMap::Index) == 0x38, assert_key_index_size);
REPLAY_MAP_STATIC_ASSERT(offsetof(ReplayClientKeyMap::Index, m_iterHead) == 0x34, assert_key_index_head);
REPLAY_MAP_STATIC_ASSERT(offsetof(ReplayClientKeyMap, m_index) == 0xFC, assert_key_map_index);
REPLAY_MAP_STATIC_ASSERT(sizeof(ReplayClientKeyMap) == 0x134, assert_key_map_size);
#undef REPLAY_MAP_STATIC_ASSERT

typedef void (__cdecl *ReplaySeekEvictedCallback)(uint32_t streamOffset, void *ctx);
typedef void (__cdecl *ReplayKeyParsedCallback)(ReplayEventEnvelope *env, void *ctx);

class ReplayStream {
public:
    __declspec(noinline) virtual ~ReplayStream();         // +0x00
    virtual void VFunc04() = 0;                           // +0x04
    virtual void VFunc08() = 0;                           // +0x08
    virtual bool IsBusy() = 0;                            // +0x0C
    virtual void SeekRaw(uint32_t offset) = 0;            // +0x10
    virtual void ReadRaw(void *dst, uint32_t size) = 0;   // +0x14
    virtual void WriteRaw(const void *src, uint32_t size) = 0; // +0x18
    virtual void VFunc1C() = 0;                           // +0x1C
    virtual void VFunc20() = 0;                           // +0x20
    virtual uint32_t GetMaxStreamSize() = 0;              // +0x24

    uint32_t GetRingDistance(const uint8_t *from, const uint8_t *to) const {
        if (to >= from) {
            return (uint32_t)(to - from);
        }
        return m_ringBufSize - (uint32_t)(from - to);
    }

    ReplayEventEnvelope *GetEventKeyHead() const;
    void SetKeyParsedCallback(ReplayKeyParsedCallback cb, void *ctx);
    void SetSeekEvictedCallback(ReplaySeekEvictedCallback cb, void *ctx);
    void EndChunkedEvent();
    uint8_t *RingAdvancePtr(uint8_t *ptr, uint32_t delta) const;
    uint32_t GetRingFreeBytes() const;
    void MarkSeekPointsCommitted(uint32_t rangeStart, uint32_t rangeEnd);
    bool NeedsIOService() const;
    void SeekToOffset(uint32_t targetOffset);
    ReplayEventEnvelope *GetClientKeyHead(uint32_t clientId) const;
    void EvictOverwrittenSeekPoints(uint32_t rangeStart, uint32_t rangeEnd);
    void RegisterSeekPoint(uint32_t streamOffset);
    void IndexParsedKey(ReplayEventEnvelope *env);
    uint32_t ComputeAndRegisterSeekPoint();
    void WriteEvent(uint16_t clientId, bool isKeyframe, float timestamp, const void *payload, uint32_t payloadSize);
    void ValidateKeyChain(const ReplayEventEnvelope *head, const ReplayEventEnvelope *tail) const;
    void BeginChunkedEvent(uint16_t clientId, bool isEvent, float timestamp);
    void AppendChunkedEventData(const void *data, uint32_t size);
    void ValidateAllKeyChains() const;
    void AdvanceRingTail();
    void Update();
    ReplayEventEnvelope *PopEventKey();

    void WriteBytesToRing(const void *data, uint32_t size);
    void ServiceRead();
    void ServiceWrite();

    int32_t                   m_mode;                 // +0x0004 (0=READ, 1=WRITE)
    ReplayHeaderPage          m_headerPage;           // +0x0008..+0x8007
    ReplaySeekTrackList       m_seekTracker;          // +0x8008..+0x841B
    ReplayClientKeyMap        m_clientMap;            // +0x841C..+0x854F
    uint32_t                  m_pad_8550;             // +0x8550..+0x8553
    ReplayEventEnvelope      *m_eventKeyHead;         // +0x8554
    ReplayEventEnvelope      *m_eventKeyTail;         // +0x8558
    uint32_t                  m_ringBufSize;          // +0x855C
    uint8_t                  *m_ringBufBase;          // +0x8560
    uint8_t                  *m_ringFlushPtr;         // +0x8564
    uint8_t                  *m_ringWritePtr;         // +0x8568
    uint8_t                  *m_ringParsePtr;         // +0x856C
    ReplaySeekEvictedCallback m_onSeekEvictedCb;      // +0x8570
    void                     *m_onSeekEvictedCtx;     // +0x8574
    ReplayKeyParsedCallback   m_onKeyParsedCb;        // +0x8578
    void                     *m_onKeyParsedCtx;       // +0x857C
    uint32_t                  m_streamBytePos;        // +0x8580
    uint32_t                  m_pendingIOBytes;       // +0x8584
    uint32_t                  m_seekSkipBytes;        // +0x8588
    bool8_t                   m_reachedEndOfStream;   // +0x858C
    uint8_t                   m_pad_858D[3];          // +0x858D..+0x858F
    uint32_t                 *m_chunkedEventSizePtr;  // +0x8590
    bool8_t                   m_isBigEndian;          // +0x8594
    bool8_t                   m_isOpen;               // +0x8595
    uint8_t                   m_pad_8596[2];          // +0x8596..+0x8597
};

class ReplayMemStream : public ReplayStream {
public:
    virtual ~ReplayMemStream() {}
    virtual void VFunc04() {}
    virtual void VFunc08() {}
    virtual bool IsBusy() { return false; }
    virtual void SeekRaw(uint32_t offset) {}
    virtual void ReadRaw(void *dst, uint32_t size) {}
    virtual void WriteRaw(const void *src, uint32_t size);
    virtual void VFunc1C() {}
    virtual void VFunc20() {}
    virtual uint32_t GetMaxStreamSize();

    void FindCompressedBlock(
        uint32_t logicalOffset,
        uint32_t *outRawOffset,
        uint32_t *outIntraOffset,
        ReplayBlockHeader *outBlockHdr) const;

    ReplayMemStream *ScalarDeletingDtor(uint8_t flags);

    ReplayBlockHeader m_compressedBlockTable[512]; // +0x8598..+0x9597
    uint32_t          m_compressedBlockCount;      // +0x9598
    uint8_t          *m_backingBuffer;             // +0x959C
    uint32_t          m_backingBufferSize;         // +0x95A0
    uint32_t          m_currentOffset;             // +0x95A4
    uint32_t          m_maxWrittenOffset;          // +0x95A8
    uint32_t          m_logicalUncompressedSize;   // +0x95AC
    bool8_t           m_isCompressed;              // +0x95B0
    uint8_t           m_pad_95B1[3];               // +0x95B1..+0x95B3
};

template <typename T>
inline const T &MaxRef(const T &a, const T &b) {
    return (a < b) ? b : a;
}

#define DSF_REPLAY_STREAM_STATIC_ASSERT(cond, name) typedef char dsf_replay_stream_sa_##name[(cond) ? 1 : -1]
DSF_REPLAY_STREAM_STATIC_ASSERT(sizeof(ReplayHeaderPage) == 0x8000, ReplayHeaderPage_size);
DSF_REPLAY_STREAM_STATIC_ASSERT(offsetof(ReplayHeaderPage, m_header) == 0x08, ReplayHeaderPage_m_header);
DSF_REPLAY_STREAM_STATIC_ASSERT(offsetof(ReplayHeaderPage, m_header) + offsetof(ReplayStreamHeader, m_seekPoints) == 0x20, ReplayHeaderPage_m_seekPoints);
DSF_REPLAY_STREAM_STATIC_ASSERT(offsetof(ReplayHeaderPage, m_header) + offsetof(ReplayStreamHeader, m_metadataPayload) == 0x220, ReplayHeaderPage_m_metadataPayload);
DSF_REPLAY_STREAM_STATIC_ASSERT(sizeof(ReplaySeekTrackEntry) == 8, ReplaySeekTrackEntry_size);
DSF_REPLAY_STREAM_STATIC_ASSERT(offsetof(ReplaySeekTrackEntry, m_streamOffset) == 0, ReplaySeekTrackEntry_m_streamOffset);
DSF_REPLAY_STREAM_STATIC_ASSERT(offsetof(ReplaySeekTrackEntry, m_isCommitted) == 4, ReplaySeekTrackEntry_m_isCommitted);
DSF_REPLAY_STREAM_STATIC_ASSERT(sizeof(ReplaySeekTrackList) == 0x414, ReplaySeekTrackList_size);
DSF_REPLAY_STREAM_STATIC_ASSERT(offsetof(ReplaySeekTrackList, m_nodes) == 12, ReplaySeekTrackList_m_nodes);
DSF_REPLAY_STREAM_STATIC_ASSERT(offsetof(ReplaySeekTrackList, m_sentinel) == 0x40C, ReplaySeekTrackList_m_sentinel);
DSF_REPLAY_STREAM_STATIC_ASSERT(sizeof(ReplayClientKeyNode) == 0x14, ReplayClientKeyNode_size);
DSF_REPLAY_STREAM_STATIC_ASSERT(offsetof(ReplayClientKeyNode, m_iterNext) == 4, ReplayClientKeyNode_m_iterNext);
DSF_REPLAY_STREAM_STATIC_ASSERT(offsetof(ReplayClientKeyNode, m_clientId) == 8, ReplayClientKeyNode_m_clientId);
DSF_REPLAY_STREAM_STATIC_ASSERT(offsetof(ReplayClientKeyNode, m_tail) == 0x10, ReplayClientKeyNode_m_tail);
DSF_REPLAY_STREAM_STATIC_ASSERT(sizeof(ReplayStream) == 0x8598, ReplayStream_size);
DSF_REPLAY_STREAM_STATIC_ASSERT(offsetof(ReplayStreamEngine, m_platformHost) == 0x1C, ReplayStreamEngine_m_platformHost);
DSF_REPLAY_STREAM_STATIC_ASSERT(sizeof(ReplayClientKeyInsertResult) == 8, ReplayClientKeyInsertResult_size);
DSF_REPLAY_STREAM_STATIC_ASSERT(offsetof(ReplayClientKeyInsertResult, m_node) == 0, ReplayClientKeyInsertResult_m_node);
DSF_REPLAY_STREAM_STATIC_ASSERT(offsetof(ReplayClientKeyInsertResult, m_inserted) == 4, ReplayClientKeyInsertResult_m_inserted);
DSF_REPLAY_STREAM_STATIC_ASSERT(sizeof(ReplayMemStream) == 0x95B4, ReplayMemStream_size);
#undef DSF_REPLAY_STREAM_STATIC_ASSERT

#endif // DSF_DECOMP_REPLAY_STREAM_H
