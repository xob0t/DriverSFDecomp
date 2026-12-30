#ifndef DSF_FIXED_EVENT_QUEUE_H
#define DSF_FIXED_EVENT_QUEUE_H
#include "common/dsf_base.h"
#include <stddef.h>
struct EventFeedEntry {
    int32_t  m_expiryMs;    // +0x00
    uint16_t m_message[64]; // +0x04..+0x83
    uint16_t m_title[64];   // +0x84..+0x103
};

DSF_LAYOUT_ASSERT(sizeof(EventFeedEntry) == 0x104, EventFeedEntry_size);
DSF_LAYOUT_ASSERT(offsetof(EventFeedEntry, m_message) == 0x04, EventFeedEntry_m_message);
DSF_LAYOUT_ASSERT(offsetof(EventFeedEntry, m_title) == 0x84, EventFeedEntry_m_title);

template <int Capacity>
struct FixedEventQueue {
    EventFeedEntry m_entries[Capacity];
    uint32_t       m_count;

    FixedEventQueue() : m_count(0) {}

    __forceinline void PushBack(const EventFeedEntry &entry) {
        EventFeedEntry *dst = &m_entries[m_count];
        if (dst != 0) {
            *dst = entry;
        }
        ++m_count;
    }

    struct Iterator {
        EventFeedEntry *m_ptr;
    };

    Iterator Erase(Iterator pos);
    Iterator Insert(Iterator pos, const EventFeedEntry &val);
};

typedef FixedEventQueue<4>  FixedEventQueue4;
typedef FixedEventQueue<64> FixedEventQueue64;

DSF_LAYOUT_ASSERT(offsetof(FixedEventQueue4, m_count) == 0x410, FixedEventQueue4_m_count);
DSF_LAYOUT_ASSERT(sizeof(FixedEventQueue4) == 0x414, FixedEventQueue4_size);
DSF_LAYOUT_ASSERT(offsetof(FixedEventQueue64, m_count) == 0x4100, FixedEventQueue64_m_count);
DSF_LAYOUT_ASSERT(sizeof(FixedEventQueue64) == 0x4104, FixedEventQueue64_size);

DSF_LAYOUT_ASSERT(offsetof(EventFeedEntry, m_expiryMs) == 0, EventFeedEntry_m_expiryMs);
DSF_LAYOUT_ASSERT(sizeof(FixedEventQueue4::Iterator) == sizeof(EventFeedEntry *), FixedEventQueue4_Iterator_size);
DSF_LAYOUT_ASSERT(sizeof(FixedEventQueue64::Iterator) == sizeof(EventFeedEntry *), FixedEventQueue64_Iterator_size);
#endif
