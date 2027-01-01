#ifndef DSF_UISCREENSLEAVES_H
#define DSF_UISCREENSLEAVES_H

#include "common/dsf_base.h"
#include "common/HashCrc32.h"
#include "common/PoolListLink.h"
#include <stddef.h>
#include <string.h>
#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif
#include <algorithm>
#include <new>
#include <intrin.h>
#pragma intrinsic(strlen)

class MmDkObject;
class MmDkMenu;
class MmDkPage;
class MenuController;

// =========================================================================
// MenuScreen Base (calling landed 0x006CC9F0; inline virtual stubs keep
// derived COMDAT vtables free of new unresolved externals)
// =========================================================================

class MenuScreen {
public:
    MenuController *m_menuController; // +0x04
    MmDkPage       *m_mmdkPage;       // +0x08
    const char     *m_pageName;       // +0x0C

    // Landed at 0x006CC9F0 (decomp/src/ui/frontend_singleplayer_hud.cpp)
    MenuScreen(MenuController *controller, const char *pageName);

    virtual ~MenuScreen() {}
};

DSF_LAYOUT_ASSERT(sizeof(MenuScreen) == 0x10, MenuScreen_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(MenuScreen, m_menuController) == 0x04, MenuScreen_m_menuController);
DSF_LAYOUT_ASSERT(offsetof(MenuScreen, m_mmdkPage) == 0x08, MenuScreen_m_mmdkPage);
DSF_LAYOUT_ASSERT(offsetof(MenuScreen, m_pageName) == 0x0C, MenuScreen_m_pageName);
#endif

// =========================================================================
// SplitScreenHUDVars & SplitScreenHUD
// =========================================================================

struct SplitScreenHUDVars {
    int32_t *m_var00;               // +0x00
    int32_t *m_var04;               // +0x04
    int32_t *m_var08;               // +0x08
    int32_t *m_var0C;               // +0x0C
    int32_t *m_var10;               // +0x10
    int32_t *m_var14;               // +0x14
    int32_t *m_varPlayerA[2];       // +0x18..+0x1F
    int32_t *m_varZapBlocked[2];    // +0x20..+0x27
    int32_t *m_varZapCursor[2];     // +0x28..+0x2F
    int32_t *m_varPlayerD[2];       // +0x30..+0x37
    bool8_t  m_zapBlockedCached[2]; // +0x38..+0x39
    uint8_t  _pad_3A[2];            // +0x3A..+0x3B

    SplitScreenHUDVars();
};

DSF_LAYOUT_ASSERT(sizeof(SplitScreenHUDVars) == 0x3C, SplitScreenHUDVars_size);
DSF_LAYOUT_ASSERT(offsetof(SplitScreenHUDVars, m_varPlayerA) == 0x18, SplitScreenHUDVars_m_varPlayerA);
DSF_LAYOUT_ASSERT(offsetof(SplitScreenHUDVars, m_varZapBlocked) == 0x20, SplitScreenHUDVars_m_varZapBlocked);
DSF_LAYOUT_ASSERT(offsetof(SplitScreenHUDVars, m_varZapCursor) == 0x28, SplitScreenHUDVars_m_varZapCursor);
DSF_LAYOUT_ASSERT(offsetof(SplitScreenHUDVars, m_varPlayerD) == 0x30, SplitScreenHUDVars_m_varPlayerD);
DSF_LAYOUT_ASSERT(offsetof(SplitScreenHUDVars, m_zapBlockedCached) == 0x38, SplitScreenHUDVars_m_zapBlockedCached);

