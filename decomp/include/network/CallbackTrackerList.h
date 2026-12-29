#ifndef DSF_NETWORK_CALLBACK_TRACKER_LIST_H
#define DSF_NETWORK_CALLBACK_TRACKER_LIST_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

struct CallbackHandle;
struct OnlineDialogCallbackHandle;

class CallbackTrackerList {
public:
    struct Node {
        Node *prev;
        Node *next;
        void *value;
    };
    struct Sentinel {
        Node *prev;
        Node *next;
    };

    Node    *m_poolFreeHead; // +0x00
    uint32_t m_freeCount;    // +0x04
    uint32_t m_activeCount;  // +0x08
    uint8_t  m_storage[4 * sizeof(Node)]; // +0x0C (0x30 bytes)
    Sentinel m_sentinel;     // +0x3C (0x08 bytes)

    __forceinline CallbackTrackerList() {
        m_freeCount = 0;
        m_activeCount = 0;
        m_poolFreeHead = reinterpret_cast<Node *>(m_storage);
        Node *end = reinterpret_cast<Node *>(&m_sentinel);
        m_sentinel.next = end;
        m_sentinel.prev = end;
    }

    ~CallbackTrackerList() {
        ClearAndInvalidateAll();
    }

    void RegisterHandle(OnlineDialogCallbackHandle *handle);
    void UnregisterHandle(OnlineDialogCallbackHandle *handle);
    void UnregisterHandle(CallbackHandle *handle);
    void ClearAndInvalidateAll();
};

#define TRACKER_STATIC_ASSERT(cond, name) typedef char assert_network_tracker_##name[(cond) ? 1 : -1]
TRACKER_STATIC_ASSERT(sizeof(CallbackTrackerList::Node) == 0x0C, node_size);
TRACKER_STATIC_ASSERT(offsetof(CallbackTrackerList::Node, value) == 8, node_value);
TRACKER_STATIC_ASSERT(sizeof(CallbackTrackerList) == 0x44, size);
TRACKER_STATIC_ASSERT(offsetof(CallbackTrackerList, m_storage) == 0x0C, nodes);
TRACKER_STATIC_ASSERT(offsetof(CallbackTrackerList, m_sentinel) == 0x3C, sentinel);
#undef TRACKER_STATIC_ASSERT

#endif
