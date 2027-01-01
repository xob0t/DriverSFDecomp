#ifndef DSF_DECOMP_FLOW_STATES_SCORING_H
#define DSF_DECOMP_FLOW_STATES_SCORING_H

#include "common/LoadingPump.h"
#include "ui/PauseMenuState.h"
#include "dsf_decomp.h"
#include "replay/ReplaySystemCalls.h"
#include "audio/GameSoundManager.h"
#include "profile/ProfileManagerRecord.h"
#include "world/DynamicAtrdSpatialGrid.h"
#include "world/LevelChunkLoader.h"
#include <stdlib.h>
#include <new>

#include <stddef.h>

// Forward declarations
class GameVehicle;
class VehicleDynamics;
class Engine;
class ScoringSystemStunts;
struct TrafficOvertakingScoring;
class MenuController;
class FrontEndMenuController;
class AsyncTaskBase;

// External global variables
extern Engine *g_Engine;
struct lua_State;
extern lua_State *g_lua_State;
extern bool8_t g_TitleScreenEnteredFlag;
extern uint8_t *g_BootSyncFlagPtr;
extern uint8_t g_BootSyncFlagInstance;
#include "common/PlatformUserId.h"

// External C / engine functions
extern Engine * __cdecl Engine_GetSingleton();
extern void __cdecl GraphicsPoolStack_Push(int32_t poolId, uint8_t selectSlot, uint32_t slotIdx, uint32_t reserved);
extern void __cdecl GraphicsPoolStack_Pop();
extern void __cdecl DeleteLuaState();
extern void __cdecl AsyncSpoolJobManager_CancelAll();
extern MenuController * __cdecl MenuRegistry_GetControllerById(uint32_t menuId);
extern uint32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(uint32_t classId, void *obj);
extern void __cdecl InputControllers_FlushState();

// =========================================================================
// Helper Value Wrappers & RAII Guards
// =========================================================================

struct ScopedGraphicsPoolStack {
    ScopedGraphicsPoolStack(int32_t poolId, uint8_t selectSlot, uint32_t slotIdx, uint32_t reserved) {
        GraphicsPoolStack_Push(poolId, selectSlot, slotIdx, reserved);
    }
    ~ScopedGraphicsPoolStack() {
        GraphicsPoolStack_Pop();
    }
};

#include "common/FlowStatePtrArg.h"

struct GameVehicleHandle {
    GameVehicle *ptr;
};

struct PresenceParams {
    volatile uint32_t m_unk00;
    uint32_t          m_unk04;
    uint32_t          m_flags;

    PresenceParams() : m_flags(0) {}
};

struct AsyncTaskHandle {
    AsyncTaskBase *ptr;
};

// =========================================================================
// Scoring Classes (TU-19)
// =========================================================================

#include "vehicle/VehicleDynamicsHandle.h"

class GameVehicle {
public:
    void *m_vftable; // +0x00
    VehicleDynamicsHandle GetVehicleDynamicsConst() const;
};

#include "common/GamerTagManager.h"

struct ScoringVec4 {
    float x;
    float y;
    float z;
    float w;

    ScoringVec4() {}
    ScoringVec4(float ix, float iy, float iz, float iw)
        : x(ix), y(iy), z(iz), w(iw) {}
};

struct JTurnScoring {
    float    m_prevHeading;       // +0x00
    float    m_totalAngleChange;  // +0x04
    int32_t  m_airborneTicks;     // +0x08
    int32_t  m_completionTicks;   // +0x0C
    bool8_t  m_active;            // +0x10
    uint8_t  m_pad_11[3];

    JTurnScoring()
        : m_prevHeading(0.0f)
        , m_totalAngleChange(0.0f)
        , m_airborneTicks(0)
        , m_completionTicks(0)
        , m_active(0) {}

    void Reset();
    void Update(GameVehicle *vehicle, uint32_t wheelsInContact);
};