class SplitScreenHUD {
public:
    uint8_t            _pad_0000[0x50];              // +0x0000..+0x004F
    MmDkObject        *m_nameplateContainerObjs[8];  // +0x0050..+0x006F
    MmDkObject        *m_nameplateTextObjs[8];       // +0x0070..+0x008F
    MmDkObject        *m_nameplateSecondaryObjs[8];  // +0x0090..+0x00AF
    uint8_t            _pad_00B0[0x100];             // +0x00B0..+0x01AF
    float              m_nameplateMinScale;          // +0x01B0
    float              m_nameplateMaxScale;          // +0x01B4
    uint8_t            _pad_01B8[0x08];              // +0x01B8..+0x01BF
    float              m_nameplateOnscreenMaxDist;   // +0x01C0
    float              m_nameplateOffscreenMaxDist;  // +0x01C4
    float              m_nameplateFadeStartDist;     // +0x01C8
    float              m_nameplateBaseAlpha;         // +0x01CC
    float              m_markerScaleNearDist;        // +0x01D0
    float              m_markerScaleFarDist;         // +0x01D4
    float              m_markerScaleNear;            // +0x01D8
    float              m_markerScaleFar;             // +0x01DC
    float              m_worldYOffsetNear;           // +0x01E0
    float              m_worldYOffsetFar;            // +0x01E4
    float              m_worldYOffsetMinDist;        // +0x01E8
    float              m_worldYOffsetMaxDist;        // +0x01EC
    uint8_t            _pad_01F0[0x10];              // +0x01F0..+0x01FF
    bool8_t            m_enable3DMarkers;            // +0x0200
    bool8_t            m_enableNameplates;           // +0x0201
    uint8_t            _pad_0202[0x4602];            // +0x0202..+0x4803
    SplitScreenHUDVars m_vars;                       // +0x4804..+0x483F
    uint32_t           m_pageState4840;              // +0x4840
    uint8_t            _pad_4844[0x34];              // +0x4844..+0x4877
    bool8_t            m_previewFlag4878;            // +0x4878
    uint8_t            _pad_4879[0x33];              // +0x4879..+0x48AB
    uint32_t           m_dummyVehicleObjs[2];        // +0x48AC..+0x48B3
    uint8_t            _pad_48B4[0x02];              // +0x48B4..+0x48B5
    bool8_t            m_previewFlag48B6;            // +0x48B6
    uint8_t            _pad_48B7;                    // +0x48B7

    void Reset();
    void SetZapCursorState(bool8_t active, bool8_t blocked, int32_t playerIndex);
};

DSF_LAYOUT_ASSERT(offsetof(SplitScreenHUD, m_nameplateContainerObjs) == 0x50, SplitScreenHUD_m_nameplateContainerObjs);
DSF_LAYOUT_ASSERT(offsetof(SplitScreenHUD, m_nameplateMinScale) == 0x1B0, SplitScreenHUD_m_nameplateMinScale);
DSF_LAYOUT_ASSERT(offsetof(SplitScreenHUD, m_enable3DMarkers) == 0x200, SplitScreenHUD_m_enable3DMarkers);
DSF_LAYOUT_ASSERT(offsetof(SplitScreenHUD, m_vars) == 0x4804, SplitScreenHUD_m_vars);
DSF_LAYOUT_ASSERT(offsetof(SplitScreenHUD, m_pageState4840) == 0x4840, SplitScreenHUD_m_pageState4840);
DSF_LAYOUT_ASSERT(offsetof(SplitScreenHUD, m_previewFlag4878) == 0x4878, SplitScreenHUD_m_previewFlag4878);
DSF_LAYOUT_ASSERT(offsetof(SplitScreenHUD, m_dummyVehicleObjs) == 0x48AC, SplitScreenHUD_m_dummyVehicleObjs);
DSF_LAYOUT_ASSERT(offsetof(SplitScreenHUD, m_previewFlag48B6) == 0x48B6, SplitScreenHUD_m_previewFlag48B6);

// =========================================================================
// TextUtil & GarageMenu
// =========================================================================

int32_t __cdecl TextUtil_WideToLatin1(char *dst, int32_t dstCapacity, const uint16_t *src);

class GarageMenu {
public:
    uint8_t _pad_00[0x1D];   // +0x00..+0x1C
    bool8_t m_isActive;      // +0x1D
    uint8_t _pad_1E[0x12];   // +0x1E..+0x2F
    void   *m_creditsTextObj;// +0x30
    int32_t m_entryMode;     // +0x34
    int32_t m_entryParamB;   // +0x38
    int32_t m_entryParamC;   // +0x3C

    void Reset();
    void SetEntryMode(int32_t entryMode, int32_t paramB, int32_t paramC);
};

