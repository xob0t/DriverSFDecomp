#ifndef DSF_WORLD_RUNTIME_PROP_LINKS_H
#define DSF_WORLD_RUNTIME_PROP_LINKS_H

#include "dsf_decomp.h"

struct RuntimeProp;

struct PropHandle {
    RuntimeProp *m_prop;       // +0x00
    int32_t      m_generation; // +0x04
};

// Both list sentinels contain just the links shared by the pool slots.
struct RuntimePropLink {
    RuntimePropLink *m_next; // +0x00
    RuntimePropLink *m_prev; // +0x04
};

#endif
