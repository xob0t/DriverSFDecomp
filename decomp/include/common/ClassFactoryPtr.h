#ifndef DSF_COMMON_CLASS_FACTORY_PTR_H
#define DSF_COMMON_CLASS_FACTORY_PTR_H

#include "dsf_decomp.h"

extern uint32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(uint32_t classId, void *obj);

// Shared global-namespace class-factory smart pointer preserving VC9 COMDAT mangling.
template <typename T>
class ClassFactoryPtr {
public:
    T *m_ptr;

    ClassFactoryPtr() : m_ptr(0) {}

    T *operator->() const { return m_ptr; }
    operator T *() const { return m_ptr; }
    ClassFactoryPtr &operator=(T *p) {
        m_ptr = p;
        return *this;
    }

    void Release() {
        T *obj = m_ptr;
        uint32_t classId = ClassFactory_ClassOf(obj);
        if (classId != 0x5B) {
            obj->~T();
            ClassFactory_FreeObject(classId, obj);
        } else {
            delete obj;
        }
    }
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(ClassFactoryPtr<int>) == 4, class_factory_ptr_size);
DSF_LAYOUT_ASSERT(offsetof(ClassFactoryPtr<int>, m_ptr) == 0, class_factory_ptr_m_ptr);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