DSF_LAYOUT_ASSERT(offsetof(GarageMenu, m_isActive) == 0x1D, GarageMenu_m_isActive);
DSF_LAYOUT_ASSERT(offsetof(GarageMenu, m_creditsTextObj) == 0x30, GarageMenu_m_creditsTextObj);
DSF_LAYOUT_ASSERT(offsetof(GarageMenu, m_entryMode) == 0x34, GarageMenu_m_entryMode);
DSF_LAYOUT_ASSERT(offsetof(GarageMenu, m_entryParamB) == 0x38, GarageMenu_m_entryParamB);
DSF_LAYOUT_ASSERT(offsetof(GarageMenu, m_entryParamC) == 0x3C, GarageMenu_m_entryParamC);

// =========================================================================
// MenuScreen Subclass Constructors (8 classes)
// =========================================================================

class OnlinePausePlayerListScreen : public MenuScreen {
public:
    OnlinePausePlayerListScreen(MenuController *menu, const char *name);
};

DSF_LAYOUT_ASSERT(sizeof(OnlinePausePlayerListScreen) == 0x10, OnlinePausePlayerListScreen_size);

class OnlinePlayerListScreen : public MenuScreen {
public:
    char     m_leaderNameWords[32];  // +0x010..+0x02F
    uint8_t  _pad_030[0x168];       // +0x030..+0x197
    uint8_t  m_connectedSlotIds[8]; // +0x198..+0x19F
    uint8_t  _pad_1A0[0x08];        // +0x1A0..+0x1A7
    uint8_t  m_otherPlayerIds[8];   // +0x1A8..+0x1AF
    int32_t  m_count1B0;            // +0x1B0
    int32_t  m_count1B4;            // +0x1B4
    int32_t  m_count1B8;            // +0x1B8
    bool8_t  m_flag1BC;             // +0x1BC
    bool8_t  m_flag1BD;             // +0x1BD
    bool8_t  m_flag1BE;             // +0x1BE
    bool8_t  m_flag1BF;             // +0x1BF
    bool8_t  m_flag1C0;             // +0x1C0
    uint8_t  _pad_1C1[3];           // +0x1C1..+0x1C3

    OnlinePlayerListScreen(MenuController *menu, const char *name);
};

DSF_LAYOUT_ASSERT(sizeof(OnlinePlayerListScreen) == 0x1C4, OnlinePlayerListScreen_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(OnlinePlayerListScreen, m_leaderNameWords) == 0x10, OnlinePlayerListScreen_m_leaderNameWords);
DSF_LAYOUT_ASSERT(offsetof(OnlinePlayerListScreen, m_connectedSlotIds) == 0x198, OnlinePlayerListScreen_m_connectedSlotIds);
DSF_LAYOUT_ASSERT(offsetof(OnlinePlayerListScreen, m_otherPlayerIds) == 0x1A8, OnlinePlayerListScreen_m_otherPlayerIds);
DSF_LAYOUT_ASSERT(offsetof(OnlinePlayerListScreen, m_count1B0) == 0x1B0, OnlinePlayerListScreen_m_count1B0);
DSF_LAYOUT_ASSERT(offsetof(OnlinePlayerListScreen, m_flag1C0) == 0x1C0, OnlinePlayerListScreen_m_flag1C0);
#endif

class PCPopUpEditboxInputHelper {
public:
    int32_t  m_mode;    // +0x04 (screen +0x5C)
    uint32_t m_field08; // +0x08 (screen +0x60)
    uint32_t m_field0C; // +0x0C (screen +0x64)
    bool8_t  m_flag10;  // +0x10 (screen +0x68)
    uint8_t  _pad_11[3];// +0x11..+0x13
    uint32_t m_field14; // +0x14 (screen +0x6C)
    uint32_t m_field18; // +0x18 (screen +0x70)
    int32_t  m_field1C; // +0x1C (screen +0x74)
    uint32_t m_field20; // +0x20 (screen +0x78)
    bool8_t  m_flag24;  // +0x24 (screen +0x7C)
    uint8_t  _pad_25[3];// +0x25..+0x27
    uint32_t m_field28; // +0x28 (screen +0x80)

