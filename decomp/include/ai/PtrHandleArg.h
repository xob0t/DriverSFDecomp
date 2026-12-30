#ifndef DSF_AI_PTR_HANDLE_ARG_H
#define DSF_AI_PTR_HANDLE_ARG_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace non-POD 4-byte AI pointer handle argument wrapper.
template <typename T>
struct PtrHandleArg {
    T *ptr;

    PtrHandleArg() : ptr(0) {}
    PtrHandleArg(T *p) : ptr(p) {}
    PtrHandleArg(const PtrHandleArg &o) : ptr(o.ptr) {}
    T *operator->() const { return ptr; }
    operator T *() const { return ptr; }
};

DSF_LAYOUT_ASSERT(sizeof(PtrHandleArg<void>) == 0x04, PtrHandleArg_void_size);
DSF_LAYOUT_ASSERT(offsetof(PtrHandleArg<void>, ptr) == 0x00, PtrHandleArg_void_ptr);

#endif // DSF_AI_PTR_HANDLE_ARG_H
