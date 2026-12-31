#ifndef DSF_SPIKE_FRONTEND_SINGLEPLAYER_HUD_H
#define DSF_SPIKE_FRONTEND_SINGLEPLAYER_HUD_H

#include "ui/ProfileStatsDisplay.h"
#include "ui/CallbackTrackerList.h"
#include "common/SafeString.h"
#include <stddef.h>
#include <string.h>
#include <intrin.h>
#include "dsf_decomp.h"
#include "ui/HudUnlockItems.h"

// =========================================================================
// Forward Declarations & External Functions
// =========================================================================

class Engine;
class OnlineAccountService;
class GamerTagManager;
class FrontendOverlayManager;
class ErrorMessageManager;
class MmDkMenu;
class MmDkPage;
class MmDkCResText;
class MmDkIResBase;
class MenuController;
class MenuDescriptor;
class MenuScreen;
class SocialOverlayMenuController;
class ChallengeBrowserScreen;
class FrontEndMenuController;
class SingleplayerHUD;

extern Engine *g_Engine;
extern const char *g_FrontEnd_InitialPageName;
extern uint32_t g_FrontEnd_LastReturnPageHash;

extern Engine * __cdecl Engine_GetSingleton();
extern void * __cdecl GameAllocator_Allocate(size_t size);
extern void __cdecl GameAllocator_Free(void *ptr);
extern void __cdecl CallLuaFunction(const char *funcName, const char *sig, ...);
extern MenuController * __cdecl MenuRegistry_GetControllerById(uint32_t menuId);

// =========================================================================
// Engine & Subsystem Services
// =========================================================================

class OnlineAccountService {
public:
    int32_t GetLoginState();
};

#include "common/GamerTagManager.h"

class ErrorMessageManager {
public:
    uint32_t m_firstPrioritySlotWord; // +0x00
    void AbortAllExceptPriority1();
};

class FrontendOverlayManager {
public:
    void               *m_vftable;             // +0x00
    ErrorMessageManager m_errorMessageManager; // +0x04
};

class Engine {
public:
    uint8_t                 _pad_000[0x5B4];
    OnlineAccountService   *m_onlineAccountService;   // +0x5B4
    uint8_t                 _pad_5B8[0x160];
    GamerTagManager * volatile m_gamerTagManager;     // +0x718
    FrontendOverlayManager *m_frontendOverlayManager; // +0x71C

    static __forceinline Engine *Get() {
        if (g_Engine == 0) {
            g_Engine = Engine_GetSingleton();
        }
        return g_Engine;
    }
};

// =========================================================================
// MmDk Interfaces, Render Params & Render Job
// =========================================================================

struct MeshPageBinding {
    uint32_t name;
    uint32_t parameter;
    MenuScreen *screen;
};

class GameResMesh3D {
public:
    uint8_t m_pad_00[0x54];
    MeshPageBinding m_bindings[1];

    int32_t RegisterPageBinding(uint32_t arg1, uint32_t arg2, MenuScreen *screen);
};


struct MmDkResourceEntry {
    uint8_t        _pad_00[0x1C];
    GameResMesh3D *m_resource; // +0x1C
};

class MmDkObject {
public:
    virtual void VSlot00(); // +0x00
    virtual void VSlot01(); // +0x04
    virtual void VSlot02(); // +0x08
    virtual void VSlot03(); // +0x0C
    virtual void VSlot04(); // +0x10
    virtual void VSlot05(); // +0x14
    virtual void VSlot06(); // +0x18
    virtual void VSlot07(); // +0x1C
    virtual void VSlot08(); // +0x20
    virtual void VSlot09(); // +0x24
    virtual void VSlot10(); // +0x28
    virtual void VSlot11(); // +0x2C
    virtual void VSlot12(); // +0x30
    virtual void VSlot13(); // +0x34
    virtual void VSlot14(); // +0x38
    virtual void VSlot15(); // +0x3C
    virtual void VSlot16(); // +0x40
    virtual void VSlot17(); // +0x44
    virtual void VSlot18(); // +0x48
    virtual void VSlot19(); // +0x4C
    virtual void VSlot20(); // +0x50
    virtual void VSlot21(); // +0x54
    virtual void VSlot22(); // +0x58
    virtual void VSlot23(); // +0x5C
    virtual void VSlot24(); // +0x60
    virtual void VSlot25(); // +0x64
    virtual void VSlot26(); // +0x68
    virtual void VSlot27(); // +0x6C
    virtual void VSlot28(); // +0x70
    virtual void VSlot29(); // +0x74
    virtual void VSlot30(); // +0x78
    virtual void VSlot31(); // +0x7C
    virtual void VSlot32(); // +0x80
    virtual void VSlot33(); // +0x84
    virtual void VSlot34(); // +0x88
    virtual void VSlot35(); // +0x8C
    virtual MmDkResourceEntry *GetResourceEntry(int32_t resType); // +0x90 (slot 36)
};

