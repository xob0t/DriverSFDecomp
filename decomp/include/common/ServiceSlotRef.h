#ifndef DSF_COMMON_SERVICE_SLOT_REF_H
#define DSF_COMMON_SERVICE_SLOT_REF_H

#include "common/dsf_base.h"

// Shared global-namespace service slot wrapper matching VC9's return ABI.
template <typename T>
struct ServiceSlotRef {
    T *ptr;
    T *operator->() const { return ptr; }
    operator T *() const { return ptr; }
};

DSF_LAYOUT_ASSERT(sizeof(ServiceSlotRef<int>) == 4, global_service_slot_ref_size);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(ServiceSlotRef<int>) == 4, global_service_slot_ref_align);
#endif

#endif
