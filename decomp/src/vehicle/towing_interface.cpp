#include "vehicle/GameVehicleKinematics.h"

// FUNCTION: DRIVER 0x008E98F0
TrailerPathBufferBase **TowingLink::GetKinematicsIface(TrailerPathBufferBase **out) const {
    *out = m_kinematicsIface;
    return out;
}

// FUNCTION: DRIVER 0x008E9A10
TrailerPathBufferBase **TowingLink::GetKinematicsIfaceAlt(TrailerPathBufferBase **out) const {
    *out = m_kinematicsIface;
    return out;
}
