#ifndef DSF_UI_CALLBACK_TRACKER_LIST_H
#define DSF_UI_CALLBACK_TRACKER_LIST_H

#include "dsf_decomp.h"
#include <stddef.h>

class CallbackTrackerList {
public:
    void                         *m_poolFreeHead; // +0x00
    uint32_t                      m_freeCount;    // +0x04
    uint32_t                      m_activeCount;  // +0x08
    IntrusiveNode<void *>         m_nodes[4];     // +0x0C..+0x3B
    IntrusiveListSentinel<void *> m_sentinel;     // +0x3C..+0x43 (sizeof = 0x44)

    CallbackTrackerList()
        : m_poolFreeHead(&m_nodes[0])
        , m_freeCount(0)
        , m_activeCount(0)
    {
        IntrusiveNode<void *> *s = reinterpret_cast<IntrusiveNode<void *> *>(&m_sentinel);
        m_sentinel.next = s;
        m_sentinel.prev = s;
    }

    ~CallbackTrackerList();
};

#define TRACKER_STATIC_ASSERT(cond, name) typedef char assert_ui_tracker_##name[(cond) ? 1 : -1]
TRACKER_STATIC_ASSERT(sizeof(CallbackTrackerList) == 0x44, size);
TRACKER_STATIC_ASSERT(offsetof(CallbackTrackerList, m_nodes) == 0x0C, nodes);
TRACKER_STATIC_ASSERT(offsetof(CallbackTrackerList, m_sentinel) == 0x3C, sentinel);
#undef TRACKER_STATIC_ASSERT

#endif
