#ifndef DSF_DECOMP_ZAP_EVENTS_TASKS_H
#define DSF_DECOMP_ZAP_EVENTS_TASKS_H

#include "dsf_decomp.h"
#include "zap/ZapComponentBase.h"
#include <stddef.h>

class GameVehicle;
class PlayerZapController;
class ZapCamera;
class PlayerVehicleMgr;
struct lua_State;

struct ZapLevel {
    int32_t value;
    ZapLevel() {}
    ZapLevel(int32_t v) : value(v) {}
};

#include "zap/ZapHelperTypes.h"

// External C / engine functions
extern void __cdecl ObjectPool_Create(uint32_t poolId, uint32_t capacity);
extern void __cdecl ObjectPool_Destroy(uint32_t poolId);
extern uint32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(uint32_t classId, void *obj);
extern void __cdecl ClassFactory_MakeObject(void **outObj, uint32_t classId);
extern void * __cdecl ClassFactory_GetClassInfo(uint32_t classId);

extern bool __cdecl Lua_PushGlobalTableFunction(lua_State *L, const char *tableName, const char *funcName);
extern "C" void __cdecl lua_pushinteger(lua_State *L, int32_t n);
extern int32_t __cdecl Lua_PCall(lua_State *L, int32_t nargs, int32_t nresults, int32_t errFlag);

struct EngineDirectory {
    uint8_t           m_pad_00[0x684];
    PlayerVehicleMgr *m_playerVehicleMgr; // +0x684
};

extern EngineDirectory *g_Engine;
extern EngineDirectory * __cdecl Engine_GetSingleton();

extern int32_t     g_ZapTransitionPool0x2ARefCount;
extern ZapLevel    g_ZapLevel_Zero;
extern uint32_t    g_ZapLeaveLevel0PlayerPosParam;
extern lua_State  *g_lua_State;
extern const char *g_LuaZapCallbackNamespace;
extern const char *g_LuaCallbackOnZapLevelReachedName;

class PlayerVehicleMgr;

// Base for IZapTransitionTask (initializes m_owner before derived vftable and provides base vftable)
#include "zap/IZapTransitionTaskBase.h"

class IZapTransitionTask : public IZapTransitionTaskBase {
public:
    bool8_t m_flag08; // +0x08
    bool8_t m_flag09; // +0x09
    uint8_t m_pad_0A[2];

    __declspec(noinline) IZapTransitionTask();
    __declspec(noinline) virtual ~IZapTransitionTask();
    virtual bool IsComplete() { return false; }                           // +0x04
    virtual bool IsTransitionActive() { return false; }                   // +0x08
    virtual void Init(PlayerZapController *owner);                        // +0x0C
    virtual void OnComplete() {}                                          // +0x10
    virtual void Abort() {}                                               // +0x14
    virtual void vslot6();                                                // +0x18
    virtual void RetargetPoint(const Vec4f *pt, float param);             // +0x1C
    virtual void Tick() {}                                                // +0x20
};

class ZapTransitionTask_LeaveLevel5 : public IZapTransitionTask {
public:
    float   m_elapsedTime; // +0x0C
    bool8_t m_stateFlag10; // +0x10
    uint8_t m_pad_11[3];

    ZapTransitionTask_LeaveLevel5();
    virtual ~ZapTransitionTask_LeaveLevel5();
    virtual bool IsComplete() { return false; }
    virtual void OnComplete() {}
    virtual void Abort() {}
    virtual void Tick() {}
    ZapTransitionTask_LeaveLevel5 *ScalarDeletingDtor(uint32_t flags);
};

class ZapTransitionTask_EnterLevel5 : public IZapTransitionTask {
public:
    float m_elapsedTime; // +0x0C

    ZapTransitionTask_EnterLevel5();
    virtual ~ZapTransitionTask_EnterLevel5();
    virtual bool IsComplete() { return false; }
    virtual void OnComplete() {}
    virtual void Abort() {}
    virtual void Tick() {}
    ZapTransitionTask_EnterLevel5 *ScalarDeletingDtor(uint32_t flags);
};

class PlayerZapTransitionMgr : public ZapComponentBase {
public:
    int32_t             m_state;               // +0x14
    IZapTransitionTask *m_activeTask;          // +0x18
    GameVehicle        *m_attachedVehicle;     // +0x1C
    ZapCameraMode       m_savedCameraType;     // +0x20
    ZapCameraMode       m_requestedCameraMode; // +0x24
    uint8_t             m_pad_28[0x10];        // +0x28..+0x37 (PC 1.04 sizeof == 0x38)

    PlayerZapTransitionMgr();
    virtual void Init(PlayerZapController *owner);
    virtual ~PlayerZapTransitionMgr();
    virtual void Update();