    __forceinline PCPopUpEditboxInputHelper()
        : m_mode(4)
        , m_field08(0)
        , m_field0C(0)
        , m_flag10(1)
        , m_field14(0)
        , m_field18(0)
        , m_field1C(-1)
        , m_field20(0)
        , m_flag24(0)
        , m_field28(0)
    {}

    virtual void OnInputEvent() {}
};

DSF_LAYOUT_ASSERT(sizeof(PCPopUpEditboxInputHelper) == 0x2C, PCPopUpEditboxInputHelper_size);

class PCPopUpEditboxScreen : public MenuScreen {
public:
    uint8_t                   _pad_10[0x48];  // +0x10..+0x57
    PCPopUpEditboxInputHelper m_inputHelper;  // +0x58..+0x83
    uint32_t                  m_field84;      // +0x84
    uint32_t                  m_field88;      // +0x88
    uint8_t                   _pad_8C[0x20];  // +0x8C..+0xAB

    PCPopUpEditboxScreen(MenuController *menuCtrl, const char *pageName);
};

DSF_LAYOUT_ASSERT(sizeof(PCPopUpEditboxScreen) == 0xAC, PCPopUpEditboxScreen_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(PCPopUpEditboxScreen, m_inputHelper) == 0x58, PCPopUpEditboxScreen_m_inputHelper);
DSF_LAYOUT_ASSERT(offsetof(PCPopUpEditboxScreen, m_field84) == 0x84, PCPopUpEditboxScreen_m_field84);
DSF_LAYOUT_ASSERT(offsetof(PCPopUpEditboxScreen, m_field88) == 0x88, PCPopUpEditboxScreen_m_field88);
#endif

struct PCFriendsEntryArray {
    uint8_t  m_entriesStorage[100 * 0x3E0]; // +0x00000..+0x1837F
    uint32_t m_count;                       // +0x18380

    PCFriendsEntryArray() : m_count(0) {}
};

DSF_LAYOUT_ASSERT(offsetof(PCFriendsEntryArray, m_count) == 0x18380, PCFriendsEntryArray_m_count);

class PCFriendsScreenBase : public MenuScreen {
public:
    int32_t m_scrollOffset; // +0x00010
    int32_t m_selectedA;    // +0x00014
    int32_t m_selectedB;    // +0x00018
    int32_t m_state1C;      // +0x0001C

    __forceinline PCFriendsScreenBase(MenuController *menuCtrl, const char *pageName)
        : MenuScreen(menuCtrl, pageName)
        , m_scrollOffset(0)
        , m_selectedA(-1)
        , m_selectedB(-1)
        , m_state1C(0)
    {}
};

DSF_LAYOUT_ASSERT(sizeof(PCFriendsScreenBase) == 0x20, PCFriendsScreenBase_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(PCFriendsScreenBase, m_scrollOffset) == 0x10, PCFriendsScreenBase_m_scrollOffset);
DSF_LAYOUT_ASSERT(offsetof(PCFriendsScreenBase, m_state1C) == 0x1C, PCFriendsScreenBase_m_state1C);
#endif

class PCFriendsScreen : public PCFriendsScreenBase {
public:
    PCFriendsEntryArray m_friendEntries; // +0x00020..+0x183A3
    bool8_t             m_needsRefresh;  // +0x183A4
    bool8_t             m_flag183A5;     // +0x183A5
    bool8_t             m_flag183A6;     // +0x183A6
    bool8_t             m_flag183A7;     // +0x183A7

    PCFriendsScreen(MenuController *menuCtrl, const char *pageName);
};

DSF_LAYOUT_ASSERT(sizeof(PCFriendsScreen) == 0x183A8, PCFriendsScreen_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(PCFriendsScreen, m_friendEntries) == 0x20, PCFriendsScreen_m_friendEntries);
DSF_LAYOUT_ASSERT(offsetof(PCFriendsScreen, m_needsRefresh) == 0x183A4, PCFriendsScreen_m_needsRefresh);
#endif

struct OnlineStatDescriptor {
    int32_t m_statId; // +0x00
    int32_t m_value;  // +0x04

    OnlineStatDescriptor()
        : m_statId(-1)
        , m_value(0)
    {}
};

