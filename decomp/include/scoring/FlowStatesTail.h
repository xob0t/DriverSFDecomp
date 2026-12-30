#ifndef DSF_DECOMP_FLOW_STATES_TAIL_H
#define DSF_DECOMP_FLOW_STATES_TAIL_H

#include "common/HashCrc32.h"
#include "render/RenderStateStack.h"
#include "common/dsf_base.h"
#include "replay/ReplaySaveBuffer.h"
#include "replay/ReplaySystemCalls.h"
#include "cutscene/CutsceneDirector.h"
#include "profile/InputControlSlot.h"
#include "common/LoadingScreenManager.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "common/GameWorldCoordinator.h"

// Forward declarations
class Engine;
class MenuController;
class FlowStateMachine;
struct EvidenceBoardDef;
class EvidenceBoardDatabase;
class MoviePlayer;
class TimeMgr;

// =========================================================================
// External Globals & C Functions
// =========================================================================

extern Engine *g_Engine;
struct lua_State;
extern lua_State *g_lua_State;
extern EvidenceBoardDatabase *g_EvidenceBoardDb;
extern int32_t g_InvalidBoardIndex;
extern const char *g_ReplayLoadedFileFormat;
extern bool8_t g_SplitScreenMainMenuActive;
extern bool8_t g_SplitScreenSessionActive;

extern Engine * __cdecl Engine_GetSingleton();
extern void __cdecl LuaCallback_ReleaseRef(void *luaState, int32_t ref);
extern void __cdecl LuaCallback_InvokeVoid(void *luaState, int32_t ref);
extern void __cdecl EvidenceBoardDef_UnrequestSpool(EvidenceBoardDef *boardDef);
extern void __cdecl EvidenceBoardDef_RequestSpool(EvidenceBoardDef *boardDef);
extern void __cdecl EvidenceBoardDb_Reset();
extern MenuController * __cdecl MenuRegistry_GetControllerById(uint32_t menuId);
extern uint32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(uint32_t classId, void *obj);
extern bool __cdecl SplitScreen_getIsDisconnectPopupShowing();
extern void __cdecl SplitScreenPause_SetState(int32_t state);

extern void __cdecl SplitScreenLobbyFlow_CallbackA();
extern void __cdecl SplitScreenLobbyFlow_CallbackB();
extern void __cdecl OnlineConnectionFlowState_OnNetworkEvent();

// =========================================================================
// Base Interfaces & Helpers
// =========================================================================

#include "common/ServiceSlotRef.h"

#include "common/FlowStatePtrArg.h"

#include "scoring/FlowStateHelpers.h"

class IActiveLifeBehaviour {
public:
    IFlowOwner *m_flowOwner; // +0x04

    virtual ~IActiveLifeBehaviour() {} // +0x00
    virtual void vslot04() {}
    virtual void Update() {}
    virtual void OnEnter() {}
    virtual void OnExit() {}
    virtual void RequestShutdown() {}
    virtual bool CanPause() { return false; }
};

class ICameraEffectListener {
public:
    virtual ~ICameraEffectListener() {}
    virtual void OnCameraEvent(int32_t eventId, void *arg) {}
};

// FlowStateMachine provided by scoring/FlowStateHelpers.h

class FlowStateBase : public IActiveLifeBehaviour {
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

// WorldPauseGuard provided by scoring/FlowStateHelpers.h

struct InputButtonWatcher {
    InputControlSlot *m_slot;       // +0x00
    bool              m_wasPressed; // +0x04
    uint8_t           m_pad[3];

    InputButtonWatcher() {}
    __forceinline InputButtonWatcher(int32_t actionId, int32_t playerIdx);

    __forceinline InputControlSlot *ReadSlotVolatile() const {
        return *static_cast<InputControlSlot * const volatile *>(&m_slot);
    }

    __forceinline bool ReadWasPressedVolatile() const {
        return *static_cast<const volatile bool *>(&m_wasPressed);
    }

