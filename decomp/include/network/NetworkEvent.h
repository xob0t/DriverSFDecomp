#ifndef DSF_NETWORK_EVENT_H
#define DSF_NETWORK_EVENT_H

#include "common/dsf_integer_types.h"

struct NetworkEvent {
    int32_t m_eventId; // +0x00

    __forceinline NetworkEvent() {}
    __forceinline NetworkEvent(int32_t id) : m_eventId(id) {}
};

extern void __cdecl NetworkEventListeners_Broadcast(NetworkEvent *ev);

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(NetworkEvent) == 4, network_event_size);
DSF_LAYOUT_ASSERT(offsetof(NetworkEvent, m_eventId) == 0, network_event_id);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif // DSF_NETWORK_EVENT_H
