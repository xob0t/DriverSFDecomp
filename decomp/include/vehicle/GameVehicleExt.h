#ifndef DSF_DECOMP_GAME_VEHICLE_EXT_H
#define DSF_DECOMP_GAME_VEHICLE_EXT_H

#include "dsf_decomp.h"
#include "ai/AIVec4.h"
#include "common/VehicleDeletionListener.h"
#include "vehicle/DynamicVehicleActor.h"
#include "vehicle/LaneTrackDataService.h"
#include "vehicle/VehicleSpecVsct.h"
#include <stddef.h>

#define DSF_DECOMP_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

class GameVehicle;
class PhysicsVehicle;
class VehicleCarrierControlProxy;
class VehicleLightsComponent;
class VehicleRenderDamageComponent;
class VehiclePulseOverlayComponent;
class TowingLink;
class LaneTrackData;
class GameVehicleManager;
class VehicleComponentMgr;
class TrafficAvoidanceManager;
class PlayerVehicleMgr;
class ScoringSystemStunts;
class CameraController;
class SpoolSystem;
class VehicleSirenAudioService;
class CharacterOccupantModelMgr;
class OccupantModelIdSet;
struct SimClock120Hz;
struct VehicleEngineDirectory;

#include "common/Vec4fInit.h"

#include "common/ServiceHandle.h"

struct VehicleHandle {
    GameVehicle *ptr;
    VehicleHandle() : ptr(0) {}
    VehicleHandle(GameVehicle *p) : ptr(p) {}
    VehicleHandle(const VehicleHandle &o) : ptr(o.ptr) {}
};

#include "vehicle/PhysicsVehicleHandle.h"

#include "vehicle/VehicleCarrierControlProxy.h"

struct PulseOverlayHandle {
    VehiclePulseOverlayComponent *ptr;
    PulseOverlayHandle() : ptr(0) {}
    PulseOverlayHandle(VehiclePulseOverlayComponent *p) : ptr(p) {}
};

struct RenderDamageHandle {
    VehicleRenderDamageComponent *ptr;
    RenderDamageHandle() : ptr(0) {}
    RenderDamageHandle(VehicleRenderDamageComponent *p) : ptr(p) {}
};

struct TrafficAvoidanceTrackHandle {
    LaneTrackData *ptr;
    TrafficAvoidanceTrackHandle() : ptr(0) {}
    TrafficAvoidanceTrackHandle(LaneTrackData *p) : ptr(p) {}
    LaneTrackData *operator->() const { return ptr; }
};

struct GameVehicleManagerHandle {
    GameVehicleManager *ptr;
    GameVehicleManagerHandle() : ptr(0) {}
    GameVehicleManagerHandle(GameVehicleManager *p) : ptr(p) {}
    GameVehicleManager *operator->() const { return ptr; }
};

struct LightsListIterHandle {
    void *ptr;
    LightsListIterHandle() : ptr(0) {}
    LightsListIterHandle(void *p) : ptr(p) {}
};

struct OccupantModelNameHandle {
    const char *ptr;
    OccupantModelNameHandle() : ptr(0) {}
    OccupantModelNameHandle(const char *p) : ptr(p) {}
};

#include "vehicle/BitFlags16.h"

#include "common/SimClock120Hz.h"

#include "vehicle/LaneTrackData.h"

DSF_DECOMP_STATIC_ASSERT(sizeof(VehicleSubMeshRegion) == 0x30, damage_region_stride);
DSF_DECOMP_STATIC_ASSERT(offsetof(CVehicleSpecification, m_regions) + offsetof(VehicleSubMeshRegion, regionMask) == 0x2C, damage_default_mask);

// Init and SpawnOccupantSeat take VehicleSpec*. Their argument and the
// CVehicleSpecification receiver in SetSiren are the same pointer at +0x5B4.
class VehicleSpec {
public:
    CVehicleSpecification m_data; // +0x0000

