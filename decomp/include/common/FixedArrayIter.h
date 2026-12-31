#ifndef DSF_COMMON_FIXED_ARRAY_ITER_H
#define DSF_COMMON_FIXED_ARRAY_ITER_H

#include <stddef.h>

template <typename T>
struct FixedArrayIter {
    T *m_ptr;

    __forceinline FixedArrayIter() {}
    __forceinline FixedArrayIter(T *p) : m_ptr(p) {}
    __forceinline FixedArrayIter(const FixedArrayIter &other) : m_ptr(other.m_ptr) {}

    __forceinline T &operator*() const { return *m_ptr; }
    __forceinline T *operator->() const { return m_ptr; }
    __forceinline FixedArrayIter &operator++() {
        ++m_ptr;
        return *this;
    }
    __forceinline FixedArrayIter operator++(int) {
        FixedArrayIter tmp = *this;
        ++m_ptr;
        return tmp;
    }
    __forceinline bool operator==(const FixedArrayIter &rhs) const { return m_ptr == rhs.m_ptr; }
    __forceinline bool operator!=(const FixedArrayIter &rhs) const { return m_ptr != rhs.m_ptr; }
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_FAI_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(FixedArrayIter<int>) == 4, fixed_array_iter_size);
#ifdef DSF_LOCAL_FAI_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_FAI_ASSERT
#endif

#endif // DSF_COMMON_FIXED_ARRAY_ITER_H
