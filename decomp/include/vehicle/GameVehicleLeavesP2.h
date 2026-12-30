#ifndef DSF_GAMEVEHICLELEAVESP2_H
#define DSF_GAMEVEHICLELEAVESP2_H

#include "dsf_decomp.h"
#include "network/ObjPtrHandle.h"
#include "common/OBB.h"
#include "common/FastRand.h"
#include "common/PoolListLink.h"
#include "common/Vec4fInit.h"
#include "common/VehicleDeletionListener.h"
#include "ai/PtrHandleArg.h"
#include "vehicle/BitFlags16.h"
#include "vehicle/GameVehicleTuningOverrides.h"
#include "vehicle/PhysicsVehicleHandle.h"
#include "vehicle/TrajectoryVector.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class GameVehicle;
class PhysicsVehicle;
class CarrierTrajectory;

// Matches VehicleCarrierControlProxy::GetTrajectory (0x008E4BD0 in 000F07C5 / GameVehicleCore.h)
struct TrajectoryHandle {
    CarrierTrajectory *ptr;
    TrajectoryHandle() : ptr(0) {}
    TrajectoryHandle(CarrierTrajectory *p) : ptr(p) {}
    TrajectoryHandle(const TrajectoryHandle &o) : ptr(o.ptr) {}
};

// Matches VehicleLightsComponent::HasActiveLights (0x008A7800 in GameVehicleExt.h)
class VehicleLightsComponent {
public:
    bool HasActiveLights() const;
};

// Matches VehicleCarrierControlProxy::GetTrajectory (0x008E4BD0 in GameVehicleCore.h)
class VehicleCarrierControlProxy {
public:
    TrajectoryHandle GetTrajectory() const;
};

// Minimal view of AIVehicleController for performance bonus (+0xE74)
class AIVehicleController {
public:
    uint8_t m_pad_000[0xE74];
    float   m_performanceBonus; // +0xE74
};

// PhysicsVehicle view for 0x008CE0F0 (+0xAEC), 0x008CE980 (+0xA9C/+0xAA0), 0x008CF300 (GetGunTargetPosition)
class PhysicsVehicle {
public:
    void   **m_vftable;                // +0x0000
    uint8_t  m_pad_0004[0xA98];        // +0x0004..+0x0A9B
    float    m_prevSteeringWheelAngle; // +0x0A9C
    float    m_currSteeringWheelAngle; // +0x0AA0
    uint8_t  m_pad_0AA4[0x48];         // +0x0AA4..+0x0AEB
    uint32_t m_dynamicFlags;           // +0x0AEC
    uint8_t  m_pad_0AF0[0x838];        // +0x0AF0..+0x1327

    const Vec4f *GetGunTargetPosition() const;
};

// DynamicVehicleActor view for GameVehicle leaves
class DynamicVehicleActor {
public:
    void                *m_vftable;                  // +0x000
    float                m_splineCollisionScale;     // +0x004
    PhysicsVehicle      *m_physicsVehicle;           // +0x008
    GameVehicle         *m_ownerGameVehicle;         // +0x00C
    Vec4f                m_splineErrorVec;           // +0x010
    uint8_t              m_pad_020[0x270];           // +0x020..+0x28F
    Vec4f                m_splineAccumulatedImpulse; // +0x290
    uint8_t              m_pad_2A0[0x1C];            // +0x2A0..+0x2BB
    AIVehicleController *m_controllerLink;           // +0x2BC

    PhysicsVehicleHandle GetPhysicsVehicle() const;
    bool8_t IsOffSplineTrack() const;
    ObjPtrHandle<const PhysicsVehicle> GetPhysicsVehicleConst() const;
};

// 100-slot deduplicated active occupant model ID set
class OccupantModelIdSet {
public:
    uint16_t m_modelIds[100]; // +0x00..+0xC7
    uint16_t m_numEntries;    // +0xC8
    uint16_t m_pad_CA;        // +0xCA

    void Remove(int16_t modelId);
};

// TrackedNearbyVehicleSet: deletion listener + 64-slot pooled list of GameVehicle*
struct TrackedVehiclePool64 {
    dsf::PoolListNode<GameVehicle *> *m_freeHead;
    uint32_t                          m_freeCount;
    uint32_t                          m_activeCount;
    dsf::PoolListNode<GameVehicle *>  m_nodes[64];
    dsf::PoolListLink<GameVehicle *>  m_sentinel;
};

class TrackedNearbyVehicleSet : public IVehicleDeletionListener {
public:
    Vec4f                  m_centerPos;    // +0x004
    float                  m_queryRadius;  // +0x014
    uint8_t                m_pad_018[0x0C];// +0x018..+0x023
    bool8_t                m_needsRefresh; // +0x024
    uint8_t                m_pad_025[0x03];// +0x025..+0x027
    TrackedVehiclePool64   m_vehicles;     // +0x028..+0x33B

