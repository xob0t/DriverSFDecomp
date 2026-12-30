#ifndef DSF_PENDING_LOAD_REQUEST_H
#define DSF_PENDING_LOAD_REQUEST_H
#include "common/dsf_base.h"

struct PendingLoadRequestKey {
    uint16_t m_bankId;    // +0x00
    bool8_t  m_isMission; // +0x02
    uint8_t  m_pad03;     // +0x03
};

struct PendingLoadRequest {
    uint32_t              m_a;   // +0x00
    PendingLoadRequestKey m_key; // +0x04

    bool operator==(const PendingLoadRequestKey &rhs) const {
        return rhs.m_bankId == m_key.m_bankId && rhs.m_isMission == m_key.m_isMission;
    }
};

struct PendingLoadRequestPool {
    IntrusiveNode<PendingLoadRequest>        *m_poolFreeHead; // +0x00
    uint32_t                                  m_freeCount;    // +0x04
    uint32_t                                  m_activeCount;  // +0x08
    IntrusiveNode<PendingLoadRequest>         m_nodes[10];    // +0x0C..+0xAB
    IntrusiveListSentinel<PendingLoadRequest> m_sentinel;     // +0xAC..+0xB3

    void PushBack(const PendingLoadRequest &val);

    PendingLoadRequestPool() {
        m_poolFreeHead = &m_nodes[0];
        m_freeCount = 0;
        m_activeCount = 0;
        IntrusiveNode<PendingLoadRequest> *end = reinterpret_cast<IntrusiveNode<PendingLoadRequest> *>(&m_sentinel);
        m_sentinel.next = end;
        m_sentinel.prev = end;
    }

    void Clear() {
        m_freeCount = 0;
        m_activeCount = 0;
        IntrusiveNode<PendingLoadRequest> *end = reinterpret_cast<IntrusiveNode<PendingLoadRequest> *>(&m_sentinel);
        m_sentinel.next = end;
        m_sentinel.prev = end;
        m_poolFreeHead = &m_nodes[0];
    }
};


DSF_LAYOUT_ASSERT(sizeof(PendingLoadRequest) == 0x08, pending_request_size);
DSF_LAYOUT_ASSERT(offsetof(PendingLoadRequest, m_key) == 0x04, pending_request_key);
DSF_LAYOUT_ASSERT(sizeof(PendingLoadRequestPool) == 0xB4, pending_pool_size);
DSF_LAYOUT_ASSERT(offsetof(PendingLoadRequestPool, m_nodes) == 0x0C, pending_pool_nodes);
DSF_LAYOUT_ASSERT(offsetof(PendingLoadRequestPool, m_sentinel) == 0xAC, pending_pool_sentinel);
#endif
