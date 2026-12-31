#ifndef DSF_DECOMP_COMMON_ENGINESERVICESLOT_H
#define DSF_DECOMP_COMMON_ENGINESERVICESLOT_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

extern void __cdecl Engine_DestroyServiceSlot(int32_t slotIndex);

struct EngineServiceHandle {
    void *m_ptr;
    EngineServiceHandle() {}
    EngineServiceHandle(void *p) : m_ptr(p) {}
    EngineServiceHandle(const EngineServiceHandle &rhs) : m_ptr(rhs.m_ptr) {}
    template <typename T>
    __forceinline T *As() const {
        return static_cast<T *>(m_ptr);
    }
};

extern EngineServiceHandle __cdecl Engine_GetSlot(int32_t slotIndex);

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_ENGINE_SLOT_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(EngineServiceHandle) == 4, engine_service_handle_size);
DSF_LAYOUT_ASSERT(offsetof(EngineServiceHandle, m_ptr) == 0, engine_service_handle_m_ptr);
#ifdef DSF_LOCAL_ENGINE_SLOT_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_ENGINE_SLOT_ASSERT
#endif

#endif // DSF_DECOMP_COMMON_ENGINESERVICESLOT_H
