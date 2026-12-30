#ifndef DSF_SPIKE_DIALOGS_LEADERBOARD_ONESHOT_H
#define DSF_SPIKE_DIALOGS_LEADERBOARD_ONESHOT_H

#include "common/dsf_base.h"
#include "common/PoolListLink.h"
#include "audio/AudioEmitter.h"
#include "ui/FrontendMenuManager.h"
#include <stddef.h>
#include <string.h>
#include <intrin.h>

inline void * __cdecl operator new(size_t, void *p) {
    return p;
}
inline void __cdecl operator delete(void *, void *) {
}

extern void __cdecl GameAllocator_Free(void *ptr);

// =========================================================================
// Common helpers & external C functions
// =========================================================================

extern int32_t __cdecl WStr_CopySafe(uint16_t *dst, size_t dstCount, const uint16_t *src);
extern int32_t __cdecl Game_Snwprintf(uint16_t *dst, size_t dstCount, const uint16_t *fmt, ...);
extern void __cdecl CallLuaFunction(const char *funcName, const char *sig);
extern const uint16_t k_EmptyWideString;
extern const uint16_t *g_FormatIdWide;
extern const uint16_t *g_OkButtonIdWide;

extern uint32_t g_NextSystemDialogId;

// =========================================================================
// Menu / Frontend / Engine Services
// =========================================================================

class MmDkMenu {
public:
    void **m_vftable; // +0x00
    void PopScreen(int32_t a, int32_t b, int32_t c);
};

class MenuController {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot08() = 0;
    virtual void VSlot0C() = 0;
    virtual void VSlot10() = 0;
    virtual void VSlot14() = 0;
    virtual void SetIntVar(const char *name, int32_t value) = 0;       // +0x18
    virtual void VSlot1C() = 0;
    virtual void GetIntVar(const char *name, int32_t *outValue) = 0;   // +0x20

    void     *m_binaryDataPtr; // +0x04
    MmDkMenu *m_mmdkMenu;      // +0x08
    int32_t   m_layerId;       // +0x0C
    uint8_t   m_pad10[0x0D];   // +0x10..+0x1C
    bool8_t   m_isVisible;     // +0x1D
    uint8_t   m_pad1E[0x12];   // +0x1E..+0x2F (PC 1.04 sizeof == 0x30)
};

class StringManager {
public:
    const uint16_t *LookupById(uint32_t stringId);
};

class PlatformKeyboardHost {
public:
    void Open(uint32_t maxLen, const uint16_t *title, const uint16_t *desc, const uint16_t *defaultText, bool8_t flag0, bool8_t flag3, uint32_t unk0);
};

class IOverlayFeedbackService {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot08() = 0;
    virtual void VSlot0C() = 0;
    virtual void VSlot10() = 0;
    virtual void VSlot14() = 0;
    virtual void OnValidationError() = 0; // +0x18
};

class PlatformUserService {
public:
    uint8_t  m_pad00[0x90];   // +0x00..+0x8F
    uint32_t m_localUserId;   // +0x90
};

class OnlineAccessManager;
class OnlineErrorManager;

struct PresenceParams;

class PresenceService {
public:
    void RequestUserPresence(uint32_t userId);
    void SetLocalUserRawPresence(int32_t presenceId, PresenceParams params);
};

class ChallengeLeaderboardController;

#include "common/ServiceSlotRef.h"

#include "common/ServiceProxy.h"