    void UnregisterDeletionListeners();
};

// CVehicleSpecification view (matches VehicleSpecVsct.h size 0x49C0, +0x30E/+0x48DC proven in PC 1.04)
class CVehicleSpecification {
public:
    void    *m_vftable;           // +0x0000
    uint8_t  m_pad_0004[0x30A];   // +0x0004..+0x030D
    uint8_t  m_randomColourCount; // +0x030E
    uint8_t  m_pad_030F[0x45CD];  // +0x030F..+0x48DB
    float    m_dimensions[3];     // +0x48DC..+0x48E7 (width, height, length)
    uint8_t  m_pad_48E8[0xD8];    // +0x48E8..+0x49BF

    __forceinline uint8_t GetRandomColourCount() const { return m_randomColourCount; }

    // Extern matched in decomp/src/vehicle/vehicle_spec_vsct.cpp (0x0088C8F0, 0x0088CF90)
    uint32_t GetModelId() const;
    uint32_t GetSirenType() const;
};

struct VehicleSpecPtrArg {
    const CVehicleSpecification *ptr;
    VehicleSpecPtrArg(const CVehicleSpecification *p) : ptr(p) {}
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
    uint8_t                     m_pad_0A4[0x0C];            // +0x0A4..+0x0AF
    GameVehicleTuningOverrides  m_tuning;                   // +0x0B0..+0x0EF
    Mat44f                      m_renderWorldMatrix;        // +0x0F0..+0x12F
    uint8_t                     m_pad_130[0x38C];           // +0x130..+0x4BB
    float                       m_width;                    // +0x4BC
    float                       m_height;                   // +0x4C0
    float                       m_length;                   // +0x4C4
    uint8_t                     m_pad_4C8[0x30];            // +0x4C8..+0x4F7
    float                       m_lastRenderLodDistance;    // +0x4F8
    uint8_t                     m_pad_4FC[0x04];            // +0x4FC..+0x4FF
    float                       m_lastRenderMatrixTime;     // +0x500
    uint8_t                     m_pad_504[0x24];            // +0x504..+0x527
    float                       m_nonPlayerDamageCap;       // +0x528
    int32_t                     m_raceId;                   // +0x52C
    uint32_t                    m_cachedLightMask;          // +0x530
    uint8_t                     m_pad_534[0x08];            // +0x534..+0x53B
    DynamicVehicleActor        *m_dynamicActor;             // +0x53C
    void                       *m_carrierActor;             // +0x540
    int32_t                     m_simMode;                  // +0x544
    uint32_t                    m_visualLodHint;            // +0x548
    void                       *m_controlProxyPlayer;       // +0x54C
    VehicleCarrierControlProxy *m_controlProxyMode2;        // +0x550
    uint32_t                    m_controlMode;              // +0x554
    void                       *m_renderDamageComponent;    // +0x558
    VehicleLightsComponent     *m_lightsComponent;          // +0x55C
    void                       *m_trailComponent;           // +0x560
    void                       *m_pulseEffectComponent;     // +0x564
    void                       *m_zapFlashSlots[2];         // +0x568
    uint8_t                     m_pad_570[0x44];            // +0x570..+0x5B3
    CVehicleSpecification      *m_vehicleSpec;              // +0x5B4
    uint8_t                     m_pad_5B8[0x1C];            // +0x5B8..+0x5D3
    BitFlags16                  m_occupantSlotFlags;        // +0x5D4
    uint8_t                     m_pad_5D6[0x02];            // +0x5D6..+0x5D7
    uint8_t                     m_hideReasonMask;           // +0x5D8
    uint8_t                     m_pad_5D9;                  // +0x5D9
    uint8_t                     m_colourIndex;              // +0x5DA
    uint8_t                     m_pad_5DB[0x12];            // +0x5DB..+0x5EC
    bool8_t                     m_hasValidTowedRenderMat;   // +0x5ED
    uint8_t                     m_pad_5EE[0x02];            // +0x5EE..+0x5EF
    bool                        m_sirenActive;              // +0x5F0
    uint8_t                     m_pad_5F1[0x03];            // +0x5F1..+0x5F3

