#include "world/ChunkProvidersAudio.h"
struct TypedResourceEvent : public ResourceEvent { uint32_t m_classId; };

// FUNCTION: DRIVER 0x00490400
void ScndProviderOwner::DispatchAdd(ObjectHandle<ScndResourceWrapper> wrapper, uint32_t classId) {
    TypedResourceEvent ev;
    ev.m_type = 0;
    ev.m_wrapper = wrapper.ptr;
    ev.m_classId = classId;
    ProviderListenerPair *it = m_listeners.Begin();
    ProviderListenerPair *end = m_listeners.End();
    for (; it != end; ++it) {
        it->m_listener->OnResourceEvent(&ev, it->m_userData);
    }
}
