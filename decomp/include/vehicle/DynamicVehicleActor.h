#ifndef DSF_DECOMP_DYNAMIC_VEHICLE_ACTOR_H
#define DSF_DECOMP_DYNAMIC_VEHICLE_ACTOR_H

#include "dsf_decomp.h"
#include <stddef.h>

#include "vehicle/VehicleDynamicsHandle.h"

class GameVehicle;
class VehicleLightsComponent;
class PhysicsVehicle;
class OccupantAnimController;
class VehicleSpec;
struct PhysicsVehicleHandle;
struct VehicleHandle;

// Prefix reached through GameVehicle +0x53C. The actor continues past +0x57.
// 0x008D0CD0 clears +0x48/+0x55 and 0x008CFA10 reads +0x57.
class DynamicVehicleActor {
public:
    uint8_t m_pad_00[0x08];
    PhysicsVehicle *m_physicsVehicle; // +0x08
    uint8_t m_pad_0C[0x3C];
    float   m_stuckTimer;          // +0x48
    uint8_t m_pad_4C[0x09];
    bool8_t m_stuckTrackingActive; // +0x55
    uint8_t m_pad_56;
    bool    m_splineStoppedFlag;   // +0x57

    __declspec(noinline) void ConfigureBoostParams(float p1, float p2, float p3, float p4, float p5,
                              float p6, float p7, float p8, float p9);
    VehicleDynamicsHandle GetVehicleDynamicsConst() const;
    void ClearStuckTimer() {
        m_stuckTrackingActive = 0;
        m_stuckTimer = 0.0f;
    }

    void SetCollisionFilterTier(uint32_t tier);
    void SetLightsComponent(VehicleLightsComponent *lights);
    void ClearPlayerInCarArms();
    void RefreshPlayerInCarArmsModel();
    bool WillStepPhysicsSubstep() const;
    void SetOccupantVisible(int32_t seatIndex, bool visible);
    void SetOccupantFrozen(int32_t seatIndex, bool frozen);
    float GetEffectiveWeightTransfer() const;
    float GetAverageDrivenTireHeat() const;
    int32_t LockCutscenePhysics();
    bool RestoreNormalPhysics();
    PhysicsVehicleHandle GetPhysicsVehicle() const;
    uint32_t GetWheelsInContactCount() const;
    bool IsCollisionBlameActive() const;
    float GetCollisionBlameTimer() const;
    VehicleHandle GetCollisionBlameAttacker() const;
    void SetCollisionBlameTimer(float duration, GameVehicle *aggressor);
    void ApplyPointImpulse(const Vec4f *impulse, const Vec4f *point);
    void ApplyLinearAndAngularImpulse(const Vec4f *linear, const Vec4f *angular);
    void SetDamage(float damage);
    void UpgradeOccupants();
    void SpawnOccupantSeat(int32_t seatIndex, VehicleHandle vehicle, VehicleSpec *spec);
    void SetAngularVelocity(Vec4f angVel);
    void SetLinearVelocity(Vec4f vel);
    float GetHeading() const;
    uint32_t GetWheelsOnMovingBodyCount() const;
    float GetDamage() const;
    void DowngradeOccupants();
    Mat44f GetInterpolatedWorldMatrix(float alpha) const;
    OccupantAnimController *GetOccupantActor(uint32_t seatIndex);
    void ForceOffTrackState(float duration);
    bool GetWheelSurfaceTypes(int32_t *outTypes, uint32_t maxWheels) const;
    void SetupPlayerInCarArms(VehicleHandle vehicle);
    Vec4f GetAngularVelocity() const;
    Vec4f GetRawLinearAcceleration() const;
    Vec4f GetLinearAcceleration() const;
};

#define DSF_DECOMP_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]
DSF_DECOMP_STATIC_ASSERT(offsetof(DynamicVehicleActor, m_physicsVehicle) == 0x08, dva_physics);
DSF_DECOMP_STATIC_ASSERT(offsetof(DynamicVehicleActor, m_stuckTimer) == 0x48, dva_stuck_timer);
DSF_DECOMP_STATIC_ASSERT(offsetof(DynamicVehicleActor, m_stuckTrackingActive) == 0x55, dva_stuck_flag);
DSF_DECOMP_STATIC_ASSERT(offsetof(DynamicVehicleActor, m_splineStoppedFlag) == 0x57, dva_spline_stopped);
DSF_DECOMP_STATIC_ASSERT(sizeof(DynamicVehicleActor) == 0x58, dva_prefix_size);
DSF_DECOMP_STATIC_ASSERT(__alignof(DynamicVehicleActor) == 4, dva_prefix_alignment);
#undef DSF_DECOMP_STATIC_ASSERT

#endif // DSF_DECOMP_DYNAMIC_VEHICLE_ACTOR_H