struct HandbrakeTurnScoring {
    float    m_prevHeading;   // +0x00
    float    m_angleTurned;   // +0x04
    int32_t  m_airborneTicks; // +0x08
    bool8_t  m_active;        // +0x0C
    uint8_t  m_pad_0D[3];

    HandbrakeTurnScoring()
        : m_prevHeading(0.0f)
        , m_angleTurned(0.0f)
        , m_airborneTicks(0)
        , m_active(0) {}

    void Reset();
    void Update(GameVehicle *vehicle, uint32_t wheelsInContact);
};

struct SpinTurnScoring {
    float    m_prevHeading;    // +0x00
    float    m_currentAngle;   // +0x04
    float    m_prevSpinAngle;  // +0x08
    int32_t  m_airborneTicks;  // +0x0C
    int32_t  m_graceTicks;     // +0x10
    bool8_t  m_active;         // +0x14
    bool8_t  m_isSliding;      // +0x15
    uint8_t  m_pad_16[2];

    SpinTurnScoring()
        : m_isSliding(0) {
        m_prevHeading = 0.0f;
        m_currentAngle = 0.0f;
        m_airborneTicks = 0;
        m_graceTicks = 0;
        m_active = 0;
    }

    void Reset();
    void Update(GameVehicle *vehicle, uint32_t wheelsInContact);
};

struct BarrelRollScoring {
    ScoringVec4 m_initialAxis;   // +0x00
    float       m_prevRoll;      // +0x10
    float       m_totalRoll;     // +0x14
    int32_t     m_landedWheels;  // +0x18
    int32_t     m_airborneTicks; // +0x1C
    bool8_t     m_active;        // +0x20
    uint8_t     m_pad_21[3];

    BarrelRollScoring();
    void CheckCollisionAbort(GameVehicle *vehicle);
    void Reset();

    void Update(GameVehicle *vehicle, uint32_t wheelsInContact);
};

struct BoostScoring {
    float    m_activeTimeSec;    // +0x00
    float    m_accumulatedWp;    // +0x04
    int32_t  m_hudPromptHandle;  // +0x08

    BoostScoring();
    void Reset();
    void Update(GameVehicle *vehicle);
};

struct BurnoutScoring {
    int32_t  m_throttleDropTicks; // +0x00
    int32_t  m_burnoutTicks;      // +0x04
    bool8_t  m_armed;             // +0x08
    bool8_t  m_active;            // +0x09
    bool8_t  m_checkEnabled;      // +0x0A
    uint8_t  m_pad_0B;

    void Update(GameVehicle *vehicle);
};

class StuntManeuverScoring {
public:
    JTurnScoring         m_jturn;                // +0x00
    HandbrakeTurnScoring m_handbrakeTurn;        // +0x14
    SpinTurnScoring      m_spinTurn;             // +0x24
    BarrelRollScoring    m_barrelRoll;           // +0x3C
    BoostScoring         m_boost;                // +0x60
    BurnoutScoring       m_burnout;              // +0x6C
    bool8_t              m_isUnderTrailer;       // +0x78
    bool8_t              m_underTrailerRewarded; // +0x79
    uint8_t              m_pad_7A[2];
    GameVehicle         *m_trailerVehicle;       // +0x7C

    StuntManeuverScoring();
    void OnCollisionReset(GameVehicle *vehicle);
    void OnUnderTrailerState(bool isUnder, uint32_t clearedTrailer, struct VehicleHandle tractor);
    void SetBurnoutCheckEnabled(bool8_t enabled);
    void Reset();
    void Update(GameVehicleHandle vehicle, uint32_t wheelsInContact);
};

// =========================================================================
// Engine & Subsystem Services
// =========================================================================

class SpoolSystem {
public:
    uint32_t IsStalled();
    void RequestShutdown();
};

class AsyncFChunkLoader {
public:
    void  **m_vftable;          // +0x0000
    uint8_t m_pad_0004[0x5688];
    bool8_t m_isBusy;           // +0x568C

    void ReleaseRequest(void **requestInOut);
};