    __declspec(noinline) void DestroyActiveTask();
    void CameraHandoff();
    __declspec(noinline) void ResetForNewTask();
    void CreateStandardTask();
    void CreateLeaveLevel0Task(float param);
    void CreateLeaveLevel5Task();
    void CreateEnterLevel5Task();
    void AbortActiveTask();
    PlayerZapTransitionMgr *ScalarDeletingDtor(uint32_t flags);
};

class ZapTargetSelector : public ZapComponentBase {
public:
    uint8_t m_pad_14[0x18];
};

class ZapCameraMovementCtrl {
public:
    uint8_t m_pad_00[0x74];
    int32_t m_cameraTransitionMode;      // +0x74 (PlayerZapController + 0x440)
    int32_t m_savedCameraTransitionMode; // +0x78 (PlayerZapController + 0x444)
    GameVehicle *m_trackedVehicle;           // +0x7C
    GameVehicle *m_secondaryTrackedVehicle;  // +0x80
    bool8_t     m_flag84;                    // +0x84
    bool8_t     m_selectionEnabled;          // +0x85
    bool8_t     m_allowWallSlide;            // +0x86
    bool8_t     m_breakTrackOnInput;         // +0x87

    void RestoreCameraTransitionMode() {
        m_cameraTransitionMode = m_savedCameraTransitionMode;
    }
};

#include "zap/ZapVisualComponent.h"

#include "zap/ZapEventDispatcher.h"

class ZapCameraYawController : public ZapComponentBase {
public:
    uint8_t m_pad_14[0x1C];
};

class ZapCameraRollController : public ZapComponentBase {
public:
    uint8_t m_pad_14[0x10];
};

class PlayerZapController {
public:
    uint8_t                 m_pad_000[0x338];
    ZapTargetSelector       m_targetSelector;    // +0x338 (size 0x2C -> 0x364)
    uint8_t                 m_pad_364[0x68];
    ZapCameraMovementCtrl   m_cameraMovementCtrl; // +0x3CC (size 0x88 -> 0x454)
    ZapVisualController     m_visualController;  // +0x454 (size 0xF0 -> 0x544)
    ZapEventDispatcher      m_eventDispatcher;   // +0x544 (size 0x28 -> 0x56C)
    uint8_t                 m_pad_56C[0x3C];
    ZapCameraYawController  m_yawController;     // +0x5A8 (size 0x30 -> 0x5D8)
    ZapCameraRollController m_rollController;    // +0x5D8 (size 0x24 -> 0x5FC)
    uint8_t                 m_pad_5FC[0x8E0];
    ZapCamera              *m_zapCamera;         // +0xEDC
    uint8_t                 m_pad_EE0[0x04];     // +0xEE0..+0xEE3 (PC 1.04 sizeof == 0xEE4)
};

typedef char ZapVisualPlayerSize[(sizeof(PlayerZapController) == 0xEE4) ? 1 : -1];
// VC9 supports offsetof on these non-standard-layout types.
#if defined(_MSC_VER) && !defined(__clang__)
typedef char ZapVisualPlayerOffset[(offsetof(PlayerZapController, m_visualController) == 0x454) ? 1 : -1];
typedef char ZapTasksMovementOffset[(offsetof(PlayerZapController, m_cameraMovementCtrl) == 0x3CC) ? 1 : -1];
#endif
#define ZAP_TASKS_STATIC_ASSERT(cond, name) typedef char assert_zap_tasks_##name[(cond) ? 1 : -1]
ZAP_TASKS_STATIC_ASSERT(sizeof(ZapCameraMovementCtrl) == 0x88, movement_size);
ZAP_TASKS_STATIC_ASSERT(offsetof(ZapCameraMovementCtrl, m_trackedVehicle) == 0x7C, tracked_vehicle);
ZAP_TASKS_STATIC_ASSERT(offsetof(ZapCameraMovementCtrl, m_breakTrackOnInput) == 0x87, break_track);
#undef ZAP_TASKS_STATIC_ASSERT
typedef char ZapTasksDispatcherSize[(sizeof(ZapEventDispatcher) == 0x28) ? 1 : -1];
typedef char ZapTasksOwnerOffset[(offsetof(ZapEventDispatcher, m_owner) == 0x04) ? 1 : -1];

class IZapEvent {
public:
    void                *m_callbackCtx; // +0x04
    PlayerZapController *m_owner;       // +0x08

    IZapEvent(void *callbackCtx, PlayerZapController *owner)
        : m_callbackCtx(callbackCtx)
        , m_owner(owner) {}

    __declspec(noinline) virtual ~IZapEvent() = 0;
    virtual void Execute() {}
};

class ZapEvent_OnLeaveLevel : public IZapEvent {
public:
    ZapLevel m_level; // +0x0C

