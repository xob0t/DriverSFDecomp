#include "world/ResourceProviderPools.h"

// FUNCTION: DRIVER 0x00493890
AdvtIdHandle AdvtResourceWrapper::GetId() const {
    return AdvtIdHandle(m_header->m_id);
}

// FUNCTION: DRIVER 0x00493C80
void AdvtResourcePool::VCallSubmitCamera(PointerArgHandle cameraOrView) {
    SubmitCamera(cameraOrView.m_ptr);
}

// FUNCTION: DRIVER 0x00493CA0
ObjectHandle<AdvtResourceWrapper> AdvtResourcePool::Acquire() {
    AdvtResourceWrapper *wrapper = m_freeList.Back();
    m_freeList.PopBack();
    return ObjectHandle<AdvtResourceWrapper>(wrapper);
}

// FUNCTION: DRIVER 0x00493DB0
void AdvtResourcePool::Release(const ObjectHandle<AdvtResourceWrapper> &wrapper) {
    m_freeList.PushBack(wrapper.ptr);
}

// FUNCTION: DRIVER 0x00493E90
void __cdecl AdvtWrapperArray_DestroyRange(AdvtResourceWrapper *begin, AdvtResourceWrapper *end) {
    while (begin != end) {
        (begin++)->~AdvtResourceWrapper();
    }
}

// FUNCTION: DRIVER 0x00493FD0
ObjectHandle<ModlResourceWrapper> ModlProvider::AcquireRecord() {
    ModlResourceWrapper *record = m_freeList.Back();
    m_freeList.PopBack();
    return ObjectHandle<ModlResourceWrapper>(record);
}

// FUNCTION: DRIVER 0x00494090
void ModlProvider::ReleaseRecord(const ObjectHandle<ModlResourceWrapper> &record) {
    m_freeList.PushBack(record.ptr);
}

// FUNCTION: DRIVER 0x00494510
ObjectHandle<UidlResourceWrapper> UidlManager::Acquire() {
    UidlResourceWrapper *wrapper = m_freeList.Back();
    --m_freeList.m_size;
    return ObjectHandle<UidlResourceWrapper>(wrapper);
}

// FUNCTION: DRIVER 0x00494670
void UidlManager::Release(const ObjectHandle<UidlResourceWrapper> &wrapper) {
    m_freeList.PushBack(wrapper.ptr);
}

// FUNCTION: DRIVER 0x00495260
const AmbientPathTable *AmbientPathProvider::GetPathTable() const {
    if (m_pathTable != NULL && m_pathTable->m_pathCount != 0) {
        return m_pathTable;
    }
    return NULL;
}
