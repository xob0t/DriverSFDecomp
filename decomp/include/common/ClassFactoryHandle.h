#ifndef DSF_COMMON_CLASS_FACTORY_HANDLE_H
#define DSF_COMMON_CLASS_FACTORY_HANDLE_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace 4-byte ClassFactory object handle preserving VC9 ABI.
struct ClassFactoryHandle {
    void *m_ptr;

    ClassFactoryHandle() {}
    ClassFactoryHandle(void *p) : m_ptr(p) {}
};

DSF_LAYOUT_ASSERT(sizeof(ClassFactoryHandle) == 0x04, ClassFactoryHandle_size);
DSF_LAYOUT_ASSERT(offsetof(ClassFactoryHandle, m_ptr) == 0x00, ClassFactoryHandle_m_ptr);

#endif // DSF_COMMON_CLASS_FACTORY_HANDLE_H
