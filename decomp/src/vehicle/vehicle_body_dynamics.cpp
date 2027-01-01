#include "vehicle/VehicleDynamicsLeaves.h"

// FUNCTION: DRIVER 0x008AC880
void VehicleDynamics::WakeFromSleep() {
    if (m_dynamicsSimState == 2) SetSimState(m_savedSimState);
}

// FUNCTION: DRIVER 0x008AD6B0
float VehicleDynamics::GetEngineRpm() const {
    return m_powertrain.GetEngineRpm();
}

// FUNCTION: DRIVER 0x008AC6F0
const VehicleWheel *VehicleDynamics::ForwardWheelConst(uint32_t wheelIdx) const {
    return GetWheelConst(wheelIdx);
}

// FUNCTION: DRIVER 0x008AF730
float VehicleDynamics::ForwardSpeed() const {
    return GetForwardSpeed();
}

// FUNCTION: DRIVER 0x008B7C10
unsigned VehicleWheel_GetOppositeAxleWheelIndex(int index) {
    return index < 4 ? index ^ 2 : index ^ 1;
}