class EngineDirectory {
public:
    uint8_t                                    m_pad000[0x11C];            // +0x000..+0x11B
    StringManager                             *m_stringManager;            // +0x11C
    uint8_t                                    m_pad120[0x1A4];            // +0x120..+0x2C3
    IOverlayFeedbackService                   *m_overlayFeedbackService;   // +0x2C4
    uint8_t                                    m_pad2C8[0x098];            // +0x2C8..+0x35F
    PlatformKeyboardHost * volatile            m_platformKeyboardHost;     // +0x360
    uint8_t                                    m_pad364[0x00C];            // +0x364..+0x36F
    PlatformUserService                       *m_platformUserService;      // +0x370
    uint8_t                                    m_pad374[0x24C];            // +0x374..+0x5BF
    PresenceService                           *m_presenceService;          // +0x5C0
    uint8_t                                    m_pad5C4[0x084];            // +0x5C4..+0x647
    OnlineAccessManager                       *m_onlineAccessManager;      // +0x648
    OnlineErrorManager                        *m_onlineErrorManager;       // +0x64C
    uint8_t                                    m_pad650[0x0CC];            // +0x650..+0x71B
    FrontendMenuManager                       *m_frontendOverlayManager;   // +0x71C
    ChallengeLeaderboardController * volatile  m_challengeLeaderboardCtrl; // +0x720
};

extern EngineDirectory *g_EngineSingleton;
extern EngineDirectory * __cdecl Engine_GetSingleton();

static inline EngineDirectory *GetEngine() {
    if (g_EngineSingleton == 0) {
        g_EngineSingleton = Engine_GetSingleton();
    }
    return g_EngineSingleton;
}

static inline ServiceProxy<OnlineErrorManager> GetOnlineErrorProxy() {
    return ServiceProxy<OnlineErrorManager>(GetEngine()->m_onlineErrorManager);
}

static inline ServiceSlotRef<OnlineAccessManager> GetOnlineAccessRef(EngineDirectory *eng) {
    ServiceSlotRef<OnlineAccessManager> ref;
    ref.ptr = *reinterpret_cast<OnlineAccessManager * volatile *>(&eng->m_onlineAccessManager);
    return ref;
}

static inline ServiceProxy<PresenceService> GetPresenceProxy() {
    return ServiceProxy<PresenceService>(GetEngine()->m_presenceService);
}

// =========================================================================
// VirtualKeyboardController
// =========================================================================

extern const uint32_t g_VirtualKeyboardModeFlags[];
extern const uint16_t * const g_VirtualKeyboardFilterTables[];
extern const uint16_t * const g_VirtualKeyboardErrorTitleIds[];
extern const uint16_t * const g_VirtualKeyboardErrorBodyIds[];
extern void __cdecl VirtualKeyboardController_OnErrorDialogCb();

// =========================================================================
// ChallengeLeaderboardController & ChallengeLeaderboardFriendList
// =========================================================================

template <typename NodeT, int Capacity>
struct FixedPoolStorage {
    NodeT    *pool_free_head;
    uint32_t  free_count;
    uint32_t  active_count;
    NodeT     nodes[Capacity];

    FixedPoolStorage() {
        pool_free_head = &nodes[0];
        free_count = 0;
        active_count = 0;
    }

    FixedPoolStorage(const FixedPoolStorage &) {
        pool_free_head = &nodes[0];
        free_count = 0;
        active_count = 0;
    }
};

template <typename T>
struct IntrusiveListBase {
    dsf::PoolListLink<T> sentinel;

    IntrusiveListBase() {}
};

struct ChallengeLeaderboardFriendList
    : public FixedPoolStorage<dsf::PoolListNode<uint32_t>, 101>
    , public IntrusiveListBase<uint32_t> {
    typedef dsf::PoolListLink<uint32_t> Link;
    typedef dsf::PoolListNode<uint32_t> Node;

    ChallengeLeaderboardFriendList() {
        Link *end = &sentinel;
        sentinel.next = end;
        sentinel.prev = end;
    }
    ChallengeLeaderboardFriendList(const ChallengeLeaderboardFriendList &other);
};

DSF_LAYOUT_ASSERT(sizeof(ChallengeLeaderboardFriendList) == 0x4D0, leaderboard_friend_list);

struct LeaderboardRow {
    char     m_playerName[32];     // +0x00..+0x1F
    char     m_formattedValue[16]; // +0x20..+0x2F
    uint32_t m_userId;             // +0x30
    uint32_t m_rank;               // +0x34
};

