#include "replay/ReplayStream.h"
#include "common/EnginePlatformHost.h"
#include <new>

static inline Engine *GetReplayEngine() {
    if (!g_Engine)
        g_Engine = Engine_GetSingleton();
    return g_Engine;
}

typedef char assert_ReplayHeaderPage_size[sizeof(ReplayHeaderPage) == 0x8000 ? 1 : -1];
typedef char assert_ReplaySeekTrackList_size[sizeof(ReplaySeekTrackList) == 0x414 ? 1 : -1];
typedef char assert_ReplayClientKeyMap_size[sizeof(ReplayClientKeyMap) == 0x134 ? 1 : -1];
typedef char assert_ReplayStream_size[sizeof(ReplayStream) == 0x8598 ? 1 : -1];
typedef char assert_ReplayMemStream_size[sizeof(ReplayMemStream) == 0x95B4 ? 1 : -1];

// FUNCTION: DRIVER 0x00745570
void ReplayMemStream::WriteRaw(const void *src, uint32_t size) {
    if (m_isCompressed) {
        if (m_currentOffset < 0x8000) {
            memcpy(m_backingBuffer + m_currentOffset, src, size);
            m_currentOffset += size;
            return;
        }
        if (m_backingBuffer == 0 || m_currentOffset + size > m_backingBufferSize) {
            m_currentOffset = 0xFFFFFFFFu;
        }
        if (m_currentOffset < m_backingBufferSize) {
            m_currentOffset += Replay_Compress(
                src, size, m_backingBuffer + m_currentOffset, m_backingBufferSize - m_currentOffset);
            m_maxWrittenOffset = MaxRef(m_maxWrittenOffset, m_currentOffset);
            return;
        }
    } else {
        memcpy(m_backingBuffer + m_currentOffset, src, size);
        m_currentOffset += size;
        m_maxWrittenOffset = MaxRef(m_maxWrittenOffset, m_currentOffset);
    }
}

// FUNCTION: DRIVER 0x00745640
void ReplayMemStream::FindCompressedBlock(
    uint32_t logicalOffset,
    uint32_t *outRawOffset,
    uint32_t *outIntraOffset,
    ReplayBlockHeader *outBlockHdr) const {
    uint32_t curLogical = 0x8000;
    uint32_t curRaw = 0x8000;
    for (uint32_t i = 0; i < m_compressedBlockCount; ++i) {
        if (logicalOffset >= curLogical &&
            logicalOffset < curLogical + m_compressedBlockTable[i].m_uncompressedSize) {
            *outRawOffset = curRaw;
            *outIntraOffset = logicalOffset - curLogical;
            *outBlockHdr = m_compressedBlockTable[i];
            return;
        }
        curLogical += m_compressedBlockTable[i].m_uncompressedSize;
        curRaw += m_compressedBlockTable[i].m_blockSize;
    }
    outBlockHdr->m_uncompressedSize = 0;
    outBlockHdr->m_blockSize = 0;
    *outIntraOffset = 0;
    *outRawOffset = 0;
}

