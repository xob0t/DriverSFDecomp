#ifndef DSF_WORLD_PROP_PROVIDER_H
#define DSF_WORLD_PROP_PROVIDER_H

#include "world/ResourceRegistry.h"

class PropResourceWrapper;
class PropTypeProxy;

class PropProvider : public ResourceRegistry {
public:
    virtual ~PropProvider() {}

    ObjectHandle<PropResourceWrapper> AcquireWrapper();
    bool QueryOwnedWrappers(uint64_t uid, PropTypeProxy *outProxy);
};

#endif
