#ifndef DSF_COMMON_SERVICE_HANDLE_H
#define DSF_COMMON_SERVICE_HANDLE_H

// Shared global-namespace service handle preserving VC9 COMDAT mangling.
template <typename T>
struct ServiceHandle {
    T *ptr;

    ServiceHandle() : ptr(0) {}
    ServiceHandle(T *p) : ptr(p) {}
    T *operator->() const { return ptr; }
    operator T *() const { return ptr; }
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(ServiceHandle<int>) == 4, service_handle_size);
DSF_LAYOUT_ASSERT(offsetof(ServiceHandle<int>, ptr) == 0, service_handle_ptr);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
