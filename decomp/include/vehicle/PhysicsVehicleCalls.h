#ifndef DSF_DECOMP_VEHICLE_PHYSICS_VEHICLE_CALLS_H
#define DSF_DECOMP_VEHICLE_PHYSICS_VEHICLE_CALLS_H

#include "dsf_decomp.h"

struct GunTargetHandle;
struct TrailComponentHandle;
class VehicleTrailComponent;
class CVehicleSpecification;
class VehicleDynamics;

// Initialize (0x00878B90) writes these bytes separately. ResetDamage
// (0x00885160) clears the last three without changing initialization.
struct PhysicsVehicleLifecycleAndCrushFlags {
    bool8_t m_isInitialized;
    bool8_t m_isWrecked;
    bool    m_isBurntOut;
    bool8_t m_hasCrushDeformation;
};

// Shared global-namespace PhysicsVehicle view (size 0x1328).
class PhysicsVehicle {
public:
    void                               **m_vftable;                // +0x0000
    uint8_t                              m_pad_0004[0xAA0];
    CVehicleSpecification               *m_vehicleSpec;            // +0x0AA4
    uint8_t                              m_pad_0AA8[0x178];
    bool8_t                              m_isExploded;              // +0x0C20
    bool8_t                              m_fakeVisualDamageOnly;    // +0x0C21
    uint8_t                              m_pad_0C22[0x52E];
    VehicleDynamics                    *m_vehicleDynamics;        // +0x1150
    uint8_t                              m_pad_1154[0x58];
    float                                m_simPrioritySqrt;        // +0x11AC
    uint8_t                              m_pad_11B0[0x0A];
    PhysicsVehicleLifecycleAndCrushFlags m_lifecycleAndCrushFlags; // +0x11BA
    uint8_t                              m_pad_11BE[0x0A];
    float                                m_normalizedDamage;        // +0x11C8
    uint8_t                              m_pad_11CC[0x04];          // +0x11CC..+0x11CF
    float                                m_dirtValue;              // +0x11D0
    uint8_t                              m_pad_11D4[0x1C];
    Vec4f                                m_cachedVelocities[3];     // +0x11F0..+0x121F ([0]=linear, [1]=prevAngular)
    uint8_t                              m_pad_1220[0x104];         // +0x1220..+0x1323
    bool8_t                              m_playerGlowEnabled[2];   // +0x1324
    uint8_t                              m_pad_1326[2];            // +0x1326..+0x1327

    void SetTrailComponent(TrailComponentHandle trail);
    void SetTrailComponent(VehicleTrailComponent *trail);
    void SetCollisionFilterTier(uint32_t tier);
    GunTargetHandle GetGunTargetId() const;
    const Vec4f *GetGunTargetPosition() const;
    void SetGunTarget(GunTargetHandle targetId, const Vec4f *pos);
    void ForceDetachablePanelsState(uint32_t partId, int32_t state, float p4, uint32_t p5, uint32_t p6, uint32_t p7);
    Vec4f GetPrevAngularVelocity() const;
    Vec4f GetCachedLinearVelocity() const;
    bool8_t IsWreckedOrExploded() const;
    float GetNormalizedDamage() const;
    void ResetDamage();
    void SetSimPrioritySqrt(float priority);
    void SetDirtValue(float v) { m_dirtValue = v; }
    void SetAnimatedPanelState(bool open, uint32_t param);
    void SetPlayerGlowColor(int32_t playerIndex, const Vec4f *color);
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(PhysicsVehicleLifecycleAndCrushFlags) == 4, phys_flags_size);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_vehicleSpec) == 0xAA4, pv_spec);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_vehicleDynamics) == 0x1150, pv_dynamics);
DSF_LAYOUT_ASSERT(sizeof(PhysicsVehicle) == 0x1328, phys_veh_size);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_vftable) == 0, phys_veh_calls_vftable);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_simPrioritySqrt) == 0x11AC, phys_veh_sim_prio);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_lifecycleAndCrushFlags) == 0x11BA, phys_veh_flags);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_dirtValue) == 0x11D0, phys_veh_dirt);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_playerGlowEnabled) == 0x1324, phys_veh_glow);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_isExploded) == 0x0C20, phys_veh_exploded);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_fakeVisualDamageOnly) == 0x0C21, phys_veh_fake_dmg);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_normalizedDamage) == 0x11C8, phys_veh_norm_dmg);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_cachedVelocities) == 0x11F0, phys_veh_cached_vel);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif // DSF_DECOMP_VEHICLE_PHYSICS_VEHICLE_CALLS_H
