#ifndef DSF_WORLD_CHUNK_RESOURCE_INTERFACES_H
#define DSF_WORLD_CHUNK_RESOURCE_INTERFACES_H

// Async and prop chunks share these slots. Audio has different virtual methods.
class IResourceWrapper {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void vslot0C() = 0;
    virtual void vslot10() = 0;
    virtual ~IResourceWrapper() {} // vtable +0x14
};

class IResourceProvider {
public:
    virtual ~IResourceProvider() {}
};

#endif
