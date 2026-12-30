#ifndef DSF_DECOMP_COMMON_POOL_LIST_LINK_H
#define DSF_DECOMP_COMMON_POOL_LIST_LINK_H

namespace dsf {

template <typename T> struct PoolListNode;

// The sentinel has links only. A free node stores the pool cursor in its first word.
template <typename T>
struct PoolListLink {
    union {
        PoolListLink<T> *prev;
        PoolListNode<T> *nextFree;
    };
    PoolListLink<T> *next;
};

template <typename T>
struct PoolListNode : PoolListLink<T> {
    T value;
};

} // namespace dsf

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(dsf::PoolListLink<int>) == 8, pool_list_link_size);
DSF_LAYOUT_ASSERT(offsetof(dsf::PoolListLink<int>, next) == 4, pool_list_link_next);
DSF_LAYOUT_ASSERT(sizeof(dsf::PoolListNode<int>) == 12, pool_list_node_size);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