    __forceinline void WriteWasPressedVolatile(bool v) {
        *static_cast<volatile bool *>(&m_wasPressed) = v;
    }
};

class InputActionManager {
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
    virtual InputControlSlot **GetActionSlot(InputControlSlot **out, int32_t actionId, int32_t playerIdx) = 0; // +0x3C
};

// =========================================================================
// Engine Subsystem Services
// =========================================================================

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

class AudioManager {
public:
    void **m_vftable; // +0x00
    bool PauseAudio(uint32_t eventId);
    bool ResumeAudio(uint32_t eventId);
    uint32_t PostDefaultEvent(uint32_t eventId);
};

#include "audio/MusicManager.h"

class InputMgr {
public:
    bool CheckControllerStatus(int32_t padIndex, int32_t *outStatus);
};

struct SpeechChannel;

class SubtitleManager {
public:
    void Initialize();
    void Shutdown();
    void ClearCompletionCallback(SpeechChannel *channel);
    void Update();
    bool IsMovieTrackPlaying(uint32_t trackCrc32);
    void StopTrack(uint32_t trackCrc32);
    void SetPaused(bool paused);
    void Render(void *renderCtx);
};

class SpoolSystem {
public:
    void Update(int32_t flags);
};

#include "audio/GameSoundManager.h"

class FmvOverlayBase;

struct OverlayPtrArg {
    FmvOverlayBase *ptr;
    template <typename T>
    OverlayPtrArg(T *p) : ptr(p) {}
    OverlayPtrArg(const OverlayPtrArg &other) : ptr(other.ptr) {}
};

class IOverlayRenderable;
template <typename T> struct CopyPtrHandle;

class OverlayRenderLayer {
public:
    void AddOverlay(CopyPtrHandle<IOverlayRenderable> overlay);
    void RemoveOverlay(CopyPtrHandle<IOverlayRenderable> overlay);
    void RemoveOverlay(OverlayPtrArg overlay);
};

class PlatformUserService {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void vslot0C() = 0;
    virtual void vslot10() = 0;
    virtual void vslot14() = 0;
    virtual void vslot18() = 0;
    virtual void vslot1C() = 0;
    virtual bool IsPlatformServiceBusy() = 0; // +0x20
};

#include "common/GamerTagManager.h"

struct FrontendOverlaySubSystem {
    uint8_t m_pad_00[0x117AC];
    int32_t m_activeOverlayCount; // +0x117AC (+0x117B0 in FrontendOverlayManager)
};

class FrontendOverlayManager {
public:
    uint32_t                 m_unk00; // +0x00
    FrontendOverlaySubSystem m_sub;   // +0x04
};

class OneShotSoundManager {
public:
    void **m_vftable; // +0x00
    uint32_t PlayUIOrCountdown(const char *eventName, bool8_t preventDuplicate);
    uint32_t PlayGUIByEventId(uint32_t eventId, bool8_t preventDuplicate);
};

struct MovieDrawParams {
    uint32_t m_mode;  // +0x00
    uint32_t m_unk04; // +0x04
    uint8_t  m_unk08; // +0x08
    uint8_t  m_pad09; // +0x09
    uint16_t m_unk0A; // +0x0A
    uint16_t m_unk0C; // +0x0C
    uint16_t m_unk0E; // +0x0E
    uint16_t m_unk10; // +0x10
    uint8_t  m_unk12; // +0x12
    uint8_t  m_pad13; // +0x13

    __forceinline MovieDrawParams() {
        m_unk0E = 0;
        m_unk12 = 0;
        m_unk08 = 0;
        m_unk04 = 0;
        m_unk10 = 0;
        m_unk0A = 0;
        m_unk0C = 0;
        m_mode = 5;
    }
};

class MoviePlayer {
public:
    void    *m_vftable;           // +0x00
    uint8_t  m_pad_04[0x14];
    uint64_t m_shaderUid;         // +0x18
    uint8_t  m_pad_20[0x89];
    bool8_t  m_isPreparing;       // +0xA9
    bool8_t m_isPlaying;          // +0xAA
    uint8_t m_pad_AB;
    bool8_t m_completedNaturally; // +0xAC

