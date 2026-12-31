#ifndef DSF_VEHICLE_MANAGER_BATCH3_H
#define DSF_VEHICLE_MANAGER_BATCH3_H

#define _HAS_EXCEPTIONS 0
#include "dsf_decomp.h"
#include "common/ClassFactoryHandle.h"
#include "common/Mat34f.h"
#include "network/ObjPtrHandle.h"
#include "vehicle/ActiveVehicleListNode.h"
#include "vehicle/PhysicsVehicleHandle.h"
#include "vehicle/PodVehicleHandle.h"
#include "vehicle/VehicleCarrierControlProxy.h"
#include "vehicle/VehicleContainersLeaves.h"
#include "vehicle/VehicleDeformSnapshot.h"
#include "vehicle/VehicleLightsComponent.h"
#include "vehicle/VehicleControlAndCallbacks.h"
#include "vehicle/VehicleRenderDamageComponent.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

struct lua_State;
class GameVehicle;
class PhysicsVehicle;
class DynamicVehicleActor;
class VehicleDynamics;
class VehicleSpec;

// ============================================================================
// External Lua & ClassFactory APIs
// ============================================================================
#define LUA_REGISTRYINDEX (-10000)

extern lua_State *g_lua_State;

extern "C" {
    void __cdecl luaL_unref(lua_State *L, int32_t t, int32_t ref);
}

extern ClassFactoryHandle __cdecl ClassFactory_MakeObject(uint32_t classId);
extern const char * __cdecl ClassFactory_GetClassInfo(uint32_t classId);

// ============================================================================
// AsyncTaskGroup (matches ParticleExplosions.h / GraphicsResourceMgr.h)
// ============================================================================
class AsyncTaskGroup {
public:
    void Dispatch(); // 0x00BC88D0
    void Wait();     // 0x00BC8B20
};

// ============================================================================
// VehicleSimulationArbiter (matches VehicleSimArbiter.h, sizeof == 0xC34)
// ============================================================================
class VehicleSimulationArbiter {
public:
    uint8_t m_pad_000[0xC34];

    void AddVehicleTargetAnchor(
        PodVehicleHandle veh,
        int32_t priorityTier,
        float innerRadius,
        float outerRadius,
        float priorityWeight,
        float secondaryPriority,
        int32_t roleMode,
        bool8_t isEnabled
    );
};

DSF_LAYOUT_ASSERT(sizeof(VehicleSimulationArbiter) == 0xC34, spike_vsa_size);

// ============================================================================
// TowingLink & CarrierBlendController
// ============================================================================
class TowingLink {
public:
    GameVehicle *m_tractor; // +0x00
    GameVehicle *m_trailer; // +0x04
    uint8_t      m_pad_08[0x70];

    void InvokeLuaCallback() const;
};

DSF_LAYOUT_ASSERT(sizeof(TowingLink) == 0x78, spike_towing_size);
DSF_LAYOUT_ASSERT(offsetof(TowingLink, m_tractor) == 0x00, spike_towing_tractor);
DSF_LAYOUT_ASSERT(offsetof(TowingLink, m_trailer) == 0x04, spike_towing_trailer);

class CarrierBlendController {
public:
    uint8_t m_pad_00[0xA0];
    float   m_blendTimer; // +0xA0

    void Tick(VehicleCarrierControlProxy *carrier);
};

DSF_LAYOUT_ASSERT(offsetof(CarrierBlendController, m_blendTimer) == 0xA0, spike_cbc_timer);

// ============================================================================
// VehicleDynamics & MutableVehicleDynamicsHandle
// ============================================================================
struct MutableVehicleDynamicsHandle {
    VehicleDynamics *ptr;
    MutableVehicleDynamicsHandle() : ptr(0) {}
    MutableVehicleDynamicsHandle(VehicleDynamics *p) : ptr(p) {}
};

DSF_LAYOUT_ASSERT(sizeof(MutableVehicleDynamicsHandle) == 4, spike_mvdh_size);

class VehicleDynamics {
public:
    uint32_t GetWheelsInContactCountThunk() const;
};

// ============================================================================
// VehicleDynamicsSnapshot (matches CoreUtilsLeaves.h, sizeof == 0x84)
// ============================================================================
class VehicleDynamicsSnapshot {
public:
    Vec4f    m_position;         // +0x00
    Mat34f   m_rotation3x4;      // +0x10
    Vec4f    m_linearVelocity;   // +0x40
    Vec4f    m_angularVelocity;  // +0x50
    float    m_steerInput;       // +0x60
    float    m_initialSpeed;     // +0x64
    float    m_engineRpm;        // +0x68
    float    m_smoothedLoad;     // +0x6C
    int32_t  m_gearIndex;        // +0x70
    float    m_throttleInput;    // +0x74
    float    m_brakeInput;       // +0x78
    bool8_t  m_handbrakeActive;  // +0x7C
    bool8_t  m_boostStateActive; // +0x7D
    bool8_t  m_hornSirenButton;  // +0x7E
    uint8_t  m_pad_7F;           // +0x7F
    uint32_t m_validMask;        // +0x80

