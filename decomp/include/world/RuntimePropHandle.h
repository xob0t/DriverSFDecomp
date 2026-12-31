#ifndef DSF_WORLD_RUNTIME_PROP_HANDLE_H
#define DSF_WORLD_RUNTIME_PROP_HANDLE_H

#include "dsf_decomp.h"

// RuntimePropLinks already declares the world type with the struct tag.
#ifndef DSF_WORLD_RUNTIME_PROP_LINKS_H
class RuntimeProp;
#endif

// Shared global-namespace 8-byte runtime prop handle preserving VC9 COMDAT mangling.
struct RuntimePropHandle {
    RuntimeProp *m_prop;
    uint32_t     m_generation;

    RuntimePropHandle() : m_prop(0), m_generation(0) {}
    RuntimePropHandle(RuntimeProp *p, uint32_t g) : m_prop(p), m_generation(g) {}
    bool operator==(const RuntimePropHandle &o) const {
        return m_prop == o.m_prop && m_generation == o.m_generation;
    }
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(RuntimePropHandle) == 8, runtime_prop_handle_size);
DSF_LAYOUT_ASSERT(offsetof(RuntimePropHandle, m_prop) == 0, runtime_prop_handle_m_prop);
DSF_LAYOUT_ASSERT(offsetof(RuntimePropHandle, m_generation) == 4, runtime_prop_handle_m_gen);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

extern RuntimePropHandle g_InvalidPropHandle;

#endif
