#include "vehicle/VehicleSimArbiter.h"

// FUNCTION: DRIVER 0x008F6B90
__declspec(noinline) VehicleHandle VehicleTargetSimAnchor::GetVehicle() const {
    return VehicleHandle(m_vehicle);
}

// FUNCTION: DRIVER 0x008F6CE0
__declspec(noinline) int32_t PlayerSpoolSimAnchor::GetSpoolSlot() const {
    return m_spoolSlot;
}

// FUNCTION: DRIVER 0x008F6EB0
__declspec(noinline) RuntimePropHandle PropSimAnchor::GetPropHandle() const {
    return m_propHandle;
}
