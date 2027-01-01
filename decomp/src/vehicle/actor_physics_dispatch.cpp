#include "vehicle/DynamicVehicleActor.h"
#include "vehicle/PhysicsVehicleCalls.h"
#include <intrin.h>

// FUNCTION: DRIVER 0x008DB1A0
void DynamicVehicleActor::SetCollisionFilterTier(uint32_t tier) {
    m_physicsVehicle->SetCollisionFilterTier(tier);
}

// FUNCTION: DRIVER 0x008DB2E0
void DynamicVehicleActor::ApplyPointImpulse(const Vec4f *impulse, const Vec4f *point) {
    m_physicsVehicle->ApplyLinearImpulseAtPoint(impulse, point);
}

// FUNCTION: DRIVER 0x008DB950
void DynamicVehicleActor::SetLightsComponent(VehicleLightsComponent *lights) {
    m_physicsVehicle->SetLightsComponent(lights);
    _ReadWriteBarrier();
}

// FUNCTION: DRIVER 0x008DB2F0
void DynamicVehicleActor::ApplyLinearAndAngularImpulse(const Vec4f *linear, const Vec4f *angular) {
    m_physicsVehicle->ApplyLinearAndAngularImpulse(linear, angular);
}