    SpecFloatValue GetSpecMetric2C70() const { return m_data.m_config.m_params[0].inner; }
    AIVec4 ComputeCollisionBoxHalfExtents(int32_t idx, const VehicleSpecConfig *cfg) const;
    AIVec4 GetWheelGroundRestPosition(int32_t wheelIdx, const VehicleSpecConfig *cfg) const;
};
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleSpec, m_data) == 0, spec_data);
DSF_DECOMP_STATIC_ASSERT(sizeof(VehicleSpec) == sizeof(CVehicleSpecification), spec_view_size);
DSF_DECOMP_STATIC_ASSERT(offsetof(CVehicleSpecification, m_config) + offsetof(VehicleSpecConfig, m_params) == 0x2C70, spec_2c70);
DSF_DECOMP_STATIC_ASSERT(offsetof(CVehicleSpecification, m_wheelGroundOffsets) == 0x3900, spec_3900);
DSF_DECOMP_STATIC_ASSERT(offsetof(CVehicleSpecification, m_activeLodRenderList) == 0x4550, spec_4550);
DSF_DECOMP_STATIC_ASSERT(offsetof(CVehicleSpecification, m_modelHeader) == 0x4850, spec_model_header);
DSF_DECOMP_STATIC_ASSERT(offsetof(CVehicleSpecification, m_modelInfo) == 0x4858, spec_model_info);
DSF_DECOMP_STATIC_ASSERT(offsetof(CVehicleSpecification, m_modelSubHeader) == 0x485C, spec_485c);
DSF_DECOMP_STATIC_ASSERT(sizeof(VehicleLodRenderEntry) == 8, spec_lod_entry_size);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleModelSubHeader, rootNodes) == 0x60, spec_panel_nodes);
DSF_DECOMP_STATIC_ASSERT(sizeof(VehicleModelNode) == 0x50, spec_panel_node_desc_size);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleModelNode, subType) == 0x0A, spec_panel_id);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleModelNode, panelPartIndex) == 0x2A, spec_panel_part_index);

#include "vehicle/PhysicsVehicleCalls.h"
DSF_DECOMP_STATIC_ASSERT(sizeof(PhysicsVehicle) == 0x1328, phys_view_size);
DSF_DECOMP_STATIC_ASSERT(offsetof(PhysicsVehicle, m_lifecycleAndCrushFlags) == 0x11BA, phys_flags);
DSF_DECOMP_STATIC_ASSERT(offsetof(PhysicsVehicle, m_lifecycleAndCrushFlags) +
                         offsetof(PhysicsVehicleLifecycleAndCrushFlags, m_isBurntOut) == 0x11BC, phys_burnt_out_offset);
DSF_DECOMP_STATIC_ASSERT(offsetof(PhysicsVehicle, m_dirtValue) == 0x11D0, phys_dirt);
DSF_DECOMP_STATIC_ASSERT(offsetof(PhysicsVehicle, m_playerGlowEnabled) == 0x1324, phys_glow_enabled);

class TowingLink {
public:
    GameVehicle *m_tractor;              // +0x00
    GameVehicle *m_trailer;              // +0x04
    uint8_t      m_pad_08[0x5C];
    float        m_combinedLength;       // +0x64
    float        m_coupledSpecMetric2C70;// +0x68
    uint8_t      m_pad_6C[0x09];
    bool8_t      m_isCoupled;            // +0x75
    uint8_t      m_pad_76[0x02];

    void BuildTrailerPathFromCarrier(TrajectoryHandle trajectory);
};
DSF_DECOMP_STATIC_ASSERT(offsetof(TowingLink, m_combinedLength) == 0x64, tow_len);
DSF_DECOMP_STATIC_ASSERT(offsetof(TowingLink, m_coupledSpecMetric2C70) == 0x68, tow_2c70);
DSF_DECOMP_STATIC_ASSERT(offsetof(TowingLink, m_isCoupled) == 0x75, tow_coupled);