DSF_LAYOUT_ASSERT(sizeof(OnlineStatDescriptor) == 0x08, OnlineStatDescriptor_size);

class OnlineStatsScreen : public MenuScreen {
public:
    int32_t              m_field10;        // +0x010
    uint32_t             m_field14;        // +0x014
    int32_t              m_field18;        // +0x018
    uint32_t             m_field1C;        // +0x01C
    uint32_t             m_field20;        // +0x020
    OnlineStatDescriptor m_statDescs[100]; // +0x024..+0x343

    OnlineStatsScreen(MenuController *menuCtrl, const char *pageName);
};

DSF_LAYOUT_ASSERT(sizeof(OnlineStatsScreen) == 0x344, OnlineStatsScreen_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(OnlineStatsScreen, m_field10) == 0x10, OnlineStatsScreen_m_field10);
DSF_LAYOUT_ASSERT(offsetof(OnlineStatsScreen, m_field18) == 0x18, OnlineStatsScreen_m_field18);
DSF_LAYOUT_ASSERT(offsetof(OnlineStatsScreen, m_statDescs) == 0x24, OnlineStatsScreen_m_statDescs);
#endif

class ConnectingGameScreen : public MenuScreen {
public:
    bool8_t  m_isActive;     // +0x10
    uint8_t  _pad_11[0x2B];  // +0x11..+0x3B
    int32_t  m_natTypes[8];  // +0x3C..+0x5B

    ConnectingGameScreen(MenuController *menuCtrl, const char *pageName);
};

DSF_LAYOUT_ASSERT(sizeof(ConnectingGameScreen) == 0x5C, ConnectingGameScreen_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(ConnectingGameScreen, m_isActive) == 0x10, ConnectingGameScreen_m_isActive);
DSF_LAYOUT_ASSERT(offsetof(ConnectingGameScreen, m_natTypes) == 0x3C, ConnectingGameScreen_m_natTypes);
#endif

class ChallengeRewardsScreen : public MenuScreen {
public:
    uint32_t m_titleHash;   // +0x10
    void    *m_abilityRewardsSprite;   // +0x14
    void    *m_challengeRewardsSprite; // +0x18
    int32_t *m_rewardsPopupVar;        // +0x1C
    void    *m_leaderboardTimeline;    // +0x20
    int32_t  m_loadState;              // +0x24
    uint32_t _pad_28;       // +0x28
    int32_t  m_id2C;        // +0x2C
    int32_t  m_id30;        // +0x30
    bool8_t  m_flag34;      // +0x34
    bool8_t  m_flag35;      // +0x35
    bool8_t  m_flag36;      // +0x36
    uint8_t  _pad_37;       // +0x37

    ChallengeRewardsScreen(MenuController *menuCtrl, const char *pageName);
};

DSF_LAYOUT_ASSERT(sizeof(ChallengeRewardsScreen) == 0x38, ChallengeRewardsScreen_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(ChallengeRewardsScreen, m_titleHash) == 0x10, ChallengeRewardsScreen_m_titleHash);
DSF_LAYOUT_ASSERT(offsetof(ChallengeRewardsScreen, m_abilityRewardsSprite) == 0x14, ChallengeRewardsScreen_m_abilityRewardsSprite);
DSF_LAYOUT_ASSERT(offsetof(ChallengeRewardsScreen, m_challengeRewardsSprite) == 0x18, ChallengeRewardsScreen_m_challengeRewardsSprite);
DSF_LAYOUT_ASSERT(offsetof(ChallengeRewardsScreen, m_rewardsPopupVar) == 0x1C, ChallengeRewardsScreen_m_rewardsPopupVar);
DSF_LAYOUT_ASSERT(offsetof(ChallengeRewardsScreen, m_leaderboardTimeline) == 0x20, ChallengeRewardsScreen_m_leaderboardTimeline);
DSF_LAYOUT_ASSERT(offsetof(ChallengeRewardsScreen, m_loadState) == 0x24, ChallengeRewardsScreen_m_loadState);
DSF_LAYOUT_ASSERT(offsetof(ChallengeRewardsScreen, m_id2C) == 0x2C, ChallengeRewardsScreen_m_id2C);
DSF_LAYOUT_ASSERT(offsetof(ChallengeRewardsScreen, m_flag34) == 0x34, ChallengeRewardsScreen_m_flag34);
#endif

