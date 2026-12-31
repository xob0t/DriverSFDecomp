#ifndef DSF_DECOMP_UI_MENU_SCREEN_H
#define DSF_DECOMP_UI_MENU_SCREEN_H

#include <stddef.h>
#include "common/dsf_integer_types.h"

class MenuController;
class MmDkPage;

// Page event dispatch uses the first eight virtual slots.
class MenuScreen {
public:
    MenuController *m_menuController; // +0x04
    MmDkPage       *m_mmdkPage;       // +0x08
    const char     *m_pageName;       // +0x0C

    virtual void VSlot00();                                  // +0x00 (slot 0)
    virtual void OnEvent5();                                 // +0x04 (slot 1)
    virtual void OnEvent6();                                 // +0x08 (slot 2)
    virtual void OnEvent2(uint32_t argA, uint32_t argB);     // +0x0C (slot 3)
    virtual void OnEvent1(uint32_t argA, uint32_t argB);     // +0x10 (slot 4)
    virtual void OnEvent0(uint32_t argA, uint32_t argB);     // +0x14 (slot 5)
    virtual void OnEvent3(uint32_t argA, uint32_t argB);     // +0x18 (slot 6)
    virtual void OnEvent4();                                 // +0x1C (slot 7)

    MmDkPage *GetPage();
    MenuController *GetController();
    const char *GetPageName();
    void DispatchPageEvent(uint32_t argA, uint32_t argB, uint32_t eventKind);
};

class SplitScreenMenuScreen : public MenuScreen {
public:
    int32_t m_savedCursorIndices[2];
    void ResetCursors();
};

class GarageChallengesScreen : public MenuScreen {
public:
    uint8_t m_pad10[0x34];
    int32_t m_challengeIds[20];
    int32_t GetChallengeIdAtIndex(int32_t index) const;
};

extern int32_t g_SplitScreenCompRoundWinners[7];
extern int32_t g_SplitScreenCompRoundMedalsP2[7];
extern int32_t g_SplitScreenCompRoundMedalsP1[7];
void __cdecl SplitScreenCompSeries_SetRoundResult(int32_t round, int32_t p1, int32_t p2, int32_t winner);

#define MENUSCREEN_STATIC_ASSERT(cond, field) typedef char assert_MenuScreen_##field[(cond) ? 1 : -1]
MENUSCREEN_STATIC_ASSERT(sizeof(SplitScreenMenuScreen) == 0x18, split_screen_prefix);
MENUSCREEN_STATIC_ASSERT(sizeof(GarageChallengesScreen) == 0x94, garage_challenges_prefix);
MENUSCREEN_STATIC_ASSERT(sizeof(MenuScreen) == 0x10, size);
#if defined(_MSC_VER) && !defined(__clang__)
MENUSCREEN_STATIC_ASSERT(offsetof(MenuScreen, m_menuController) == 4, m_menuController);
MENUSCREEN_STATIC_ASSERT(offsetof(MenuScreen, m_mmdkPage) == 8, m_mmdkPage);
MENUSCREEN_STATIC_ASSERT(offsetof(SplitScreenMenuScreen, m_savedCursorIndices) == 0x10, saved_cursors);
MENUSCREEN_STATIC_ASSERT(offsetof(GarageChallengesScreen, m_challengeIds) == 0x44, challenge_ids);
MENUSCREEN_STATIC_ASSERT(offsetof(MenuScreen, m_pageName) == 12, m_pageName);
#endif
#undef MENUSCREEN_STATIC_ASSERT

#endif // DSF_DECOMP_UI_MENU_SCREEN_H
