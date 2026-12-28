#ifndef DSF_COMMON_BASE_H
#define DSF_COMMON_BASE_H

#include "../dsf_decomp.h"
#include <stddef.h>

// VC9 predates the static_assert keyword. Give each check a descriptive name.
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]

namespace dsf {

DSF_LAYOUT_ASSERT(sizeof(void *) == 4, target_x86);
DSF_LAYOUT_ASSERT(sizeof(uint32_t) == 4, word_size);
DSF_LAYOUT_ASSERT(sizeof(bool8_t) == 1, flag_size);

// Keep these separate. Constructors and copy semantics affect VC9's return ABI.
template <typename T>
struct ServiceSlotRef {
    T *ptr;
    T *operator->() const { return ptr; }
};

template <typename T>
struct ServiceProxy {
    T *ptr;
    __forceinline ServiceProxy(T *p) : ptr(p) {}
    __forceinline T *operator->() { return ptr; }
};

template <typename T>
struct ObjectHandle {
    T *ptr;
    ObjectHandle() {}
    ObjectHandle(T *p) : ptr(p) {}
    ObjectHandle(const ObjectHandle &other) : ptr(other.ptr) {}
};

DSF_LAYOUT_ASSERT(sizeof(ServiceSlotRef<int>) == 4, service_slot_ref_size);
DSF_LAYOUT_ASSERT(sizeof(ServiceProxy<int>) == 4, service_proxy_size);
DSF_LAYOUT_ASSERT(sizeof(ObjectHandle<int>) == 4, object_handle_size);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(ServiceSlotRef<int>) == 4, service_slot_ref_align);
DSF_LAYOUT_ASSERT(__alignof(ServiceProxy<int>) == 4, service_proxy_align);
DSF_LAYOUT_ASSERT(__alignof(ObjectHandle<int>) == 4, object_handle_align);
#endif

} // namespace dsf

#endif
