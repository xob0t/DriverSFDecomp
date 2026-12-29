#ifndef DSF_DECOMP_FLOW_STATES_SCORING_H
#define DSF_DECOMP_FLOW_STATES_SCORING_H

#include "dsf_decomp.h"
#include "replay/ReplaySystemCalls.h"
#include "audio/GameSoundManager.h"
#include "profile/ProfileManagerRecord.h"
#include "world/DynamicAtrdSpatialGrid.h"
#include "world/LevelChunkLoader.h"
#include <stdlib.h>
#include <new>

// Forward declarations
class GameVehicle;
class VehicleDynamics;
class Engine;
class MenuController;
class FrontEndMenuController;
class AsyncTaskBase;

// External global variables
extern Engine *g_Engine;
struct lua_State;
extern lua_State *g_lua_State;
extern bool8_t g_TitleScreenEnteredFlag;
extern bool8_t g_PauseMenuActiveFlag;
extern uint8_t *g_BootSyncFlagPtr;
extern uint8_t g_BootSyncFlagInstance;
struct UserId {
    int32_t value;
    bool operator==(const UserId &other) const { return value == other.value; }
    bool operator!=(const UserId &other) const { return value != other.value; }
};

extern UserId g_InvalidUserId;

// External C / engine functions
extern Engine * __cdecl Engine_GetSingleton();
extern void __cdecl GraphicsPoolStack_Push(int32_t poolId, uint8_t selectSlot, uint32_t slotIdx, uint32_t reserved);
extern void __cdecl GraphicsPoolStack_Pop();
extern void __cdecl DeleteLuaState();
extern void __cdecl AsyncSpoolJobManager_CancelAll();
extern MenuController * __cdecl MenuRegistry_GetControllerById(uint32_t menuId);
extern void __cdecl LoadingPump_TickOnce();
extern uint32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(uint32_t classId, void *obj);
extern void __cdecl InputControllers_FlushState();
extern void __cdecl SingletonRegistry_RunDestructors();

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

struct FlowStatePtrArg {
    void *ptr;
    FlowStatePtrArg(void *p) : ptr(p) {}
    FlowStatePtrArg(const FlowStatePtrArg &other) : ptr(other.ptr) {}
};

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

class GameVehicle {
public:
    VehicleDynamics **GetVehicleDynamicsConst(VehicleDynamics **outDyn) const;
};