    void StopAndClose();
    int32_t GetCurrentFrame() const;
    void DrawWithIdentity(void *renderCtx, float x, float y, float w, float h, uint32_t paramsAddr, uint32_t flag);

    __forceinline void DrawSimple(void *renderCtx, float x, float y, float w, float h) {
        MovieDrawParams params;
        DrawWithIdentity(renderCtx, x, y, w, h, reinterpret_cast<uint32_t>(&params), 0);
    }
};

class MenuController {
public:
    void **m_vftable; // +0x00
    void SetInputEnabled(bool8_t enabled);
};

class GameplayFlowStateStub {
public:
    void       *m_vtable;    // +0x00
    IFlowOwner *m_flowOwner; // +0x04
};

class Engine {
public:
    union {
        void *m_serviceSlots[0x200];
        struct {
            void                   *m_filesystemIoService;    // +0x000
            uint8_t                 m_pad_004[0x2C];
            PauseMenuFlowManager   *m_pauseMenuFlowManager;   // +0x030
            uint8_t                 m_pad_034[0x1C];
            AudioManager           *m_audioManager;           // +0x050
            MusicManager           *m_musicManager;           // +0x054
            uint8_t                 m_pad_058[0x10];
            InputMgr               *m_inputMgr;               // +0x068
            uint8_t                 m_pad_06C[0x54];
            IFlowOwner             *m_splitScreenFlowOwner;   // +0x0C0
            uint8_t                 m_pad_0C4[0x08];
            TimeMgr                *m_timeMgr;                // +0x0CC
            uint8_t                 m_pad_0D0[0x18];
            GameplayFlowStateStub  *m_gameplayFlowState;      // +0x0E8
            uint8_t                 m_pad_0EC[0xFC];
            SubtitleManager        *m_subtitleManager;        // +0x1E8
            uint8_t                 m_pad_1EC[0x18];
            SpoolSystem            *m_spoolSystem;            // +0x204
            uint8_t                 m_pad_208[0x54];
            GameSoundManager       *m_gameSoundManager;       // +0x25C
            uint8_t                 m_pad_260[0x64];
            InputActionManager     *m_inputActionManager;     // +0x2C4
            uint8_t                 m_pad_2C8[0x68];
            OverlayRenderLayer     *m_overlayRenderLayer;     // +0x330
            uint8_t                 m_pad_334[0x34];
            LoadingScreenManager   *m_loadingScreenManager;   // +0x368
            uint8_t                 m_pad_36C[0x04];
            PlatformUserService    *m_platformUserService;    // +0x370
            uint8_t                 m_pad_374[0x3A4];
            GamerTagManager        *m_gamerTagManager;        // +0x718
            FrontendOverlayManager *m_frontendOverlayManager; // +0x71C
            uint8_t                 m_pad_720[0x08];
            OneShotSoundManager    *m_oneShotSoundManager;    // +0x728
            uint8_t                 m_pad_72C[0x1C];
            MoviePlayer            *m_moviePlayer;            // +0x748
            uint8_t                 m_pad_74C[0x08];
            CutsceneDirector       *m_cutsceneDirector;       // +0x754
        };
    };

    static Engine *GetSingleton() {
        if (g_Engine == NULL) {
            g_Engine = Engine_GetSingleton();
        }
        return g_Engine;
    }

    static inline ServiceSlotRef<SpoolSystem> GetSpoolSystem() {
        ServiceSlotRef<SpoolSystem> ref;
        ref.ptr = GetSingleton()->m_spoolSystem;
        return ref;
    }

    static inline ServiceSlotRef<SubtitleManager> GetSubtitleManager() {
        ServiceSlotRef<SubtitleManager> ref;
        ref.ptr = GetSingleton()->m_subtitleManager;
        return ref;
    }

    OneShotSoundManager *GetOneShotSoundManager() const {
        return m_oneShotSoundManager;
    }