class MmDkPage : public MmDkObject {
public:
    MmDkObject *FindObject(const char *objectName, int32_t flags);
};

class MmDkMenu {
public:
    void **m_vftable; // +0x00
    uint8_t m_pad04[0x1B4];
    MmDkPage *m_activePage;
    MmDkPage *m_nextPage;
    uint8_t m_pad1C0[0x90];
    int32_t m_transition;

    MmDkPage *GetTransitionPage() const;
    MmDkPage *FindPage(const char *pageName);
    void *GetMainContext();
    void GotoPage(const char *pageName);
    void Render(void *renderContext);
};


struct ShiftSectorStateSentinelDword {
    uint32_t m_value; // +0x00

    ShiftSectorStateSentinelDword();
};

struct MmDkRenderParams {
    float    m_f00; // +0x00
    float    m_f04; // +0x04
    float    m_f08; // +0x08
    float    m_f0C; // +0x0C
    float    m_f10; // +0x10
    uint32_t m_u14; // +0x14
    uint32_t m_u18; // +0x18
    uint32_t m_u1C; // +0x1C
    uint32_t m_u20; // +0x20

    MmDkRenderParams(float a0, float a1, float a2, float a3, float a4,
                     uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8);
};

struct MmDkThreadRenderState {
    uint8_t          _pad_000[0xDC];
    uint32_t         m_fieldDC;   // +0xDC
    uint8_t          _pad_0E0[0x400];
    uint32_t         m_field4E0;  // +0x4E0
    MmDkRenderParams m_params;    // +0x4E4..+0x507
    uint8_t          _pad_508[0x0C];

    MmDkThreadRenderState()
        : m_fieldDC(0)
        , m_field4E0(0)
        , m_params(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0)
    {}
};

class MmDkRenderThreadSetup {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void BindToCurrentThread(); // +0x08 (slot 2)
};

class ThreadAffinityGuard {
public:
    bool8_t IsCurrentThread();
};

struct MenuRenderJob {
    MmDkMenu              *m_menus[32];          // +0x000
    void                  *m_renderContexts[32]; // +0x080
    MmDkRenderThreadSetup *m_renderSetup;        // +0x100
    int32_t                m_count;              // +0x104
    ThreadAffinityGuard    m_affinityGuard;      // +0x108
};

extern __declspec(thread) uint32_t g_TlsPad0;
extern __declspec(thread) uint32_t g_TlsPad1;
extern __declspec(thread) uint32_t g_TlsPad2;
extern __declspec(thread) ShiftSectorStateSentinelDword *g_TlsMmDkSentinel;
extern __declspec(thread) MmDkThreadRenderState *g_TlsMmDkRenderState;

void __stdcall MenuRenderJob_Execute(MenuRenderJob *job);

// =========================================================================
// MenuScreen, MenuDescriptor, MenuController
// =========================================================================

class MenuScreen {
public:
    MenuController *m_menuController; // +0x04
    MmDkPage       *m_mmdkPage;       // +0x08
    const char     *m_pageName;       // +0x0C (PC 1.04 0x006CC9F0 / 0x006FC9E5: base sizeof == 0x10)

    MenuScreen(MenuController *controller, const char *pageName);

    virtual void VSlot00(); // +0x00
    virtual void VSlot01(); // +0x04
    virtual void VSlot02(); // +0x08
    virtual void OnEvent2(uint32_t argA, uint32_t argB) {} // +0x0C
    virtual void VSlot04(); // +0x10
    virtual void VSlot05(); // +0x14
    virtual void VSlot06(); // +0x18
    virtual void Update() {} // +0x1C
    virtual void OnWidgetEvent4(uint32_t a1, uint32_t a2, uint32_t a4, uint32_t a5); // +0x20 (slot 8)
    virtual void OnWidgetEvent5(uint32_t a1, uint32_t a2, uint32_t a4, uint32_t a5); // +0x24 (slot 9)
    virtual void OnWidgetEvent0(uint32_t a1, uint32_t a2, uint32_t a4, uint32_t a5); // +0x28 (slot 10)
    virtual void OnWidgetEvent1(uint32_t a1, uint32_t a2, uint32_t a4, uint32_t a5); // +0x2C (slot 11)