#include "vehicle/VehicleLightsComponent.h"
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleLightsComponent, m_sirenLightsActive) == 0x2BF, lights_siren);

#include "vehicle/VehiclePulseOverlayComponent.h"

#include "vehicle/VehicleRenderDamageComponent.h"

struct GunTargetHandle;

class IVehicleEventObserver {
public:
    virtual void VSlot00() = 0; // +0x00
    virtual void VSlot01() = 0; // +0x04
    virtual void VSlot02() = 0; // +0x08
    virtual void VSlot03() = 0; // +0x0C
    virtual void VSlot04() = 0; // +0x10
    virtual void VSlot05() = 0; // +0x14
    virtual void VSlot06() = 0; // +0x18
    virtual void OnDamageReset(VehicleHandle veh) = 0;                                                       // +0x1C
    virtual void OnForceDetachablePanels(VehicleHandle veh, int32_t state, uint32_t partId, float p4, uint32_t p5) = 0; // +0x20
    virtual void OnIsGhostChanged(VehicleHandle veh, bool isGhost) = 0;                                      // +0x24
    virtual void VSlot10() = 0; // +0x28
    virtual void OnBurntOutChanged(VehicleHandle veh, bool burntOut) = 0;                        // +0x2C
    virtual void OnDirtValueChanged(VehicleHandle veh, float dirt) = 0;                          // +0x30
    virtual void OnFlashColourChanged(VehicleHandle veh, bool active, Vec4f colour) = 0;         // +0x34
    virtual void OnHideReasonMaskChanged(VehicleHandle veh, uint8_t mask) = 0;                   // +0x38
    virtual void OnSoftnessChanged(VehicleHandle veh, bool overridden, float softness) = 0;      // +0x3C
    virtual void VSlot16() = 0; // +0x40
    virtual void VSlot17() = 0; // +0x44
    virtual void OnSirenChanged(VehicleHandle veh, bool active) = 0;                             // +0x48
    virtual void OnForceOpenPanelsChanged(VehicleHandle veh, bool open) = 0;                     // +0x4C
    virtual void VSlot20() = 0; // +0x50
    virtual void OnOccupantRestored(VehicleHandle veh, int32_t seatIndex) = 0;                   // +0x54
    virtual void OnOccupantsUpgraded(VehicleHandle veh) = 0;                                     // +0x58
    virtual void OnOccupantsDowngraded(VehicleHandle veh, bool force) = 0;                       // +0x5C
    virtual void OnOccupantsSpooled(VehicleHandle veh) = 0;                                      // +0x60
    virtual void VSlot25() = 0; // +0x64
    virtual void OnGunTargetChanged(VehicleHandle veh, GunTargetHandle targetId, const Vec4f *pos) = 0;      // +0x68
};

class GameVehicleManager {
public:
    uint8_t                m_pad_0000[0x89B0];
    IVehicleEventObserver *m_vehicleEventObserver; // +0x89B0

    void AddPulseOverlayVehicle(VehicleHandle veh);
    void UnregisterSpatialRoadProxy(VehicleHandle veh);
    LightsListIterHandle ReleaseLightsComponent(VehicleHandle veh);
    void AcquireLightsComponent(VehicleHandle veh, bool forceCreate);
    bool RegisterNativeDeletionListener(VehicleHandle veh, void *listener);
    void UnregisterNativeDeletionListener(VehicleHandle veh, void *listener);
    bool HasDeletionListeners(VehicleHandle veh) const;
};
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicleManager, m_vehicleEventObserver) == 0x89B0, gvm_observer);

struct TrailComponentAllocHandle;
class VehicleTrailComponent;

class VehicleComponentMgr {
public:
    PulseOverlayHandle AllocPulseOverlayComponent();
    RenderDamageHandle AllocRenderDamageComponent();
    TrailComponentAllocHandle AllocTrailComponent();
    void FreeTrailComponent(VehicleTrailComponent **trail);
};

class LaneTrackData;