class MultiQuickOptionsMenu : public MenuScreen {
public:
    int32_t  m_subMenuState; // +0x10
    int32_t  m_savedVolumes[4];   // +0x14..+0x23
    int32_t  m_workingVolumes[4]; // +0x24..+0x33
    uint8_t  m_vibrationA;   // +0x34
    uint8_t  m_vibrationB;   // +0x35
    uint8_t  _pad_36[2];     // +0x36..+0x37
    int32_t  m_brightnessA;  // +0x38
    int32_t  m_brightnessB;  // +0x3C

    MultiQuickOptionsMenu(MenuController *menuCtrl, const char *pageName);
};

DSF_LAYOUT_ASSERT(sizeof(MultiQuickOptionsMenu) == 0x40, MultiQuickOptionsMenu_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(MultiQuickOptionsMenu, m_subMenuState) == 0x10, MultiQuickOptionsMenu_m_subMenuState);
DSF_LAYOUT_ASSERT(offsetof(MultiQuickOptionsMenu, m_savedVolumes) == 0x14, MultiQuickOptionsMenu_m_savedVolumes);
DSF_LAYOUT_ASSERT(offsetof(MultiQuickOptionsMenu, m_workingVolumes) == 0x24, MultiQuickOptionsMenu_m_workingVolumes);
DSF_LAYOUT_ASSERT(offsetof(MultiQuickOptionsMenu, m_vibrationA) == 0x34, MultiQuickOptionsMenu_m_vibrationA);
DSF_LAYOUT_ASSERT(offsetof(MultiQuickOptionsMenu, m_brightnessA) == 0x38, MultiQuickOptionsMenu_m_brightnessA);
#endif

// =========================================================================
// IconSelectScreen (3 functions)
// =========================================================================

class IconSelectScreen {
public:
    uint8_t _pad_00[0x2C];         // +0x00..+0x2B
    int32_t m_packPageCounts[50];  // +0x2C..+0xF3

    float GetGridSlotX(int32_t row, int32_t col) const;
    float GetGridSlotY(int32_t row, int32_t col) const;
    int32_t GetPackIndexForPage(int32_t pageIdx) const;
};

DSF_LAYOUT_ASSERT(offsetof(IconSelectScreen, m_packPageCounts) == 0x2C, IconSelectScreen_m_packPageCounts);

// =========================================================================
// OnlineLeaderboardFriendsFilter (1 function)
// =========================================================================

struct LeaderboardFriendResultNode {
    LeaderboardFriendResultNode *m_prev;       // +0x00
    LeaderboardFriendResultNode *m_next;       // +0x04
    uint32_t                     _pad_08;      // +0x08
    uint32_t                     m_friendId;   // +0x0C
    uint8_t                      _pad_10[0x7C];// +0x10..+0x8B
    uint32_t                     m_rank;       // +0x8C
};

DSF_LAYOUT_ASSERT(offsetof(LeaderboardFriendResultNode, m_next) == 0x04, LeaderboardFriendResultNode_m_next);
DSF_LAYOUT_ASSERT(offsetof(LeaderboardFriendResultNode, m_friendId) == 0x0C, LeaderboardFriendResultNode_m_friendId);
DSF_LAYOUT_ASSERT(offsetof(LeaderboardFriendResultNode, m_rank) == 0x8C, LeaderboardFriendResultNode_m_rank);

struct LeaderboardFriendResultSentinel {
    LeaderboardFriendResultNode *m_prev; // +0x00
    LeaderboardFriendResultNode *m_next; // +0x04
};

struct LeaderboardBatchResult {
    uint8_t                         _pad_0000[0x48A4];
    LeaderboardFriendResultSentinel m_resultListSentinel; // +0x48A4
};

DSF_LAYOUT_ASSERT(offsetof(LeaderboardBatchResult, m_resultListSentinel) == 0x48A4, LeaderboardBatchResult_m_resultListSentinel);

