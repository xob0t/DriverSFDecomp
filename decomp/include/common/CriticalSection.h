#ifndef DSF_COMMON_CRITICAL_SECTION_H
#define DSF_COMMON_CRITICAL_SECTION_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

struct CriticalSection {
    void     *m_debugInfo;
    int32_t   m_lockCount;
    int32_t   m_recursionCount;
    void     *m_owningThread;
    void     *m_lockSemaphore;
    uint32_t  m_spinCount;
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_CS_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(CriticalSection) == 0x18, CriticalSection_size);
DSF_LAYOUT_ASSERT(offsetof(CriticalSection, m_lockCount) == 0x04, CriticalSection_lockCount);
DSF_LAYOUT_ASSERT(offsetof(CriticalSection, m_spinCount) == 0x14, CriticalSection_spinCount);
#ifdef DSF_LOCAL_CS_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_CS_ASSERT
#endif

extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection *lpCriticalSection);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection *lpCriticalSection);
}

#endif // DSF_COMMON_CRITICAL_SECTION_H