class PauseMenuFlowManager {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void RegisterListener(FlowStatePtrArg listener) = 0;                                 // +0x08
    virtual void UnregisterListener(FlowStatePtrArg listener) = 0;                               // +0x0C
    virtual void BroadcastEvent(int32_t eventId, const char *arg, FlowStatePtrArg userdata) = 0; // +0x10

    void UnregisterState(void *stateMember) { UnregisterListener(stateMember); }
    void RequestState(int32_t state, const char *arg1, const FlowStatePtrArg &arg2) { BroadcastEvent(state, arg1, arg2); }
};

class OnlineNewsService {
public:
    void OnMenuExitStub();
};

class FrontEndSplashController {
public:
    void OnExit();
};

class PlatformUserService {
public:
    uint8_t m_pad_04[0x8C];
    UserId  m_activeUserId; // +0x90 (dword 0x24)

    UserId GetActiveUserId() const { return m_activeUserId; }

    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual uint32_t GetSignInState(UserId userIdx) = 0; // +0x0C
    virtual uint32_t GetOnlineStatus(UserId userIdx) = 0; // +0x10
};

class OnlineSessionBaseManager {
public:
    void    *m_vtable;              // +0x00
    uint8_t  m_pad_04[0x08];
    UserId   m_pendingInviteUserId; // +0x0C
    uint8_t  m_pad_10[0x20];
    int32_t  m_inviteState;         // +0x30

    int32_t CanProceedFromTitleScreen();
};

class PresenceService {
public:
    void RequestUserPresence(uint32_t userId);
    void SetLocalUserRawPresence(int32_t presenceId, PresenceParams params);
};

class EvidenceBoardFlowState {
public:
    uint8_t  m_pad_0000[0x2DD4];
    int32_t  m_pendingBoardIdx;  // +0x2DD4
    uint8_t  m_pad_2DD8[0x08];
    bool8_t  m_playDebriefIntro; // +0x2DE0
    bool8_t  m_flag2DE1;         // +0x2DE1

    void SetSelectedIndex(uint32_t itemIndex);
};

class CommentaryManagerStub {
public:
    uint8_t m_pad_00000[0x1C3DC];
    bool8_t m_eboardActiveFlag; // +0x1C3DC
};

class PauseMapFlowState;

struct LuaVec2f;
struct LuaVec4f;

class SpoolCentreManager {
public:
    ~SpoolCentreManager();
    bool IsLocationResident(const LuaVec2f *xz);
    void AddSpoolCentre(LuaVec4f pos, int32_t slot);
    void SetNonSimSpoolCentre(int32_t slot, bool nonSim);
    void GetPositionRaw(LuaVec4f *out, int32_t slot);
    LuaVec4f GetPosition(int32_t slot);
    void UpdateSpoolCentre(float x, float y, float z, int32_t slot);
    bool IsSlotActive(int32_t slot) const;
};

class EngineService {
public:
    void NoOpDestructStub();
};

class EngineServiceNoOp : public EngineService {
public:
    __forceinline ~EngineServiceNoOp() { NoOpDestructStub(); }
};

class AnimResourceBanks {
public:
    ~AnimResourceBanks();
};

class ShiftAsrdAtrdOwner {
public:
    uint8_t                m_pad_00[0xA0];
    DynamicAtrdSpatialGrid m_grid; // +0xA0
};
#if defined(_MSC_VER) && !defined(__clang__)
typedef char assert_shift_atrd_grid[offsetof(ShiftAsrdAtrdOwner, m_grid) == 0xA0 ? 1 : -1];
#endif
typedef char assert_shift_atrd_size[sizeof(ShiftAsrdAtrdOwner) == 0x91F4 ? 1 : -1];