    // RequestExit keeps the slot in EAX until the play call needs ECX.
    static inline ServiceSlotRef<OneShotSoundManager> GetOneShotSoundManagerRef() {
        ServiceSlotRef<OneShotSoundManager> ref;
        ref.ptr = GetSingleton()->GetOneShotSoundManager();
        return ref;
    }

    static inline ServiceSlotRef<GameSoundManager> GetGameSoundManager() {
        ServiceSlotRef<GameSoundManager> ref;
        ref.ptr = GetSingleton()->m_gameSoundManager;
        return ref;
    }

    static inline ServiceSlotRef<InputMgr> GetInputMgr() {
        ServiceSlotRef<InputMgr> ref;
        ref.ptr = GetSingleton()->m_inputMgr;
        return ref;
    }

    static inline ServiceSlotRef<InputMgr> GetInputMgr(Engine *eng) {
        ServiceSlotRef<InputMgr> ref;
        ref.ptr = eng->m_inputMgr;
        return ref;
    }
};

typedef char assert_one_shot_manager[offsetof(Engine, m_oneShotSoundManager) == 0x728 ? 1 : -1];
typedef char assert_cutscene_director[offsetof(Engine, m_cutsceneDirector) == 0x754 ? 1 : -1];

__forceinline InputButtonWatcher::InputButtonWatcher(int32_t actionId, int32_t playerIdx) {
    Engine::GetSingleton()->m_inputActionManager->GetActionSlot(&m_slot, actionId, playerIdx);
    m_wasPressed = false;
}

static __forceinline void InitButtonWatcher(InputActionManager *iam, InputButtonWatcher *watcher, int32_t actionId, int32_t playerIdx) {
    iam->GetActionSlot(&watcher->m_slot, actionId, playerIdx);
    watcher->m_wasPressed = false;
}

// =========================================================================
// PauseMenuFlowState (0x00792D60)
// =========================================================================

class PauseMenuFlowState : public FlowStateBase {
public:
    WorldPauseGuard m_pauseGuard;              // +0x160 (5 bytes)
    uint8_t         m_pad_165[3];
    Mat44f          m_savedCamPrevMatrix;      // +0x168
    Mat44f          m_savedCamMatrix;          // +0x1A8
    float           m_savedCamFov;             // +0x1E8
    float           m_savedCamAspectRatio;     // +0x1EC
    float           m_savedCamNearZ;           // +0x1F0
    float           m_savedCamFarZ;            // +0x1F4
    uint32_t        m_savedViewport[2];        // +0x1F8
    bool8_t         m_savedShiftMapEnabled[2]; // +0x200
    bool8_t         m_isPausedActive;          // +0x202
    bool8_t         m_returnToPauseMenuFlag;   // +0x203 (PC 1.04 0x00792DB0: new(0x204))

    PauseMenuFlowState();
    virtual ~PauseMenuFlowState() {
        m_fsm.UnregisterStateService(0x3E);
        m_fsm.UnregisterStateService(0x3D);
        m_fsm.UnregisterStateService(0x3C);
    }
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

// =========================================================================
// EvidenceBoardFlowState & Sub-Objects
// =========================================================================

struct EvidenceBoardDef {
    const char *m_name;
    uint8_t m_pad_04[0x2C];
};

class EvidenceBoardDatabase {
public:
    uint8_t           m_pad_00[0x13C];
    uint32_t          m_boardCount; // +0x13C
    uint8_t           m_pad_140[0x0C];
    EvidenceBoardDef *m_boards;     // +0x14C

    int32_t FindBoardByHash(uint32_t hash);
};

struct EvidenceBoard2DContext {
    uint8_t m_data[0xC0]; // +0x18..+0xD7

    EvidenceBoard2DContext();
    ~EvidenceBoard2DContext();
};

struct EvidenceBoardSubB {
    uint8_t m_data[0x18]; // +0xD8..+0xEF

    EvidenceBoardSubB();
    ~EvidenceBoardSubB();
};

struct EvidenceBoardUI {
    EvidenceBoardDef *m_boardData;   // +0x00 (+0xF0 in FlowState)
    uint8_t           m_data[0x1C4]; // +0xF0..+0x2B7 (size 0x1C8)

