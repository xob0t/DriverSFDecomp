#include "world/ResourceProviderPools.h"

// FUNCTION: DRIVER 0x00493D10
void AdvtResourcePool::DispatchRemove(ObjectHandle<AdvtResourceWrapper> wrapper) {
    ResourceEvent ev;
    ev.m_type = 1;
    ev.m_wrapper = wrapper.ptr;
    ProviderListenerPair *it = m_listeners.Begin();
    ProviderListenerPair *end = m_listeners.End();
    for (; it != end; ++it) {
        it->m_listener->OnResourceEvent(&ev, it->m_userData);
    }
}

// FUNCTION: DRIVER 0x00493FF0
void ModlProvider::DispatchAdd(ObjectHandle<ModlResourceWrapper> wrapper) {
    ResourceEvent ev;
    ev.m_type = 0;
    ev.m_wrapper = wrapper.ptr;
    ProviderListenerPair *it = m_listeners.Begin();
    ProviderListenerPair *end = m_listeners.End();
    for (; it != end; ++it) {
        it->m_listener->OnResourceEvent(&ev, it->m_userData);
    }
}

// FUNCTION: DRIVER 0x004945A0
void UidlManager::DispatchRemove(ObjectHandle<UidlResourceWrapper> wrapper) {
    ResourceEvent ev;
    ev.m_type = 1;
    ev.m_wrapper = wrapper.ptr;
    ProviderListenerPair *it = m_listeners.Begin();
    ProviderListenerPair *end = m_listeners.End();
    for (; it != end; ++it) {
        it->m_listener->OnResourceEvent(&ev, it->m_userData);
    }
}

// FUNCTION: DRIVER 0x00495280
void AmbientPathProvider::DispatchAdd(ObjectHandle<AmbientPathResourceWrapper> wrapper) {
    ResourceEvent ev;
    ev.m_type = 0;
    ev.m_wrapper = wrapper.ptr;
    ProviderListenerPair *it = m_listeners.Begin();
    ProviderListenerPair *end = m_listeners.End();
    for (; it != end; ++it) {
        it->m_listener->OnResourceEvent(&ev, it->m_userData);
    }
}