class Engine {
public:
    union {
        void *m_serviceSlots[0x200];
        struct {
            void                     *m_filesystemIoService;      // +0x000
            uint8_t                   m_pad_004[0x2C];
            PauseMenuFlowManager     *m_pauseMenuFlowManager;     // +0x030
            uint8_t                   m_pad_034[0xC0];
            PauseMapFlowState        *m_pauseMapFlowState;        // +0x0F4
            EvidenceBoardFlowState * volatile m_eboardManager;    // +0x0F8
            uint8_t                   m_pad_0FC[0xF8];
            AsyncFChunkLoader        *m_asyncFChunkLoader;        // +0x1F4
            uint8_t                   m_pad_1F8[0x0C];
            SpoolSystem              *m_spoolSystem;              // +0x204
            uint8_t                   m_pad_208[0x54];
            GameSoundManager         *m_gameSoundManager;         // +0x25C
            uint8_t                   m_pad_260[0x78];
            TrafficOvertakingScoring *m_scoringSystemOvertaking; // +0x2D8
            ScoringSystemStunts      *m_scoringSystemStunts;     // +0x2DC
            uint8_t                   m_pad_2E0[0x8C];
            ProfileManager           *m_profileManager;           // +0x36C
            PlatformUserService      *m_platformUserService;      // +0x370
            uint8_t                   m_pad_374[0x08];
            FrontEndSplashController *m_frontEndSplashController; // +0x37C
            uint8_t                   m_pad_380[0x240];
            PresenceService * volatile m_presenceService;          // +0x5C0
            uint8_t                   m_pad_5C4[0x20];
            OnlineNewsService        *m_onlineNewsService;        // +0x5E4
            uint8_t                   m_pad_5E8[0x48];
            OnlineSessionBaseManager *m_onlineSessionBaseManager; // +0x630
            uint8_t                   m_pad_634[0xE4];
            GamerTagManager          *m_gamerTagManager;          // +0x718
            uint8_t                   m_pad_71C[0x14];
            CommentaryManagerStub    *m_commentaryManager;        // +0x730
        };
    };

    static Engine *GetSingleton() {
        if (g_Engine == NULL) {
            g_Engine = Engine_GetSingleton();
        }
        return g_Engine;
    }
};

typedef char assert_scoring_engine_traffic[offsetof(Engine, m_scoringSystemOvertaking) == 0x2D8 ? 1 : -1];
typedef char assert_scoring_engine_stunts[offsetof(Engine, m_scoringSystemStunts) == 0x2DC ? 1 : -1];
typedef char assert_scoring_engine_pm[offsetof(Engine, m_profileManager) == 0x36C ? 1 : -1];
typedef char assert_scoring_engine_board[offsetof(Engine, m_eboardManager) == 0xF8 ? 1 : -1];

// =========================================================================
// FlowState Base & Subclasses
// =========================================================================

#include "scoring/FlowStateHelpers.h"

class PauseMapFlowState : public FlowStateBehaviourBase {
public:
    void PrepareEnter(int32_t initialMode);
    void RequestExit();
};

class ICreditsSecondaryBase : public IActiveLifeBehaviour {
public:
    virtual ~ICreditsSecondaryBase() {}
    virtual void SecondaryStub04() = 0;
    virtual void SecondaryStub08() = 0;
    virtual void SecondaryStub0C() = 0;
    virtual void SecondaryStub10() = 0;
};

class CreditsRenderer {
public:
    uint8_t m_data[0xE0];

    CreditsRenderer();
    ~CreditsRenderer();
    void Stop();
};

class CreditsFlowState : public FlowStateBehaviourBase, public ICreditsSecondaryBase {
public:
    uint8_t         m_pad_0C[4];     // +0x0C
    CreditsRenderer m_credits;       // +0x10
    uint32_t        m_playbackState; // +0xF0
    uint8_t         m_pad_F4[4];     // +0xF4..+0xF7 (PC 1.04 0x0078E2A1: new(0xF8))

    CreditsFlowState();
    virtual ~CreditsFlowState();
    virtual void Update() {}
    virtual void OnEnter() {}
    virtual void OnExit() {}
    virtual void SecondaryStub04() {}
    virtual void SecondaryStub08() {}
    virtual void SecondaryStub0C() {}
    virtual void SecondaryStub10() {}
    void Stop();
    CreditsFlowState *ScalarDeletingDtor(uint8_t flags);
};