    void DispatchWidgetEvent(uint32_t a1, uint32_t a2, uint32_t eventKind, uint32_t a4, uint32_t a5);
    MmDkMenu *GetMenu() const;
    int32_t BindWidgetCallback(const char *objectName, uint32_t arg2, uint32_t arg3);
};

class ChallengeBrowserScreen : public MenuScreen {
public:
    void RefreshCategoryCounts();
    void RefreshItemList();
};

class MenuScreenDescriptor;

class MenuScreenListProvider {
public:
    virtual void VSlot00();                   // +0x00
    virtual void VSlot01();                   // +0x04
    virtual void Release();                   // +0x08 (slot 2)
    virtual void VSlot03();                   // +0x0C (slot 3)
    virtual MenuScreenDescriptor *GetFirst(); // +0x10 (slot 4)
};

class MenuDescriptor : public MenuScreenListProvider {
public:
    uint32_t        m_menuId;       // +0x04
    char            m_menuName[32]; // +0x08..+0x27
    MenuController *m_controller;   // +0x28

    virtual void VSlot00(); // +0x00
    virtual void VSlot01(); // +0x04
    virtual void VSlot02(); // +0x08
    virtual MenuController *GetController(); // +0x0C (slot 3)
};

class FrontEndMenuDescriptor : public MenuDescriptor {
public:
    virtual MenuController *GetController();
};

class MenuController {
public:
    void     *m_binaryDataPtr;     // +0x04
    MmDkMenu *m_mmdkMenu;          // +0x08
    int32_t   m_menuId;            // +0x0C
    void     *m_screenListProvider;// +0x10
    void     *m_callbackTable;     // +0x14
    uint32_t  m_field18;           // +0x18
    bool8_t   m_isLoaded;          // +0x1C
    bool8_t   m_isActive;          // +0x1D
    uint8_t   m_pad1E;             // +0x1E
    bool8_t   m_wantsInputEnabled; // +0x1F
    int32_t   m_screenCount;       // +0x20
    uint16_t  m_buttonStateP1[2];  // +0x24
    uint16_t  m_buttonStateP2[2];  // +0x28
    uint8_t   m_inputBufferIndex;  // +0x2C
    uint8_t   m_inputFlags;        // +0x2D
    uint8_t   _pad_2E[0x02];       // sizeof = 0x30

    MenuController(MenuScreenListProvider *provider, int32_t menuId);

    virtual void ResetState();                                       // +0x00 (slot 0)
    virtual void UpdateImpl(uint32_t timeMs, bool8_t useOverlayMgr) {} // +0x04
    virtual void VSlot02();                                          // +0x08
    virtual void OnMenuLoaded();                                     // +0x0C
    virtual void OnEnterGameplay();                                  // +0x10
    virtual ~MenuController();                                       // +0x14 (slot 5)
    virtual void SetVarInt(const char *name, int32_t value);         // +0x18 (slot 6)
    virtual int32_t SetVarFloat(const char *name, float value) { return 0; }               // +0x1C
    virtual int32_t GetVarInt(const char *name, int32_t *outValue) { return 0; }           // +0x20
    virtual int32_t GetVarFloat(const char *name, float *outValue) { return 0; }           // +0x24
    virtual int32_t SetTextWidgetWideText(const char *name, const uint16_t *s) { return 0; } // +0x28
    virtual void SetTextWidgetText(const char *name, const char *s) {}                       // +0x2C (slot 11)

    MmDkMenu *GetMmDkMenuOrdered() const {
        return *static_cast<MmDkMenu * const volatile *>(&m_mmdkMenu);
    }

    MenuScreen *FindScreen(const char *name);
    MmDkCResText *FindTextResource(const char *textResName) const;
    void SetTextWideString(const char *textResName, const uint16_t *wideText);
    void SetTextString(const char *textResName, const char *text);
    void *FindList(const char *listName, MmDkPage *page);
    void SetObjectPosX(MmDkObject *obj, float x);
    void SetObjectPosY(MmDkObject *obj, float y);
};

class SocialOverlayMenuController : public MenuController {
public:
    void SetFromSPorMP(int32_t mode);
};

