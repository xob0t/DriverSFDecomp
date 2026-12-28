#ifndef DSF_DECOMP_FLOW_STATES_TAIL_H
#define DSF_DECOMP_FLOW_STATES_TAIL_H

#include "dsf_decomp.h"
#include "profile/InputControlSlot.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "common/GameWorldCoordinator.h"

// Forward declarations
class Engine;
class MenuController;
struct FlowStateMachine;
struct EvidenceBoardDef;
class EvidenceBoardDatabase;
class ReplaySystem;
struct ReplaySaveBuffer;
class MoviePlayer;
class CutsceneDirector;
class TimeMgr;

// =========================================================================
// External Globals & C Functions
// =========================================================================

extern Engine *g_Engine;
struct lua_State;
extern lua_State *g_lua_State;
extern EvidenceBoardDatabase *g_EvidenceBoardDb;
extern int32_t g_InvalidBoardIndex;
extern const char g_EmptyString[];
extern const char *g_ReplayLoadedFileFormat;
extern bool8_t g_SplitScreenMainMenuActive;
extern bool8_t g_SplitScreenSessionActive;

extern Engine * __cdecl Engine_GetSingleton();
extern uint32_t __cdecl Hash_ComputeCrc32DefaultSeed(const void *data, uint32_t length);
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
extern void __cdecl RenderStateStack_PushLayerB(uint8_t layer);
extern void __cdecl RenderStateStack_PopLayerB();

extern void __cdecl SplitScreenLobbyFlow_CallbackA();
extern void __cdecl SplitScreenLobbyFlow_CallbackB();
extern void __cdecl OnlineConnectionFlowState_OnNetworkEvent();

// =========================================================================
// Base Interfaces & Helpers
// =========================================================================

template <typename T>
struct ServiceSlotRef {
    T *ptr;
};

struct FlowStatePtrArg {
    void *ptr;
    FlowStatePtrArg(void *p) : ptr(p) {}
    FlowStatePtrArg(const FlowStatePtrArg &other) : ptr(other.ptr) {}
};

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
    virtual void OnChildTransition24() = 0;      // +0x24
    virtual void OnChildFinishExit28() = 0;      // +0x28
    virtual void ChangeSubState(int32_t id) = 0; // +0x2C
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
};

class ICameraEffectListener {
public:
    virtual ~ICameraEffectListener() {}
    virtual void OnCameraEvent() {}
};

struct FlowStateMachine {
    uint8_t m_data[0x158];

    void UnregisterStateService(int32_t slot);
    void ExitCurrentState();
};

class FlowStateBase : public IActiveLifeBehaviour {
public:
    FlowStateMachine m_fsm; // +0x08
};

struct WorldPauseGuard {
    uint8_t m_flags[5];

    WorldPauseGuard();
    ~WorldPauseGuard();
};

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
    virtual void RegisterListener(FlowStatePtrArg listener) = 0;                                // +0x08
    virtual void UnregisterListener(FlowStatePtrArg listener) = 0;                              // +0x0C
    virtual void BroadcastEvent(int32_t eventId, const char *arg, FlowStatePtrArg userdata) = 0; // +0x10
};

class AudioManager {
public:
    bool PauseAudio(uint32_t eventId);
    bool ResumeAudio(uint32_t eventId);
    uint32_t PostDefaultEvent(uint32_t eventId);
};

struct MusicSubController {
    void SetCutsceneDuck(int32_t enable);
};

class MusicManager {
public:
    uint8_t            m_pad_00[0x34];
    MusicSubController m_subController; // +0x34 (embedded)
};

class InputMgr {
public:
    uint32_t CheckControllerStatus(int32_t padIndex, int32_t *outStatus);
};

class SubtitleManager {
public:
    void SetPaused(bool paused);
};

class SpoolSystem {
public:
    void Update(int32_t flags);
};

class GameSoundManager {
public:
    uint8_t m_pad_00[0x0C];
    bool8_t m_pauseMapFlag0C; // +0x0C

    void SetSimTimeScale(float scale);
};

class FmvOverlayBase;

struct OverlayPtrArg {
    FmvOverlayBase *ptr;
    template <typename T>
    OverlayPtrArg(T *p) : ptr(p) {}
    OverlayPtrArg(const OverlayPtrArg &other) : ptr(other.ptr) {}
};

class OverlayRenderLayer {
public:
    void RemoveOverlay(OverlayPtrArg overlay);
};

class LoadingScreenManager {
public:
    void Deactivate();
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
    virtual void vslot9C() = 0;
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
    uint8_t m_pad_00[0xA9];
    bool8_t m_isPreparing;        // +0xA9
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

class CutsceneDirector {
public:
    void *m_activeScene; // +0x00

    ~CutsceneDirector();
};

class MenuController {
public:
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
    WorldPauseGuard m_pauseGuard; // +0x160

    virtual ~PauseMenuFlowState() {
        m_fsm.UnregisterStateService(0x3E);
        m_fsm.UnregisterStateService(0x3D);
        m_fsm.UnregisterStateService(0x3C);
    }

    PauseMenuFlowState *ScalarDeletingDestroy(uint8_t flags);
};

// =========================================================================
// EvidenceBoardFlowState & Sub-Objects
// =========================================================================

struct EvidenceBoardDef {
    uint8_t m_data[0x30];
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
    uint8_t                m_pad_2DE3;

    EvidenceBoardFlowState();
    virtual ~EvidenceBoardFlowState();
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
    uint8_t m_pad_04[0xFC]; // Partial 0x100-byte view including the vfptr.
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
// ReplaySystem & TimeMgr
// =========================================================================

struct ReplaySaveBuffer {
    int32_t m_refCount;
    void Release();
};

struct ReplaySaveBufferPtr {
    ReplaySaveBuffer *m_ptr;

    ReplaySaveBufferPtr() : m_ptr(NULL) {}
    ~ReplaySaveBufferPtr() {
        if (m_ptr != NULL) {
            m_ptr->Release();
        }
    }
};

class ReplaySystem {
public:
    ~ReplaySystem();
    void SetPlaybackSourceData(int32_t sourceType, ReplaySaveBufferPtr *bufInOut, const char *fileFormat);
    void SetLoadedFileSource();
    void SetDefaultMemorySource();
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

    virtual ~TimeMgr();
    void OnExit();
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
    uint8_t  m_pad_53;

    virtual ~FmvFlowState();
    void StopAndCleanup();
    void OnExit(int32_t reason);
    void Update();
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
    __declspec(noinline) bool IsControllerConnected(int32_t padIndex);
    bool CheckDisconnect();
    bool CheckPauseInput();
};

class OnlinePauseFlowState : public IActiveLifeBehaviour, public ICameraEffectListener {
public:
    InputButtonWatcher m_pauseBtn; // +0x0C

    OnlinePauseFlowState();
    void Update();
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

#endif // DSF_DECOMP_FLOW_STATES_TAIL_H
