#ifndef DSF_COMMON_RACE_HANDLE_H
#define DSF_COMMON_RACE_HANDLE_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class RaceInstance;

// Shared global-namespace 4-byte RaceInstance handle wrapper.
struct RaceHandle {
    RaceInstance *m_ptr;

    RaceHandle() {}
    RaceInstance *operator->() const { return m_ptr; }
};

DSF_LAYOUT_ASSERT(sizeof(RaceHandle) == 0x04, RaceHandle_size);
DSF_LAYOUT_ASSERT(offsetof(RaceHandle, m_ptr) == 0x00, RaceHandle_m_ptr);

#endif // DSF_COMMON_RACE_HANDLE_H
