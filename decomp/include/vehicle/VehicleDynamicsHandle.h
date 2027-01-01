#ifndef DSF_VEHICLE_DYNAMICS_HANDLE_H
#define DSF_VEHICLE_DYNAMICS_HANDLE_H

#include "common/dsf_base.h"

class VehicleDynamics;

struct VehicleDynamicsHandle {
    const VehicleDynamics *ptr;
    VehicleDynamicsHandle() : ptr(0) {}
    VehicleDynamicsHandle(const VehicleDynamics *p) : ptr(p) {}
};

DSF_LAYOUT_ASSERT(sizeof(VehicleDynamicsHandle) == 4, const_dynamics_handle_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsHandle, ptr) == 0, const_dynamics_handle_ptr);

struct MutableVehicleDynamicsHandle {
    VehicleDynamics *ptr;
    MutableVehicleDynamicsHandle() : ptr(0) {}
    MutableVehicleDynamicsHandle(VehicleDynamics *p) : ptr(p) {}
};

DSF_LAYOUT_ASSERT(sizeof(MutableVehicleDynamicsHandle) == 4, mutable_dynamics_size);
DSF_LAYOUT_ASSERT(offsetof(MutableVehicleDynamicsHandle, ptr) == 0, mutable_dynamics_ptr);

#endif
