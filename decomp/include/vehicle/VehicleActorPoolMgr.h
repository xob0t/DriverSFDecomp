#ifndef DSF_VEHICLE_ACTOR_POOL_MGR_H
#define DSF_VEHICLE_ACTOR_POOL_MGR_H

#include "common/dsf_base.h"

class DynamicVehicleActor;
class CarrierVehicleActor;

struct DynamicVehicleActorHandle {
    DynamicVehicleActor *ptr;
    DynamicVehicleActorHandle() : ptr(0) {}
    DynamicVehicleActorHandle(DynamicVehicleActor *p) : ptr(p) {}
};
DSF_LAYOUT_ASSERT(sizeof(DynamicVehicleActorHandle) == 4, dva_handle_size);

struct CarrierVehicleActorHandle {
    CarrierVehicleActor *ptr;
    CarrierVehicleActorHandle() : ptr(0) {}
    CarrierVehicleActorHandle(CarrierVehicleActor *p) : ptr(p) {}
};
DSF_LAYOUT_ASSERT(sizeof(CarrierVehicleActorHandle) == 4, cva_handle_size);

// ---------------------------------------------------------------------------
// VehicleActorPoolMgr (Engine +0x798)
// ---------------------------------------------------------------------------
class VehicleActorPoolMgr {
public:
    DynamicVehicleActorHandle AllocDynamicActor();
    CarrierVehicleActorHandle AllocCarrierActor();
};

#endif
