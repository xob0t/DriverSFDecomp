#ifndef DSF_VEHICLE_POD_VEHICLE_HANDLE_H
#define DSF_VEHICLE_POD_VEHICLE_HANDLE_H

class GameVehicle;

// Shared global-namespace 4-byte POD vehicle handle preserving VC9 COMDAT mangling.
// Used by vehicle/VehicleSimArbiter.h and vehicle/VehicleManagerLeaves.h.
struct PodVehicleHandle {
    GameVehicle *m_ptr;

    GameVehicle *operator->() const { return m_ptr; }
    bool operator==(const PodVehicleHandle &o) const { return m_ptr == o.m_ptr; }
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(PodVehicleHandle) == 4, pod_vehicle_handle_size);
DSF_LAYOUT_ASSERT(offsetof(PodVehicleHandle, m_ptr) == 0, pod_vehicle_handle_ptr);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