extern void __cdecl ChallengeLeaderboard_OnOnlineAccessReady();

struct OnlinePlatformHelper {
    bool IsBlocked();
};
extern OnlinePlatformHelper * __cdecl OnlinePlatform_GetInstance();

class ChallengeLeaderboardController : public IActiveLifeBehaviour {
public:
    MenuController                *m_menuHost;          // +0x004
    uint32_t                       m_field08;           // +0x008
    ChallengeLeaderboardFriendList m_friendList;        // +0x00C..+0x4DB
    LeaderboardRow                 m_rows[100];         // +0x4DC..+0x1ABB
    bool8_t                        m_flag1ABC;          // +0x1ABC
    uint8_t                        m_pad1ABD[0x1F];     // +0x1ABD..+0x1ADB
    int32_t                        m_field1ADC;         // +0x1ADC
    int32_t                        m_field1AE0;         // +0x1AE0
    int32_t                        m_pageStartRank;     // +0x1AE4
    int32_t                        m_scrollOffset;      // +0x1AE8
    int32_t                        m_field1AEC;         // +0x1AEC
    int32_t                        m_rowCount;          // +0x1AF0
    uint8_t                        m_pad1AF4[0x04];     // +0x1AF4..+0x1AF7
    int32_t                        m_field1AF8;         // +0x1AF8
    int32_t                        m_field1AFC;         // +0x1AFC
    uint8_t                        m_pad1B00[0x58];     // +0x1B00..+0x1B57
    uint32_t                       m_field1B58;         // +0x1B58
    uint32_t                       m_field1B5C;         // +0x1B5C
    uint32_t                       m_pad1B60;           // +0x1B60
    SystemDialogClient             m_dialogClient;      // +0x1B64..+0x1BB7
    bool8_t                        m_flag1BB8;          // +0x1BB8
    bool8_t                        m_flag1BB9;          // +0x1BB9
    bool8_t                        m_flag1BBA;          // +0x1BBA
    bool8_t                        m_flag1BBB;          // +0x1BBB
    bool8_t                        m_flag1BBC;          // +0x1BBC
    bool8_t                        m_flag1BBD;          // +0x1BBD
    bool8_t                        m_flag1BBE;          // +0x1BBE
    bool8_t                        m_flag1BBF;          // +0x1BBF

    ChallengeLeaderboardController();
    virtual ~ChallengeLeaderboardController();

    void *ScalarDeletingDtor(uint8_t flags);
    void ExitLeaderboard();
    void Close();
    void OnLeaderboardRowsReceived(void *rowsData, uint32_t arg2, bool8_t failed);
    static void __cdecl StaticRowsCallback(void *rowsData, uint32_t arg2, bool8_t failed);
    void OpenSelectedGamercard();
    void Open(MenuController *menuHost);
    void Refresh();
};

// =========================================================================
// OneShotSoundManager & Wwise AudioEmitter
// =========================================================================

namespace AK {
namespace SoundEngine {
    extern AkUniqueID __cdecl GetIDFromString(const char *in_pszString);
}
}

struct OneShotSoundEntry {
    AudioEmitter *m_emitter;   // +0x00 (node +0x08)
    AkPlayingID   m_playingId; // +0x04 (node +0x0C)
    uint32_t      m_category;  // +0x08 (node +0x10)
};

class OneShotSoundManager {
public:
    uint8_t                           m_basePad[0x28];       // +0x000..+0x027
    bool8_t                           m_initialized;         // +0x028
    uint8_t                           m_pad29[3];            // +0x029..+0x02B
    AudioEmitter                     *m_player2dEmitters[2]; // +0x02C..+0x033
    AudioEmitter                     *m_guiEmitter;          // +0x034
    AudioEmitter                     *m_motionEmitters[2];   // +0x038..+0x03F
    uint8_t                           m_poolPad[0x150];      // +0x040..+0x18F
    IntrusiveListSentinel<OneShotSoundEntry> m_activeSoundsSentinel; // +0x190..+0x197

