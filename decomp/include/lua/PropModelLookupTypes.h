#ifndef DSF_LUA_PROP_MODEL_LOOKUP_TYPES_H
#define DSF_LUA_PROP_MODEL_LOOKUP_TYPES_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace PropModelLookupMap node/entry/range types preserving VC9 COMDAT mangling.
struct PropModelLookupEntry {
    uint32_t m_key;
    uint64_t m_modelUid;
};

// The sentinel contains just the links. Only pool nodes carry an entry.
struct PropModelLookupLink {
    PropModelLookupLink *prev;
    PropModelLookupLink *next;

    PropModelLookupEntry &Entry();
};

struct PropModelLookupNode : PropModelLookupLink {
    PropModelLookupEntry entry;
};

inline PropModelLookupEntry &PropModelLookupLink::Entry() {
    return static_cast<PropModelLookupNode *>(this)->entry;
}

struct PropModelLookupRange {
    PropModelLookupLink *first;
    PropModelLookupLink *second;
};

DSF_LAYOUT_ASSERT(sizeof(PropModelLookupEntry) == 0x10, PropModelLookupEntry_size);
DSF_LAYOUT_ASSERT(offsetof(PropModelLookupEntry, m_key) == 0x00, PropModelLookupEntry_m_key);
DSF_LAYOUT_ASSERT(offsetof(PropModelLookupEntry, m_modelUid) == 0x08, PropModelLookupEntry_m_modelUid);
DSF_LAYOUT_ASSERT(sizeof(PropModelLookupLink) == 0x08, PropModelLookupLink_size);
DSF_LAYOUT_ASSERT(offsetof(PropModelLookupLink, prev) == 0x00, PropModelLookupLink_prev);
DSF_LAYOUT_ASSERT(offsetof(PropModelLookupLink, next) == 0x04, PropModelLookupLink_next);
DSF_LAYOUT_ASSERT(sizeof(PropModelLookupNode) == 0x18, PropModelLookupNode_size);
DSF_LAYOUT_ASSERT(offsetof(PropModelLookupNode, entry) == 0x08, PropModelLookupNode_entry);
DSF_LAYOUT_ASSERT(offsetof(PropModelLookupNode, entry.m_modelUid) == 0x10, PropModelLookupNode_entry_uid);
DSF_LAYOUT_ASSERT(sizeof(PropModelLookupRange) == 0x08, PropModelLookupRange_size);
DSF_LAYOUT_ASSERT(offsetof(PropModelLookupRange, first) == 0x00, PropModelLookupRange_first);
DSF_LAYOUT_ASSERT(offsetof(PropModelLookupRange, second) == 0x04, PropModelLookupRange_second);

#endif // DSF_LUA_PROP_MODEL_LOOKUP_TYPES_H