// FlowStateMachine provided by scoring/FlowStateHelpers.h

class FlowStateBase : public FlowStateBehaviourBase {
public:
    FlowStateMachine m_fsm; // +0x08

    virtual void Update() {}                                      // +0x08
    virtual void OnEnter() {}                                     // +0x0C
    virtual void OnExit() {}                                      // +0x10
    virtual void RequestShutdown() {}                             // +0x14
    virtual bool CanPause() { return false; }                     // +0x18
    virtual int32_t GetCurrentStateId() { return 0; }             // +0x1C
    virtual bool HasActiveState() { return false; }               // +0x20
    virtual void RequestNextState() {}                            // +0x24
    virtual void RequestPreviousState() {}                        // +0x28
    virtual void ChangeSubState(int32_t subStateId) {}            // +0x2C
    virtual void SetWrapFallbackStateById(int32_t stateId) {}     // +0x30
    virtual void **RegisterEvent(void **outHandle, int32_t eventId); // +0x34
    virtual void UnregisterMenuEvent(int32_t eventId) {}          // +0x38
};

class FrontEndFlowState : public FlowStateBase {
public:
    void    *m_guiFrontEndChunkHandle; // +0x160
    bool8_t  m_stateFlag164;           // +0x164
    uint8_t  m_pad_165[3];

    FrontEndFlowState();
    virtual ~FrontEndFlowState();
    virtual void Update() {}
    virtual void OnEnter() {}
    virtual void OnExit() {}
    virtual void RequestShutdown() {}
    __forceinline bool IsSpoolReadyInner();
    bool IsSpoolReady();
    void UnloadGuiFrontEndChunk();
    FrontEndFlowState *ScalarDeletingDtor(uint8_t flags);
    void NoOp();
};

class LuaSessionFlowState : public FlowStateBehaviourBase {
public:
    virtual ~LuaSessionFlowState();
    virtual void Update() {}
    virtual void OnEnter() {}
    LuaSessionFlowState *ScalarDeletingDtor(uint8_t flags);
};

class FrontEndMenuFlowState : public FlowStateBase {
public:
    uint32_t m_pauseRegistrationMember; // +0x160 (dword 0x58)

    virtual void OnExit();
};

// =========================================================================
// Menu Controller & TitleScreenFlowState
// =========================================================================

class MenuController {
public:
    uint8_t m_pad_04[0x19];
    bool8_t m_flag1D; // +0x1D
    uint8_t m_pad_1E[0x12]; // +0x1E..+0x2F (PC 1.04 sizeof == 0x30)

    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void vslot0C() = 0;
    virtual void vslot10() = 0;
    virtual void vslot14() = 0;
    virtual void SetIntVar(const char *name, int32_t value) = 0; // +0x18
};

class FrontEndMenuController : public MenuController {
public:
    void OnReturnFromGameplay();
    void ReturnToPressStart();
};

class TitleScreenSubState {
public:
    uint8_t                 m_pad_00[0x08];
    FrontEndMenuController *m_menuController; // +0x08
    bool8_t                 m_activated;      // +0x0C

    bool HasActiveOnlineSession();
    void ActivateFrontEndMenu();
    void Update();
};

class TitleScreenFlowState : public FlowStateBehaviourBase {
public:
    uint8_t                 m_pad_08[0x44];
    FrontEndMenuController *m_menuController; // +0x4C
    uint32_t                m_state50;        // +0x50
    bool8_t                 m_enteredFlag;    // +0x54
    uint8_t                 m_pad_55[0x47];   // +0x55..+0x9B (PC 1.04 0x00790670: new(0x9C))

    void OnEnter();
};

// =========================================================================
// ProfileTaskManager, ScriptLoadTask, BootSync, PauseFlowWatcher
// =========================================================================

