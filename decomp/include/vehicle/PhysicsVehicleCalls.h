#ifndef DSF_DECOMP_VEHICLE_PHYSICS_VEHICLE_CALLS_H
#define DSF_DECOMP_VEHICLE_PHYSICS_VEHICLE_CALLS_H

#include "dsf_decomp.h"

struct GunTargetHandle;
struct TrailComponentHandle;
class VehicleTrailComponent;
class CVehicleSpecification;
class GameVehicle;
class VehicleLightsComponent;
class VehicleDynamics;

// Initialize (0x00878B90) writes these bytes separately. ResetDamage
// (0x00885160) clears the last three without changing initialization.
struct PhysicsVehicleLifecycleAndCrushFlags {
    bool8_t m_isInitialized;
    bool8_t m_isWrecked;
    bool    m_isBurntOut;
    bool8_t m_hasCrushDeformation;
};

// Known prefix through the handling record's speed value in miles per hour.
struct VehicleHandlingSpeed {
    struct SpeedMph { float value; };
    uint8_t m_pad0000[0x2BE0];
    SpeedMph m_topSpeedMph;

    SpeedMph GetTopSpeed() const { return m_topSpeedMph; }
};

// Shared global-namespace PhysicsVehicle view (size 0x1328).
class PhysicsVehicle {
public:
    void                               **m_vftable;                // +0x0000
    uint8_t                              m_pad_0004[0xA4C];
    GameVehicle                         *m_ownerGameVehicle;
    uint8_t                              m_pad_0A54[0x50];
    CVehicleSpecification               *m_vehicleSpec;            // +0x0AA4
    uint8_t                              m_pad_0AA8[0x40];
    VehicleHandlingSpeed                *m_handlingAndVariantSpec;
    uint8_t                              m_pad_0AEC[0x134];
    bool8_t                              m_isExploded;              // +0x0C20
    bool8_t                              m_fakeVisualDamageOnly;    // +0x0C21
    uint8_t                              m_pad_0C22[0x52E];
    VehicleDynamics                    *m_vehicleDynamics;        // +0x1150
    uint8_t                              m_pad_1154[0x44];
    int32_t                              m_activeCollisionTier;
    int32_t                              m_requestedCollisionTier;
    int32_t                              m_forcedTier7Refcount;
    uint8_t                              m_pad_11A4[8];
    float                                m_simPrioritySqrt;        // +0x11AC
    uint8_t                              m_pad_11B0[0x0A];
    PhysicsVehicleLifecycleAndCrushFlags m_lifecycleAndCrushFlags; // +0x11BA
    uint8_t                              m_pad_11BE[0x0A];
    float                                m_normalizedDamage;        // +0x11C8
    uint8_t                              m_pad_11CC[0x04];          // +0x11CC..+0x11CF
    float                                m_dirtValue;              // +0x11D0
    uint8_t                              m_pad_11D4[4];
    uint32_t                             m_specialPartIndices[5];
    float                                m_frontEngineDamage;
    Vec4f                                m_cachedVelocities[3];     // +0x11F0..+0x121F ([0]=linear, [1]=prevAngular)
    uint8_t                              m_pad_1220[8];
    PhysicsVehicle                      *m_coupledPartnerPhysics;
    bool8_t                              m_hasCoupledTrailer;
    bool8_t                              m_isCoupledTrailer;
    uint8_t                              m_pad_122E[0xF6];
    bool8_t                              m_playerGlowEnabled[2];   // +0x1324
    uint8_t                              m_pad_1326[2];            // +0x1326..+0x1327

    void SetTrailComponent(TrailComponentHandle trail);
    void SetTrailComponent(VehicleTrailComponent *trail);
    void SetCollisionFilterTier(uint32_t tier);
    void SetLightsComponent(VehicleLightsComponent *lights);
    void UncoupleTowedTrailer();
    void UncoupleIfLinked();
    void ApplyCollisionLayerToBodies(uint32_t layer);
    void ApplyCollisionMaskToBodies(uint32_t mask);
    void ReapplyCollisionFilterTier();
    void ForceCollisionFilterTier7(int32_t count);
    void ReleaseForcedCollisionFilterTier7();
    bool ApplyLinearAndAngularImpulse(const Vec4f *linear, const Vec4f *angular);
    bool ApplyLinearImpulseAtPoint(const Vec4f *impulse, const Vec4f *point);
    GunTargetHandle GetGunTargetId() const;
    const Vec4f *GetGunTargetPosition() const;
    void SetGunTarget(GunTargetHandle targetId, const Vec4f *pos);
    void ForceDetachablePanelsState(uint32_t partId, int32_t state, float p4, uint32_t p5, uint32_t p6, uint32_t p7);
    Vec4f GetPrevAngularVelocity() const;
    Vec4f GetCachedLinearVelocity() const;
    bool8_t IsWreckedOrExploded() const;
    float GetFrontEngineDamage() const;
    void SetFrontEngineDamage(float damage);
    bool8_t IsAllDamageDisabled() const;
    float GetSpecTopSpeedMps() const;
    float GetNormalizedDamage() const;
    void ResetDamage();
    void SetSimPrioritySqrt(float priority);
    void SetDirtValue(float v) { m_dirtValue = v; }
    void SetAnimatedPanelState(bool open, uint32_t param);
    void SetPlayerGlowColor(int32_t playerIndex, const Vec4f *color);
    void EndClosePanelsForChain();
    void SetDamage(float normalizedDamage);
    Vec4f GetDynamicsVec4_ABC50() const;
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
DSF_LAYOUT_ASSERT(sizeof(VehicleHandlingSpeed::SpeedMph) == 4, handling_speed_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleHandlingSpeed, m_topSpeedMph) == 0x2BE0, VehicleHandlingSpeed_m_topSpeedMph);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_ownerGameVehicle) == 0xA50, PhysicsVehicle_m_ownerGameVehicle);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_handlingAndVariantSpec) == 0xAE8, PhysicsVehicle_m_handlingAndVariantSpec);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_specialPartIndices) == 0x11D8, PhysicsVehicle_m_specialPartIndices);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_frontEngineDamage) == 0x11EC, PhysicsVehicle_m_frontEngineDamage);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_vftable) == 0, phys_veh_calls_vftable);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_simPrioritySqrt) == 0x11AC, phys_veh_sim_prio);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_lifecycleAndCrushFlags) == 0x11BA, phys_veh_flags);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_dirtValue) == 0x11D0, phys_veh_dirt);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_playerGlowEnabled) == 0x1324, phys_veh_glow);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_isExploded) == 0x0C20, phys_veh_exploded);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_fakeVisualDamageOnly) == 0x0C21, phys_veh_fake_dmg);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_normalizedDamage) == 0x11C8, phys_veh_norm_dmg);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_cachedVelocities) == 0x11F0, phys_veh_cached_vel);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_activeCollisionTier) == 0x1198, physics_activeCollisionTier);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_requestedCollisionTier) == 0x119C, physics_requestedCollisionTier);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_forcedTier7Refcount) == 0x11A0, physics_forcedTier7Refcount);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_coupledPartnerPhysics) == 0x1228, physics_coupledPartnerPhysics);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_hasCoupledTrailer) == 0x122C, physics_hasCoupledTrailer);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_isCoupledTrailer) == 0x122D, physics_isCoupledTrailer);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif // DSF_DECOMP_VEHICLE_PHYSICS_VEHICLE_CALLS_H