// =========================================================================
// FrontEndMenuController Sub-objects & Class
// =========================================================================

struct FrontEndMenuVars {
    int32_t *m_var00;            // +0x00
    int32_t *Multiplayer_on;     // +0x04
    int32_t *Splitscreen_on;     // +0x08
    int32_t *Continue_on;        // +0x0C
    int32_t *Newgame_on;         // +0x10
    int32_t *Devmenu_on;         // +0x14
    int32_t *prevPageMenuIndex;  // +0x18
    int32_t *noSavedData;        // +0x1C
    int32_t *optionsExited;      // +0x20
    int32_t *Uplay_on;           // +0x24
    int32_t *Uniquekey_on;       // +0x28
    int32_t *L_iScroll_Text;     // +0x2C
    int32_t *L_iScroll_Text_Max; // +0x30
    int32_t *L_iScroll_State;    // +0x34
    int32_t *L_iScroll_Wait;     // +0x38
    int32_t *L_iScroll_Complete; // +0x3C
    int32_t *PC_OfflineMode;     // +0x40

    FrontEndMenuVars()
        : m_var00(0)
        , Multiplayer_on(0)
        , Splitscreen_on(0)
        , Continue_on(0)
        , Newgame_on(0)
        , Devmenu_on(0)
        , prevPageMenuIndex(0)
        , noSavedData(0)
        , optionsExited(0)
        , Uplay_on(0)
        , Uniquekey_on(0)
        , L_iScroll_Complete(0)
        , PC_OfflineMode(0)
    {}

    void Bind(MmDkMenu *menu);
};



struct MenuBackgroundMovie {
    uint8_t _pad_000[0x438];

    MenuBackgroundMovie();
    ~MenuBackgroundMovie();
    void Play();
    void Stop();
    void Draw(void *renderCtx);
};

class FrontEndMenuController : public MenuController {
public:
    FrontEndMenuVars    m_menuVars;            // +0x0030..+0x0073
    void               *m_field74;             // +0x0074
    ProfileStatsDisplay m_profileStatsDisplay; // +0x0078..+0x0CF3
    CallbackTrackerList m_callbackTrackerList; // +0x0CF4..+0x0D37
    uint32_t            m_fieldD38;            // +0x0D38
    bool8_t             m_fieldD3C;            // +0x0D3C
    bool8_t             m_fieldD3D;            // +0x0D3D
    bool8_t             m_fieldD3E;            // +0x0D3E
    uint8_t             _pad_D3F;              // +0x0D3F
    uint32_t            m_fieldD40;            // +0x0D40
    int32_t             m_newsTickerIndex;     // +0x0D44
    bool8_t             m_newsTickerStarted;   // +0x0D48
    bool8_t             m_newsTickerEnabled;   // +0x0D49
    uint8_t             _pad_D4A[0x02];        // +0x0D4A
    MenuBackgroundMovie m_bgMovie;             // +0x0D4C..+0x1183
    bool8_t             m_bgMovieActive;       // +0x1184
    uint8_t             _pad_1185[0x03];       // sizeof = 0x1188

    FrontEndMenuController(MenuDescriptor *descriptor);

    virtual void ResetState();
    virtual void UpdateImpl(uint32_t timeMs, bool8_t useOverlayMgr) {}
    virtual void VSlot02() {}

    void DisableNewsTicker();
    void ClearAndEnableNewsTicker();
    void StartBackgroundMovie();
    void StopBackgroundMovie();
    void DrawBackgroundMovie(void *renderCtx);
    virtual void OnMenuLoaded();
    void ReturnToPressStart();
    virtual void OnEnterGameplay();
    void OnReturnFromGameplay();
    void OnEnterExtrasOrStats();
    FrontEndMenuController *ScalarDeletingDtor(uint8_t flags);

    void RestoreBrowserVars();
    void SaveBrowserStateBeforeGame();
    void ReturnToMainMenu();
    void RefreshAchievementsPage();

    static void __cdecl RefreshChallengeSelectScreen();

    void *operator new(size_t size) {
        return GameAllocator_Allocate(size);
    }
};

// =========================================================================
// HudMenuVars
// =========================================================================

#include "ui/HudMenuVars.h"

// =========================================================================
// SingleplayerHUD Sub-objects & Class
// =========================================================================

#include "ui/ZapVehiclePreviewInfo.h"

