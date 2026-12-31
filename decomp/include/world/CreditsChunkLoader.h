#ifndef DSF_WORLD_CREDITSCHUNKLOADER_H
#define DSF_WORLD_CREDITSCHUNKLOADER_H

#include "common/dsf_base.h"

struct CreditsLoadListener {
    virtual void Slot00() = 0;
    virtual void Loaded(void *table) = 0;
};

struct CreditsChunkLoader {
    uint8_t pad00[16];
    void *table;
    CreditsLoadListener *listener;
    void OnChunkLoaded(void *data);
};

DSF_LAYOUT_ASSERT(offsetof(CreditsChunkLoader, table) == 0x10, CreditsChunkLoader_table);
DSF_LAYOUT_ASSERT(offsetof(CreditsChunkLoader, listener) == 0x14, CreditsChunkLoader_listener);

#endif
