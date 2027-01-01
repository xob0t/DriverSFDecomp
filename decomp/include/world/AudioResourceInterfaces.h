#ifndef DSF_WORLD_AUDIO_RESOURCE_INTERFACES_H
#define DSF_WORLD_AUDIO_RESOURCE_INTERFACES_H

#include "dsf_decomp.h"

class ChunkReader;
template <typename T> struct ObjectHandle;

class IResourceWrapper {
public:
    virtual void Load(ChunkReader *chunkReader, uint32_t entryIndex) = 0; // +0x00
    // Shared no-op at 0x008EC3A0 pops three words. Their meanings are unknown.
    virtual void vslot04(uint32_t, uint32_t, uint32_t) {}                                             // +0x04 (0x008EC3A0)
    virtual void Unload() = 0;                                            // +0x08
    virtual bool IsReady() = 0;                                           // +0x0C
    virtual uint32_t GetType() = 0;                                       // +0x10
    virtual ~IResourceWrapper() {}                                        // +0x14
};

class IResourceProvider {
public:
    virtual void vslot00() = 0;
    virtual ObjectHandle<IResourceWrapper> AcquireWrapper() = 0;
    virtual ~IResourceProvider() {}
};

#endif
