#include "network/AsyncNetUiReplay1Hop.h"

// FUNCTION: DRIVER 0x00869040
void AsyncSpoolTaskQueue::EnqueueCallback(SystemEventListenerPtr listener, int32_t mode) {
    BlockedLaneEntry packed;
    packed.m_words[0] = 0;
    memcpy(&packed.m_words[1], &listener, sizeof(listener));
    packed.m_words[2] = static_cast<uint32_t>(mode);
    IntrusiveNode<BlockedLaneEntry> *node = AllocNode(packed);
    IntrusiveNode<BlockedLaneEntry> *end =
        reinterpret_cast<IntrusiveNode<BlockedLaneEntry> *>(&m_sentinel);
    node->prev = m_sentinel.prev;
    node->next = end;
    m_sentinel.prev->next = node;
    m_sentinel.prev = node;
}

// FUNCTION: DRIVER 0x00868FF0
void AsyncSpoolTaskQueue::EnqueueTask(ObjectHandle<IAsyncSpoolTask> task) {
    BlockedLaneEntry packed;
    memcpy(&packed.m_words[0], &task, sizeof(task));
    packed.m_words[1] = 0;
    packed.m_words[2] = 0;
    IntrusiveNode<BlockedLaneEntry> *node = AllocNode(packed);
    IntrusiveNode<BlockedLaneEntry> *end =
        reinterpret_cast<IntrusiveNode<BlockedLaneEntry> *>(&m_sentinel);
    node->prev = m_sentinel.prev;
    node->next = end;
    m_sentinel.prev->next = node;
    m_sentinel.prev = node;
}

// FUNCTION: DRIVER 0x007471A0
ReplayClientKeyInsertResult ReplayClientKeyMap::Insert(const ReplayClientKeyValue &val) {
    uint32_t key = val.m_words[0];
    uint32_t bucket = key % 13u;
    ReplayClientKeyNode **slot = &m_index.m_buckets[bucket];
    for (ReplayClientKeyNode *cur = *slot; cur != 0; cur = cur->prev) {
        if (cur->value.m_words[0] == key) {
            return ReplayClientKeyInsertResult(cur, false);
        }
    }
    ReplayClientKeyNode *node = AllocNode(val);
    if (*slot != 0) {
        node->next = (*slot)->next;
        node->prev = (*slot)->prev;
        (*slot)->next = node;
        (*slot)->prev = node;
    } else {
        node->next = m_index.m_iterHead;
        node->prev = 0;
        *slot = node;
        m_index.m_iterHead = node;
    }
    return ReplayClientKeyInsertResult(node, true);
}

// FUNCTION: DRIVER 0x006DC050
ProfileStatsDisplay::ProfileStatsDisplay() {
    m_isInitialized = 0;
    for (int32_t i = 0; i < 0x47; ++i) {
        Game_StrncpySafe(m_entries[i], 0x2D, "", 0x2D);
    }
}

// FUNCTION: DRIVER 0x004EE970
void ScriptedBuffer::StopReading() {
    m_isReading = 0;
    m_stream.RewindRead();
}

// FUNCTION: DRIVER 0x0054BA60
void SoundProgressionService::PlayBoundaryPushbackEvent() {
    m_emitter->PostEventSimple(0x8292AB57u);
}