    EvidenceBoardUI();
    ~EvidenceBoardUI();
    void Refresh();
};

struct EvidenceBoardFloatTween {
    uint8_t m_pad_00[0x1C];
    bool8_t m_active; // +0x1C
    uint8_t m_pad_1D[3];
};

struct EvidenceBoardVec2Tween {
    uint8_t m_pad_00[0x28];
    bool8_t m_active; // +0x28
    uint8_t m_pad_29[3];
};

struct EvidenceBoardScene {
    EvidenceBoardDef       *m_boardDef;        // +0x0000 (+0x02B8 in FlowState)
    uint8_t                 m_pad_0004[0x160C];
    int32_t                 m_activeAnimCount; // +0x1610
    uint8_t                 m_pad_1614[0x1414];
    EvidenceBoardFloatTween m_zoomTween;       // +0x2A28 (m_active at +0x2A44)
    EvidenceBoardVec2Tween  m_panTween;        // +0x2A48 (m_active at +0x2A70)
    uint8_t                 m_pad_2A74[0x8C];  // total 0x2B00 -> ends at +0x2DB8

    EvidenceBoardScene();
    ~EvidenceBoardScene();
    void StartFade(float targetAlpha, float duration);
    void ResetCameraAndTimeline(int32_t a, bool8_t b, int32_t c);
    void SkipIntroAnimations();
    bool IsTransitionOrDialogActive();
};

struct EvidenceBoardPrompt {
    uint8_t m_data[0x1C]; // +0x2DB8..+0x2DD3

    EvidenceBoardPrompt();
    ~EvidenceBoardPrompt();
    void Reset();
};

class EvidenceBoardFlowState : public IActiveLifeBehaviour {
public:
    int32_t                m_state;            // +0x0008
    InputButtonWatcher     m_inputWatcher;     // +0x000C
    bool8_t                m_field14;          // +0x0014
    uint8_t                m_pad_15[3];
    EvidenceBoard2DContext m_ctx2D;            // +0x0018
    EvidenceBoardSubB      m_subB;             // +0x00D8
    EvidenceBoardUI        m_ui;               // +0x00F0
    EvidenceBoardScene     m_scene;            // +0x02B8
    EvidenceBoardPrompt    m_prompt;           // +0x2DB8
    int32_t                m_pendingBoardIdx;  // +0x2DD4
    int32_t                m_loadedBoardIdx;   // +0x2DD8
    int32_t                m_luaCallbackRef;   // +0x2DDC
    bool8_t                m_playDebriefIntro; // +0x2DE0
    bool8_t                m_flag2DE1;         // +0x2DE1
    bool8_t                m_audioMuted;       // +0x2DE2
    uint8_t                m_pad_2DE3[5];      // +0x2DE3..+0x2DE7 (PC 1.04 0x00793BC0: new(0x2DE8))

    EvidenceBoardFlowState();
    virtual ~EvidenceBoardFlowState();
    virtual void Update() {}
    virtual void OnEnter() {}
    virtual void OnExit() {}
    void SetSelectedIndex(uint32_t itemIndex);
    void SelectBoardByName(const char *boardName);
    void SetLuaCallbackRef(int32_t ref);
    void UnloadCurrentBoard();
    void BeginLoadBoard(int32_t boardIdx);
    void SetAudioMute(bool8_t mute);
    void EnterInteractiveState();
    EvidenceBoardFlowState *ScalarDeletingDtor(uint8_t flags);
};

// =========================================================================
// PauseMapFlowState / PauseFlow
// =========================================================================

class WorldMap3DRenderer {
public:
    uint8_t m_pad_04[0x8E84]; // +0x04..+0x8E87 (PC 1.04 0x007950E1: PauseMapFlowState 0x8E98 - 0x10 = 0x8E88)
    virtual ~WorldMap3DRenderer();
    void Render(void * volatile renderCtx);
};

class PauseMapFlowState : public IActiveLifeBehaviour {
public:
    int32_t            m_state;       // +0x08
    int32_t            m_initialMode; // +0x0C
    WorldMap3DRenderer m_worldMap3D;  // +0x10

