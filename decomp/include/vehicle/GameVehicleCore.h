#ifndef DSF_DECOMP_GAME_VEHICLE_CORE_H
#define DSF_DECOMP_GAME_VEHICLE_CORE_H

#include "dsf_decomp.h"
#include "vehicle/DynamicVehicleActor.h"
#include "vehicle/VehicleSpecVsct.h"

class GameVehicle;
class PhysicsVehicle;
class CarrierTrajectory;

struct VehicleHandle {
    GameVehicle *ptr;
    VehicleHandle() : ptr(0) {}
    VehicleHandle(GameVehicle *p) : ptr(p) {}
};

struct VehicleRefHandle {
    GameVehicle *ptr;
    VehicleRefHandle() : ptr(0) {}
    VehicleRefHandle(GameVehicle *p) : ptr(p) {}
    VehicleRefHandle(const VehicleRefHandle &o) : ptr(o.ptr) {}
};

struct TrajectoryHandle {
    CarrierTrajectory *ptr;
    TrajectoryHandle() : ptr(0) {}
    TrajectoryHandle(CarrierTrajectory *p) : ptr(p) {}
    TrajectoryHandle(const TrajectoryHandle &o) : ptr(o.ptr) {}
};

struct GunTargetHandle {
    uint32_t id;
    GunTargetHandle() : id(0) {}
    GunTargetHandle(uint32_t v) : id(v) {}
};

struct PhysicsVehicleHandle {
    PhysicsVehicle *ptr;
    PhysicsVehicleHandle() : ptr(0) {}
    PhysicsVehicleHandle(PhysicsVehicle *p) : ptr(p) {}
};

class PhysicsVehicle {
public:
    GunTargetHandle GetGunTargetId() const;
};

class VehicleTrailComponent {
public:
    void SetTrailColor(VehicleRefHandle veh, int32_t ownerId, const Vec4f *color);
    void SetInterceptedTrailsColor(VehicleHandle veh, const Vec4f *color);
    void SnapTransform(Mat44f worldMatrix);
};

class VehicleCarrierControlProxy {
public:
    void SetTrajectory(TrajectoryHandle trajectory);
};

class TowingLink {
public:
    GameVehicle *m_tractor;         // +0x00
    GameVehicle *m_trailer;         // +0x04
    uint8_t      m_pad_08[0x6D];
    bool8_t      m_isCoupled;       // +0x75
    uint8_t      m_pad_76[0x02];

    void ClearTrailerPath();
};

struct VehicleAlertFxComponent {
    GameVehicle *m_ownerVehicle;    // +0x00
    uint8_t      m_activeFlagMask;  // +0x04
};

struct GameVehicleTuningOverrides {
    float    m_softnessOverride;                // +0x00 (+0xB0)
    float    m_damageReceivedMultiplier;        // +0x04 (+0xB4)
    float    m_damageDealtMultiplier;           // +0x08 (+0xB8)
    float    m_criticalDamageThresholdOverride; // +0x0C (+0xBC)
    float    m_maxAllowedDamage;                // +0x10 (+0xC0)
    float    m_singleImpactDamageCap;           // +0x14 (+0xC4)
    float    m_forcedSteeringOverride;          // +0x18 (+0xC8)
    float    m_forwardSpeedCap;                 // +0x1C (+0xCC)
    float    m_performanceMultiplier;           // +0x20 (+0xD0)
    float    m_physicsParam1;                   // +0x24 (+0xD4)
    float    m_physicsParam2;                   // +0x28 (+0xD8)
    float    m_emergencyBrakeDecelTime;         // +0x2C (+0xDC)
    float    m_emergencyBrakePrevSpeed;         // +0x30 (+0xE0)
    float    m_collisionDampingScale;           // +0x34 (+0xE4)
    float    m_postCollisionSpinDamping;        // +0x38 (+0xE8)
    uint16_t m_hasSoftnessOverride : 1;         // +0x3C bit 0
    uint16_t m_bit1 : 1;                        // +0x3C bit 1
    uint16_t m_hasMaxAllowedDamage : 1;         // +0x3C bit 2
    uint16_t m_bits3_7 : 5;                     // +0x3C bits 3..7
    uint16_t m_disableVisualDeformation : 1;    // +0x3C bit 8
    uint16_t m_bits9_15 : 7;                    // +0x3C bits 9..15
    uint8_t  m_pad_3E[0x02];

    bool HasMaxAllowedDamage() const { return m_hasMaxAllowedDamage != 0; }
};