    VehicleDynamicsSnapshot();
    void SetAngularVelocity(const Vec4f *angVel);
};

DSF_LAYOUT_ASSERT(sizeof(VehicleDynamicsSnapshot) == 0x84, spike_vds_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_angularVelocity) == 0x50, spike_vds_angvel);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_validMask) == 0x80, spike_vds_mask);

// ============================================================================
// PhysicsVehicle (matches PhysicsVehicleCalls.h, sizeof == 0x1328)
// ============================================================================
class PhysicsVehicle {
public:
    void            **m_vftable;                  // +0x0000
    uint8_t           m_pad_0004[0xC08];          // +0x0004..+0x0C0B
    uint32_t          m_activeRenderLodMask;      // +0x0C0C
    uint8_t           m_pad_0C10[0x540];          // +0x0C10..+0x114F
    VehicleDynamics  *m_vehicleDynamics;          // +0x1150
    uint8_t           m_pad_1154[0x157];          // +0x1154..+0x12AA
    bool              m_isPlayerControlled;       // +0x12AB
    bool              m_hasSecondaryController;   // +0x12AC
    uint8_t           m_pad_12AD[0x03];           // +0x12AD..+0x12AF
    int32_t           m_controllingLocalPlayerId; // +0x12B0
    uint8_t           m_pad_12B4[0x74];           // +0x12B4..+0x1327

    void UpdateDeadCarAutoBrakeFlag();
    void DetachWheelByIndex(int32_t wheelIndex, int32_t silentOnly);
    void FillAudioRecord(void *outRecord) const;
    int32_t SetRigidBodyMotionType(uint32_t motionType);
    int32_t SetRigidBodyUserData(void *userData);
    bool8_t SetMotionMode(int32_t motionMode);
    void SetCollisionFilterTier(uint32_t tier);
    void ApplyTransformState(VehicleDynamicsSnapshot *state);
};

DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_activeRenderLodMask) == 0x0C0C, spike_pv_lod);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_vehicleDynamics) == 0x1150, spike_pv_dyn);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_isPlayerControlled) == 0x12AB, spike_pv_player);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_hasSecondaryController) == 0x12AC, spike_pv_sec);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_controllingLocalPlayerId) == 0x12B0, spike_pv_pid);
DSF_LAYOUT_ASSERT(sizeof(PhysicsVehicle) == 0x1328, spike_pv_size);

// ============================================================================
// DynamicVehicleActor & DynamicVehicleActorListener
// ============================================================================
class DynamicVehicleActor {
public:
    void           *m_vftable;          // +0x000
    float           m_splineScale;      // +0x004
    PhysicsVehicle *m_physicsVehicle;   // +0x008
    GameVehicle    *m_ownerGameVehicle; // +0x00C

    PhysicsVehicleHandle GetPhysicsVehicle() const;
    ObjPtrHandle<const PhysicsVehicle> GetPhysicsVehicleConst() const;
    MutableVehicleDynamicsHandle GetVehicleDynamics();
    bool RestoreNormalPhysics();
    void SetAngularVelocity(Vec4f angVel);
};

DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_physicsVehicle) == 0x008, spike_dva_phys);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_ownerGameVehicle) == 0x00C, spike_dva_owner);

struct DynamicVehicleActorListener {
    void                *m_vftable;       // +0x00
    DynamicVehicleActor *m_ownerActor;    // +0x04
    void                *m_savedUserData; // +0x08

    void Detach();
};

DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActorListener, m_ownerActor) == 0x04, spike_dval_owner);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActorListener, m_savedUserData) == 0x08, spike_dval_udata);

// ============================================================================
// GameVehicle (matches GameVehicleCore.h / GameVehicleExt.h, sizeof == 0x5F4)
// ============================================================================
class GameVehicle {
public:
    uint8_t                     m_pad_000[0x53C];
    DynamicVehicleActor        *m_dynamicActor;      // +0x53C
    CarrierBlendController     *m_carrierActor;      // +0x540
    int32_t                     m_simMode;           // +0x544
    uint8_t                     m_pad_548[0x08];
    VehicleCarrierControlProxy *m_controlProxyMode2; // +0x550
    uint8_t                     m_pad_554[0x20];
    TowingLink                 *m_towingLink;        // +0x574
    uint8_t                     m_pad_578[0x7C];

