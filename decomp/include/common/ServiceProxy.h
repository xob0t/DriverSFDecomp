#ifndef DSF_COMMON_SERVICE_PROXY_H
#define DSF_COMMON_SERVICE_PROXY_H

// Shared global-namespace service proxy preserving VC9 COMDAT mangling.
template <typename T>
struct ServiceProxy {
    T *ptr;
    ServiceProxy(T *p) : ptr(p) {}
    T *operator->() { return ptr; }
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(ServiceProxy<int>) == 4, global_service_proxy_size);
DSF_LAYOUT_ASSERT(offsetof(ServiceProxy<int>, ptr) == 0, global_service_proxy_ptr);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