    ZapEvent_OnLeaveLevel(void *callbackCtx, PlayerZapController *owner, const ZapLevel &level);
    virtual ~ZapEvent_OnLeaveLevel();
    virtual void Execute();
    ZapEvent_OnLeaveLevel *ScalarDeletingDtor(uint32_t flags);
};

class ZapEvent_OnExitZap : public IZapEvent {
public:
    GameVehicle *m_targetVehicle; // +0x0C
    bool8_t      m_skipFlag;      // +0x10
    uint8_t      m_pad_11[3];

    ZapEvent_OnExitZap(void *callbackCtx, PlayerZapController *owner, GameVehicle *targetVehicle, bool8_t skipFlag);
    virtual ~ZapEvent_OnExitZap();
    virtual void Execute();
    ZapEvent_OnExitZap *ScalarDeletingDtor(uint32_t flags);
};

class ZapEvent_OnLevelChanged : public IZapEvent {
public:
    ZapLevel m_fromLevel; // +0x0C
    ZapLevel m_toLevel;   // +0x10

    ZapEvent_OnLevelChanged(void *callbackCtx, PlayerZapController *owner, const ZapLevel &fromLevel, const ZapLevel &toLevel);
    virtual ~ZapEvent_OnLevelChanged();
    virtual void Execute();
    ZapEvent_OnLevelChanged *ScalarDeletingDtor(uint32_t flags);
};

class ZapEvent_OnArriveLevel0 : public IZapEvent {
public:
    GameVehicle *m_targetVehicle;     // +0x0C
    ZapLevel     m_arrivedLevel;      // +0x10
    bool8_t      m_isZapReturn;       // +0x14
    bool8_t      m_skipVelocityBoost; // +0x15
    bool8_t      m_forceCallback;     // +0x16
    uint8_t      m_pad_17;
    int32_t      m_localId;           // +0x18

    ZapEvent_OnArriveLevel0(void *callbackCtx, PlayerZapController *owner, const ZapLevel &level,
                            GameVehicle *targetVehicle, int32_t localId,
                            bool8_t isZapReturn, bool8_t skipVelocityBoost, bool8_t forceCallback);
    virtual ~ZapEvent_OnArriveLevel0();
    virtual void Execute();
    void EmitCallbackOnZapLevelReached(const ZapLevel &level);
    ZapEvent_OnArriveLevel0 *ScalarDeletingDtor(uint32_t flags);
};

#define DSF_ZAP_EVENTS_TASKS_STATIC_ASSERT(cond, name) typedef char dsf_zap_events_tasks_sa_##name[(cond) ? 1 : -1]
DSF_ZAP_EVENTS_TASKS_STATIC_ASSERT(sizeof(IZapTransitionTask) == 0xC, IZapTransitionTask_size);
DSF_ZAP_EVENTS_TASKS_STATIC_ASSERT(sizeof(ZapTransitionTask_LeaveLevel5) == 0x14, ZapTransitionTask_LeaveLevel5_size);
DSF_ZAP_EVENTS_TASKS_STATIC_ASSERT(sizeof(ZapTargetSelector) == 0x2C, ZapTargetSelector_size);
DSF_ZAP_EVENTS_TASKS_STATIC_ASSERT(sizeof(ZapCameraYawController) == 0x30, ZapCameraYawController_size);
DSF_ZAP_EVENTS_TASKS_STATIC_ASSERT(sizeof(ZapCameraRollController) == 0x24, ZapCameraRollController_size);
DSF_ZAP_EVENTS_TASKS_STATIC_ASSERT(sizeof(ZapEvent_OnExitZap) == 0x14, ZapEvent_OnExitZap_size);
DSF_ZAP_EVENTS_TASKS_STATIC_ASSERT(sizeof(ZapEvent_OnLevelChanged) == 0x14, ZapEvent_OnLevelChanged_size);
DSF_ZAP_EVENTS_TASKS_STATIC_ASSERT(sizeof(ZapEvent_OnArriveLevel0) == 0x1C, ZapEvent_OnArriveLevel0_size);
DSF_ZAP_EVENTS_TASKS_STATIC_ASSERT(offsetof(EngineDirectory, m_playerVehicleMgr) == 0x684, EngineDirectory_m_playerVehicleMgr);
DSF_ZAP_EVENTS_TASKS_STATIC_ASSERT(sizeof(PlayerZapTransitionMgr) == 0x38, PlayerZapTransitionMgr_size);
DSF_ZAP_EVENTS_TASKS_STATIC_ASSERT(sizeof(PlayerZapController) == 0xEE4, PlayerZapController_size);
#undef DSF_ZAP_EVENTS_TASKS_STATIC_ASSERT

#endif // DSF_DECOMP_ZAP_EVENTS_TASKS_H
