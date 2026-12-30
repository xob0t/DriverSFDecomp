#ifndef DSF_SPIKE_MULTIPLAYER_ONLINE_HUD_H
#define DSF_SPIKE_MULTIPLAYER_ONLINE_HUD_H

#include "ui/UiTextCopy.h"
#include <stddef.h>
#include <stdarg.h>
#include <string.h>
#include <new>
#include <intrin.h>
#include "common/dsf_base.h"
#include "common/LocalPlayerCountService.h"
#include "network/PartyBusManager.h"
#include "ui/FrontendOverlayManager.h"
#include "ui/MenuScreen.h"
#include "ui/TextureSlot.h"

#pragma intrinsic(strlen)

// =========================================================================
// Helper Macros
// =========================================================================

#define DSF_VSLOT_PAD_4(p) \
    virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3()
#define DSF_VSLOT_PAD_16(p) \
    DSF_VSLOT_PAD_4(p##_a); DSF_VSLOT_PAD_4(p##_b); DSF_VSLOT_PAD_4(p##_c); DSF_VSLOT_PAD_4(p##_d)

// =========================================================================
// Forward Declarations & External Functions
// =========================================================================

class Engine;
class OnlineIconSpooler;
class SplitScreenManager;
class NetworkClock;
class ZapController;
class GamerTagManager;
class PlayerGamePlay;
class MinimapManager;
class MinimapMarkerManager;
class OnlineNameplateManager;
class RenderTarget;

class MmDkIResBase;
class MmDkCResSprite;
class MmDkResourceManager;
class MmDkObject;
class MmDkAnimation;
class MmDkPage;
class MmDkMenu;

class MenuDescriptor;
class LobbyPlayerOptionsScreen;
class OnlinePlayerListScreen;
class MenuController;
class OnlineMenuController;
class MultiplayerHUD;

extern Engine *g_Engine;
extern const char *g_VoiceChatOutroPrefix;
extern uint32_t g_MmDk_RuntimeContext;

extern Engine * __cdecl Engine_GetSingleton();
extern void * __cdecl GameAllocator_Allocate(size_t size);
extern int32_t __cdecl Game_Snprintf(char *dst, uint32_t dstCap, const char *fmt, ...);
extern MenuController * __cdecl MenuRegistry_GetControllerByName(const char *name);
#include "ui/UiTextFormat.h"

// =========================================================================
// Engine Subsystems
// =========================================================================

#include "common/ServiceSlotRef.h"

template <typename T>
struct ServiceProxy {
    T *ptr;
    __forceinline ServiceProxy(T *p) : ptr(p) {}
    __forceinline T *operator->() { return ptr; }
};

struct TextureSlotRef {
    TextureSlot *m_ptr;

    TextureSlotRef(TextureSlot *ptr) : m_ptr(ptr) {}
    TextureSlotRef(const TextureSlotRef &other) : m_ptr(other.m_ptr) {}
};

class OnlineIconSpooler {
public:
    void OnPlayerLeft(uint8_t playerId);
    void SetPlayerIcon(uint8_t playerId, int32_t iconId);
    uint32_t FindIconIdForPlayer(uint8_t playerIdx);
    void BindIconToTextureSlot(TextureSlotRef slot, uint32_t iconId);
};

#include "common/SplitScreenManager.h"

class NetworkClock {
public:
    uint8_t _pad_00[0x0C];
    float   m_simTimeSec; // +0x0C
};

class GameVehicle;
template <typename T> class WeakHandle;

class ZapController {
public:
    ~ZapController();
    bool8_t IsInZapOrTransitioning(int32_t playerIdx);
    WeakHandle<GameVehicle> GetTargetedGameVehicle(int32_t localId) const;
    void InjectAutoPilotInput(int32_t localId, float steer, float accel, uint32_t triggerZapIn);
};

#include "common/GamerTagManager.h"

class PlayerGamePlay {
public:
    void   *m_vftable;           // +0x00
    uint8_t m_localPlayerIds[2]; // +0x04
    bool8_t m_playerActive[8];   // +0x06
};

class RenderTarget {
public:
    virtual void VSlot00();                                  // +0x00
    virtual void VSlot01();                                  // +0x04
    virtual void VSlot02();                                  // +0x08
    virtual uint64_t GetTextureUid(int32_t a, int32_t b);    // +0x0C (slot 3)
};

class __declspec(align(8)) MinimapManager {
public:
    void **m_vftable; // +0x00
    RenderTarget **GetActiveRenderTarget(RenderTarget **outRt, int32_t viewportIdx);
};

class MinimapMarkerManager {
public:
    void SetTargetMarkerText(uint32_t handle, const char *text);
    void SetTargetMarkerIcons(uint32_t handle, uint32_t iconA, uint32_t iconB);
    void SetTargetMarkerStyle(uint32_t handle, uint32_t style);
};

struct OnlineNameplateEntry {
    uint8_t  _pad_00[0x20];
    char     m_name[0x2C];        // +0x20..+0x4B
    float    m_computedWidth;     // +0x4C
    uint32_t m_playerId;          // +0x50
    uint8_t  _pad_54[0x03];
    bool8_t  m_nameOrColourDirty; // +0x57
    uint8_t  _pad_58[0x04];       // sizeof = 0x5C
};

class OnlineNameplateManager {
public:
    OnlineNameplateEntry m_slots[8];          // +0x000..+0x2DF
    uint32_t             m_activePlayerCount; // +0x2E0
    bool8_t              m_forceRefresh;      // +0x2E4

    void Update();
    __declspec(noinline) bool8_t RecomputeSlotWidthIfDirty(int32_t slotIdx);
};

class Engine {
public:
    uint8_t                 _pad_000[0x390];
    OnlineIconSpooler      *m_onlineIconSpooler;      // +0x390
    uint8_t                 _pad_394[0x018];
    PartyBusManager        *m_partyBusManager;        // +0x3AC
    SplitScreenManager     *m_splitScreenManager;     // +0x3B0
    uint8_t                 _pad_3B4[0x1D0];
    NetworkClock           *m_networkClock;           // +0x584
    uint8_t                 _pad_588[0x0F0];
    ZapController          *m_zapController;          // +0x678
    uint8_t                 _pad_67C[0x09C];
    GamerTagManager        *m_gamerTagManager;        // +0x718
    FrontendOverlayManager *m_frontendOverlayManager; // +0x71C
    uint8_t                 _pad_720[0x018];
    void                   *m_networkController;      // +0x738
    PlayerGamePlay         *m_playerGamePlay;         // +0x73C
    uint8_t                  _pad_740[0x004];
    uint32_t                 m_localPlayerCount;  // +0x744, service address
    uint8_t                  _pad_748[0x018];
    MinimapManager          *m_minimapManager;         // +0x760
    MinimapMarkerManager    *m_minimapMarkerManager;   // +0x764
    uint8_t                  _pad_768[0x008];
    OnlineNameplateManager  *m_onlineNameplateManager; // +0x770

    static __forceinline Engine *Get() {
        if (g_Engine == 0) {
            g_Engine = Engine_GetSingleton();
        }
        return g_Engine;
    }

    NetworkClock *GetNetworkClockVolatile() const {
        NetworkClock * const volatile *slot = &m_networkClock;
        return *slot;
    }

    ServiceSlotRef<NetworkClock> GetNetworkClockRefVolatile() const {
        ServiceSlotRef<NetworkClock> ref;
        ref.ptr = GetNetworkClockVolatile();
        return ref;
    }

    inline ServiceSlotRef<MinimapManager> GetMinimapManagerVolatile() {
        ServiceSlotRef<MinimapManager> ref;
        ref.ptr = *reinterpret_cast<MinimapManager * volatile *>(&m_minimapManager);
        return ref;
    }

    inline ServiceProxy<MinimapMarkerManager> GetMinimapMarkerManagerVolatile() {
        return ServiceProxy<MinimapMarkerManager>(
            *reinterpret_cast<MinimapMarkerManager * volatile *>(&m_minimapMarkerManager));
    }
};

#define ONLINE_HUD_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
ONLINE_HUD_STATIC_ASSERT(offsetof(PlayerGamePlay, m_localPlayerIds) == 0x04, assert_hud_player_ids);
ONLINE_HUD_STATIC_ASSERT(sizeof(((PlayerGamePlay *)0)->m_localPlayerIds) == 2, assert_hud_player_ids_size);
ONLINE_HUD_STATIC_ASSERT(offsetof(PlayerGamePlay, m_playerActive) == 0x06, assert_hud_player_active);
ONLINE_HUD_STATIC_ASSERT(sizeof(((PlayerGamePlay *)0)->m_playerActive) == 8, assert_hud_player_active_size);
ONLINE_HUD_STATIC_ASSERT(sizeof(PlayerGamePlay) == 0x10, assert_hud_player_prefix);
ONLINE_HUD_STATIC_ASSERT(offsetof(Engine, m_playerGamePlay) == 0x73C, assert_hud_player_slot);
ONLINE_HUD_STATIC_ASSERT(offsetof(Engine, m_partyBusManager) == 0x3AC, assert_hud_party_slot);
#undef ONLINE_HUD_STATIC_ASSERT

typedef char assert_player_count_slot[offsetof(Engine, m_localPlayerCount) == 0x744 ? 1 : -1];

static inline ServiceSlotRef<PartyBusManager> GetPartyBusManagerRef(Engine *eng) {
    ServiceSlotRef<PartyBusManager> ref;
    ref.ptr = eng->m_partyBusManager;
    return ref;
}

static inline ServiceSlotRef<PlayerGamePlay> GetPlayerGamePlayRef(Engine *eng) {
    ServiceSlotRef<PlayerGamePlay> ref;
    ref.ptr = eng->m_playerGamePlay;
    return ref;
}

// =========================================================================
// MmDk Types
// =========================================================================

class MmDkIResBase {
public:
    virtual ~MmDkIResBase();
};

class MmDkCResSprite : public MmDkIResBase {
public:
    TextureSlot *GetTextureSlot();
};

struct MmDkResourceEntry {
    uint8_t       _pad_00[0x1C];
    MmDkIResBase *m_resource; // +0x1C
};

#include "ui/MmDkResourceManager.h"

class MmDkObject {
public:
    uint8_t     _pad_04[0x38];
    MmDkObject *m_parent;        // +0x3C
    uint8_t     _pad_40[0x37];
    bool8_t     m_useAltTarget;  // +0x77
    uint8_t     _pad_78[0x10];
    void       *m_primaryTarget; // +0x88
    void       *m_altTarget;     // +0x8C

    DSF_VSLOT_PAD_4(o0);                                                       // +0x00..+0x0C (slots 0..3)
    virtual void o1_0();                                                       // +0x10 (slot 4)
    virtual void o1_1();                                                       // +0x14 (slot 5)
    virtual uint32_t GetTypeId();                                              // +0x18 (slot 6)
    virtual void o1_3();                                                       // +0x1C (slot 7)
    DSF_VSLOT_PAD_4(o2);                                                       // +0x20..+0x2C (slots 8..11)
    DSF_VSLOT_PAD_4(o3);                                                       // +0x30..+0x3C (slots 12..15)
    DSF_VSLOT_PAD_4(o4);                                                       // +0x40..+0x4C (slots 16..19)
    virtual uint32_t GetTransformMask();                                       // +0x50 (slot 20)
    virtual void o5_1();                                                       // +0x54 (slot 21)
    virtual void o5_2();                                                       // +0x58 (slot 22)
    virtual void o5_3();                                                       // +0x5C (slot 23)
    DSF_VSLOT_PAD_4(o6);                                                       // +0x60..+0x6C (slots 24..27)
    DSF_VSLOT_PAD_4(o7);                                                       // +0x70..+0x7C (slots 28..31)
    virtual void SyncTransform(void *target, uint32_t mask, int32_t flags);    // +0x80 (slot 32)

    void SetVisibility(int32_t show, int32_t hide, int32_t a3);

    bool IsA(uint32_t typeId);
    void *GetActiveTarget();

    __forceinline bool IsAInline(uint32_t typeId) {
        return (((GetTypeId() & (0xFFFFFFFFu >> ((7u - (typeId >> 28)) * 4u))) ^ typeId) & 0x0FFFFFFFu) == 0;
    }

    __forceinline void *GetActiveTargetInline() {
        if (m_useAltTarget != 0) {
            return m_altTarget;
        }
        return m_primaryTarget;
    }
};

class MmDkAnimation {
public:
    uint8_t _pad_00[0x48];
    float   m_startTime;   // +0x48
    uint8_t _pad_4C[0x20];
    float   m_currentTime; // +0x6C

    int32_t GetState();
    float GetCurrentTime();
};

class MmDkPage : public MmDkObject {
public:
    uint8_t  _pad_90[0x90];
    uint32_t m_activeFlags; // +0x120

    MmDkObject *FindObject(const char *objectName, int32_t flags);
    uint32_t IsActiveFlagBit0();
};

class MmDkMenu {
public:
    uint8_t              _pad_000[0x280];
    MmDkResourceManager *m_resourceManager; // +0x280
};

uint32_t __cdecl MmDk_GetRuntimeContext();
// 0x006D48B0 is MultiplayerHUD::SyncParentTransform (__thiscall)

// =========================================================================
// MenuDescriptor, player screens, MenuController
// =========================================================================

class LobbyPlayerOptionsScreen : public MenuScreen {
public:
    void DisableAllActions();
};

class OnlinePlayerListScreen : public MenuScreen {
public:
    void Refresh();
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

    virtual void VSlot00();                  // +0x00
    virtual void VSlot01();                  // +0x04
    virtual void VSlot02();                  // +0x08
    virtual MenuController *GetController(); // +0x0C (slot 3)
};

class OnlineMenuDescriptor : public MenuDescriptor {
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
    uint16_t  m_buttonStates[2][2];// +0x24
    uint8_t   m_inputBufferIndex;  // +0x2C
    uint8_t   m_inputFlags;        // +0x2D
    uint8_t   _pad_2E[0x02];       // sizeof = 0x30

    MenuController(MenuScreenListProvider *provider, int32_t menuId);

    virtual void ResetState();                                         // +0x00 (slot 0)
    virtual void UpdateImpl(uint32_t timeMs, bool8_t useOverlayMgr);   // +0x04 (slot 1)
    virtual void VSlot02();                                            // +0x08 (slot 2)
    virtual void OnLoaded() {}                                         // +0x0C (slot 3)
    virtual void OnPreUnload() {}                                      // +0x10 (slot 4)
    virtual ~MenuController();                                         // +0x14 (slot 5)
    virtual void SetVarInt(const char *name, int32_t value);           // +0x18 (slot 6)
    virtual int32_t SetVarFloat(const char *name, float value) { return 0; }               // +0x1C (slot 7)
    virtual int32_t GetVarInt(const char *name, int32_t *outValue) { return 0; }           // +0x20 (slot 8)
    virtual int32_t GetVarFloat(const char *name, float *outValue) { return 0; }           // +0x24 (slot 9)
    virtual int32_t SetTextWidgetWideText(const char *name, const uint16_t *s) { return 0; } // +0x28 (slot 10)
    virtual void SetTextWidgetText(const char *name, const char *s) {}                       // +0x2C (slot 11)

    MenuScreen *FindScreen(const char *name);
    void *FindTimeline(const char *timelineName, MmDkPage *page);
};

// =========================================================================
// OnlineMenuController
// =========================================================================

struct VoiceChatSlot {
    int32_t m_state;       // +0x00
    int32_t m_playerId;    // +0x04
    float   m_stopTimeSec; // +0x08
    bool8_t m_active;      // +0x0C
    uint8_t _pad_0D[0x03]; // sizeof = 0x10

    VoiceChatSlot()
        : m_state(0), m_playerId(0), m_stopTimeSec(0.0f), m_active(0) {}
};

class OnlineMenuController : public MenuController {
public:
    VoiceChatSlot   m_voiceChatSlots[3];    // +0x30..+0x5F
    uint8_t         _pad_60[0x60];          // +0x60..+0xBF
    MmDkCResSprite *m_playerIconSprites[8]; // +0xC0..+0xDF
    uint8_t         _pad_E0[0x15];          // +0xE0..+0xF4
    uint8_t         m_selectedPlayerIdx;    // +0xF5
    bool8_t         m_useLuaTalkingStatus;  // +0xF6
    bool8_t         m_fieldF7;              // +0xF7
    bool8_t         m_fieldF8;              // +0xF8
    uint8_t         _pad_F9[0x03];          // sizeof = 0xFC

    OnlineMenuController(MenuScreenListProvider *provider);
    virtual void ResetState();
    virtual void UpdateImpl(uint32_t timeMs, bool8_t useOverlay) {}
    virtual void OnLoaded() {}

    void CallVirtualResetState();
    void SetJoinResult(bool8_t success);
    void HideVoiceChatSlot(int32_t slotIdx);
    uint8_t GetSelectedPlayerIndex() const;
    void BindPlayerIconSprites();
    bool IsVoiceChatOutroPlaying(int32_t slotIndex);
    void StopVoiceChatSlot(int32_t playerId);
    __declspec(noinline) void StopAllVoiceChatSlots();
    void SetSelectedPlayerIndex(uint8_t playerIdx);
    void BindPlayerAvatarIcon(uint8_t playerIdx);
    void SetUseLuaTalkingStatus(bool8_t enabled);

    void *operator new(size_t size) {
        return GameAllocator_Allocate(size);
    }
};

// =========================================================================
// MultiplayerHUD / OnlineHUD
// =========================================================================

struct EventFeedEntry {
    int32_t  m_expiryMs;    // +0x00
    uint16_t m_message[64]; // +0x04..+0x83
    uint16_t m_title[64];   // +0x84..+0x103 (sizeof = 0x104)
};

template <int Capacity>
struct FixedEventQueue {
    EventFeedEntry m_entries[Capacity];
    uint32_t       m_count;

    FixedEventQueue() : m_count(0) {}

    __forceinline void PushBack(const EventFeedEntry &entry) {
        EventFeedEntry *dst = &m_entries[m_count];
        if (dst != 0) {
            *dst = entry;
        }
        ++m_count;
    }
};

#include "ui/ZapVehiclePreviewInfo.h"

class MultiplayerHUD : public MenuController {
public:
    uint8_t               _pad_030[0x20];                 // +0x0030..+0x004F
    MmDkObject           *m_nameplateContainerObjs[8];    // +0x0050..+0x006F
    MmDkObject           *m_nameplateTextObjs[8];         // +0x0070..+0x008F
    MmDkObject           *m_nameplateSecondaryObjs[8];    // +0x0090..+0x00AF
    uint8_t               _pad_0B0[0x20];                 // +0x00B0..+0x00CF
    uint32_t              m_nameplateMarkerHandles[2][8]; // +0x00D0..+0x010F
    float                 m_nameplateCachedRgb[8][4];     // +0x0110..+0x018F
    float                 m_nameplateCachedAlpha[8];      // +0x0190..+0x01AF
    float                 m_nameplateMinScale;            // +0x01B0
    float                 m_nameplateMaxScale;            // +0x01B4
    uint8_t               _pad_1B8[0x08];                 // +0x01B8..+0x01BF
    float                 m_nameplateOnscreenMaxDist;     // +0x01C0
    float                 m_nameplateOffscreenMaxDist;    // +0x01C4
    float                 m_nameplateFadeStartDist;       // +0x01C8
    float                 m_nameplateBaseAlpha;           // +0x01CC
    float                 m_markerScaleNearDist;          // +0x01D0
    float                 m_markerScaleFarDist;           // +0x01D4
    float                 m_markerScaleNear;              // +0x01D8
    float                 m_markerScaleFar;               // +0x01DC
    float                 m_worldYOffsetNear;             // +0x01E0
    float                 m_worldYOffsetFar;              // +0x01E4
    float                 m_worldYOffsetMinDist;          // +0x01E8
    float                 m_worldYOffsetMaxDist;          // +0x01EC
    float                 m_defaultNameplateRgba[4];      // +0x01F0..+0x01FF
    bool8_t               m_enable3DMarkers;              // +0x0200
    bool8_t               m_enableNameplates;             // +0x0201
    uint8_t               _pad_202[0x02];                 // +0x0202..+0x0203
    int32_t               m_eventBarDurationMs;           // +0x0204
    int32_t               m_sessionAlertExpiryMs;         // +0x0208
    int32_t               m_alertExpiryMs;                // +0x020C
    MmDkPage             *m_nameplateLabelsPage;          // +0x0210
    MmDkPage             *m_masterPage;                   // +0x0214
    void                 *m_eventTextObjs[4];             // +0x0218..+0x0227
    void                 *m_eventTitleObjs[4];            // +0x0228..+0x0237
    void                 *m_eventTransitionBars[4];       // +0x0238..+0x0247
    MmDkAnimation        *m_eventBarAnims[3];             // +0x0248..+0x0253
    FixedEventQueue<4>    m_activeEvents;                 // +0x0254..+0x0667
    FixedEventQueue<64>   m_pendingEvents;                // +0x0668..+0x476B
    int32_t               m_eventFeedAnimState;           // +0x476C
    bool8_t               m_zapThumbnailSuppressed;       // +0x4770
    uint8_t               _pad_4771[0x03];                // +0x4771..+0x4773
    int32_t              *m_varZapReticule;               // +0x4774
    int32_t              *m_varZapBlocked;                // +0x4778
    int32_t              *m_varZapThumbnail;              // +0x477C
    int32_t              *m_varLZapThumbnail;             // +0x4780
    int32_t              *m_varCarDamage;                 // +0x4784
    int32_t              *m_varCarSpeed;                  // +0x4788
    int32_t              *m_varSuppressNameplates;        // +0x478C
    int32_t              *m_varSpeedometerKm;             // +0x4790
    bool8_t               m_minimapRtBound;               // +0x4794
    uint8_t               _pad_4795[0x03];                // +0x4795..+0x4797
    MmDkCResSprite       *m_minimapSpriteRes;             // +0x4798
    uint32_t              m_field479C;                    // +0x479C
    MmDkObject           *m_minimapPageObj;               // +0x47A0
    MmDkObject           *m_minimapMaskObj;               // +0x47A4
    float                 m_cachedMinimapHeight;          // +0x47A8
    uint8_t               _pad_47AC[0x18];                // +0x47AC..+0x47C3
    MmDkObject           *m_dummyVehicleObj;              // +0x47C4
    ZapVehiclePreviewInfo m_dummyVehicleTexSlot;          // +0x47C8..+0x47DB
    uint32_t              m_lastPreviewVehicleModelId;    // +0x47DC
    void                 *m_zapVehicleStatTexts[5];       // +0x47E0..+0x47F3
    bool8_t               m_zapPreviewInitialized;        // +0x47F4
    uint8_t               _pad_47F5[0x03];                // +0x47F5..+0x47F7
    MmDkAnimation        *m_willpowerShowAnim;            // +0x47F8
    MmDkObject           *m_willpowerMaskObj;             // +0x47FC
    bool8_t               m_willpowerMaskVisible;         // +0x4800
    uint8_t               _pad_4801[0x03];                // +0x4801..+0x4803

    MultiplayerHUD(MenuDescriptor *descriptor);

    virtual void ResetState() {}
    virtual void UpdateImpl(uint32_t timeMs, bool8_t useOverlayMgr);
    virtual void OnLoaded() {}
    virtual void OnPreUnload() {}

    // External sibling methods in same class
    void UpdateMinimapViewportRect(int32_t viewportIdx);
    void UpdateVehicleAndZapHUD();
    void CreatePlayerTargetMarkers();
    void UpdateEventFeed(uint32_t timeMs);

    // Target methods
    void SetZapThumbnailSuppressed(bool8_t suppressed);
    void SetNameplateMinScale(float val);
    void SetNameplateMaxScale(float val);
    void SetNameplateOnscreenMaxDist(float val);
    void SetNameplateOffscreenMaxDist(float val);
    void SetNameplateFadeStartDist(float val);
    void SetNameplateBaseAlpha(float val);
    void SetMarkerScaleNearDist(float val);
    void SetMarkerScaleFarDist(float val);
    void SetMarkerScaleFar(float val);
    void SetMarkerScaleNear(float val);
    void SetWorldYOffsetNear(float val);
    void SetWorldYOffsetFar(float val);
    void SetWorldYOffsetMinDist(float val);
    void SetWorldYOffsetMaxDist(float val);
    void SetNameplatesEnabled(bool8_t enabled);
    void SetEventBarDurationMs(int32_t durationMs);
    __declspec(noinline) void UpdateAlertTimers(int32_t currentTimeMs);
    bool8_t AreEventBarAnimsIdle();
    void SetZapReticuleState(bool8_t visible, bool8_t blocked, int32_t unusedPlayerIdx);
    void BindMinimapSprites();
    __declspec(noinline) void UpdateWillpowerBarVisibility();
    void UpdateSpeedometer();
    __declspec(noinline) void SyncDirtyPlayerNameplates();
    void SetPlayerMarkerIcons(uint32_t playerId, uint32_t iconA, uint32_t iconB);
    void SetPlayerMarkerStyle(uint32_t playerId, bool8_t flag);
    void PushEventFeedMessage(const char *title, const char *fmt, va_list args);
    void ShowSessionAlert(const char *playerName, const char *action);
    void ShowTopAlert(const char *upperText, const char *lowerText, bool8_t useAltBg);
    __declspec(noinline) void UpdateMinimapTexture();
    void SyncParentTransform(MmDkObject *obj);
};

#define DSF_MP_ONLINE_HUD_STATIC_ASSERT(cond, name) typedef char dsf_mp_online_hud_sa_##name[(cond) ? 1 : -1]
DSF_MP_ONLINE_HUD_STATIC_ASSERT(sizeof(OnlineNameplateEntry) == 0x5C, OnlineNameplateEntry_size);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(offsetof(OnlineNameplateEntry, m_name) == 0x20, OnlineNameplateEntry_m_name);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(offsetof(OnlineNameplateEntry, m_playerId) == 0x50, OnlineNameplateEntry_m_playerId);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(offsetof(OnlineNameplateEntry, m_nameOrColourDirty) == 0x57, OnlineNameplateEntry_m_nameOrColourDirty);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(sizeof(MenuController) == 0x30, MenuController_size);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(sizeof(VoiceChatSlot) == 0x10, VoiceChatSlot_size);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(offsetof(VoiceChatSlot, m_playerId) == 4, VoiceChatSlot_m_playerId);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(offsetof(VoiceChatSlot, m_stopTimeSec) == 8, VoiceChatSlot_m_stopTimeSec);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(offsetof(VoiceChatSlot, m_active) == 12, VoiceChatSlot_m_active);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(sizeof(EventFeedEntry) == 0x104, EventFeedEntry_size);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(offsetof(EventFeedEntry, m_expiryMs) == 0, EventFeedEntry_m_expiryMs);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(offsetof(EventFeedEntry, m_message) == 4, EventFeedEntry_m_message);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(offsetof(EventFeedEntry, m_title) == 0x84, EventFeedEntry_m_title);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(sizeof(ZapVehiclePreviewInfo) == 0x14, ZapVehiclePreviewInfo_size);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(offsetof(NetworkClock, m_simTimeSec) == 0xC, NetworkClock_m_simTimeSec);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(sizeof(OnlineNameplateManager) == 0x2E8, OnlineNameplateManager_size);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(offsetof(OnlineNameplateManager, m_slots) == 0, OnlineNameplateManager_m_slots);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(offsetof(OnlineNameplateManager, m_activePlayerCount) == 0x2E0, OnlineNameplateManager_m_activePlayerCount);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(offsetof(OnlineNameplateManager, m_forceRefresh) == 0x2E4, OnlineNameplateManager_m_forceRefresh);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(offsetof(MmDkResourceEntry, m_resource) == 0x1C, MmDkResourceEntry_m_resource);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(offsetof(MmDkAnimation, m_startTime) == 0x48, MmDkAnimation_m_startTime);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(offsetof(MmDkAnimation, m_currentTime) == 0x6C, MmDkAnimation_m_currentTime);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(offsetof(MmDkMenu, m_resourceManager) == 0x280, MmDkMenu_m_resourceManager);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(sizeof(MenuDescriptor) == 0x2C, MenuDescriptor_size);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(sizeof(OnlineMenuController) == 0xFC, OnlineMenuController_size);
DSF_MP_ONLINE_HUD_STATIC_ASSERT(sizeof(MultiplayerHUD) == 0x4804, MultiplayerHUD_size);
#undef DSF_MP_ONLINE_HUD_STATIC_ASSERT

#endif // DSF_SPIKE_MULTIPLAYER_ONLINE_HUD_H