class CallbackTrackerList {
public:
    void    *m_freeHead;        // +0x00
    uint32_t m_freeCount;       // +0x04
    uint32_t m_activeCount;     // +0x08
    uint8_t  m_nodes[0x30];     // +0x0C (4 * 12 bytes)
    void    *m_sentinelPrev;    // +0x3C
    void    *m_sentinelNext;    // +0x40

    __forceinline CallbackTrackerList() {
        m_freeHead = m_nodes;
        m_freeCount = 0;
        m_activeCount = 0;
        m_sentinelNext = &m_sentinelPrev;
        m_sentinelPrev = &m_sentinelPrev;
    }

    ~CallbackTrackerList() {
        ClearAndInvalidateAll();
    }

    void UnregisterHandle(void *handle);
    void ClearAndInvalidateAll();
};

struct ReplayCallbackHandle {
    void                *m_target;
    void                *m_fnPtr;
    uint32_t             m_unk08;
    void                *m_invoker;
    CallbackTrackerList *m_ownerList;

    void Bind(void *target, void *fnPtr, CallbackTrackerList *ownerList);
    ~ReplayCallbackHandle() {
        if (m_ownerList != NULL) {
            m_ownerList->UnregisterHandle(this);
        }
    }
};

class ProfileTaskManager {
public:
    bool8_t HasPendingTasks();
    uint8_t EnqueueProfileSignIn(ReplayCallbackHandle *handle, uint32_t signInArg);
    uint8_t EnqueueSignInCallback(CallbackTrackerList *cbList, void *cbObj, void *cbFn, uint32_t signInArg);
};

class ScriptLoadTask : public FlowStateBehaviourBase {
public:
    CallbackTrackerList m_trackerA;     // +0x08
    uint32_t            m_field4C;      // +0x4C
    uint32_t            m_field50;      // +0x50
    bool8_t             m_flag54;       // +0x54
    uint8_t             m_pad_55[3];
    CallbackTrackerList m_trackerB;     // +0x58

    __forceinline ScriptLoadTask()
        : m_field4C(0)
        , m_field50(6)
        , m_flag54(0) {}
    virtual void Update() {}
    virtual void OnEnter() {}
    ScriptLoadTask *ScalarDeletingDtor(uint8_t flags);
};

#include "common/SingletonRegistry.h"

extern void __cdecl BootSyncFlag_Teardown();
extern SingletonDestructorNode g_BootSyncFlagTeardownNode;
__declspec(noinline) uint8_t * __cdecl BootSyncFlag_GetInstance();

class AsyncTaskBase {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void vslot0C() = 0;
    virtual void vslot10() = 0;
    virtual void vslot14() = 0;
    virtual void vslot18() = 0;
    virtual bool IsStep1Complete() = 0; // +0x1C
    virtual void BeginStep2() = 0;      // +0x20
    virtual bool IsStep2Complete() = 0; // +0x24
};

class InitialiseState {
public:
    uint8_t m_pad_00[0x14];
    bool8_t m_allLoadingComplete; // +0x14

    void SetAllLoadingComplete(bool8_t complete);
};

struct NetworkErrorListenerNode {
    NetworkErrorListenerNode *m_next;
    NetworkErrorListenerNode *m_prev;
    void (*m_callback)();

    __forceinline NetworkErrorListenerNode(void (*cb)()) {
        m_callback = cb;
        m_prev = g_NetworkErrorListenerListHead.m_prev;
        m_next = &g_NetworkErrorListenerListHead;
        g_NetworkErrorListenerListHead.m_prev->m_next = this;
        g_NetworkErrorListenerListHead.m_prev = this;
    }

    static NetworkErrorListenerNode g_NetworkErrorListenerListHead;
};

extern void __cdecl PauseFlowWatcher_OnNetworkErrorThunk();

class PauseFlowWatcherBase {
public:
    uint8_t                  m_pad_04[0x04];
    NetworkErrorListenerNode m_listenerNode; // +0x08

    __forceinline PauseFlowWatcherBase()
        : m_listenerNode(&PauseFlowWatcher_OnNetworkErrorThunk) {}
    virtual ~PauseFlowWatcherBase() {}
};