template <typename T, int Capacity>
struct LeaderboardFriendPoolList {
    typedef dsf::PoolListLink<T> Link;
    typedef dsf::PoolListNode<T> Node;

    Node    *m_poolFreeHead;
    uint32_t m_freeCount;
    uint32_t m_activeCount;
    Node     m_nodes[Capacity];
    Link     m_sentinel;

    __forceinline void PushBack(const T &val) {
        Node *node = m_poolFreeHead;
        if (m_freeCount != 0) {
            Node *nextFree = node->nextFree;
            new (&node->value) T(val);
            --m_freeCount;
            m_poolFreeHead = nextFree;
        } else {
            new (&node->value) T(val);
            ++m_poolFreeHead;
        }
        ++m_activeCount;
        Link *end = &m_sentinel;
        node->prev = m_sentinel.prev;
        node->next = end;
        m_sentinel.prev->next = node;
        m_sentinel.prev = node;
    }

    __forceinline void Reset() {
        m_poolFreeHead = &m_nodes[0];
        m_freeCount = 0;
        m_activeCount = 0;
        Link *end = &m_sentinel;
        m_sentinel.next = end;
        m_sentinel.prev = end;
    }
};

typedef LeaderboardFriendPoolList<uint32_t, 101> LeaderboardFriendIdList;

DSF_LAYOUT_ASSERT(sizeof(LeaderboardFriendIdList) == 0x4D0, LeaderboardFriendIdList_size);
DSF_LAYOUT_ASSERT(offsetof(LeaderboardFriendIdList, m_sentinel) == 0x4C8, LeaderboardFriendIdList_m_sentinel);

class OnlineLeaderboardFriendsFilter {
public:
    bool8_t                 m_isReady;        // +0x000
    uint8_t                 _pad_001;         // +0x001
    bool8_t                 m_batchInFlight;  // +0x002
    bool8_t                 m_isFiltering;    // +0x003
    uint32_t                m_processedCount; // +0x004
    LeaderboardFriendIdList m_pendingList;    // +0x008..+0x4D7
    LeaderboardFriendIdList m_rankedList;     // +0x4D8..+0x9A7

    bool8_t OnBatchResult(const LeaderboardBatchResult *boardResult);
};

DSF_LAYOUT_ASSERT(offsetof(OnlineLeaderboardFriendsFilter, m_isFiltering) == 0x003, OnlineLeaderboardFriendsFilter_m_isFiltering);
DSF_LAYOUT_ASSERT(offsetof(OnlineLeaderboardFriendsFilter, m_processedCount) == 0x004, OnlineLeaderboardFriendsFilter_m_processedCount);
DSF_LAYOUT_ASSERT(offsetof(OnlineLeaderboardFriendsFilter, m_pendingList) == 0x008, OnlineLeaderboardFriendsFilter_m_pendingList);
DSF_LAYOUT_ASSERT(offsetof(OnlineLeaderboardFriendsFilter, m_rankedList) == 0x4D8, OnlineLeaderboardFriendsFilter_m_rankedList);
DSF_LAYOUT_ASSERT(sizeof(OnlineLeaderboardFriendsFilter) == 0x9A8, OnlineLeaderboardFriendsFilter_size);


// =========================================================================
// SocialMediaSendUpdateScreen & OnlinePassScreen (non-ctor leaf methods)
// =========================================================================

extern int32_t __cdecl WStr_CopySafe(uint16_t *dst, size_t dstCount, const uint16_t *src);

class SocialMediaSendUpdateScreen : public MenuScreen {
public:
    uint8_t  _pad_10[0x08];       // +0x010..+0x017
    uint16_t m_initialText[0xF0]; // +0x018..+0x1F7
    uint32_t _pad_1F8;            // +0x1F8..+0x1FB
    uint32_t m_maxChars;          // +0x1FC

    void SetInitialText(const uint16_t *text, uint32_t maxChars);
};

DSF_LAYOUT_ASSERT(sizeof(SocialMediaSendUpdateScreen) == 0x200, SocialMediaSendUpdateScreen_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(SocialMediaSendUpdateScreen, m_initialText) == 0x018, SocialMediaSendUpdateScreen_text);
DSF_LAYOUT_ASSERT(offsetof(SocialMediaSendUpdateScreen, m_maxChars) == 0x1FC, SocialMediaSendUpdateScreen_maxChars);
#endif

