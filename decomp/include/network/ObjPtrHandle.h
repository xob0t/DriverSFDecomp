#ifndef DSF_NETWORK_OBJ_PTR_HANDLE_H
#define DSF_NETWORK_OBJ_PTR_HANDLE_H

template <typename T>
struct ObjPtrHandle {
    T *ptr;

    ObjPtrHandle() : ptr(0) {}
    ObjPtrHandle(T *p) : ptr(p) {}
    ObjPtrHandle(const ObjPtrHandle &other) : ptr(other.ptr) {}
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(ObjPtrHandle<int>) == 4, obj_ptr_handle_size);
DSF_LAYOUT_ASSERT(offsetof(ObjPtrHandle<int>, ptr) == 0, obj_ptr_handle_ptr);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
