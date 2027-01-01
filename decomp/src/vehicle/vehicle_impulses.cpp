#include "vehicle/PhysicsVehicleCalls.h"
#include "vehicle/VehicleDynamicsLeaves.h"

void __cdecl RigidBody_ApplyLinearAndAngularImpulse(void *body, const Vec4f *linear, const Vec4f *angular);
void __cdecl RigidBody_ApplyImpulseAtPoint(void *body, const Vec4f *impulse, const Vec4f *point);

// FUNCTION: DRIVER 0x00880200
bool PhysicsVehicle::ApplyLinearAndAngularImpulse(const Vec4f *linear, const Vec4f *angular) {
    void *body = m_vehicleDynamics->GetRigidBody();
    m_vehicleDynamics->WakeFromSleep();
    RigidBody_ApplyLinearAndAngularImpulse(body, linear, angular);
    return true;
}

// FUNCTION: DRIVER 0x00880240
bool PhysicsVehicle::ApplyLinearImpulseAtPoint(const Vec4f *impulse, const Vec4f *point) {
    void *body = m_vehicleDynamics->GetRigidBody();
    m_vehicleDynamics->WakeFromSleep();
    RigidBody_ApplyImpulseAtPoint(body, impulse, point);
    return true;
}