#include "vehicle/TrafficAvoidanceManager.h"

class SpoolSystem {
public:
    bool HasActiveNonEvictingRequest(int32_t entityType, uint16_t entityId);
    void RequestEntityChecked(int32_t entityType, uint16_t entityId, int32_t param3, int32_t priority);
};

struct VehicleSirenAudioEntry {
    int32_t type;
    GameVehicle *vehicle;
    uint32_t objectId;
    float timer;
    float distanceSq[2];
};

struct VehicleSirenEntries {
    VehicleSirenAudioEntry entries[12];
    int32_t count;

    const VehicleSirenAudioEntry *Begin() const { return entries; }
    const VehicleSirenAudioEntry *End() const { return entries + count; }
};

class VehicleSirenAudioService {
public:
    bool8_t m_initialized;
    uint8_t m_pad01[3];
    VehicleSirenEntries m_active;

    bool8_t ContainsVehicle(GameVehicle *vehicle) const;
    void SetSirenActive(VehicleHandle veh, int32_t active, uint32_t sirenVariant);
};

DSF_DECOMP_STATIC_ASSERT(sizeof(VehicleSirenAudioEntry) == 0x18, siren_entry_size);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleSirenAudioEntry, vehicle) == 4, siren_entry_vehicle);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleSirenAudioService, m_active) == 4, siren_entries);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleSirenAudioService, m_active) + offsetof(VehicleSirenEntries, count) == 0x124, siren_count);

#include "vehicle/CharacterOccupantModelMgr.h"

struct VehicleEngineDirectory {
    uint8_t                        m_pad_000[0x7C];
    SimClock120Hz * volatile       m_simClock120Hz;            // +0x07C
    uint8_t                        m_pad_080[0x184];
    SpoolSystem                   *m_spoolSystem;              // +0x204
    uint8_t                        m_pad_208[0x70];
    VehicleSirenAudioService      *m_vehicleSirenAudioService; // +0x278
    uint8_t                        m_pad_27C[0x34];
    CharacterOccupantModelMgr     *m_characterOccupantModelMgr;// +0x2B0
    uint8_t                        m_pad_2B4[0x28];
    ScoringSystemStunts           *m_scoringSystemStunts;      // +0x2DC
    uint8_t                        m_pad_2E0[0x6C];
    CameraController * volatile    m_cameraController;         // +0x34C
    uint8_t                        m_pad_350[0x334];
    PlayerVehicleMgr              *m_playerVehicleMgr;         // +0x684
    uint8_t                        m_pad_688[0x10C];
    GameVehicleManager            *m_gameVehicleManager;       // +0x794
    uint8_t                        m_pad_798[0x0C];
    VehicleComponentMgr           *m_vehicleComponentMgr;      // +0x7A4
    LaneTrackDataService * volatile m_laneTrackDataService;    // +0x7A8
    uint8_t                        m_pad_7AC[0x08];
    TrafficAvoidanceManager       *m_trafficAvoidanceMgr;      // +0x7B4
};
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleEngineDirectory, m_simClock120Hz) == 0x07C, eng_7c);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleEngineDirectory, m_spoolSystem) == 0x204, eng_204);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleEngineDirectory, m_vehicleSirenAudioService) == 0x278, eng_278);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleEngineDirectory, m_characterOccupantModelMgr) == 0x2B0, eng_2b0);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleEngineDirectory, m_scoringSystemStunts) == 0x2DC, eng_2dc);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleEngineDirectory, m_cameraController) == 0x34C, eng_34c);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleEngineDirectory, m_playerVehicleMgr) == 0x684, eng_684);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleEngineDirectory, m_gameVehicleManager) == 0x794, eng_794);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleEngineDirectory, m_vehicleComponentMgr) == 0x7A4, eng_7a4);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleEngineDirectory, m_laneTrackDataService) == 0x7A8, eng_7a8);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleEngineDirectory, m_trafficAvoidanceMgr) == 0x7B4, eng_7b4);