    void PrepareEnter(int32_t initialMode);
    void RequestExit();
    void RenderDispatch(FlowStatePtrArg renderCtx);
    PauseMapFlowState *ScalarDeletingDtor(uint8_t flags);
};

// =========================================================================
// SplitScreenFlowState & FlowEventListenerList
// =========================================================================

class SplitScreenFlowState : public IActiveLifeBehaviour, public ICameraEffectListener {
public:
    uint32_t m_unk0C;   // +0x0C
    int32_t  m_field10; // +0x10
    int32_t  m_field14; // +0x14
    int32_t  m_field18; // +0x18
    bool8_t  m_field1C; // +0x1C
    uint8_t  m_pad_1D[3];

    SplitScreenFlowState();
    virtual ~SplitScreenFlowState();
    virtual void Update() {}
    virtual void OnEnter() {}
    virtual void OnExit() {}
    virtual void OnCameraEvent(int32_t eventId, void *arg) {}
    SplitScreenFlowState *ScalarDeletingDtor(uint8_t flags);
};

struct FlowEventListenerNode;
typedef void (__thiscall *FlowEventListenerCallback)(FlowEventListenerNode *self, void *arg);

struct FlowEventListenerNode {
    FlowEventListenerNode    *m_next;
    FlowEventListenerNode    *m_prev;
    FlowEventListenerCallback m_callback;

    static FlowEventListenerNode g_Head;

    __forceinline void Unlink() {
        m_prev->m_next = m_next;
        m_next->m_prev = m_prev;
    }

    __forceinline void InsertBefore(FlowEventListenerNode *pos) {
        m_prev = pos->m_prev;
        m_next = pos;
        pos->m_prev->m_next = this;
        pos->m_prev = this;
    }

    __forceinline void InsertAfter(FlowEventListenerNode *pos) {
        m_prev = pos;
        m_next = pos->m_next;
        m_next->m_prev = this;
        m_prev->m_next = this;
    }
};

// =========================================================================
// ReplaySaveBufferPtr & TimeMgr
// =========================================================================

struct ReplaySaveBufferPtr {
    ReplaySaveBuffer *m_ptr;

    ReplaySaveBufferPtr() : m_ptr(NULL) {}
    ~ReplaySaveBufferPtr() {
        if (m_ptr != NULL) {
            m_ptr->Release();
        }
    }
};

class __declspec(align(8)) SimTask120Hz {
public:
    uint8_t       m_pad_00[0x20];
    volatile bool m_isPaused; // +0x20
    uint8_t       m_pad_21[0x0F];

    void Unregister();
    void SetSpeedScale(float scale);
};

class TimeMgr : public FlowStateBase {
public:
    void          *m_pauseFlowListener[2]; // +0x160
    SimTask120Hz   m_simTask;              // +0x168
    uint8_t        m_pad_198[0x08];        // +0x198..+0x19F (PC 1.04 0x007977C0: new(0x1A0))

    virtual ~TimeMgr();
    virtual void OnExit();
    void SetRate(float rate);
    TimeMgr *ScalarDeletingDtor(uint8_t flags);
};

// =========================================================================
// GameplayFlow
// =========================================================================

class GameplayFlow {
public:
    __declspec(noinline) bool IsControllerConnected(int32_t padIndex);
    bool CheckSplitScreenDisconnect();
};

// =========================================================================
// FmvFlowState
// =========================================================================

struct FmvIntrusiveNode {
    FmvIntrusiveNode *m_next;
    FmvIntrusiveNode *m_prev;
    void             *m_callback;

    ~FmvIntrusiveNode() {
        m_prev->m_next = m_next;
        m_next->m_prev = m_prev;
    }
};

class FmvOverlayBase {
public:
    FmvIntrusiveNode m_listenerA;       // +0x04 (+0x0C in FmvFlowState)
    FmvIntrusiveNode m_listenerB;       // +0x10 (+0x18 in FmvFlowState)
    FmvIntrusiveNode m_listenerC;       // +0x1C (+0x24 in FmvFlowState)
    float            m_viewportRect[4]; // +0x28 (+0x30 in FmvFlowState)

