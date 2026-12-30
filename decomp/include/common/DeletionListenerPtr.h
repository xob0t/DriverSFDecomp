#ifndef DSF_DELETION_LISTENER_PTR_H
#define DSF_DELETION_LISTENER_PTR_H

class IVehicleDeletionListener;
class IActiveLifeBehaviour;
class BlastCloudManager;
class PropFragmentManager;

struct DeletionListenerPtr {
    void *ptr;

    template <typename T>
    DeletionListenerPtr(T *p) : ptr(static_cast<IVehicleDeletionListener *>(p)) {}
    DeletionListenerPtr(IActiveLifeBehaviour *p) : ptr(p) {}
    DeletionListenerPtr(BlastCloudManager *p) : ptr(p) {}
    DeletionListenerPtr(PropFragmentManager *p);
    DeletionListenerPtr(const DeletionListenerPtr &other) : ptr(other.ptr) {}
};

template <typename Handle, typename Owner>
static inline Handle ActiveLifeListenerArg(Owner *owner) {
    return Handle(static_cast<IActiveLifeBehaviour *>(owner));
}

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(DeletionListenerPtr) == 4, deletion_listener_ptr_size);
DSF_LAYOUT_ASSERT(offsetof(DeletionListenerPtr, ptr) == 0, deletion_listener_ptr_ptr);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
