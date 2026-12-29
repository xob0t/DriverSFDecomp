#ifndef DSF_WORLD_ANOD_PROVIDER_H
#define DSF_WORLD_ANOD_PROVIDER_H

#include "world/ResourceRegistry.h"

struct AnodEntry;

class AnodProvider : public ResourceRegistry {
public:
    virtual ~AnodProvider() {}

    AnodEntry *FindOwnedWrapper(uint64_t uid);
};

#endif
