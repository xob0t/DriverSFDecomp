#ifndef DSF_COMMON_KEYED_MAP_PAIR_H
#define DSF_COMMON_KEYED_MAP_PAIR_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace key/value pair template for FixedKeyedMap containers.
template <typename K, typename V>
struct KeyedMapPair {
    K key;
    V value;

    KeyedMapPair() {}
    KeyedMapPair(const K &k, const V &v) : key(k), value(v) {}
};

DSF_LAYOUT_ASSERT((sizeof(KeyedMapPair<uint32_t, uint32_t>) == 0x08), KeyedMapPair_u32_u32_size);

#endif // DSF_COMMON_KEYED_MAP_PAIR_H
