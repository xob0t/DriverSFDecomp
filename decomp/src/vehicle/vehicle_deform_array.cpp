#include "vehicle/VehicleDeformLeaves.h"

// FUNCTION: DRIVER 0x0087E570
VehicleDeformablePartArray::VehicleDeformablePartArray() {
    VehicleDeformablePart *part = m_parts;
    int32_t remaining = 31;
    do {
        part->m_havokRigidBody = 0;
        part->Reset();
        ++part;
    } while (--remaining >= 0);
}