class PauseFlowWatcher : public PauseFlowWatcherBase {
public:
    bool8_t m_flag14; // +0x14
    bool8_t m_flag15; // +0x15
    uint8_t m_pad_16[2];

    __forceinline PauseFlowWatcher()
        : m_flag14(0)
        , m_flag15(0) {}
    virtual ~PauseFlowWatcher() {}
};

// =========================================================================
// PauseMenuFlowState
// =========================================================================

// WorldPauseGuard provided by scoring/FlowStateHelpers.h

class PauseMenuFlowState : public FlowStateBase {
public:
    WorldPauseGuard m_pauseGuard;            // +0x160 (5 bytes)
    uint8_t         m_pad_165[3];
    Mat44f          m_savedCamPrevMatrix;    // +0x168
    Mat44f          m_savedCamMatrix;        // +0x1A8
    float           m_savedCamFov;           // +0x1E8
    float           m_savedCamAspectRatio;   // +0x1EC
    float           m_savedCamNearZ;         // +0x1F0
    float           m_savedCamFarZ;          // +0x1F4
    uint32_t        m_savedViewport[2];      // +0x1F8
    bool8_t         m_savedShiftMapEnabled[2]; // +0x200
    bool8_t         m_isPausedActive;        // +0x202
    bool8_t         m_returnToPauseMenuFlag; // +0x203

    PauseMenuFlowState();
    virtual ~PauseMenuFlowState();
    virtual void Update() {}
    virtual void OnEnter() {}
    virtual void OnExit() {}
    virtual bool CanPause() { return true; }
    void FinishExit();
    void CloseSubmenuAndResume(bool8_t notifyOwner);
    void TriggerGarageOrShop(int32_t garageOrShopId);
    void EnterGarageShop(int32_t unused);
    void EnterEvidenceBoard(bool8_t modeFlag);
    void EnterEvidenceBoardActiveMission(bool8_t modeFlag);
    void ExitEvidenceBoard();
    PauseMenuFlowState *ScalarDeletingDestroy(uint8_t flags);
};

