#ifndef DSF_POINTER_ARG_HANDLE_H
#define DSF_POINTER_ARG_HANDLE_H

struct PointerArgHandle {
    void *m_ptr;
    PointerArgHandle(void *ptr) : m_ptr(ptr) {}
    PointerArgHandle(const PointerArgHandle &rhs) : m_ptr(rhs.m_ptr) {}
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(PointerArgHandle) == 4, pointer_arg_handle_size);
DSF_LAYOUT_ASSERT(offsetof(PointerArgHandle, m_ptr) == 0, pointer_arg_handle_m_ptr);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
