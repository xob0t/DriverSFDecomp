#include "ui/UiScreensLeaves.h"

// =========================================================================
// SplitScreenHUDVars & SplitScreenHUD (3 functions)
// =========================================================================

// FUNCTION: DRIVER 0x006DAFD0 SIZE 0x3A
SplitScreenHUDVars::SplitScreenHUDVars() {
    m_var00 = 0;
    m_var04 = 0;
    m_var08 = 0;
    m_var0C = 0;
    m_var10 = 0;
    m_var14 = 0;
    for (int32_t i = 0; i < 2; ++i) {
        m_varPlayerA[i] = 0;
        m_varZapBlocked[i] = 0;
        m_varZapCursor[i] = 0;
        m_varPlayerD[i] = 0;
        m_zapBlockedCached[i] = 0;
    }
}

// FUNCTION: DRIVER 0x006DB140
void SplitScreenHUD::Reset() {
    m_pageState4840 = 0;
    m_previewFlag4878 = 0;
    m_dummyVehicleObjs[0] = 0;
    m_dummyVehicleObjs[1] = 0;
    m_previewFlag48B6 = 0;

    memset(m_nameplateContainerObjs, 0, sizeof(m_nameplateContainerObjs));
    memset(m_nameplateTextObjs, 0, sizeof(m_nameplateTextObjs));
    memset(m_nameplateSecondaryObjs, 0, sizeof(m_nameplateSecondaryObjs));

    m_nameplateMinScale = 0.3f;
    m_nameplateMaxScale = 0.7f;
    m_nameplateOnscreenMaxDist = 280.0f;
    m_nameplateOffscreenMaxDist = 50.0f;
    m_nameplateFadeStartDist = 100.0f;
    m_nameplateBaseAlpha = 0.7f;
    m_markerScaleNearDist = 100.0f;
    m_markerScaleFarDist = 300.0f;
    m_markerScaleFar = 0.0f;
    m_markerScaleNear = 0.7f;
    m_worldYOffsetNear = 2.0f;
    m_worldYOffsetFar = 5.0f;
    m_worldYOffsetMinDist = 40.0f;
    m_worldYOffsetMaxDist = 150.0f;

    m_enable3DMarkers = 0;
    m_enableNameplates = 1;
}

// FUNCTION: DRIVER 0x006DB3A0
void SplitScreenHUD::SetZapCursorState(bool8_t active, bool8_t blocked, int32_t playerIndex) {
    if (m_vars.m_varZapCursor[playerIndex] != 0) {
        *m_vars.m_varZapCursor[playerIndex] = (active != 0 && blocked == 0) ? 1 : 0;
    }
    if (m_vars.m_varZapBlocked[playerIndex] != 0) {
        bool8_t isBlocked = (active != 0 && blocked != 0) ? 1 : 0;
        if (m_vars.m_zapBlockedCached[playerIndex] != isBlocked) {
            *m_vars.m_varZapBlocked[playerIndex] = (isBlocked != 0) ? 1 : 0;
            m_vars.m_zapBlockedCached[playerIndex] = isBlocked;
        }
    }
}

// =========================================================================
// TextUtil & GarageMenu (3 functions)
// =========================================================================

// FUNCTION: DRIVER 0x006DBFF0
int32_t __cdecl TextUtil_WideToLatin1(char *dst, int32_t dstCapacity, const uint16_t *src) {
    if (dst == 0 || dstCapacity == 0) {
        return -1;
    }
    if (src == 0) {
        *dst = '\0';
        return -1;
    }
    while (*src != 0 && --dstCapacity != 0) {
        uint16_t ch = *src++;
        if (ch > 0xFFu) {
            ch = '_';
        }
        *dst++ = static_cast<char>(ch);
    }
    *dst = '\0';
    return 0;
}

// FUNCTION: DRIVER 0x006DCDC0
void GarageMenu::Reset() {
    m_isActive = 0;
    m_creditsTextObj = 0;
    m_entryMode = -1;
    m_entryParamB = 1;
    m_entryParamC = 0;
}

// FUNCTION: DRIVER 0x006DCED0
void GarageMenu::SetEntryMode(int32_t entryMode, int32_t paramB, int32_t paramC) {
    m_entryMode = entryMode;
    m_entryParamB = paramB;
    m_entryParamC = paramC;
}

// =========================================================================
// MenuScreen Subclass Constructors (8 functions)
// =========================================================================









// =========================================================================
// IconSelectScreen (3 functions)
// =========================================================================

// FUNCTION: DRIVER 0x006EB450 SIZE 0xEC
float IconSelectScreen::GetGridSlotX(int32_t row, int32_t col) const {
    float result = 0.0f;
    switch (col) {
    case 0:
        if (row == 0) {
            result = 615.0f;
        } else {
            result = 626.0f;
        }
        break;
    case 1:
        if (row == 0) {
            result = 695.0f;
        } else {
            result = 705.0f;
        }
        break;
    case 2:
        if (row == 0) {
            result = 776.0f;
        } else {
            result = 787.0f;
        }
        break;
    case 3:
        if (row == 0) {
            result = 858.0f;
        } else {
            result = 869.0f;
        }
        break;
    }
    return result;
}

