#ifndef DSF_WORLD_RESOURCE_PROVIDER_POOLS_H
#define DSF_WORLD_RESOURCE_PROVIDER_POOLS_H
#include "world/ChunkResourceInterfaces.h"
#include "world/ResourceRegistry.h"
#include "core/UidlManager.h"
template <typename T, uint32_t Capacity>
class FixedStackArray : public FixedArray<T, Capacity> {
public:
    __forceinline void PopBack() {
        --this->m_size;
    }
};

// =========================================================================
// 0x00493890, 0x00493C80, 0x00493CA0, 0x00493DB0, 0x00493E90: ADVT
// =========================================================================

struct AdvtIdHandle {
    uint32_t m_id;

    AdvtIdHandle() {}
    AdvtIdHandle(uint32_t id) : m_id(id) {}
    AdvtIdHandle(const AdvtIdHandle &other) : m_id(other.m_id) {}
};

struct AdvtChunkHeader {
    uint32_t m_id; // +0x00
};

class AdvtResourceWrapper : public IResourceWrapper {
public:
    AdvtChunkHeader *m_header;      // +0x04
    uint8_t          m_pad_08[0x88]; // +0x08..+0x8F (sizeof = 0x90)

    AdvtIdHandle GetId() const;
};

class AdvtResourcePool {
public:
    FixedArray<ProviderListenerPair, 1> m_listeners; // +0x04
    FixedArray<AdvtResourceWrapper, 19>      m_wrappers;     // +0x10..+0xAC3 (count at +0xAC0)
    FixedStackArray<AdvtResourceWrapper *, 19> m_freeList;   // +0xAC4..+0xB13 (count at +0xB10)
    Vec4f                                    m_cameraPos;    // +0xB14

    virtual void vslot00() = 0;                                // +0x00
    virtual void vslot04() = 0;                                // +0x04
    virtual void vslot08() = 0;                                // +0x08
    virtual void vslot0C() = 0;                                // +0x0C
    virtual void vslot10() = 0;                                // +0x10
    virtual void vslot14() = 0;                                // +0x14
    virtual void SubmitCamera(const void *cameraOrView) = 0; // +0x18 (vslot 6)

    void VCallSubmitCamera(PointerArgHandle cameraOrView);
    ObjectHandle<AdvtResourceWrapper> Acquire();
    void Release(const ObjectHandle<AdvtResourceWrapper> &wrapper);
    void DispatchRemove(ObjectHandle<AdvtResourceWrapper> wrapper);
};

DSF_LAYOUT_ASSERT(sizeof(AdvtResourceWrapper) == 0x90, AdvtResourceWrapper_size);
DSF_LAYOUT_ASSERT(offsetof(AdvtResourceWrapper, m_header) == 0x04, AdvtResourceWrapper_m_header);
DSF_LAYOUT_ASSERT(offsetof(AdvtResourcePool, m_wrappers) == 0x10, AdvtResourcePool_m_wrappers);
DSF_LAYOUT_ASSERT(offsetof(AdvtResourcePool, m_freeList) == 0xAC4, AdvtResourcePool_m_freeList);
DSF_LAYOUT_ASSERT(offsetof(AdvtResourcePool, m_cameraPos) == 0xB14, AdvtResourcePool_m_cameraPos);

// =========================================================================
// 0x00493FD0, 0x00494090, 0x00494210: MODL Provider & Wrapper
// =========================================================================

class ModlResourceWrapper : public IResourceWrapper {
public:
    void *m_payload; // +0x04

    ModlResourceWrapper() : m_payload(NULL) {}
};

class ModlProvider {
public:
    void *m_vftable;
    FixedArray<ProviderListenerPair, 1> m_listeners;
    FixedArray<ModlResourceWrapper, 157>      m_wrappers;     // +0x10..+0x4FB (count at +0x4F8)
    FixedStackArray<ModlResourceWrapper *, 157> m_freeList;   // +0x4FC..+0x773 (count at +0x770)

    ObjectHandle<ModlResourceWrapper> AcquireRecord();
    void ReleaseRecord(const ObjectHandle<ModlResourceWrapper> &record);
    void DispatchAdd(ObjectHandle<ModlResourceWrapper> wrapper);
};

DSF_LAYOUT_ASSERT(sizeof(ModlResourceWrapper) == 0x08, ModlResourceWrapper_size);
DSF_LAYOUT_ASSERT(offsetof(ModlResourceWrapper, m_payload) == 0x04, ModlResourceWrapper_m_payload);
DSF_LAYOUT_ASSERT(offsetof(ModlProvider, m_wrappers) == 0x10, ModlProvider_m_wrappers);
DSF_LAYOUT_ASSERT(offsetof(ModlProvider, m_freeList) == 0x4FC, ModlProvider_m_freeList);

// =========================================================================
// Ambient path table and provider
// =========================================================================

struct AmbientPathTable {
    uint32_t m_pathCount; // +0x00
};

class AmbientPathProvider {
public:
    void *m_vftable;
    FixedArray<ProviderListenerPair, 1> m_listeners;
    uint8_t m_pad_10[4];
    const AmbientPathTable *m_pathTable; // +0x14

    const AmbientPathTable *GetPathTable() const;
    void DispatchAdd(ObjectHandle<class AmbientPathResourceWrapper> wrapper);
};

DSF_LAYOUT_ASSERT(offsetof(AmbientPathProvider, m_pathTable) == 0x14, AmbientPathProvider_m_pathTable);

DSF_LAYOUT_ASSERT(sizeof(AdvtIdHandle) == 4, advt_id_size);
DSF_LAYOUT_ASSERT(offsetof(AdvtChunkHeader, m_id) == 0, advt_chunk_id);
DSF_LAYOUT_ASSERT(offsetof(AmbientPathTable, m_pathCount) == 0, ambient_path_count);

#endif