struct WorldNumericMarkerEntry {
    Mat44f   m_transform; // +0x00..+0x3F
    uint32_t m_value;     // +0x40
};

struct FocusButtonRect {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    uint32_t m_d;
};

struct HudDareEntry {
    HudDareEntry *m_hashNext;  // +0x00
    uint32_t      m_field04;   // +0x04
    uint32_t      m_id;        // +0x08
    uint8_t       _pad_0C[0x20];
    int32_t       m_slotIndex; // +0x2C
    float         m_progress;  // +0x30
};

struct HudDareIter {
    HudDareEntry *m_node;
    HudDareIter(HudDareEntry *node) : m_node(node) {}
};

struct HudDareSlot {
    uint32_t  m_field00;     // +0x00
    uint32_t  m_field04;     // +0x04
    uint32_t  m_field08;     // +0x08
    int32_t  *m_progressVar; // +0x0C
    int32_t  *m_stateVar;    // +0x10
    uint32_t  m_field14;     // +0x14 (sizeof = 0x18)
};

struct HudCreditEntry {
    HudCreditEntry *m_hashNext;  // +0x00
    HudCreditEntry *m_listNext;  // +0x04
    uint32_t        m_id;        // +0x08
    uint8_t         _pad_0C[0x10];
    int32_t         m_slotIndex; // +0x1C
};

struct HudCreditLineSlot {
    uint32_t  m_field00;    // +0x00
    uint32_t  m_field04;    // +0x04
    int32_t  *m_visibleVar; // +0x08
    uint32_t  m_field0C;    // +0x0C
    uint32_t  m_field10;    // +0x10 (sizeof = 0x14)
};

struct HudCreditHashTable {
    HudCreditEntry *m_buckets[11]; // +0x00..+0x2B
    HudCreditEntry *m_listHead;    // +0x2C (sizeof = 0x30)

    void Clear(HudCreditHashTable *self) {
        if (self != 0) {
            memset(self, 0, sizeof(HudCreditHashTable));
        }
    }
};

