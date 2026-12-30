#ifndef DSF_DECOMP_CUTSCENE_PTR_HANDLE_H
#define DSF_DECOMP_CUTSCENE_PTR_HANDLE_H

template <typename T>
struct PtrHandle {
    T *m_ptr;

    PtrHandle() {}
    PtrHandle(T *p) : m_ptr(p) {}

    T *operator->() const { return m_ptr; }
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(PtrHandle<int>) == 4, cutscene_ptr_handle_size);
DSF_LAYOUT_ASSERT(offsetof(PtrHandle<int>, m_ptr) == 0, cutscene_ptr_handle_m_ptr);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