    void SetMotionRTPCById(AkRtpcID rtpcId, AkRtpcValue value, int32_t playerIndex);
    void SetMotionRTPC(const char *rtpcName, AkRtpcValue value, int32_t playerIndex);
    void SetRTPC(AkRtpcID rtpcId, AkRtpcValue value);
    void Stop(AkPlayingID playingId);
    void PostStopEvent(AkPlayingID playingId, AkUniqueID stopEventId);
    void StopAll();
    bool IsPlaying(AkPlayingID playingId);
    bool IsPlayingEvent(AkUniqueID eventId, int32_t playerIndex);
    void ResetMotionListenerMasks();
    AkPlayingID PlayByEventId(AkUniqueID eventId, int32_t playerIndex, bool8_t preventDuplicate);
    AkPlayingID Play(const char *eventName, int32_t playerIndex, bool8_t preventDuplicate);
    AkPlayingID PlayMotionByEventId(AkUniqueID eventId, int32_t playerIndex, bool8_t preventDuplicate);
    AkPlayingID PlayGUIByEventId(AkUniqueID eventId, bool8_t preventDuplicate);
};

#define DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(cond, name) typedef char dsf_dialogs_lb_oneshot_sa_##name[(cond) ? 1 : -1]
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(PlatformUserService, m_localUserId) == 0x90, PlatformUserService_m_localUserId);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(EngineDirectory, m_stringManager) == 0x11C, EngineDirectory_m_stringManager);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(EngineDirectory, m_platformKeyboardHost) == 0x360, EngineDirectory_m_platformKeyboardHost);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(EngineDirectory, m_platformUserService) == 0x370, EngineDirectory_m_platformUserService);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(EngineDirectory, m_presenceService) == 0x5C0, EngineDirectory_m_presenceService);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(EngineDirectory, m_onlineAccessManager) == 0x648, EngineDirectory_m_onlineAccessManager);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(EngineDirectory, m_onlineErrorManager) == 0x64C, EngineDirectory_m_onlineErrorManager);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(EngineDirectory, m_frontendOverlayManager) == 0x71C, EngineDirectory_m_frontendOverlayManager);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(EngineDirectory, m_challengeLeaderboardCtrl) == 0x720, EngineDirectory_m_challengeLeaderboardCtrl);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(sizeof(LeaderboardRow) == 0x38, LeaderboardRow_size);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(LeaderboardRow, m_playerName) == 0, LeaderboardRow_m_playerName);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(LeaderboardRow, m_formattedValue) == 0x20, LeaderboardRow_m_formattedValue);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(LeaderboardRow, m_userId) == 0x30, LeaderboardRow_m_userId);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(LeaderboardRow, m_rank) == 0x34, LeaderboardRow_m_rank);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(sizeof(ChallengeLeaderboardController) == 0x1BC0, ChallengeLeaderboardController_size);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(OneShotSoundManager, m_initialized) == 0x28, OneShotSoundManager_m_initialized);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(OneShotSoundManager, m_player2dEmitters) == 0x2C, OneShotSoundManager_m_player2dEmitters);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(OneShotSoundManager, m_guiEmitter) == 0x34, OneShotSoundManager_m_guiEmitter);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(OneShotSoundManager, m_motionEmitters) == 0x38, OneShotSoundManager_m_motionEmitters);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(offsetof(OneShotSoundManager, m_activeSoundsSentinel) == 0x190, OneShotSoundManager_m_activeSoundsSentinel);
DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT(sizeof(MenuController) == 0x30, MenuController_size);
#undef DSF_DIALOGS_LB_ONESHOT_STATIC_ASSERT

#endif // DSF_SPIKE_DIALOGS_LEADERBOARD_ONESHOT_H
