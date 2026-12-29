#ifndef DSF_DECOMP_VEHICLE_PHYSICS_VEHICLE_CALLS_H
#define DSF_DECOMP_VEHICLE_PHYSICS_VEHICLE_CALLS_H

#include "common/dsf_integer_types.h"

struct GunTargetHandle;
struct TrailComponentHandle;
struct Vec4f;
class VehicleTrailComponent;

// Core and kinematics only call through pointers. Each keeps its own handle definitions.
class PhysicsVehicle {
public:
    void **m_vftable; // +0x00
    void SetTrailComponent(TrailComponentHandle trail);
    void SetTrailComponent(VehicleTrailComponent *trail);
    void SetCollisionFilterTier(uint32_t tier);
    GunTargetHandle GetGunTargetId() const;
    const Vec4f *GetGunTargetPosition() const;
    void SetGunTarget(GunTargetHandle targetId, const Vec4f *pos);
    void ForceDetachablePanelsState(uint32_t partId, int32_t state, float p4, uint32_t p5, uint32_t p6, uint32_t p7);
    void ResetDamage();
};

#endif // DSF_DECOMP_VEHICLE_PHYSICS_VEHICLE_CALLS_H