class SingleplayerHUD : public MenuController {
public:
    HudMenuVars             m_menuVars;                  // +0x0030..+0x0097
    uint8_t                 _pad_098[0x20];              // +0x0098..+0x00B7
    uint32_t                m_maxVisibleDares;           // +0x00B8
    ZapVehiclePreviewInfo   m_zapVehiclePreviewSlots[2]; // +0x00BC..+0x00E3
    uint32_t                m_lastPreviewModelId[2];     // +0x00E4..+0x00EB
    uint32_t                m_fieldEC;                   // +0x00EC
    MmDkObject             *m_helicopterCursorObj;       // +0x00F0
    uint8_t                 _pad_0F4[0x3C];              // +0x00F4..+0x012F
    bool8_t                 m_ssZapStatsVisible[2];      // +0x0130..+0x0131
    bool8_t                 m_zapStatsSuppressed;        // +0x0132
    uint8_t                 _pad_133;                    // +0x0133
    void                   *m_dareListPos6Obj;           // +0x0134
    WorldNumericMarkerEntry m_worldNumericMarkers[10];   // +0x0138..+0x03DF
    int32_t                 m_worldNumericMarkerCount;   // +0x03E0
    uint8_t                 _pad_3E4[0x44];              // +0x03E4..+0x0427
    uint32_t                m_focusButtonIndex;          // +0x0428
    uint32_t                m_focusButtonCount;          // +0x042C
    char                    m_focusButtonLabels[10][64]; // +0x0430..+0x06AF
    FocusButtonRect         m_focusButtonRects[10];      // +0x06B0..+0x074F
    uint32_t                m_focusButtonStates[10];     // +0x0750..+0x0777
    MmDkCResText           *m_focusButtonTextObj;        // +0x0778
    uint8_t                 _pad_77C[0x6C];              // +0x077C..+0x07E7
    MmDkPage               *m_masterPage;                // +0x07E8
    uint8_t                 _pad_7EC[0x174];             // +0x07EC..+0x095F
    HudDareEntry           *m_dareBuckets[5];            // +0x0960..+0x0973
    uint8_t                 _pad_974[0x08];              // +0x0974..+0x097B
    HudDareSlot             m_dareSlots[6];              // +0x097C..+0x0A0B
    uint32_t                m_fieldA0C;                  // +0x0A0C
    uint32_t                m_nextDareId;                // +0x0A10
    void                   *m_creditPoolHead;            // +0x0A14
    uint32_t                m_creditPoolCount1;          // +0x0A18
    uint32_t                m_creditPoolCount2;          // +0x0A1C
    uint8_t                 m_creditPoolStorage[0x208];  // +0x0A20..+0x0C27
    HudCreditHashTable      m_creditHashTable;           // +0x0C28..+0x0C57
    uint32_t                m_fieldC58;                  // +0x0C58
    HudCreditLineSlot       m_creditLineSlots[6];        // +0x0C5C..+0x0CD3
    uint32_t                m_fieldCD4;                  // +0x0CD4
    uint32_t                m_nextCreditId;              // +0x0CD8
    float                   m_creditsAnimDelaySec;       // +0x0CDC
    float                   m_creditsAnimTransferSec;    // +0x0CE0
    float                   m_creditsBankHideDelaySec;   // +0x0CE4
    float                   m_creditsTimer;              // +0x0CE8
    bool8_t                 m_fieldCEC;                  // +0x0CEC
    uint8_t                 _pad_CED[0x03];              // +0x0CED..+0x0CEF
    void                   *m_creditsBankTextObj;        // +0x0CF0
    int32_t                 m_displayedCreditsBank;      // +0x0CF4
    int32_t                 m_activeCreditLineCount;     // +0x0CF8
    bool8_t                 m_creditsTransferActive;     // +0x0CFC
    bool8_t                 m_creditsDisplayEnabled;     // +0x0CFD
    uint8_t                 _pad_CFE[0x02];              // +0x0CFE..+0x0CFF
    int32_t                *m_varUnlocksDisplay;         // +0x0D00
    int32_t                *m_varUnlocksDisplayStopped;  // +0x0D04
    int32_t              *m_varUnlockProgressType;       // +0x0D08
    uint32_t              _pad_0D0C;                     // +0x0D0C
    int32_t              *m_varUnlockProgressState;      // +0x0D10
    uint8_t               _pad_0D14[0x00C];              // +0x0D14..+0x0D1F
    MmDkCResText         *m_unlockProgressCurrentText;   // +0x0D20
    MmDkCResText         *m_unlockProgressTargetText;    // +0x0D24
    MmDkCResText         *m_unlockProgressSlashText;     // +0x0D28
    void                 *m_unlocksImageSprite;          // +0x0D2C
    uint8_t               m_flagD30;                     // +0x0D30
    bool8_t               m_unlockTextureSpoolPending;   // +0x0D31
    uint8_t               _pad_0D32[0x006];              // +0x0D32..+0x0D37
    uint64_t              m_pendingUnlockTextureUid;     // +0x0D38
    HudUnlockItemList     m_unlockItemList;              // +0x0D40..+0x0E93
    HudUnlockBatchList    m_unlockBatchList;             // +0x0E94..+0x146F
    HudUnlockProgressList m_unlockProgressList;          // +0x1470..+0x15AF

    virtual void SetTextWidgetText(const char *name, const char *s);

