#ifndef DSF_POINTER_ARG_HANDLE_H
#define DSF_POINTER_ARG_HANDLE_H

struct PointerArgHandle {
    void *m_ptr;
    PointerArgHandle(void *ptr) : m_ptr(ptr) {}
    PointerArgHandle(const PointerArgHandle &rhs) : m_ptr(rhs.m_ptr) {}
};

#endif