    bool8_t IsMotionKeyframedFlag() const;
    void StepDynamicControl();
    void CommitAsyncCarrierStep();

    bool StepCarrierBlendTimer();
    void SetControllingLocalPlayer(int32_t localPlayerId);
    void SetSecondaryControlFlag(int32_t controllerId);
    bool HasAnyWheelInContact() const;
    uint32_t GetActiveRenderLodMask() const;
    MutableVehicleDynamicsHandle GetVehicleDynamics();
    void DetachWheelByIndex(int32_t wheelIndex, int32_t silentOnly);
    bool FillAudioRecord(void *outRecord) const;
};

DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_dynamicActor) == 0x53C, spike_gv_dyn);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_carrierActor) == 0x540, spike_gv_carrier);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_simMode) == 0x544, spike_gv_simmode);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_controlProxyMode2) == 0x550, spike_gv_ctrl2);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_towingLink) == 0x574, spike_gv_towing);
DSF_LAYOUT_ASSERT(sizeof(GameVehicle) == 0x5F4, spike_gv_size);

// ============================================================================
// GameVehicleManager (matches VehicleManagerLeaves.h)
// ============================================================================
class GameVehicleManager {
public:
    void                                     *m_vtables[3];               // +0x0000
    uint8_t                                   m_pad_000C[0x7194];         // +0x000C..+0x719F
    ActiveVehicleListNode                    *m_activeDynamicHead;        // +0x71A0
    uint8_t                                   m_pad_71A4[0x5C8];          // +0x71A4..+0x776B
    VehicleKeyedMap16<16>                     m_ambientAlertEffectMap;    // +0x776C..+0x7883
    uint8_t                                   m_pad_7884[0xC08];          // +0x7884..+0x848B
    VehicleFixedPoolList12<GameVehicle *, 16> m_ambientPoolVehicles;      // +0x848C..+0x855F
    uint8_t                                   m_pad_8560[0x454];          // +0x8560..+0x89B3
    VehicleSimulationArbiter                  m_simArbiter;               // +0x89B4..+0x95E7
    uint8_t                                   m_pad_95E8[0x2C84];         // +0x95E8..+0xC26B
    uint8_t                                   stagger_tick_counters[6];   // +0xC26C..+0xC271
    uint8_t                                   m_pad_C272[0x06];           // +0xC272..+0xC277
    AsyncTaskGroup                           *async_task_groups[2];       // +0xC278..+0xC27F

    void RefreshAmbientTrafficEffectSet(AmbientTrafficSetAdapterBase *adapter);
    void DestroyVehicleInternal(GameVehicle **vehiclePtr);

    void AddDefaultVehicleSimAnchor(PodVehicleHandle vehicle, int32_t priorityTier);
    void DispatchDynamicVehicleAsyncUpdate();
    void FinishDynamicVehicleAsyncUpdate();
    void StepAmbientAlertEffects();
    void StepAmbientPoolEffects();
    void DestroyVehicle(GameVehicle **vehiclePtr);
};

DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_activeDynamicHead) == 0x71A0, spike_gvm_head);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_ambientAlertEffectMap) == 0x776C, spike_gvm_alert_map);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_ambientPoolVehicles) == 0x848C, spike_gvm_pool_list);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_simArbiter) == 0x89B4, spike_gvm_arbiter);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, stagger_tick_counters) == 0xC26C, spike_gvm_countdown);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, async_task_groups) == 0xC278, spike_gvm_async);

// ============================================================================
// VehicleControlProxyPoolMgr (Engine + 0x79C)
// ============================================================================
struct ManualControlProxyHandle {
    VehicleManualControlProxy *m_ptr;
    ManualControlProxyHandle() : m_ptr(0) {}
    ManualControlProxyHandle(VehicleManualControlProxy *p) : m_ptr(p) {}
};

struct CarrierControlProxyHandle {
    VehicleCarrierControlProxy *m_ptr;
    CarrierControlProxyHandle() : m_ptr(0) {}
    CarrierControlProxyHandle(VehicleCarrierControlProxy *p) : m_ptr(p) {}
};

DSF_LAYOUT_ASSERT(sizeof(ManualControlProxyHandle) == 4, spike_mcph_size);
DSF_LAYOUT_ASSERT(sizeof(CarrierControlProxyHandle) == 4, spike_ccph_size);

class VehicleControlProxyPoolMgr {
public:
    ManualControlProxyHandle CreateManualProxy();
    CarrierControlProxyHandle CreateCarrierProxy();
};

#endif // DSF_VEHICLE_MANAGER_BATCH3_H