    virtual void OnMenuLoaded();
    void ResetZapVehiclePreview(int32_t playerIndex);
    void SetZapStatsSuppressed(bool8_t suppressed);
    uint32_t GetMaxVisibleDares() const;
    void SetMusicArtist(char *text);
    void SetMusicTrack(char *text);
    void ShowMusicPlayerBanner();
    void AddFocusButtonPrompt(uint32_t index, const char *text, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
    void AdvanceFocusButtonIndex();
    void ClearFocusButtons();
    void SetFocusButtonIndex(uint32_t index);
    void QueueWorldNumericMarker(Mat44f transform, uint32_t value);
    void SetHeliCursorPos(Vec4f pos);
    bool IsGoogleMapVisible() const;
    void SetGoogleMapVisible(bool visible);
    void SetMaxVisibleDares(uint32_t maxVisible);
    void SetCreditsDisplayEnabled(bool enabled);
    void SetDareProgress(uint32_t dareId, float progress);
    uint32_t AllocDareId();
    void ClearCreditsQueue();
    uint32_t AllocCreditEntryId();

    __forceinline HudDareIter FindDareIter(uint32_t dareId) const {
        HudDareEntry *entry = m_dareBuckets[dareId % 5u];
        while (entry != 0) {
            if (entry->m_id == dareId) {
                break;
            }
            entry = entry->m_hashNext;
        }
        return HudDareIter(entry);
    }

    __forceinline HudDareEntry *FindDare(uint32_t dareId) const {
        HudDareEntry *entry = m_dareBuckets[dareId % 5u];
        while (entry != 0) {
            if (entry->m_id == dareId) {
                return entry;
            }
            entry = entry->m_hashNext;
        }
        return 0;
    }

    __forceinline HudCreditEntry *FindCreditEntry(uint32_t creditId) const {
        HudCreditEntry *entry = m_creditHashTable.m_buckets[creditId % 11u];
        while (entry != 0) {
            if (entry->m_id == creditId) {
                return entry;
            }
            entry = entry->m_hashNext;
        }
        return 0;
    }
};

// GetOrCreateSingleplayerHUD (0x006D2A00) allocates 0x15B0 bytes.
#define SP_HUD_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
SP_HUD_STATIC_ASSERT(sizeof(SingleplayerHUD) == 0x15B0, assert_sp_hud_size);
SP_HUD_STATIC_ASSERT(__alignof(SingleplayerHUD) == 8, assert_sp_hud_alignment);
#undef SP_HUD_STATIC_ASSERT

#define DSF_FE_SP_HUD_STATIC_ASSERT(cond, name) typedef char dsf_fe_sp_hud_sa_##name[(cond) ? 1 : -1]
DSF_FE_SP_HUD_STATIC_ASSERT(sizeof(MenuController) == 0x30, MenuController_size);
DSF_FE_SP_HUD_STATIC_ASSERT(sizeof(FrontEndMenuVars) == 0x44, FrontEndMenuVars_size);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(FrontEndMenuVars, Multiplayer_on) == 4, FrontEndMenuVars_Multiplayer_on);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(FrontEndMenuVars, PC_OfflineMode) == 0x40, FrontEndMenuVars_PC_OfflineMode);
DSF_FE_SP_HUD_STATIC_ASSERT(sizeof(ProfileStatsDisplay) == 0xC7C, ProfileStatsDisplay_size);
DSF_FE_SP_HUD_STATIC_ASSERT(sizeof(MenuBackgroundMovie) == 0x438, MenuBackgroundMovie_size);
DSF_FE_SP_HUD_STATIC_ASSERT(sizeof(ZapVehiclePreviewInfo) == 0x14, ZapVehiclePreviewInfo_size);
DSF_FE_SP_HUD_STATIC_ASSERT(sizeof(WorldNumericMarkerEntry) == 0x44, WorldNumericMarkerEntry_size);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(WorldNumericMarkerEntry, m_transform) == 0, WorldNumericMarkerEntry_m_transform);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(WorldNumericMarkerEntry, m_value) == 0x40, WorldNumericMarkerEntry_m_value);
DSF_FE_SP_HUD_STATIC_ASSERT(sizeof(HudDareSlot) == 0x18, HudDareSlot_size);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudDareSlot, m_progressVar) == 12, HudDareSlot_m_progressVar);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudDareSlot, m_stateVar) == 0x10, HudDareSlot_m_stateVar);
DSF_FE_SP_HUD_STATIC_ASSERT(sizeof(HudCreditLineSlot) == 0x14, HudCreditLineSlot_size);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudCreditLineSlot, m_visibleVar) == 8, HudCreditLineSlot_m_visibleVar);
DSF_FE_SP_HUD_STATIC_ASSERT(sizeof(HudCreditHashTable) == 0x30, HudCreditHashTable_size);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudCreditHashTable, m_buckets) == 0, HudCreditHashTable_m_buckets);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudCreditHashTable, m_listHead) == 0x2C, HudCreditHashTable_m_listHead);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(Engine, m_onlineAccountService) == 0x5B4, Engine_m_onlineAccountService);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(Engine, m_gamerTagManager) == 0x718, Engine_m_gamerTagManager);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(Engine, m_frontendOverlayManager) == 0x71C, Engine_m_frontendOverlayManager);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MmDkResourceEntry, m_resource) == 0x1C, MmDkResourceEntry_m_resource);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MmDkRenderParams, m_f00) == 0, MmDkRenderParams_m_f00);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MmDkRenderParams, m_f04) == 0x4, MmDkRenderParams_m_f04);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MmDkRenderParams, m_f08) == 0x8, MmDkRenderParams_m_f08);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MmDkRenderParams, m_f0C) == 0xC, MmDkRenderParams_m_f0C);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MmDkRenderParams, m_f10) == 0x10, MmDkRenderParams_m_f10);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MmDkRenderParams, m_u14) == 0x14, MmDkRenderParams_m_u14);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MmDkRenderParams, m_u18) == 0x18, MmDkRenderParams_m_u18);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MmDkRenderParams, m_u1C) == 0x1C, MmDkRenderParams_m_u1C);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MmDkRenderParams, m_u20) == 0x20, MmDkRenderParams_m_u20);
DSF_FE_SP_HUD_STATIC_ASSERT(sizeof(MmDkThreadRenderState) == 0x514, MmDkThreadRenderState_size);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MmDkThreadRenderState, m_fieldDC) == 0xDC, MmDkThreadRenderState_m_fieldDC);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MmDkThreadRenderState, m_field4E0) == 0x4E0, MmDkThreadRenderState_m_field4E0);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MmDkThreadRenderState, m_params) == 0x4E4, MmDkThreadRenderState_m_params);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MenuRenderJob, m_menus) == 0, MenuRenderJob_m_menus);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MenuRenderJob, m_renderContexts) == 0x80, MenuRenderJob_m_renderContexts);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MenuRenderJob, m_renderSetup) == 0x100, MenuRenderJob_m_renderSetup);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MenuRenderJob, m_count) == 0x104, MenuRenderJob_m_count);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MenuRenderJob, m_affinityGuard) == 0x108, MenuRenderJob_m_affinityGuard);
DSF_FE_SP_HUD_STATIC_ASSERT(sizeof(MenuDescriptor) == 0x2C, MenuDescriptor_size);
DSF_FE_SP_HUD_STATIC_ASSERT(sizeof(FrontEndMenuController) == 0x1188, FrontEndMenuController_size);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudMenuVars, iCarSpeed) == 0, HudMenuVars_iCarSpeed);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudMenuVars, iCarSpeed_p2) == 0x4, HudMenuVars_iCarSpeed_p2);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudMenuVars, iCar_Damage) == 0x8, HudMenuVars_iCar_Damage);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudMenuVars, iSpeedometer_Km) == 0xC, HudMenuVars_iSpeedometer_Km);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudMenuVars, L_iMinimap_Display) == 0x10, HudMenuVars_L_iMinimap_Display);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudMenuVars, iCredits_Bank) == 0x2C, HudMenuVars_iCredits_Bank);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudMenuVars, iSS_zap_stats_show) == 0x3C, HudMenuVars_iSS_zap_stats_show);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudMenuVars, iSS_zap_blocked) == 0x4C, HudMenuVars_iSS_zap_blocked);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudMenuVars, PC_OfflineMode) == 0x60, HudMenuVars_PC_OfflineMode);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudMenuVars, m_flags64) == 0x64, HudMenuVars_m_flags64);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudDareEntry, m_hashNext) == 0, HudDareEntry_m_hashNext);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudDareEntry, m_id) == 0x8, HudDareEntry_m_id);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudDareEntry, m_slotIndex) == 0x2C, HudDareEntry_m_slotIndex);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudDareEntry, m_progress) == 0x30, HudDareEntry_m_progress);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudCreditEntry, m_hashNext) == 0, HudCreditEntry_m_hashNext);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudCreditEntry, m_listNext) == 0x4, HudCreditEntry_m_listNext);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudCreditEntry, m_id) == 0x8, HudCreditEntry_m_id);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(HudCreditEntry, m_slotIndex) == 0x1C, HudCreditEntry_m_slotIndex);
DSF_FE_SP_HUD_STATIC_ASSERT(sizeof(MenuScreen) == 0x10, MenuScreen_size);
DSF_FE_SP_HUD_STATIC_ASSERT(sizeof(MeshPageBinding) == 12, mesh_binding_stride);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(GameResMesh3D, m_bindings) == 0x54, mesh_binding_offset);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MmDkMenu, m_activePage) == 0x1B8, menu_active_page);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MmDkMenu, m_nextPage) == 0x1BC, menu_next_page);
DSF_FE_SP_HUD_STATIC_ASSERT(offsetof(MmDkMenu, m_transition) == 0x250, menu_transition);
#undef DSF_FE_SP_HUD_STATIC_ASSERT

DSF_LAYOUT_ASSERT(offsetof(SingleplayerHUD, m_flagD30) == 0xD30, SingleplayerHUD_m_flagD30);
DSF_LAYOUT_ASSERT(offsetof(MenuController, m_isActive) == 0x1D, MenuController_m_isActive);

#endif // DSF_SPIKE_FRONTEND_SINGLEPLAYER_HUD_H
