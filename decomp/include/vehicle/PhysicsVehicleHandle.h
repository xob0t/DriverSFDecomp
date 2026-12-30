#ifndef DSF_VEHICLE_PHYSICS_VEHICLE_HANDLE_H
#define DSF_VEHICLE_PHYSICS_VEHICLE_HANDLE_H

class PhysicsVehicle;

// Shared global-namespace physics vehicle handle preserving VC9 COMDAT mangling.
struct PhysicsVehicleHandle {
    PhysicsVehicle *ptr;

    PhysicsVehicleHandle() : ptr(0) {}
    PhysicsVehicleHandle(PhysicsVehicle *p) : ptr(p) {}
    PhysicsVehicle *operator->() const { return ptr; }
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(PhysicsVehicleHandle) == 4, physics_vehicle_handle_size);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicleHandle, ptr) == 0, physics_vehicle_handle_ptr);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
