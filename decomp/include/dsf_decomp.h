#ifndef DSF_DECOMP_H
#define DSF_DECOMP_H

#include "common/dsf_integer_types.h"
#include "common/PointerArgHandle.h"

struct Vec4f {
    float x;
    float y;
    float z;
    float w;
};

struct Mat44f {
    Vec4f row0;
    Vec4f row1;
    Vec4f row2;
    Vec4f row3;

    void SetRows(const Vec4f *r0, const Vec4f *r1, const Vec4f *r2, const Vec4f *r3);
};

template <typename T>
struct IntrusiveNode {
    IntrusiveNode<T> *prev;
    IntrusiveNode<T> *next;
    T                 value;
};

template <typename T>
struct IntrusiveListSentinel {
    IntrusiveNode<T> *prev;
    IntrusiveNode<T> *next;
};

template <typename T, int Capacity>
struct FixedPoolList {
    void                     *pool_free_head;
    uint32_t                  free_count;
    uint32_t                  active_count;
    IntrusiveNode<T>          nodes[Capacity];
    IntrusiveListSentinel<T>  sentinel;

    bool Contains(const T &val) const {
        const IntrusiveNode<T> *end = reinterpret_cast<const IntrusiveNode<T> *>(&sentinel);
        const IntrusiveNode<T> *it = sentinel.next;
        while (it != end && !(it->value == val)) {
            it = it->next;
        }
        return it != end;
    }
};

#endif // DSF_DECOMP_H
