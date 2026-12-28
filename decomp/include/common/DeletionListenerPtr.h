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

#endif