#define DSF_FLOW_STATES_SCORING_STATIC_ASSERT(cond, name) typedef char dsf_flow_states_scoring_sa_##name[(cond) ? 1 : -1]
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(PresenceParams) == 0xC, PresenceParams_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(PresenceParams, m_flags) == 0x8, PresenceParams_m_flags);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(JTurnScoring) == 0x14, JTurnScoring_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(JTurnScoring, m_prevHeading) == 0, JTurnScoring_m_prevHeading);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(JTurnScoring, m_active) == 0x10, JTurnScoring_m_active);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(HandbrakeTurnScoring) == 0x10, HandbrakeTurnScoring_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(HandbrakeTurnScoring, m_angleTurned) == 0x4, HandbrakeTurnScoring_m_angleTurned);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(HandbrakeTurnScoring, m_active) == 0xC, HandbrakeTurnScoring_m_active);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(SpinTurnScoring) == 0x18, SpinTurnScoring_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(SpinTurnScoring, m_active) == 0x14, SpinTurnScoring_m_active);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(SpinTurnScoring, m_isSliding) == 0x15, SpinTurnScoring_m_isSliding);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(BarrelRollScoring) == 0x24, BarrelRollScoring_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(BarrelRollScoring, m_prevRoll) == 0x10, BarrelRollScoring_m_prevRoll);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(BarrelRollScoring, m_active) == 0x20, BarrelRollScoring_m_active);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(StuntManeuverScoring) == 0x80, StuntManeuverScoring_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(StuntManeuverScoring, m_jturn) == 0, StuntManeuverScoring_m_jturn);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(StuntManeuverScoring, m_handbrakeTurn) == 0x14, StuntManeuverScoring_m_handbrakeTurn);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(StuntManeuverScoring, m_spinTurn) == 0x24, StuntManeuverScoring_m_spinTurn);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(StuntManeuverScoring, m_barrelRoll) == 0x3C, StuntManeuverScoring_m_barrelRoll);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(StuntManeuverScoring, m_boost) == 0x60, StuntManeuverScoring_m_boost);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(StuntManeuverScoring, m_burnout) == 0x6C, StuntManeuverScoring_m_burnout);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(StuntManeuverScoring, m_isUnderTrailer) == 0x78, StuntManeuverScoring_m_isUnderTrailer);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(StuntManeuverScoring, m_trailerVehicle) == 0x7C, StuntManeuverScoring_m_trailerVehicle);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(AsyncFChunkLoader, m_isBusy) == 0x568C, AsyncFChunkLoader_m_isBusy);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(OnlineSessionBaseManager, m_pendingInviteUserId) == 0xC, OnlineSessionBaseManager_m_pendingInviteUserId);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(OnlineSessionBaseManager, m_inviteState) == 0x30, OnlineSessionBaseManager_m_inviteState);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(EvidenceBoardFlowState, m_pendingBoardIdx) == 0x2DD4, EvidenceBoardFlowState_m_pendingBoardIdx);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(EvidenceBoardFlowState, m_playDebriefIntro) == 0x2DE0, EvidenceBoardFlowState_m_playDebriefIntro);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(EvidenceBoardFlowState, m_flag2DE1) == 0x2DE1, EvidenceBoardFlowState_m_flag2DE1);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(CommentaryManagerStub, m_eboardActiveFlag) == 0x1C3DC, CommentaryManagerStub_m_eboardActiveFlag);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(ShiftAsrdAtrdOwner) == 0x91F4, ShiftAsrdAtrdOwner_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(FrontEndFlowState) == 0x168, FrontEndFlowState_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(TitleScreenSubState, m_menuController) == 0x8, TitleScreenSubState_m_menuController);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(TitleScreenSubState, m_activated) == 0xC, TitleScreenSubState_m_activated);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(CallbackTrackerList) == 0x44, CallbackTrackerList_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(CallbackTrackerList, m_freeHead) == 0, CallbackTrackerList_m_freeHead);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(CallbackTrackerList, m_nodes) == 0xC, CallbackTrackerList_m_nodes);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(CallbackTrackerList, m_sentinelPrev) == 0x3C, CallbackTrackerList_m_sentinelPrev);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(CallbackTrackerList, m_sentinelNext) == 0x40, CallbackTrackerList_m_sentinelNext);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(ReplayCallbackHandle) == 0x14, ReplayCallbackHandle_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(ReplayCallbackHandle, m_target) == 0, ReplayCallbackHandle_m_target);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(ReplayCallbackHandle, m_fnPtr) == 0x4, ReplayCallbackHandle_m_fnPtr);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(ReplayCallbackHandle, m_invoker) == 0xC, ReplayCallbackHandle_m_invoker);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(ReplayCallbackHandle, m_ownerList) == 0x10, ReplayCallbackHandle_m_ownerList);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(ScriptLoadTask) == 0x9C, ScriptLoadTask_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(offsetof(InitialiseState, m_allLoadingComplete) == 0x14, InitialiseState_m_allLoadingComplete);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(PauseFlowWatcherBase) == 0x14, PauseFlowWatcherBase_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(PauseFlowWatcher) == 0x18, PauseFlowWatcher_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(PauseMenuFlowState) == 0x204, PauseMenuFlowState_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(PlatformUserService) == 0x94, PlatformUserService_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(FrontEndMenuFlowState) == 0x164, FrontEndMenuFlowState_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(CreditsFlowState) == 0xF8, CreditsFlowState_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(MenuController) == 0x30, MenuController_size);
DSF_FLOW_STATES_SCORING_STATIC_ASSERT(sizeof(TitleScreenFlowState) == 0x9C, TitleScreenFlowState_size);
#undef DSF_FLOW_STATES_SCORING_STATIC_ASSERT

#endif // DSF_DECOMP_FLOW_STATES_SCORING_H