struct RenderPoseBlock {
    uint32_t m_data;
};

class GameVehicle {
public:
    void                       *m_vftable;                  // +0x000
    Vec4f                       m_zapAttackGlowColor;       // +0x004
    Vec4f                       m_overrideGlowColor;        // +0x014
    Vec4f                       m_playerGlowColors[2];      // +0x024
    Mat44f                      m_cachedWorldMatrix;        // +0x044
    Vec4f                       m_cachedVelocity;           // +0x084
    Vec4f                       m_cachedAngularVelocity;    // +0x094
    uint8_t                     m_pad_0A4[0x0C];
    GameVehicleTuningOverrides  m_tuning;                   // +0x0B0..+0x0EF
    Mat44f                      m_renderWorldMatrix;        // +0x0F0..+0x12F
    uint8_t                     m_pad_130[0x30];
    RenderPoseBlock             m_renderPoseBlock;          // +0x160
    uint8_t                     m_pad_164[0x3D8];
    DynamicVehicleActor        *m_dynamicActor;             // +0x53C
    void                       *m_carrierActor;             // +0x540
    int32_t                     m_simMode;                  // +0x544
    uint32_t                    m_visualLodHint;            // +0x548
    void                       *m_controlProxyPlayer;       // +0x54C
    VehicleCarrierControlProxy *m_controlProxyMode2;        // +0x550
    uint32_t                    m_controlMode;              // +0x554
    void                       *m_renderComponent;          // +0x558
    void                       *m_lightsComponent;          // +0x55C
    VehicleTrailComponent      *m_trailComponent;           // +0x560
    void                       *m_pulseEffectComponent;     // +0x564
    void                       *m_zapFlashSlots[2];         // +0x568
    VehicleAlertFxComponent    *m_alertFxComponent;         // +0x570
    TowingLink                 *m_towingLink;               // +0x574
    uint8_t                     m_pad_578[0x3C];
    CVehicleSpecification      *m_vehicleSpec;              // +0x5B4
    uint8_t                     m_pad_5B8[0x1C];
    uint16_t                    m_occupantSlotFlags;        // +0x5D4
    uint8_t                     m_pad_5D6[0x15];
    bool8_t                     m_isCutscenePhysicsLocked;  // +0x5EB
    uint8_t                     m_pad_5EC[0x08];

    void SetTrailColour(int32_t ownerId, const Vec4f *color);
    void SetTrailColourForVehicle(VehicleHandle veh, const Vec4f *color);
    bool8_t IsZappableType() const;
    void SetVehicleOccupantDraw(int32_t seatIndex, bool draw);
    void SetVehicleOccupantFrozen(int32_t seatIndex, bool frozen);
    float GetEffectiveGripFactor() const;
    float GetAverageDrivenWheelSlip() const;
    void ClearCarrierSpline();
    bool GetAlertEffectMask(uint32_t *outMask) const;
    bool SetCutscenePhysicsLockSingle();
    bool ClearCutscenePhysicsLockSingle();
    GunTargetHandle GetGunTargetId() const;
    bool IsGrounded() const;
    bool IsTowing() const;
    bool IsBeingTowed() const;
    bool IsArtic() const;
    bool HasRecentAggressorGrace() const;
    float GetRecentAggressorTimer() const;
    VehicleHandle GetRecentAggressorVehicle() const;
    void SetRecentAggressor(float duration, GameVehicle *aggressor);
    RenderPoseBlock *GetRenderPoseBlock();
    bool GetSplineStoppedFlag57() const;
    float GetTopSpeedMps() const;
    float GetSpecParam_2EA4() const;
    float GetSoftness() const;
    float GetMaxAllowedDamage() const;
    void SetSingleImpactDamageCap(float cap);
    float GetSingleImpactDamageCap() const;
    float GetCollisionDampingScale() const;
    float GetPostCollisionSpinDamping() const;
    void SetDamageDealtMultiplier(float mult);
    float GetDamageDealtMultiplier() const;
    void ResetDamageDealtMultiplier();
    bool IsVisualDeformationDisabled() const;
    GameVehicleTuningOverrides *GetTuningOverrides();
};

#define DSF_DECOMP_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_dynamicActor) == 0x53C, gv_core_dynamic_actor);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_simMode) == 0x544, gv_core_sim_mode);
#undef DSF_DECOMP_STATIC_ASSERT

#endif // DSF_DECOMP_GAME_VEHICLE_CORE_H