    virtual ~FmvOverlayBase() {}
    __forceinline float ReadViewportVolatile(int32_t idx) const {
        return *static_cast<const volatile float *>(&m_viewportRect[idx]);
    }
    void Render(void *renderCtx);
};

class FmvFlowState : public IActiveLifeBehaviour, public FmvOverlayBase {
public:
    int32_t  m_luaOnStartRef;      // +0x40
    int32_t  m_luaOnFinishRef;     // +0x44
    uint32_t m_unk48;              // +0x48
    uint32_t m_finishAudioEventId; // +0x4C
    bool8_t  m_field50;            // +0x50
    bool8_t  m_isPlaying;          // +0x51
    bool8_t  m_startCallbackFired; // +0x52
    uint8_t  m_pad_53[5];          // +0x53..+0x57 (PC 1.04 0x00798010: new(0x58))

    virtual ~FmvFlowState();
    void StopAndCleanup();
    virtual void OnEnter() {}
    virtual void OnExit() {}
    void OnExit(int32_t reason);
    virtual void Update();
    FmvFlowState *ScalarDeletingDtor(uint8_t flags);
};

// =========================================================================
// SplitScreenLobbyFlowState, OnlinePauseFlowState, OnlineConnectionFlowState
// =========================================================================

class SplitScreenLobbyFlowState : public IActiveLifeBehaviour {
public:
    void              (*m_callbackA)(); // +0x08
    void              (*m_callbackB)(); // +0x0C
    InputButtonWatcher  m_pauseBtnP1;   // +0x10
    InputButtonWatcher  m_pauseBtnP2;   // +0x18
    bool8_t             m_flag20;       // +0x20
    bool8_t             m_flag21;       // +0x21
    uint8_t             m_pad_22[2];

    SplitScreenLobbyFlowState();
    virtual void Update() {}
    virtual void OnEnter() {}
    virtual bool CanPause() { return false; }
    __declspec(noinline) bool IsControllerConnected(int32_t padIndex);
    bool CheckDisconnect();
    bool CheckPauseInput();
};

class OnlinePauseFlowState : public IActiveLifeBehaviour, public ICameraEffectListener {
public:
    InputButtonWatcher m_pauseBtn; // +0x0C

    OnlinePauseFlowState();
    virtual void Update();
    virtual void OnEnter() {}
    virtual void OnExit() {}
    virtual void OnCameraEvent(int32_t eventId, void *arg) {}
};

struct NetworkEventListenerNode {
    NetworkEventListenerNode *m_next;
    NetworkEventListenerNode *m_prev;
    void (*m_callback)();

    static NetworkEventListenerNode g_Head;

    __forceinline NetworkEventListenerNode(void (*cb)()) {
        m_callback = cb;
        m_prev = g_Head.m_prev;
        m_next = &g_Head;
        g_Head.m_prev->m_next = this;
        g_Head.m_prev = this;
    }
};

class OnlineConnectionFlowBase {
public:
    IFlowOwner              *m_flowOwner; // +0x04
    NetworkEventListenerNode m_node;      // +0x08

    __forceinline OnlineConnectionFlowBase()
        : m_node(&OnlineConnectionFlowState_OnNetworkEvent) {}
    virtual ~OnlineConnectionFlowBase() {}
};

class OnlineConnectionFlowState : public OnlineConnectionFlowBase {
public:
    int32_t  m_state;   // +0x14
    uint32_t m_field18; // +0x18
    bool8_t  m_flag1C;  // +0x1C
    uint8_t  m_pad_1D[3];

    __forceinline OnlineConnectionFlowState()
        : m_state(0)
        , m_field18(0)
        , m_flag1C(0) {}