extern VehicleEngineDirectory *g_Engine;
extern VehicleEngineDirectory * __cdecl Engine_GetSingleton();
extern GameVehicleManagerHandle __cdecl Engine_GetSlot(int32_t slotIndex);
extern const uint32_t g_EmergencyTypeToSirenVariant[5];

static inline VehicleEngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

static inline void EnsureEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
}

template <typename T>
static inline ServiceHandle<T> GetService(T * VehicleEngineDirectory::*member) {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return ServiceHandle<T>(g_Engine->*member);
}

static inline SimClock120Hz *GetSimClock() {
    return GetEngine()->m_simClock120Hz;
}

static inline LaneTrackDataService *GetLaneTrackDataService() {
    return GetEngine()->m_laneTrackDataService;
}

static inline CameraController *GetCameraController() {
    return GetEngine()->m_cameraController;
}

#include "vehicle/GameVehicleTuningOverrides.h"
DSF_DECOMP_STATIC_ASSERT(sizeof(GameVehicleTuningOverrides) == 0x40, tuning_size);

class GameVehicle {
public:
    void                         *m_vftable;                 // +0x000
    Vec4f                         m_zapAttackGlowColor;      // +0x004
    Vec4f                         m_overrideGlowColor;       // +0x014
    Vec4f                         m_playerGlowColors[2];     // +0x024
    Mat44f                        m_cachedWorldMatrix;       // +0x044
    Vec4f                         m_cachedVelocity;          // +0x084
    Vec4f                         m_cachedAngularVelocity;   // +0x094
    uint8_t                       m_pad_0A4[0x0C];
    GameVehicleTuningOverrides    m_tuning;                  // +0x0B0..+0x0EF
    Mat44f                        m_renderWorldMatrix;       // +0x0F0..+0x12F
    uint8_t                       m_pad_130[0x38C];
    float                         m_width;                   // +0x4BC
    float                         m_height;                  // +0x4C0
    float                         m_length;                  // +0x4C4
    uint8_t                       m_pad_4C8[0x28];
    float                         m_spawnTime;               // +0x4F0
    uint8_t                       m_pad_4F4[0x14];
    float                         m_cachedDamage;            // +0x508
    uint8_t                       m_pad_50C[0x14];
    float                         m_dirtValue;               // +0x520
    uint8_t                       m_pad_524[0x0C];
    uint32_t                      m_cachedLightMask;         // +0x530
    uint8_t                       m_pad_534[0x08];
    DynamicVehicleActor          *m_dynamicActor;            // +0x53C
    void                         *m_carrierActor;            // +0x540
    int32_t                       m_simMode;                 // +0x544
    uint32_t                      m_visualLodHint;           // +0x548
    void                         *m_controlProxyPlayer;      // +0x54C
    VehicleCarrierControlProxy   *m_controlProxyMode2;       // +0x550
    uint32_t                      m_controlMode;             // +0x554
    VehicleRenderDamageComponent *m_renderDamageComponent;   // +0x558
    VehicleLightsComponent       *m_lightsComponent;         // +0x55C
    void                         *m_trailComponent;          // +0x560
    VehiclePulseOverlayComponent *m_pulseEffectComponent;    // +0x564
    void                         *m_zapFlashSlots[2];        // +0x568
    void                         *m_alertFxComponent;        // +0x570
    TowingLink                   *m_towingLink;              // +0x574
    VehicleSpatialRoadProxy      *m_spatialRoadProxy;        // +0x578
    float                         m_lastMatrixTime;          // +0x57C
    uint8_t                       m_pad_580[0x34];
    VehicleSpec                  *m_vehicleSpec;             // +0x5B4
    uint8_t                       m_pad_5B8[0x0C];
    int16_t                       m_savedOccupantSlots[4];   // +0x5C4
    int16_t                       m_occupantSlots[4];        // +0x5CC
    BitFlags16                    m_occupantSlotFlags;       // +0x5D4
    uint8_t                       m_pad_5D6[0x04];
    uint8_t                       m_colourIndex;             // +0x5DA
    uint8_t                       m_pad_5DB;
    bool8_t                       m_zapAttackGlowEnabled;    // +0x5DC
    bool8_t                       m_playerGlowEnabled[2];    // +0x5DD
    bool8_t                       m_initialTransformPending; // +0x5DF
    uint8_t                       m_pad_5E0[0x04];
    bool                          m_isBurntOut;              // +0x5E4
    bool8_t                       m_occupantsUpgraded;       // +0x5E5
    uint8_t                       m_pad_5E6[0x03];
    bool                          m_forceOpenPanels;         // +0x5E9
    uint8_t                       m_pad_5EA;
    bool8_t                       m_isCutscenePhysicsLocked; // +0x5EB
    uint8_t                       m_pad_5EC[0x03];
    bool8_t                       m_hasDeletionListeners;    // +0x5EF
    bool                          m_sirenActive;             // +0x5F0
    uint8_t                       m_pad_5F1[0x03];

