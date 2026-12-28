#ifndef DSF_NETWORK_OBJ_PTR_HANDLE_H
#define DSF_NETWORK_OBJ_PTR_HANDLE_H

template <typename T>
struct ObjPtrHandle {
    T *ptr;

    ObjPtrHandle() : ptr(0) {}
    ObjPtrHandle(T *p) : ptr(p) {}
    ObjPtrHandle(const ObjPtrHandle &other) : ptr(other.ptr) {}
};

#endif