    // Extern matched in decomp/src/vehicle/game_vehicle_ext.cpp (0x008D3880)
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);

    bool8_t IsSplineFollowerDeviated() const;
    ObjPtrHandle<const PhysicsVehicle> GetPhysicsVehicleConst() const;

    // Target methods
    Vec4f GetPlayerGlowColor(int32_t playerIndex) const;
    bool IsOccupantSeatOverrideActive(uint8_t seatIndex) const;
    bool HasSavedOccupantBackup(uint8_t seatIndex) const;
    PtrHandleArg<void> GetZapFlashSlot(int32_t playerIndex) const;
    void SetZapFlashSlot(int32_t playerIndex, void *slotPtr);
    void SetNonPlayerDamageCap(float cap);
    void SetDynamicActorControllerLink(AIVehicleController *aiController);
    void SetVisualLodHint(uint32_t lodHint);
    float GetSplineCollisionScale04() const;
    Vec4f *GetSplineAccumulatedImpulse(Vec4f *out) const;
    PhysicsVehicleHandle GetPhysicsVehicle();
    void SetSteeringWheelAngle(float angleRad);
    float GetSpecDimensionByAxis(int32_t axis) const;
    TrajectoryHandle GetCarrierSpline() const;
    float ComputeLightsPoolPriority(float recentCutoffTime, bool8_t assumeLit) const;
    int32_t GetSirenType() const;
    Vec4f GetGunTargetPosition() const;
    Vec4f GetSplineErrorVec10() const;
    float GetEffectivePerformanceMultiplier(const AIVehicleController *fallbackController) const;
    void BuildRenderBoundingBoxMatrix(OBB *outBox) const;
};

uint8_t __cdecl VehicleSpec_SelectRandomColourIndex(VehicleSpecPtrArg spec);

// Layout assertions (PC 1.04 proven)
DSF_LAYOUT_ASSERT(sizeof(OBB) == 0x40, obb_size);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleController, m_performanceBonus) == 0xE74, aic_perf_bonus);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_prevSteeringWheelAngle) == 0xA9C, pv_prev_steer);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_currSteeringWheelAngle) == 0xAA0, pv_curr_steer);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_dynamicFlags) == 0xAEC, pv_dyn_flags);
DSF_LAYOUT_ASSERT(sizeof(PhysicsVehicle) == 0x1328, pv_p2_size);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_splineCollisionScale) == 0x004, dva_scale);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_splineErrorVec) == 0x010, dva_err_vec);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_splineAccumulatedImpulse) == 0x290, dva_imp_vec);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_controllerLink) == 0x2BC, dva_ctrl_link);
DSF_LAYOUT_ASSERT(offsetof(OccupantModelIdSet, m_numEntries) == 0xC8, omis_count);
DSF_LAYOUT_ASSERT(offsetof(TrackedNearbyVehicleSet, m_vehicles) == 0x028, tnvs_vehicles);
DSF_LAYOUT_ASSERT(offsetof(TrackedNearbyVehicleSet, m_vehicles) + offsetof(TrackedVehiclePool64, m_sentinel) == 0x334, tnvs_sentinel);
DSF_LAYOUT_ASSERT(sizeof(CVehicleSpecification) == 0x49C0, cvspec_size);
DSF_LAYOUT_ASSERT(offsetof(CVehicleSpecification, m_randomColourCount) == 0x30E, cvspec_rand_col);
DSF_LAYOUT_ASSERT(offsetof(CVehicleSpecification, m_dimensions) == 0x48DC, cvspec_dims);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_playerGlowColors) == 0x024, gv_p2_glow);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_tuning) == 0x0B0, gv_p2_tuning);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_renderWorldMatrix) == 0x0F0, gv_p2_render_mat);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_length) == 0x4C4, gv_p2_length);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_lastRenderLodDistance) == 0x4F8, gv_p2_lod_dist);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_lastRenderMatrixTime) == 0x500, gv_p2_mat_time);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_nonPlayerDamageCap) == 0x528, gv_p2_dmg_cap);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_cachedLightMask) == 0x530, gv_p2_light_mask);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_dynamicActor) == 0x53C, gv_p2_dyn_actor);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_simMode) == 0x544, gv_p2_sim_mode);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_visualLodHint) == 0x548, gv_p2_lod_hint);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_controlProxyMode2) == 0x550, gv_p2_ctrl_proxy);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_lightsComponent) == 0x55C, gv_p2_lights);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_zapFlashSlots) == 0x568, gv_p2_zap_slots);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_vehicleSpec) == 0x5B4, gv_p2_spec);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_occupantSlotFlags) == 0x5D4, gv_p2_occ_flags);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_hideReasonMask) == 0x5D8, gv_p2_hide_mask);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_colourIndex) == 0x5DA, gv_p2_colour);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_hasValidTowedRenderMat) == 0x5ED, gv_p2_towed_mat);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_sirenActive) == 0x5F0, gv_p2_siren);
DSF_LAYOUT_ASSERT(sizeof(GameVehicle) == 0x5F4, gv_p2_size);

#endif // DSF_GAMEVEHICLELEAVESP2_H