class GamerTagManager {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void vslot0C() = 0;
    virtual void vslot10() = 0;
    virtual void vslot14() = 0;
    virtual void vslot18() = 0;
    virtual void vslot1C() = 0;
    virtual void vslot20() = 0;
    virtual void vslot24() = 0;
    virtual void vslot28() = 0;
    virtual void vslot2C() = 0;
    virtual void vslot30() = 0;
    virtual void vslot34() = 0;
    virtual void vslot38() = 0;
    virtual void vslot3C() = 0;
    virtual void vslot40() = 0;
    virtual void vslot44() = 0;
    virtual void vslot48() = 0;
    virtual void vslot4C() = 0;
    virtual void vslot50() = 0;
    virtual void vslot54() = 0;
    virtual void vslot58() = 0;
    virtual void vslot5C() = 0;
    virtual void vslot60() = 0;
    virtual void vslot64() = 0;
    virtual void vslot68() = 0;
    virtual void vslot6C() = 0;
    virtual void vslot70() = 0;
    virtual void vslot74() = 0;
    virtual void vslot78() = 0;
    virtual void vslot7C() = 0;
    virtual void vslot80() = 0;
    virtual void vslot84() = 0;
    virtual void vslot88() = 0;
    virtual void vslot8C() = 0;
    virtual void vslot90() = 0;
    virtual void vslot94() = 0;
    virtual void vslot98() = 0;
    virtual void RemovePrompt(int32_t handle, int32_t flag) = 0; // +0x9C
    virtual void vslotA0() = 0;
    virtual void vslotA4() = 0;
    virtual void vslotA8() = 0;
    virtual void vslotAC() = 0;
    virtual void vslotB0() = 0;
    virtual void vslotB4() = 0;
    virtual void vslotB8() = 0;
    virtual void vslotBC() = 0;
    virtual void vslotC0() = 0;
    virtual void vslotC4() = 0;
    virtual void vslotC8() = 0;
    virtual void vslotCC() = 0;
    virtual void vslotD0() = 0;
    virtual void vslotD4() = 0;
    virtual void vslotD8() = 0;
    virtual void vslotDC() = 0;
    virtual void vslotE0() = 0;
    virtual void vslotE4() = 0;
    virtual void vslotE8() = 0;
    virtual void vslotEC() = 0;
    virtual void vslotF0() = 0;
    virtual void vslotF4() = 0;
    virtual void vslotF8() = 0;
    virtual void vslotFC() = 0;
    virtual void vslot100() = 0;
    virtual void vslot104() = 0;
    virtual void vslot108() = 0;
    virtual void vslot10C() = 0;
    virtual void vslot110() = 0;
    virtual void vslot114() = 0;
    virtual void vslot118() = 0;
    virtual void vslot11C() = 0;
    virtual void vslot120() = 0;
    virtual void vslot124() = 0;
    virtual void vslot128() = 0;
    virtual void vslot12C() = 0;
    virtual void vslot130() = 0;
    virtual void vslot134() = 0;
    virtual void vslot138() = 0;
    virtual void vslot13C() = 0;
    virtual void vslot140() = 0;
    virtual void vslot144() = 0;
    virtual void vslot148() = 0;
    virtual void vslot14C() = 0;
    virtual void vslot150() = 0;
    virtual void vslot154() = 0;
    virtual void vslot158() = 0;
    virtual void vslot15C() = 0;
    virtual void vslot160() = 0;
    virtual void vslot164() = 0;
    virtual void vslot168() = 0;
    virtual void vslot16C() = 0;
    virtual void vslot170() = 0;
    virtual void vslot174() = 0;
    virtual void vslot178() = 0;
    virtual void vslot17C() = 0;
    virtual void vslot180() = 0;
    virtual void vslot184() = 0;
    virtual void vslot188() = 0;
    virtual void vslot18C() = 0;
    virtual void vslot190() = 0;
    virtual void vslot194() = 0;
    virtual void vslot198() = 0;
    virtual void vslot19C() = 0;
    virtual void vslot1A0() = 0;
    virtual void vslot1A4() = 0;
    virtual void vslot1A8() = 0;
    virtual void vslot1AC() = 0;
    virtual void vslot1B0() = 0;
    virtual void vslot1B4() = 0;
    virtual void vslot1B8() = 0;
    virtual void vslot1BC() = 0;
    virtual void vslot1C0() = 0;
    virtual void vslot1C4() = 0;
    virtual void vslot1C8() = 0;
    virtual void vslot1CC() = 0;
    virtual void vslot1D0() = 0;
    virtual void vslot1D4() = 0;
    virtual void vslot1D8() = 0;
    virtual void vslot1DC() = 0;
    virtual void vslot1E0() = 0;
    virtual void vslot1E4() = 0;
    virtual void vslot1E8() = 0;
    virtual void vslot1EC() = 0;
    virtual void vslot1F0() = 0;
    virtual void vslot1F4() = 0;
    virtual void vslot1F8() = 0;
    virtual void vslot1FC() = 0;
    virtual void vslot200() = 0;
    virtual void vslot204() = 0;
    virtual void vslot208() = 0;
    virtual void vslot20C() = 0;
    virtual void vslot210() = 0;
    virtual void vslot214() = 0;
    virtual void vslot218() = 0;
    virtual void SetHudVariable(const char *screen, const char *varName, int32_t value) = 0; // +0x21C
};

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

    BarrelRollScoring() {
        ScoringVec4 zero(0.0f, 0.0f, 0.0f, 0.0f);
        m_initialAxis = zero;
        m_prevRoll = 0.0f;
        m_totalRoll = 0.0f;
        m_landedWheels = 0;
        m_airborneTicks = 0;
        m_active = 0;
    }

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
    uint8_t m_pad_0000[0x568C];
    bool8_t m_isBusy; // +0x568C

    void ReleaseRequest(void **requestInOut);
};

class PauseMenuFlowManager {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void UnregisterState(FlowStatePtrArg stateMember) = 0; // +0x0C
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

class PauseMapFlowState {
public:
    void PrepareEnter(int32_t initialMode);
    void RequestExit();
};

class SpoolCentreManager {
public:
    ~SpoolCentreManager();
};

class EngineServiceNoOp {
public:
    ~EngineServiceNoOp();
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
            uint8_t                   m_pad_260[0x10C];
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

typedef char assert_scoring_engine_pm[offsetof(Engine, m_profileManager) == 0x36C ? 1 : -1];
typedef char assert_scoring_engine_board[offsetof(Engine, m_eboardManager) == 0xF8 ? 1 : -1];

// =========================================================================
// FlowState Base & Subclasses
// =========================================================================

class IFlowOwner {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void vslot0C() = 0;
    virtual void vslot10() = 0;
    virtual void vslot14() = 0;
    virtual void vslot18() = 0;
    virtual void vslot1C() = 0;
    virtual void vslot20() = 0;
    virtual void OnChildTransition24() = 0; // +0x24
    virtual void OnChildFinishExit28() = 0; // +0x28
};

class IActiveLifeBehaviour {
public:
    IFlowOwner *m_flowOwner; // +0x04

