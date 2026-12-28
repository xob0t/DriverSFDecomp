#ifndef DSF_DECOMP_CUTSCENE_PTR_HANDLE_H
#define DSF_DECOMP_CUTSCENE_PTR_HANDLE_H

template <typename T>
struct PtrHandle {
    T *m_ptr;

    PtrHandle() {}
    PtrHandle(T *p) : m_ptr(p) {}

    T *operator->() const { return m_ptr; }
};

#endif
