#ifndef DSF_DECOMP_GAME_VEHICLE_CORE_H
#define DSF_DECOMP_GAME_VEHICLE_CORE_H

#include "dsf_decomp.h"
#include "vehicle/DynamicVehicleActor.h"
#include "vehicle/VehicleSpecVsct.h"
#include "vehicle/PhysicsVehicleCalls.h"

class GameVehicle;

#include "vehicle/VehicleHandle.h"

#include "vehicle/VehicleTrailComponent.h"

#include "vehicle/VehicleCarrierControlProxy.h"

struct GunTargetHandle {
    int32_t id;
    GunTargetHandle() : id(0) {}
    GunTargetHandle(uint32_t v) : id(static_cast<int32_t>(v)) {}
    bool operator==(const GunTargetHandle &rhs) const { return id == rhs.id; }
};

#include "vehicle/PhysicsVehicleHandle.h"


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
    uint8_t      m_pad_05[3];

    ~VehicleAlertFxComponent();
};

#include "vehicle/GameVehicleTuningOverrides.h"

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
    uint8_t                     m_pad_164[0x3A4];
    float                       m_cachedDamage;             // +0x508
    uint8_t                     m_pad_50C[0x28];
    int32_t                     m_trailerAttachLuaRef;         // +0x534
    int32_t                     m_trailerDetachLuaRef;         // +0x538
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

    void ClearInCarArms();
    void RefreshInCarArmsModel();
    bool IsPhysicsSubstepDue() const;
    uint32_t GetWheelsInContactCount() const;
    void SetTrailColour(int32_t ownerId, const Vec4f *color);
    void SetTrailColourForVehicle(VehicleHandle veh, const Vec4f *color);
    bool8_t IsZappableType() const;
    void SetVehicleOccupantDraw(int32_t seatIndex, bool draw);
    void SetVehicleOccupantFrozen(int32_t seatIndex, bool frozen);
    float GetEffectiveGripFactor() const;
    float GetAverageDrivenWheelSlip() const;
    int32_t GetTrailerAttachLuaCallbackRef() const;
    int32_t GetTrailerDetachLuaCallbackRef() const;
    void SetCarrierSplinePaused(bool8_t paused);
    void ClearCarrierSpline();
    bool GetAlertEffectMask(uint32_t *outMask) const;
    bool SetCutscenePhysicsLockSingle();
    bool ClearCutscenePhysicsLockSingle();
    GunTargetHandle GetGunTargetId() const;
    int32_t IsUpsideDownOrRolledOver() const;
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
    void SetLights(int32_t targetScope, uint32_t mask, bool enable);
    void EndClosePanelsForSimDemotion();
    uint32_t GetWheelsOnMovingBodyCount() const;
    bool GetWheelSurfaceTypes(int32_t *outTypes, uint32_t maxWheels) const;
    float GetDamage() const;
    void SetupInCarArms();
    float GetCollisionDampingScale() const;
    float GetPostCollisionSpinDamping() const;
    void SetDamageDealtMultiplier(float mult);
    float GetDamageDealtMultiplier() const;
    void ResetDamageDealtMultiplier();
    bool IsVisualDeformationDisabled() const;
    GameVehicleTuningOverrides *GetTuningOverrides();
};

#define DSF_DECOMP_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_trailerAttachLuaRef) == 0x534, gv_attach_ref);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_trailerDetachLuaRef) == 0x538, gv_detach_ref);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_dynamicActor) == 0x53C, gv_core_dynamic_actor);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_simMode) == 0x544, gv_core_sim_mode);
#undef DSF_DECOMP_STATIC_ASSERT

#include <stddef.h>
#define DSF_GAME_VEH_CORE_STATIC_ASSERT(cond, name) typedef char dsf_game_veh_core_sa_##name[(cond) ? 1 : -1]
DSF_GAME_VEH_CORE_STATIC_ASSERT(sizeof(GameVehicleTuningOverrides) == 0x40, GameVehicleTuningOverrides_size);
DSF_GAME_VEH_CORE_STATIC_ASSERT(offsetof(GameVehicleTuningOverrides, m_softnessOverride) == 0, GameVehicleTuningOverrides_m_softnessOverride);
DSF_GAME_VEH_CORE_STATIC_ASSERT(offsetof(GameVehicleTuningOverrides, m_postCollisionSpinDamping) == 0x38, GameVehicleTuningOverrides_m_postCollisionSpinDamping);
DSF_GAME_VEH_CORE_STATIC_ASSERT(sizeof(TowingLink) == 0x78, TowingLink_size);
DSF_GAME_VEH_CORE_STATIC_ASSERT(offsetof(TowingLink, m_tractor) == 0, TowingLink_m_tractor);
DSF_GAME_VEH_CORE_STATIC_ASSERT(offsetof(TowingLink, m_trailer) == 4, TowingLink_m_trailer);
DSF_GAME_VEH_CORE_STATIC_ASSERT(offsetof(TowingLink, m_isCoupled) == 0x75, TowingLink_m_isCoupled);
#undef DSF_GAME_VEH_CORE_STATIC_ASSERT

#endif // DSF_DECOMP_GAME_VEHICLE_CORE_H