// FUNCTION: DRIVER 0x006EB540 SIZE 0xEC
float IconSelectScreen::GetGridSlotY(int32_t row, int32_t col) const {
    float result = 0.0f;
    switch (col) {
    case 0:
        if (row == 0) {
            result = 279.0f;
        } else {
            result = 362.0f;
        }
        break;
    case 1:
        if (row == 0) {
            result = 271.0f;
        } else {
            result = 354.0f;
        }
        break;
    case 2:
        if (row == 0) {
            result = 263.0f;
        } else {
            result = 343.0f;
        }
        break;
    case 3:
        if (row == 0) {
            result = 253.0f;
        } else {
            result = 333.0f;
        }
        break;
    }
    return result;
}

// FUNCTION: DRIVER 0x006EB770
int32_t IconSelectScreen::GetPackIndexForPage(int32_t pageIdx) const {
    int32_t packIdx = 0;
    int32_t sum = 0;
    for (int32_t i = 0; i < 50; ++i) {
        if (sum >= pageIdx) {
            packIdx = i;
            break;
        }
        sum += m_packPageCounts[i];
    }
    return packIdx;
}

// =========================================================================
// OnlineLeaderboardFriendsFilter (1 function)
// =========================================================================

// FUNCTION: DRIVER 0x006EDD80
bool8_t OnlineLeaderboardFriendsFilter::OnBatchResult(const LeaderboardBatchResult *boardResult) {
    if (m_isFiltering) {
        const LeaderboardFriendResultNode *end =
            reinterpret_cast<const LeaderboardFriendResultNode *>(&boardResult->m_resultListSentinel);
        for (const LeaderboardFriendResultNode *it = boardResult->m_resultListSentinel.m_next;
             it != end;
             it = it->m_next)
        {
            if (it->m_rank != 0) {
                m_rankedList.PushBack(it->m_friendId);
            }
        }
        if (m_processedCount >= m_pendingList.m_activeCount) {
            m_isFiltering = 0;
            m_pendingList.Reset();
            m_isReady = 1;
        }
        m_batchInFlight = 0;
        return 1;
    }
    return 0;
}

// =========================================================================
// SocialMediaSendUpdateScreen & OnlinePassScreen (2 functions)
// =========================================================================

// FUNCTION: DRIVER 0x007137D0
void SocialMediaSendUpdateScreen::SetInitialText(const uint16_t *text, uint32_t maxChars) {
    m_maxChars = maxChars;
    WStr_CopySafe(m_initialText, 0xF0, text);
}

// FUNCTION: DRIVER 0x00713B40
void OnlinePassScreen::Configure(
    void *callback,
    bool8_t isTrial,
    bool8_t flagA,
    bool8_t canPurchase,
    int32_t trialSecondsRemaining)
{
    m_completionCallback = callback;
    m_isTrialMode = isTrial;
    m_flag8A = flagA;
    m_canPurchasePass = canPurchase;
    m_trialSecondsRemaining = trialSecondsRemaining;
}

// PC 1.04 zero-filled storage.
int32_t g_SplitScreenCompSelectedModeIndex = 0; // 0x012495E0
int32_t g_SplitScreenCompSelectedModeId = 0; // 0x012495E4
int32_t g_SplitScreenCoopSelectedModeIndex = 0; // 0x012497C8
int32_t g_SplitScreenCoopSelectedMissionId = 0; // 0x012497CC
bool8_t g_SplitScreenFreeDriveSelected = 0; // 0x01249B57

// FUNCTION: DRIVER 0x00703B20
int32_t SplitScreenComp_GetSelectedModeIndex() {
    return g_SplitScreenCompSelectedModeIndex;
}

// FUNCTION: DRIVER 0x00703B30
int32_t SplitScreenComp_GetSelectedModeId() {
    return g_SplitScreenCompSelectedModeId;
}

// FUNCTION: DRIVER 0x00704CB0
int32_t SplitScreenCoop_GetSelectedModeIndex() {
    return g_SplitScreenCoopSelectedModeIndex;
}

// FUNCTION: DRIVER 0x00704CC0
int32_t SplitScreenCoop_GetSelectedMissionId() {
    return g_SplitScreenCoopSelectedMissionId;
}

// FUNCTION: DRIVER 0x00706E10
void SplitScreenMainMenu_ClearFreeDriveFlag() {
    g_SplitScreenFreeDriveSelected = 0;
}

// FUNCTION: DRIVER 0x006FCC00
void MenuScreenFactory::DestroyInstance() {
    if (m_instance != 0) {
        delete m_instance;
        m_instance = 0;
    }
}

// FUNCTION: DRIVER 0x00701E20
int32_t OptionItemController::FindSelectedIndex() {
    int32_t current = GetCurrentValue();
    const int32_t *it = std::find(m_optionList.Begin(), m_optionList.End(), current);
    if (it != m_optionList.End()) {
        return static_cast<int32_t>(it - m_optionList.Begin());
    }
    return 0;
}

// FUNCTION: DRIVER 0x00703BC0
int32_t __cdecl SplitScreenUI_ParseTrailingDecimal(const char *str) {
    int32_t result = 0;
    size_t len = strlen(str);
    if (len > 1) {
        int32_t digitCount = 1;
        int32_t placeValue = 1;
        const char *p = str + len - 1;
        do {
            uint32_t digit = static_cast<uint32_t>(*p - '0');
            if (digit > 9u) {
                return result;
            }
            ++digitCount;
            result += static_cast<int32_t>(digit) * placeValue;
            --p;
            placeValue *= 10;
        } while (digitCount < 10);
    }
    return result;
}
