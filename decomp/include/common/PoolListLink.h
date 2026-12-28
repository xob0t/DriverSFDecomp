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

#endif
