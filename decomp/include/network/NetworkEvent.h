#ifndef DSF_NETWORK_EVENT_H
#define DSF_NETWORK_EVENT_H

#include "common/dsf_integer_types.h"

struct NetworkEvent {
    int32_t m_eventId; // +0x00

    __forceinline NetworkEvent() {}
    __forceinline NetworkEvent(int32_t id) : m_eventId(id) {}
};

extern void __cdecl NetworkEventListeners_Broadcast(NetworkEvent *ev);

#endif // DSF_NETWORK_EVENT_H
