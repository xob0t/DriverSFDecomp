#include "camera/CameraActionLeaves.h"
#include "vehicle/FelonyAndVehicle.h"
#include "vehicle/DeleteVehicleList.h"

// FUNCTION: DRIVER 0x008D3B70
int32_t GameVehicle::GetInterceptingTrailCount() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine->m_vehicleTrailManager->GetInterceptingTrailCount(this);
}

// FUNCTION: DRIVER 0x008D6A70
float GameVehicle::GetDisplayedSpeed() {
    return GameVehicleResource_ComputeDisplayedSpeed(GetSpeed());
}

// FUNCTION: DRIVER 0x007F1580
void TrafficFelony::CheckAbort() {
    if (ShouldAbort()) {
        AbortInternal();
    }
}

// FUNCTION: DRIVER 0x007F27D0
inline SelfRightVehicleList::~SelfRightVehicleList() {
    UnregisterAndClearLists();
}

// FUNCTION: DRIVER 0x007F3430
inline DamageFakerVehicleList::~DamageFakerVehicleList() {
    UnregisterAndClear();
}

// Instantiate both teardown paths here so VC9 emits the inline destructors
// in their owning TU as well as in the scalar deleting wrappers.
template SelfRightVehicleList *DeleteVehicleList(SelfRightVehicleList *, uint32_t);
template DamageFakerVehicleList *DeleteVehicleList(DamageFakerVehicleList *, uint32_t);

// Kept in this TU so the manager count in vehicle_swap_leaves.cpp calls it out of line.
// FUNCTION: DRIVER 0x008A0E70
bool InterceptingVehicleTrail::IsInterceptedBy(GameVehicle *veh) const {
    return m_interceptingVehicle == veh;
}

// FUNCTION: DRIVER 0x005C6BC0
float ICamTarget::GetSpeed() {
    if (m_targetKind == 0) {
        return m_vehicle->GetSpeed();
    }
    return 0.0f;
}
