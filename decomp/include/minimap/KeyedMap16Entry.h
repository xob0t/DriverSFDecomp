#ifndef DSF_DECOMP_MINIMAP_KEYED_MAP_16_ENTRY_H
#define DSF_DECOMP_MINIMAP_KEYED_MAP_16_ENTRY_H

#include "dsf_decomp.h"

struct KeyedMap16Val {
    void *m_ptr;
    KeyedMap16Val() {}
};

struct KeyedMap16Entry {
    int32_t       m_key;
    KeyedMap16Val m_value;

    KeyedMap16Entry() {}
    KeyedMap16Entry(int32_t k, KeyedMap16Val v) : m_key(k), m_value(v) {}
};

struct KeyedMap16Node {
    KeyedMap16Node  *prev;
    KeyedMap16Node  *next;
    KeyedMap16Entry  entry;
};

struct KeyedMap16Range {
    KeyedMap16Node *first;
    KeyedMap16Node *second;
};

typedef char assert_keyed_map_entry_size[sizeof(KeyedMap16Entry) == 8 ? 1 : -1];
typedef char assert_keyed_map_node_size[sizeof(KeyedMap16Node) == 0x10 ? 1 : -1];

#endif
