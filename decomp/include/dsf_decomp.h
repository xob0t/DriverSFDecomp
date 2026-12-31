#ifndef DSF_DECOMP_H
#define DSF_DECOMP_H

#include "common/dsf_integer_types.h"
#include "common/PointerArgHandle.h"

struct Vec4f {
    float x;
    float y;
    float z;
    float w;

    void SetWFromSelectMask();
    bool AllGreater(const Vec4f &other) const;
    Vec4f AddAssignReturn(const Vec4f &other);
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

#include <stddef.h>
#define DSF_DSF_DECOMP_STATIC_ASSERT(cond, name) typedef char dsf_dsf_decomp_sa_##name[(cond) ? 1 : -1]
DSF_DSF_DECOMP_STATIC_ASSERT(sizeof(Mat44f) == 0x40, Mat44f_size);
DSF_DSF_DECOMP_STATIC_ASSERT(offsetof(Mat44f, row0) == 0, Mat44f_row0);
DSF_DSF_DECOMP_STATIC_ASSERT(offsetof(Mat44f, row1) == 0x10, Mat44f_row1);
DSF_DSF_DECOMP_STATIC_ASSERT(offsetof(Mat44f, row2) == 0x20, Mat44f_row2);
DSF_DSF_DECOMP_STATIC_ASSERT(offsetof(Mat44f, row3) == 0x30, Mat44f_row3);
#undef DSF_DSF_DECOMP_STATIC_ASSERT

#endif // DSF_DECOMP_H