    void CancelToFreedrive();
};

#define DSF_FLOW_STATES_TAIL_STATIC_ASSERT(cond, name) typedef char dsf_flow_states_tail_sa_##name[(cond) ? 1 : -1]
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(sizeof(InputButtonWatcher) == 0x8, InputButtonWatcher_size);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(InputButtonWatcher, m_slot) == 0, InputButtonWatcher_m_slot);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(InputButtonWatcher, m_wasPressed) == 0x4, InputButtonWatcher_m_wasPressed);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(MusicManager, m_subController) == 0x34, MusicManager_m_subController);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(GameSoundManager, m_pauseMapFlag0C) == 0xC, GameSoundManager_m_pauseMapFlag0C);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(sizeof(FrontendOverlaySubSystem) == 0x117B0, FrontendOverlaySubSystem_size);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(FrontendOverlaySubSystem, m_activeOverlayCount) == 0x117AC, FrontendOverlaySubSystem_m_activeOverlayCount);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(FrontendOverlayManager, m_sub) == 0x4, FrontendOverlayManager_m_sub);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(sizeof(MovieDrawParams) == 0x14, MovieDrawParams_size);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(MovieDrawParams, m_mode) == 0, MovieDrawParams_m_mode);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(MoviePlayer, m_shaderUid) == 0x18, MoviePlayer_m_shaderUid);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(MoviePlayer, m_isPreparing) == 0xA9, MoviePlayer_m_isPreparing);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(MoviePlayer, m_isPlaying) == 0xAA, MoviePlayer_m_isPlaying);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(MoviePlayer, m_completedNaturally) == 0xAC, MoviePlayer_m_completedNaturally);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(EvidenceBoardDatabase, m_boardCount) == 0x13C, EvidenceBoardDatabase_m_boardCount);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(EvidenceBoardDatabase, m_boards) == 0x14C, EvidenceBoardDatabase_m_boards);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(sizeof(EvidenceBoardFloatTween) == 0x20, EvidenceBoardFloatTween_size);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(EvidenceBoardFloatTween, m_active) == 0x1C, EvidenceBoardFloatTween_m_active);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(EvidenceBoardVec2Tween, m_active) == 0x28, EvidenceBoardVec2Tween_m_active);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(sizeof(EvidenceBoardDef) == 0x30, EvidenceBoardDef_size);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(EvidenceBoardDef, m_name) == 0, EvidenceBoardDef_m_name);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(sizeof(EvidenceBoardScene) == 0x2B00, EvidenceBoardScene_size);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(EvidenceBoardScene, m_boardDef) == 0, EvidenceBoardScene_m_boardDef);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(EvidenceBoardScene, m_activeAnimCount) == 0x1610, EvidenceBoardScene_m_activeAnimCount);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(EvidenceBoardScene, m_zoomTween) == 0x2A28, EvidenceBoardScene_m_zoomTween);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(EvidenceBoardScene, m_panTween) == 0x2A48, EvidenceBoardScene_m_panTween);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(sizeof(SplitScreenFlowState) == 0x20, SplitScreenFlowState_size);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(offsetof(SimTask120Hz, m_isPaused) == 0x20, SimTask120Hz_m_isPaused);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(sizeof(FmvOverlayBase) == 0x38, FmvOverlayBase_size);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(sizeof(SplitScreenLobbyFlowState) == 0x24, SplitScreenLobbyFlowState_size);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(sizeof(OnlineConnectionFlowState) == 0x20, OnlineConnectionFlowState_size);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(sizeof(PauseMenuFlowState) == 0x204, PauseMenuFlowState_size);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(sizeof(EvidenceBoardFlowState) == 0x2DE8, EvidenceBoardFlowState_size);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(sizeof(WorldMap3DRenderer) == 0x8E88, WorldMap3DRenderer_size);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(sizeof(PauseMapFlowState) == 0x8E98, PauseMapFlowState_size);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(sizeof(TimeMgr) == 0x1A0, TimeMgr_size);
DSF_FLOW_STATES_TAIL_STATIC_ASSERT(sizeof(FmvFlowState) == 0x58, FmvFlowState_size);
#undef DSF_FLOW_STATES_TAIL_STATIC_ASSERT

#endif // DSF_DECOMP_FLOW_STATES_TAIL_H
