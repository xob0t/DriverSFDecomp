#ifndef DSF_COMMON_POOL_LIST_BASE_H
#define DSF_COMMON_POOL_LIST_BASE_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace intrusive pool-list node and sentinel templates.
template <typename T>
struct PoolListNode {
    PoolListNode<T> *prev;
    PoolListNode<T> *next;
    T                value;
};

template <typename T>
struct PoolListSentinelBase {
    PoolListNode<T> *prev;
    PoolListNode<T> *next;
};

DSF_LAYOUT_ASSERT(sizeof(PoolListNode<uint32_t>) == 0x0C, PoolListNode_u32_size);
DSF_LAYOUT_ASSERT(offsetof(PoolListNode<uint32_t>, prev) == 0x00, PoolListNode_u32_prev);
DSF_LAYOUT_ASSERT(offsetof(PoolListNode<uint32_t>, next) == 0x04, PoolListNode_u32_next);
DSF_LAYOUT_ASSERT(offsetof(PoolListNode<uint32_t>, value) == 0x08, PoolListNode_u32_value);
DSF_LAYOUT_ASSERT(sizeof(PoolListSentinelBase<uint32_t>) == 0x08, PoolListSentinelBase_u32_size);
DSF_LAYOUT_ASSERT(offsetof(PoolListSentinelBase<uint32_t>, prev) == 0x00, PoolListSentinelBase_u32_prev);
DSF_LAYOUT_ASSERT(offsetof(PoolListSentinelBase<uint32_t>, next) == 0x04, PoolListSentinelBase_u32_next);

#endif // DSF_COMMON_POOL_LIST_BASE_H