    virtual ~IActiveLifeBehaviour() {} // +0x00
    virtual void vslot04() {}
    virtual void vslot08() {}
    virtual void vslot0C() {}
    virtual void vslot10() {}
    virtual void vslot14() {}
    virtual void vslot18() {}
    virtual void vslot1C() {}
    virtual void vslot20() {}
    virtual void vslot24() {}
    virtual void vslot28() {}
    virtual void ChangeSubState(int32_t subStateId) {} // +0x2C
    virtual void vslot30() {}
    virtual void vslot34() {}
    virtual void UnregisterMenuEvent(int32_t eventId) {} // +0x38
};

class ICreditsSecondaryBase {
public:
    virtual ~ICreditsSecondaryBase() {}
    virtual void SecondaryStub() {}
};

class CreditsRenderer {
public:
    uint8_t m_data[0xE0];

    CreditsRenderer();
    ~CreditsRenderer();
    void Stop();
};

class CreditsFlowState : public IActiveLifeBehaviour, public ICreditsSecondaryBase {
public:
    uint8_t         m_pad_0C[4];     // +0x0C
    CreditsRenderer m_credits;       // +0x10
    uint32_t        m_playbackState; // +0xF0

    CreditsFlowState();
    virtual ~CreditsFlowState();
    void Stop();
    CreditsFlowState *ScalarDeletingDtor(uint8_t flags);
};

class FlowStateMachine {
public:
    uint8_t m_data[0x158]; // +0x08..+0x15F

    FlowStateMachine();
    void **RegisterStateService(void **outHandle, int32_t slot, FlowStatePtrArg owner);
    void UnregisterStateService(int32_t slot);
    void ExitCurrentState();
};

class FlowStateBase : public IActiveLifeBehaviour {
public:
    FlowStateMachine m_fsm; // +0x08
};

class FrontEndFlowState : public FlowStateBase {
public:
    void    *m_guiFrontEndChunkHandle; // +0x160
    bool8_t  m_stateFlag164;           // +0x164
    uint8_t  m_pad_165[3];

    FrontEndFlowState();
    virtual ~FrontEndFlowState();
    __forceinline bool IsSpoolReadyInner();
    bool IsSpoolReady();
    void UnloadGuiFrontEndChunk();
    void **RegisterEvent(void **outHandle, int32_t eventId);
    FrontEndFlowState *ScalarDeletingDtor(uint8_t flags);
};

class LuaSessionFlowState : public IActiveLifeBehaviour {
public:
    virtual ~LuaSessionFlowState();
    LuaSessionFlowState *ScalarDeletingDtor(uint8_t flags);
};

class FrontEndMenuFlowState : public FlowStateBase {
public:
    uint32_t m_pauseRegistrationMember; // +0x160 (dword 0x58)

    void OnExit();
};

// =========================================================================
// Menu Controller & TitleScreenFlowState
// =========================================================================

class MenuController {
public:
    uint8_t m_pad_04[0x19];
    bool8_t m_flag1D; // +0x1D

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

class TitleScreenFlowState : public IActiveLifeBehaviour {
public:
    uint8_t                 m_pad_08[0x44];
    FrontEndMenuController *m_menuController; // +0x4C
    uint32_t                m_state50;        // +0x50
    bool8_t                 m_enteredFlag;    // +0x54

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
    uint8_t EnqueueProfileSignIn(ReplayCallbackHandle *handle, uint32_t signInArg);
    uint8_t EnqueueSignInCallback(CallbackTrackerList *cbList, void *cbObj, void *cbFn, uint32_t signInArg);
};

class ScriptLoadTask : public IActiveLifeBehaviour {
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
    ScriptLoadTask *ScalarDeletingDtor(uint8_t flags);
};

struct SingletonDestructorNode {
    void (*m_fn)();
    SingletonDestructorNode *m_next;
};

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

extern void __cdecl PauseFlowWatcher_OnNetworkError();

class PauseFlowWatcherBase {
public:
    uint8_t                  m_pad_04[0x04];
    NetworkErrorListenerNode m_listenerNode; // +0x08

    __forceinline PauseFlowWatcherBase()
        : m_listenerNode(&PauseFlowWatcher_OnNetworkError) {}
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

class WorldPauseGuard {
public:
    uint8_t m_flags[5];

    WorldPauseGuard();
    ~WorldPauseGuard();
};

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
    void FinishExit();
    void CloseSubmenuAndResume(bool8_t notifyOwner);
    void TriggerGarageOrShop(int32_t garageOrShopId);
    void EnterGarageShop(int32_t unused);
    void EnterEvidenceBoard(bool8_t modeFlag);
    void EnterEvidenceBoardActiveMission(bool8_t modeFlag);
    void ExitEvidenceBoard();
};

#endif // DSF_DECOMP_FLOW_STATES_SCORING_H