// FUNCTION: DRIVER 0x00745980
ReplayMemStream *ReplayMemStream::ScalarDeletingDtor(uint8_t flags) {
    this->ReplayMemStream::~ReplayMemStream();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00745DF0
ReplayStream::~ReplayStream() {}

// FUNCTION: DRIVER 0x00745E00
ReplayEventEnvelope *ReplayStream::GetEventKeyHead() const {
    return m_eventKeyHead;
}

// FUNCTION: DRIVER 0x00745E10
void ReplayStream::SetKeyParsedCallback(ReplayKeyParsedCallback cb, void *ctx) {
    m_onKeyParsedCb = cb;
    m_onKeyParsedCtx = ctx;
}

// FUNCTION: DRIVER 0x00745E30
void ReplayStream::SetSeekEvictedCallback(ReplaySeekEvictedCallback cb, void *ctx) {
    m_onSeekEvictedCb = cb;
    m_onSeekEvictedCtx = ctx;
}

// FUNCTION: DRIVER 0x00745E50
void ReplayStream::EndChunkedEvent() {
    m_chunkedEventSizePtr = 0;
}

// FUNCTION: DRIVER 0x00745EA0
uint8_t *ReplayStream::RingAdvancePtr(uint8_t *ptr, uint32_t delta) const {
    uint8_t *end = m_ringBufBase + m_ringBufSize;
    ptr += delta;
    if (ptr >= end) {
        ptr -= m_ringBufSize;
    }
    return ptr;
}

// FUNCTION: DRIVER 0x00745F20
uint32_t ReplayStream::GetRingFreeBytes() const {
    if (m_ringFlushPtr == m_ringWritePtr) {
        return m_ringBufSize;
    }
    return GetRingDistance(m_ringWritePtr, m_ringFlushPtr);
}

// FUNCTION: DRIVER 0x00745F50
void ReplayStream::MarkSeekPointsCommitted(uint32_t rangeStart, uint32_t rangeEnd) {
    ReplaySeekTrackNode *end = reinterpret_cast<ReplaySeekTrackNode *>(&m_seekTracker.m_sentinel);
    for (ReplaySeekTrackNode *it = m_seekTracker.m_sentinel.m_next; it != end; it = it->m_next) {
        if (it->m_value.m_streamOffset >= rangeStart && it->m_value.m_streamOffset < rangeEnd) {
            it->m_value.m_isCommitted = 1;
        }
    }
}

// FUNCTION: DRIVER 0x00745F90
bool ReplayStream::NeedsIOService() const {
    if (!m_isOpen) {
        return false;
    }
    if (m_pendingIOBytes > 0) {
        return true;
    }
    if (m_mode == 1) {
        return GetRingDistance(m_ringFlushPtr, m_ringWritePtr) >= 0x8000;
    }
    return !m_reachedEndOfStream && (GetRingFreeBytes() > 0x8000);
}

// FUNCTION: DRIVER 0x00746000
void ReplayStream::SeekToOffset(uint32_t targetOffset) {
    while (IsBusy()) {
    }
    uint32_t skip = targetOffset % 0x8000;
    uint32_t aligned = targetOffset - skip;
    m_seekSkipBytes = skip;
    m_streamBytePos = aligned;
    SeekRaw(m_streamBytePos);

    m_clientMap.Clear();

    m_eventKeyHead = 0;
    m_eventKeyTail = 0;
    m_pendingIOBytes = 0;
    m_reachedEndOfStream = 0;
    m_ringParsePtr = m_ringBufBase;
    m_ringWritePtr = m_ringBufBase;
    m_ringFlushPtr = m_ringBufBase;
}

// FUNCTION: DRIVER 0x007460A0
ReplayEventEnvelope *ReplayStream::GetClientKeyHead(uint32_t clientId) const {
    ReplayClientKeyMap::Iterator it = m_clientMap.Find(clientId);
    if (it != m_clientMap.End()) {
        return it.m_node->m_head;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00746200
void ReplayStream::EvictOverwrittenSeekPoints(uint32_t rangeStart, uint32_t rangeEnd) {
    ReplaySeekTrackNode *end = reinterpret_cast<ReplaySeekTrackNode *>(&m_seekTracker.m_sentinel);
    ReplaySeekTrackNode *it = m_seekTracker.m_sentinel.m_next;
    while (it != end) {
        uint32_t offset = it->m_value.m_streamOffset;
        if (offset >= rangeStart && offset < rangeEnd && it->m_value.m_isCommitted != 0) {
            if (m_onSeekEvictedCb != 0) {
                m_onSeekEvictedCb(offset, m_onSeekEvictedCtx);
            }
            ReplaySeekTrackNode *prev = it->m_prev;
            ReplaySeekTrackNode *next = it->m_next;
            prev->m_next = next;
            next->m_prev = prev;
            it->m_prev = m_seekTracker.m_poolFreeHead;
            m_seekTracker.m_freeCount++;
            m_seekTracker.m_activeCount--;
            m_seekTracker.m_poolFreeHead = it;
            it = next;
        } else {
            it = it->m_next;
        }
    }
}

// FUNCTION: DRIVER 0x00746280
void ReplayStream::RegisterSeekPoint(uint32_t streamOffset) {
    if (m_seekTracker.m_activeCount == 64) {
        if (m_onSeekEvictedCb != 0) {
            m_onSeekEvictedCb(m_seekTracker.m_sentinel.m_next->m_value.m_streamOffset, m_onSeekEvictedCtx);
        }
        ReplaySeekTrackNode *first = m_seekTracker.m_sentinel.m_next;
        ReplaySeekTrackNode *next = first->m_next;
        first->m_prev = m_seekTracker.m_poolFreeHead;
        m_seekTracker.m_freeCount++;
        m_seekTracker.m_activeCount--;
        m_seekTracker.m_poolFreeHead = first;
        next->m_prev = reinterpret_cast<ReplaySeekTrackNode *>(&m_seekTracker.m_sentinel);
        m_seekTracker.m_sentinel.m_next = next;
    }
    ReplaySeekTrackEntry entry;
    entry.m_streamOffset = streamOffset;
    entry.m_isCommitted = (m_mode == 0) ? 1 : 0;
    m_seekTracker.PushBack(entry);
}

// FUNCTION: DRIVER 0x00746400
void ReplayStream::IndexParsedKey(ReplayEventEnvelope *env) {
    if (env->m_flags != 0) {
        if (m_eventKeyHead != 0) {
            m_eventKeyTail->m_next = env;
            m_eventKeyTail = env;
        } else {
            m_eventKeyTail = env;
            m_eventKeyHead = env;
        }
    } else {
        uint32_t clientId = env->m_clientId;
        ReplayClientKeyMap::Iterator it = m_clientMap.Find(clientId);
        if (it == m_clientMap.End()) {
            ReplayClientKeyValue val;
            val.m_clientId = clientId;
            val.m_head = env;
            val.m_tail = env;
            m_clientMap.Insert(val);
        } else {
            if (it.m_node->m_tail != 0) {
                it.m_node->m_tail->m_next = env;
            } else {
                it.m_node->m_head = env;
            }
            it.m_node->m_tail = env;
        }
    }
    env->m_next = 0;
    if (m_onKeyParsedCb != 0) {
        m_onKeyParsedCb(env, m_onKeyParsedCtx);
    }
}

// FUNCTION: DRIVER 0x007465C0
uint32_t ReplayStream::ComputeAndRegisterSeekPoint() {
    uint32_t offset = (m_streamBytePos - m_pendingIOBytes) + GetRingDistance(m_ringFlushPtr, m_ringWritePtr);
    if (offset > GetMaxStreamSize()) {
        offset = 0x8000 + GetRingDistance(m_ringFlushPtr, m_ringWritePtr);
    }
    RegisterSeekPoint(offset);
    return offset;
}

// FUNCTION: DRIVER 0x00746770
void ReplayStream::ValidateKeyChain(const ReplayEventEnvelope *head, const ReplayEventEnvelope *tail) const {
    if (head != 0) {
        const ReplayEventEnvelope *cur = head;
        do {
            if (cur == tail) {
                return;
            }
            cur = cur->m_next;
        } while (cur != 0);
        if (GetReplayEngine()->m_platformHost->IsLoggingEnabled()) {
            ReplayLog_WriteError("", "ReplaySystem: Key validation failed - never reached the end key.");
        }
    }
}

// FUNCTION: DRIVER 0x00746830
void ReplayStream::BeginChunkedEvent(uint16_t clientId, bool isEvent, float timestamp) {
    ReplayEventEnvelope env;
    env.m_next = 0;
    env.m_payloadSize = 0;
    env.m_clientId = clientId;
    env.m_timestamp = timestamp;
    env.m_flags = isEvent ? 1 : 0;

    m_chunkedEventSizePtr = reinterpret_cast<uint32_t *>(RingAdvancePtr(m_ringWritePtr, 8));
    WriteBytesToRing(&env, sizeof(env));
}

// FUNCTION: DRIVER 0x007468A0
void ReplayStream::AppendChunkedEventData(const void *data, uint32_t size) {
    *m_chunkedEventSizePtr += size;
    WriteBytesToRing(data, size);
}

// FUNCTION: DRIVER 0x007468C0
void ReplayStream::ValidateAllKeyChains() const {
    ValidateKeyChain(m_eventKeyHead, m_eventKeyTail);
    for (ReplayClientKeyNode *it = m_clientMap.m_index.m_iterHead; it != 0; it = it->m_iterNext) {
        ValidateKeyChain(it->m_head, it->m_tail);
    }
}

// FUNCTION: DRIVER 0x00746BF0
void ReplayStream::AdvanceRingTail() {
    uint8_t *oldest = m_ringParsePtr;
    for (ReplayClientKeyNode *it = m_clientMap.m_index.m_iterHead; it != 0; it = it->m_iterNext) {
        uint8_t *head = reinterpret_cast<uint8_t *>(it->m_head);
        if (head != 0) {
            if ((int32_t)GetRingDistance(m_ringFlushPtr, head) < (int32_t)GetRingDistance(m_ringFlushPtr, oldest)) {
                oldest = head;
            }
        }
    }
    uint8_t *eventHead = reinterpret_cast<uint8_t *>(m_eventKeyHead);
    if (eventHead != 0) {
        if ((int32_t)GetRingDistance(m_ringFlushPtr, eventHead) < (int32_t)GetRingDistance(m_ringFlushPtr, oldest)) {
            oldest = eventHead;
        }
    }
    m_ringFlushPtr = oldest;
    ValidateAllKeyChains();
}

// FUNCTION: DRIVER 0x00746CA0
void ReplayStream::Update() {
    if (m_isOpen) {
        if (m_mode == 0) {
            ServiceRead();
        } else if (m_mode == 1) {
            ServiceWrite();
        } else {
            if (GetReplayEngine()->m_platformHost->IsLoggingEnabled()) {
                ReplayLog_WriteError("", "ReplayStream: Unrecognised mode.");
            }
        }
    }
}

// FUNCTION: DRIVER 0x00746D00
ReplayEventEnvelope *ReplayStream::PopEventKey() {
    if (m_eventKeyHead != 0) {
        m_eventKeyHead = m_eventKeyHead->m_next;
        if (m_eventKeyHead == 0) {
            m_eventKeyTail = 0;
        }
        AdvanceRingTail();
        return m_eventKeyHead;
    }
    if (GetReplayEngine()->m_platformHost->IsLoggingEnabled()) {
        ReplayLog_WriteError("", "ReplayStream: There are no event keys to discard.");
    }
    return 0;
}

// FUNCTION: DRIVER 0x00746310
void ReplayStream::ServiceWrite() {
    if (IsBusy()) {
        return;
    }

    if (m_pendingIOBytes > 0) {
        // Wrap the x86 address before forming a pointer into the ring.
        uintptr_t p = reinterpret_cast<uintptr_t>(m_ringFlushPtr) + m_pendingIOBytes;
        if (p >= reinterpret_cast<uintptr_t>(m_ringBufBase) + m_ringBufSize) {
            p -= m_ringBufSize;
        }
        m_ringFlushPtr = reinterpret_cast<uint8_t *>(p);
        m_pendingIOBytes = 0;
    }

    if (GetRingDistance(m_ringFlushPtr, m_ringWritePtr) < 0x8000u) {
        return;
    }

    if (m_streamBytePos >= GetMaxStreamSize()) {
        m_streamBytePos = 0x8000u;
        SeekRaw(0x8000u);
    }

    m_streamBytePos += 0x8000u;
    EvictOverwrittenSeekPoints(m_streamBytePos - 0x8000u, m_streamBytePos);
    MarkSeekPointsCommitted(m_streamBytePos - 0x8000u, m_streamBytePos);
    WriteRaw(m_ringFlushPtr, 0x8000u);
    m_pendingIOBytes = 0x8000u;
}

// FUNCTION: DRIVER 0x00747140
void ReplaySeekTrackList::PushBack(const ReplaySeekTrackEntry &entry) {
    ReplaySeekTrackNode *node = m_poolFreeHead;
    if (m_freeCount) {
        ReplaySeekTrackNode *nextFree = node->m_prev;
        new (&node->m_value) ReplaySeekTrackEntry(entry);
        --m_freeCount;
        m_poolFreeHead = nextFree;
    } else {
        new (&node->m_value) ReplaySeekTrackEntry(entry);
        ++m_poolFreeHead;
    }
    ++m_activeCount;
    node->m_prev = m_sentinel.m_prev;
    node->m_next = reinterpret_cast<ReplaySeekTrackNode *>(&m_sentinel);
    m_sentinel.m_prev->m_next = node;
    m_sentinel.m_prev = node;
}

// FUNCTION: DRIVER 0x00745530 SIZE 7
uint32_t ReplayMemStream::GetMaxStreamSize() {
    return m_logicalUncompressedSize;
}

// FUNCTION: DRIVER 0x007467D0
void ReplayStream::WriteEvent(uint16_t clientId, bool isKeyframe, float timestamp, const void *payload, uint32_t payloadSize) {
    ReplayEventEnvelope env;
    env.m_next = 0;
    env.m_clientId = clientId;
    env.m_payloadSize = payloadSize;
    env.m_flags = isKeyframe ? 1 : 0;
    env.m_timestamp = timestamp;
    WriteBytesToRing(&env, sizeof(env));
    WriteBytesToRing(payload, payloadSize);
}