    // External methods in other parts of TU-27
    void SetLightsSingle(uint32_t mask, bool enable);
    bool SetCutscenePhysicsLockSingle();
    void ApplyPerformanceMultiplier();
    void SetPhysicsPriority(uint32_t priority);
    const Mat44f *RefreshWorldMatrix();

    // Inline helper (inlined in ClearCutscenePhysicsLock)
    bool ClearCutscenePhysicsLockSingleInline() {
        if (m_isCutscenePhysicsLocked) {
            if (m_dynamicActor != 0) {
                m_dynamicActor->RestoreNormalPhysics();
            }
            m_isCutscenePhysicsLocked = 0;
        }
        return true;
    }

    // Target 45 methods
    VehicleDynamicsHandle GetVehicleDynamicsConst() const;
    void TriggerNitroBurst(float p1, float p2, float p3, float p4, float p5,
                              float p6, float p7, float p8, float p9);
    void SetBoostActive(bool active);
    void SetDisableHandbrake(bool disable);
    void SetLights(int32_t targetScope, uint32_t mask, bool enable);
    void ClearDynamicActorStuckTimer();
    bool SetCutscenePhysicsLock();
    bool ClearCutscenePhysicsLock();
    float GetWidth() const;
    float GetHeight() const;
    float GetLength() const;
    void GetDimensions(Vec4fInit *out) const;
    float GetCombinedLength() const;
    float GetCoupledSpecMetric2C70() const;
    void ApplyPointImpulse(const Vec4f *impulse, const Vec4f *point);
    void ApplyLinearAndAngularImpulse(const Vec4f *linear, const Vec4f *angular);
    void SetDamage(float damage);
    void SetPerformance(float mult);
    void ResetPerformance();
    void NotifyUnderTrailerState(bool isUnder, uint32_t param2, VehicleHandle trailer);
    float GetTimeSinceSpawn() const;
    void TriggerVisualOverlay564(uint32_t effectId);
    void SetTrafficAvoidanceFlagC4A(bool flag);
    bool ReleaseRoadTracker();
    void RegisterTrafficAvoidance();
    void UnregisterTrafficAvoidance();
    bool IsRegisteredTrafficAvoidance() const;
    void SetSoftness(float softness);
    void ResetSoftness();
    void ForceOpenPanels(bool open, uint32_t param);
    void SetBurntOut(bool burntOut);
    void SetDirtValue(float dirt);
    void UpgradeOccupants();
    void SpoolOccupants();
    void ApplyVisualPanelStateFallback(uint32_t partId, int32_t state);
    void SetFlashColour(int32_t playerIndex, const Vec4f *color);
    void ResetFlashColour(int32_t playerIndex);
    void StepKinematicControlAndTransform(TrajectoryHandle trajectory);
    void SyncLightsComponent(bool forceCreate);
    void SetSiren(bool active);
    bool EnsureRenderDamageComponent();
    void RestoreSavedOccupantModel(int32_t seatIndex);
    void RestoreAllSavedOccupants();
    void SetAndShowOccupantModel(int32_t seatIndex, uint16_t modelId);
    OccupantModelNameHandle GetOriginalOccupantModelName(int32_t seatIndex) const;
    void RegisterDeletionListener(PointerArgHandle listener, int32_t priority);
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);
};

DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_tuning) == 0x0B0, gv_tuning);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_width) == 0x4BC, gv_width);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_height) == 0x4C0, gv_height);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_length) == 0x4C4, gv_length);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_spawnTime) == 0x4F0, gv_spawn_time);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_cachedDamage) == 0x508, gv_damage);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_dirtValue) == 0x520, gv_dirt);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_cachedLightMask) == 0x530, gv_light_mask);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_dynamicActor) == 0x53C, gv_dynamic_actor);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_simMode) == 0x544, gv_sim_mode);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_renderDamageComponent) == 0x558, gv_render_dmg);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_lightsComponent) == 0x55C, gv_lights);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_pulseEffectComponent) == 0x564, gv_pulse);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_towingLink) == 0x574, gv_towing_link);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_spatialRoadProxy) == 0x578, gv_road_proxy);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_lastMatrixTime) == 0x57C, gv_matrix_time);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_vehicleSpec) == 0x5B4, gv_spec);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_savedOccupantSlots) == 0x5C4, gv_saved_occ);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_occupantSlots) == 0x5CC, gv_occ);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_occupantSlotFlags) == 0x5D4, gv_occ_flags);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_colourIndex) == 0x5DA, gv_colour);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_playerGlowEnabled) == 0x5DD, gv_player_glow);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_initialTransformPending) == 0x5DF, gv_init_tf);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_isBurntOut) == 0x5E4, gv_burnt);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_occupantsUpgraded) == 0x5E5, gv_occ_upg);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_forceOpenPanels) == 0x5E9, gv_panels);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_isCutscenePhysicsLocked) == 0x5EB, gv_cutscene_lock);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_hasDeletionListeners) == 0x5EF, gv_del_listeners);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_sirenActive) == 0x5F0, gv_siren);
DSF_DECOMP_STATIC_ASSERT(sizeof(GameVehicle) == 0x5F4, gv_size);


DSF_DECOMP_STATIC_ASSERT(offsetof(CharacterOccupantModelMgr, m_modelIdSet) == 0x14, comm_modelIdSet);

struct AIVehicleCandidate {
    Vec4f position;
    Vec4f forward;
    Vec4f length;
    GameVehicle *vehicle;
    bool8_t isPlayer;
    bool8_t isRamming;
    bool8_t passLeft;
    bool8_t passRight;

    AIVehicleCandidate *Init(GameVehicle *v, bool8_t player, bool8_t ramming, bool8_t left, bool8_t right);
};

DSF_DECOMP_STATIC_ASSERT(offsetof(AIVehicleCandidate, position) == 0x0, AIVehicleCandidate_position);
DSF_DECOMP_STATIC_ASSERT(offsetof(AIVehicleCandidate, forward) == 0x10, AIVehicleCandidate_forward);
DSF_DECOMP_STATIC_ASSERT(offsetof(AIVehicleCandidate, length) == 0x20, AIVehicleCandidate_length);
DSF_DECOMP_STATIC_ASSERT(offsetof(AIVehicleCandidate, vehicle) == 0x30, AIVehicleCandidate_vehicle);
DSF_DECOMP_STATIC_ASSERT(offsetof(AIVehicleCandidate, isPlayer) == 0x34, AIVehicleCandidate_isPlayer);
DSF_DECOMP_STATIC_ASSERT(offsetof(AIVehicleCandidate, passRight) == 0x37, AIVehicleCandidate_passRight);

#endif // DSF_DECOMP_GAME_VEHICLE_EXT_H
