#ifndef DSF_WORLD_AMBIENCE_PROVIDERS_H
#define DSF_WORLD_AMBIENCE_PROVIDERS_H

#include "common/dsf_base.h"
#include "world/AudioResourceInterfaces.h"

struct AmbienceBankWrapper {
    uint8_t  m_pad_00[0x0C];
    uint32_t m_bankHandle; // +0x0C
    uint32_t m_pad_10;     // +0x10
    int32_t  m_bankState;  // +0x14 (4 == loaded)
};

#define AMBIENCE_STATIC_ASSERT(cond, name) typedef char assert_ambience_##name[(cond) ? 1 : -1]
AMBIENCE_STATIC_ASSERT(offsetof(AmbienceBankWrapper, m_bankHandle) == 0x0C, bank_handle);
AMBIENCE_STATIC_ASSERT(offsetof(AmbienceBankWrapper, m_bankState) == 0x14, bank_state);

class AmbienceBankProvider {
public:
    void                *m_vftable; // +0x00
    AmbienceBankWrapper *m_wrapper; // +0x04

    bool IsBankLoaded() const;
    bool HasReadyBankHandle() const;
};

AMBIENCE_STATIC_ASSERT(offsetof(AmbienceBankProvider, m_wrapper) == 4, bank_wrapper);

struct ResourceTypeDescriptor {
    uint32_t m_typeFourCC;

    ResourceTypeDescriptor() {}
    ResourceTypeDescriptor(uint32_t fourCC) : m_typeFourCC(fourCC) {}
    ~ResourceTypeDescriptor() {}
};

// The provider and wrapper vfptrs precede the shared descriptor vbptr at +0x08.
class SharedDescriptorWrapper : public IResourceProvider, public IResourceWrapper,
                                virtual public ResourceTypeDescriptor {
public:
    SharedDescriptorWrapper() : ResourceTypeDescriptor(0) {}
    virtual ~SharedDescriptorWrapper() {}

    virtual void Load(ChunkReader *chunkReader, uint32_t entryIndex) {}
    virtual void Unload() {}
    virtual void vslot0C() {}
    virtual uint32_t GetType();
};

class SharedEmbeddedProvider : public SharedDescriptorWrapper {
public:
    SharedEmbeddedProvider() {}

    virtual void vslot00() {}
    virtual ObjectHandle<IResourceWrapper> AcquireWrapper();
    virtual ~SharedEmbeddedProvider() {}
};

// AMBV v3 stores two consecutive arrays of 128 records with a 0x20-byte stride.
struct AmbvZoneTables {
    uint8_t m_ambience[128][0x20];
    uint8_t m_environment[128][0x20];
};
AMBIENCE_STATIC_ASSERT(offsetof(AmbvZoneTables, m_environment) == 0x1000, ambv_environment);

class AmbvProvider : public SharedEmbeddedProvider {
public:
    AmbvZoneTables *m_zoneTable; // +0x0C (offset +0x08 from IResourceWrapper)

    AmbvProvider()
        : ResourceTypeDescriptor(0x56424D41u), m_zoneTable(NULL) {}

    virtual void Load(ChunkReader *chunkReader, uint32_t entryIndex);
    virtual void Unload();
    virtual uint32_t GetType();

    void *GetAmbienceZoneTable() const;
    void *GetEnvironmentZoneTable() const;
};
DSF_LAYOUT_ASSERT(sizeof(AmbvProvider) == 0x14, ambv_provider_size);
#undef AMBIENCE_STATIC_ASSERT

#endif