class OnlinePassScreen : public MenuScreen {
public:
    uint8_t _pad_10[0x68];             // +0x10..+0x77
    int32_t m_trialSecondsRemaining;   // +0x78
    uint8_t _pad_7C[0x0C];             // +0x7C..+0x87
    bool8_t m_resultDispatched;        // +0x88
    bool8_t m_isTrialMode;             // +0x89
    bool8_t m_flag8A;                  // +0x8A
    bool8_t m_canPurchasePass;         // +0x8B
    void   *m_completionCallback;      // +0x8C
    uint8_t _pad_90[0x58];             // +0x90..+0xE7

    void Configure(
        void *callback,
        bool8_t isTrial,
        bool8_t flagA,
        bool8_t canPurchase,
        int32_t trialSecondsRemaining);
};

DSF_LAYOUT_ASSERT(sizeof(OnlinePassScreen) == 0xE8, OnlinePassScreen_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(OnlinePassScreen, m_trialSecondsRemaining) == 0x78, OnlinePassScreen_trialSecs);
DSF_LAYOUT_ASSERT(offsetof(OnlinePassScreen, m_resultDispatched) == 0x88, OnlinePassScreen_dispatched);
DSF_LAYOUT_ASSERT(offsetof(OnlinePassScreen, m_isTrialMode) == 0x89, OnlinePassScreen_isTrial);
DSF_LAYOUT_ASSERT(offsetof(OnlinePassScreen, m_canPurchasePass) == 0x8B, OnlinePassScreen_canPurchase);
DSF_LAYOUT_ASSERT(offsetof(OnlinePassScreen, m_completionCallback) == 0x8C, OnlinePassScreen_cb);
#endif

int32_t SplitScreenComp_GetSelectedModeIndex();

int32_t SplitScreenComp_GetSelectedModeId();

int32_t SplitScreenCoop_GetSelectedModeIndex();

int32_t SplitScreenCoop_GetSelectedMissionId();

void SplitScreenMainMenu_ClearFreeDriveFlag();

class MenuScreenFactory {
public:
    MenuScreenFactory *m_next;     // +0x04
    MenuScreen        *m_instance; // +0x08
    const char        *m_pageName; // +0x0C

    virtual void VSlot00();
    virtual void Attach(MenuController *ctrl);
    virtual void DestroyInstance();
};
DSF_LAYOUT_ASSERT(offsetof(MenuScreenFactory, m_instance) == 0x08, MenuScreenFactory_m_instance);
DSF_LAYOUT_ASSERT(offsetof(MenuScreenFactory, m_pageName) == 0x0C, MenuScreenFactory_m_pageName);

struct OptionValueList {
    int32_t m_values[26]; // +0x00..+0x67
    int32_t m_count;      // +0x68

    __forceinline const int32_t *Begin() const { return m_values; }
    __forceinline const int32_t *End() const { return m_values + m_count; }
};
DSF_LAYOUT_ASSERT(sizeof(OptionValueList) == 0x6C, OptionValueList_size);
DSF_LAYOUT_ASSERT(offsetof(OptionValueList, m_count) == 0x68, OptionValueList_m_count);

class OptionItemController : public MenuScreen {
public:
    const char     *m_varName;     // +0x10
    int32_t        *m_varPtr;      // +0x14
    OptionValueList m_optionList;  // +0x18..+0x83
    bool8_t         m_initialized; // +0x84
    uint8_t         _pad_85[3];

    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual int32_t GetCurrentValue();

    int32_t FindSelectedIndex();
};
DSF_LAYOUT_ASSERT(offsetof(OptionItemController, m_optionList) == 0x18, OptionItemController_m_optionList);
DSF_LAYOUT_ASSERT(offsetof(OptionItemController, m_initialized) == 0x84, OptionItemController_m_initialized);

int32_t __cdecl SplitScreenUI_ParseTrailingDecimal(const char *str);

#endif // DSF_UISCREENSLEAVES_H
