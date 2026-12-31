#include "ui/DialogStringIds.h"
#include "ui/GarageManager.h"
#include "ui/PreviewIcons.h"
#include "ui/FrontendSingleplayerHud.h"

// =========================================================================
// MenuScreen & MmDk Render Job
// =========================================================================

// FUNCTION: DRIVER 0x006CC860 SIZE 0x8C
void MenuScreen::DispatchWidgetEvent(
    uint32_t a1, uint32_t a2, uint32_t eventKind, uint32_t a4, uint32_t a5)
{
    switch (eventKind) {
    case 0:
        OnWidgetEvent0(a1, a2, a4, a5);
        break;
    case 1:
        OnWidgetEvent1(a1, a2, a4, a5);
        break;
    case 4:
        OnWidgetEvent4(a1, a2, a4, a5);
        break;
    case 5:
        OnWidgetEvent5(a1, a2, a4, a5);
        break;
    default:
        break;
    }
}

// FUNCTION: DRIVER 0x006CC930
MmDkMenu *MenuScreen::GetMenu() const {
    return m_menuController->m_mmdkMenu;
}

// FUNCTION: DRIVER 0x006CC940
int32_t MenuScreen::BindWidgetCallback(const char *objectName, uint32_t arg2, uint32_t arg3) {
    if (m_mmdkPage != 0) {
        MmDkObject *obj = m_mmdkPage->FindObject(objectName, -1);
        if (obj != 0) {
            MmDkResourceEntry *entry = obj->GetResourceEntry(4);
            if (entry != 0 && entry->m_resource != 0) {
                return entry->m_resource->RegisterPageBinding(arg2, arg3, this);
            }
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006CC9F0
MenuScreen::MenuScreen(MenuController *controller, const char *pageName)
    : m_menuController(controller)
    , m_mmdkPage(0)
    , m_pageName(pageName)
{
    m_mmdkPage = controller->GetMmDkMenuOrdered()->FindPage(pageName);
}

// FUNCTION: DRIVER 0x006CCA30
ShiftSectorStateSentinelDword::ShiftSectorStateSentinelDword()
    : m_value(0xFFFFFFFFu)
{
}

// FUNCTION: DRIVER 0x006CCA40
MmDkRenderParams::MmDkRenderParams(
    float a0, float a1, float a2, float a3, float a4,
    uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8)
    : m_f00(a0)
    , m_f04(a1)
    , m_f08(a2)
    , m_f0C(a3)
    , m_f10(a4)
    , m_u14(a5)
    , m_u18(a6)
    , m_u1C(a7)
    , m_u20(a8)
{
}

// FUNCTION: DRIVER 0x006CCAA0
void __stdcall MenuRenderJob_Execute(MenuRenderJob *job) {
    ShiftSectorStateSentinelDword sentinel;
    MmDkThreadRenderState renderState;
    if (!job->m_affinityGuard.IsCurrentThread()) {
        job->m_renderSetup->BindToCurrentThread();
        g_TlsMmDkSentinel = &sentinel;
        g_TlsMmDkRenderState = &renderState;
    }
    for (int32_t i = 0; i < job->m_count; ++i) {
        job->m_menus[i]->Render(job->m_renderContexts[i]);
    }
}

// =========================================================================
// FrontEndMenuController & FrontEndMenuDescriptor
// =========================================================================

// FUNCTION: DRIVER 0x006CCD20
void FrontEndMenuController::ResetState() {
    m_field74 = 0;
    m_fieldD3E = 0;
    m_fieldD40 = 0;
    m_newsTickerIndex = 0;
    m_newsTickerStarted = 0;
    m_newsTickerEnabled = 0;
    m_bgMovieActive = 0;
}

// FUNCTION: DRIVER 0x006CCEE0
void FrontEndMenuController::DisableNewsTicker() {
    m_newsTickerEnabled = 0;
}

// FUNCTION: DRIVER 0x006CCEF0
void FrontEndMenuController::ClearAndEnableNewsTicker() {
    SetTextWideString("NewsTickerScroller", reinterpret_cast<const uint16_t *>(L""));
    m_newsTickerEnabled = 1;
}

// FUNCTION: DRIVER 0x006CCF60
void FrontEndMenuController::StartBackgroundMovie() {
    if (!m_bgMovieActive) {
        m_bgMovie.Play();
        m_bgMovieActive = 1;
    }
}

// FUNCTION: DRIVER 0x006CCF80
void FrontEndMenuController::StopBackgroundMovie() {
    m_bgMovie.Stop();
    m_bgMovieActive = 0;
}

// FUNCTION: DRIVER 0x006CCFB0
void FrontEndMenuController::DrawBackgroundMovie(void *renderCtx) {
    m_bgMovie.Draw(renderCtx);
    _ReadWriteBarrier();
}

// FUNCTION: DRIVER 0x006CCFD0
FrontEndMenuController::FrontEndMenuController(MenuDescriptor *descriptor)
    : MenuController(descriptor, 5)
    , m_menuVars()
    , m_profileStatsDisplay()
    , m_callbackTrackerList()
    , m_bgMovie()
{
    MenuController *self = this;
    self->ResetState();
}

// FUNCTION: DRIVER 0x006CD060
void FrontEndMenuController::OnMenuLoaded() {
    ResetState();
    m_field74 = m_mmdkMenu->GetMainContext();
    m_fieldD38 = 0;
    m_menuVars.Bind(m_mmdkMenu);
    *m_menuVars.Multiplayer_on = 0;
    *m_menuVars.Splitscreen_on = 0;
    *m_menuVars.Continue_on = 0;
    *m_menuVars.Newgame_on = 0;
    *m_menuVars.Devmenu_on = 0;
    m_fieldD3C = 1;
    m_fieldD3D = 0;
    m_newsTickerIndex = 0;
    m_newsTickerEnabled = 0;
    m_bgMovieActive = 0;
    if (m_mmdkMenu != 0) {
        m_mmdkMenu->GotoPage(g_FrontEnd_InitialPageName);
    }
    m_isActive = 0;
    SetTextWideString("NewsTickerScroller", reinterpret_cast<const uint16_t *>(L""));
    Engine *eng = Engine::Get();
    if (eng->m_onlineAccountService != 0) {
        if (eng->m_onlineAccountService->GetLoginState() == 1) {
            SetVarInt("LinkActive", 1);
        } else {
            SetVarInt("LinkActive", 0);
        }
    }
    MenuController *social = MenuRegistry_GetControllerById(11);
    social->SetVarInt("iChapter_Title", 0);
    social->SetVarInt("iChapter_Title_Text", 0);
    SocialOverlayMenuController *social2 = static_cast<SocialOverlayMenuController *>(MenuRegistry_GetControllerById(11));
    if (social2 != 0) {
        social2->SetFromSPorMP(0);
    }
}

// FUNCTION: DRIVER 0x006CD4E0
void FrontEndMenuController::ReturnToPressStart() {
    Engine *eng = Engine::Get();
    ErrorMessageManager *errMgr = &eng->m_frontendOverlayManager->m_errorMessageManager;
    if (errMgr != 0) {
        errMgr->AbortAllExceptPriority1();
    }
    if (m_mmdkMenu != 0) {
        m_mmdkMenu->GotoPage(g_FrontEnd_InitialPageName);
    }
    RestoreBrowserVars();
    g_FrontEnd_LastReturnPageHash = 0xFFFFFFFFu;
    m_isActive = 1;
    StartBackgroundMovie();
}

// FUNCTION: DRIVER 0x006CDD20
void __cdecl FrontEndMenuController::RefreshChallengeSelectScreen() {
    Engine *eng = Engine::Get();
    GamerTagManager *gamerTagMgr = eng->m_gamerTagManager;
    if (gamerTagMgr != 0) {
        gamerTagMgr->RefreshUnlocks(1, 1);
        MenuController *fe = MenuRegistry_GetControllerById(5);
        if (fe != 0) {
            ChallengeBrowserScreen *scr = static_cast<ChallengeBrowserScreen *>(fe->FindScreen("ChallengeSelect"));
            if (scr != 0) {
                scr->RefreshCategoryCounts();
                scr->RefreshItemList();
            }
        }
    }
}

// FUNCTION: DRIVER 0x006CDD80
void FrontEndMenuController::OnEnterGameplay() {
    StopBackgroundMovie();
    m_fieldD38 = 0;
    SaveBrowserStateBeforeGame();
}

// FUNCTION: DRIVER 0x006CDDB0
void FrontEndMenuController::OnReturnFromGameplay() {
    ReturnToMainMenu();
    m_isActive = 1;
    StartBackgroundMovie();
}

// FUNCTION: DRIVER 0x006CDDE0
void FrontEndMenuController::OnEnterExtrasOrStats() {
    bool8_t started = 0;
    CallLuaFunction("hasSinglePlayerBeenStarted", ">b", &started);
    *m_menuVars.noSavedData = (started == 0);
    MmDkPage *page = m_mmdkMenu->FindPage("Statistics");
    void *listObj = FindList("StatisticDataList_values", page);
    m_profileStatsDisplay.PopulateMmDkList(listObj);
    RefreshAchievementsPage();
}

// FUNCTION: DRIVER 0x006CE1A0
FrontEndMenuController *FrontEndMenuController::ScalarDeletingDtor(uint8_t flags) {
    this->FrontEndMenuController::~FrontEndMenuController();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x006CE1E0
MenuController *FrontEndMenuDescriptor::GetController() {
    if (m_controller == 0) {
        m_controller = new FrontEndMenuController(this);
    }
    return m_controller;
}

// =========================================================================
// HudUnlock* & HudMenuVars
// =========================================================================

// FUNCTION: DRIVER 0x006CE220
HudUnlockProgressItem::HudUnlockProgressItem(const HudUnlockProgressItem &rhs) {
    m_f00 = rhs.m_f00;
    m_field04 = rhs.m_field04;
    m_field08 = rhs.m_field08;
    m_currentVal = rhs.m_currentVal;
    m_targetVal = rhs.m_targetVal;
    Str_CopySafe(m_str1, 16, rhs.m_str1);
    Str_CopySafe(m_str2, 16, rhs.m_str2);
}

// FUNCTION: DRIVER 0x006CE270
HudUnlockItem::HudUnlockItem(const HudUnlockItem &rhs) {
    m_f00 = rhs.m_f00;
    m_f04 = rhs.m_f04;
    m_priority = rhs.m_priority;
    m_f0C = rhs.m_f0C;
    m_f10 = rhs.m_f10;
    m_f34 = rhs.m_f34;
    Str_CopySafe(m_str1, 16, rhs.m_str1);
    Str_CopySafe(m_str2, 16, rhs.m_str2);
}

// FUNCTION: DRIVER 0x006CE2D0
HudUnlockBatchItem::HudUnlockBatchItem(const HudUnlockBatchItem &rhs) {
    m_f00 = rhs.m_f00;
    m_count = rhs.m_count;
    m_priority = rhs.m_priority;
    m_f0C = rhs.m_f0C;
    int32_t i = 0;
    for (; i < m_count; ++i) {
        m_idsA[i] = rhs.m_idsA[i];
        m_idsB[i] = rhs.m_idsB[i];
    }
    for (; i < 30; ++i) {
        m_idsA[i] = -1;
        m_idsB[i] = -1;
    }
    Str_CopySafe(m_str1, 16, rhs.m_str1);
    Str_CopySafe(m_str2, 16, rhs.m_str2);
}

// FUNCTION: DRIVER 0x006CE380
HudMenuVars::HudMenuVars() {
    iCarSpeed = 0;
    iCarSpeed_p2 = 0;
    iCar_Damage = 0;
    iSpeedometer_Km = 0;
    L_iMinimap_Display = 0;
    L_iMinimap_SS_Display = 0;
    iDare_Accept = 0;
    iShowPIP = 0;
    iShowPreviewPIP = 0;
    iWillpower_Reward = 0;
    L_Dare_Complete_Playing = 0;
    iZapThumbnail = 0;
    L_iZapThumbnail = 0;
    iZap_Reticule = 0;
    iZap_Blocked = 0;
    iGoogleMap_Display = 0;
    iSS_p1_zap_cursor = 0;
    iSS_p2_zap_cursor = 0;
    PC_OfflineMode = 0;
    for (int32_t i = 0; i < 2; ++i) {
        iSS_zap_stats_show[i] = 0;
        iSS_zap_blocked[i] = 0;
        m_flags64[i] = 0;
    }
}

// =========================================================================
// SingleplayerHUD
// =========================================================================

// FUNCTION: DRIVER 0x006CE5A0
void SingleplayerHUD::OnMenuLoaded() {
    m_masterPage = 0;
    m_focusButtonTextObj = 0;
    ResetState();
    m_focusButtonTextObj = FindTextResource("focus_button_text_01");
    SocialOverlayMenuController *social = static_cast<SocialOverlayMenuController *>(MenuRegistry_GetControllerById(11));
    if (social != 0) {
        social->SetFromSPorMP(0);
    }
}

// FUNCTION: DRIVER 0x006CE5F0
void SingleplayerHUD::ResetZapVehiclePreview(int32_t playerIndex) {
    m_zapVehiclePreviewSlots[playerIndex].Reset();
}

// FUNCTION: DRIVER 0x006CE610
void SingleplayerHUD::SetZapStatsSuppressed(bool8_t suppressed) {
    m_zapStatsSuppressed = suppressed;
}

// FUNCTION: DRIVER 0x006CE620
void SingleplayerHUD::SetTextWidgetText(const char *name, const char *s) {
    MenuController::SetTextString(name, s);
}

// FUNCTION: DRIVER 0x006CE630
uint32_t SingleplayerHUD::GetMaxVisibleDares() const {
    return m_maxVisibleDares;
}

// FUNCTION: DRIVER 0x006CE640
void SingleplayerHUD::SetMusicArtist(char *text) {
    text[0x100] = '\0';
    SetTextWidgetText("music_artist", text);
}

// FUNCTION: DRIVER 0x006CE660
void SingleplayerHUD::SetMusicTrack(char *text) {
    text[0x100] = '\0';
    SetTextWidgetText("music_track", text);
}

// FUNCTION: DRIVER 0x006CE680
void SingleplayerHUD::ShowMusicPlayerBanner() {
    if (*m_varUnlocksDisplayStopped != 0) {
        SetVarInt("iMusicPlayer_Display", 1);
    }
}

// FUNCTION: DRIVER 0x006CE6A0
void SingleplayerHUD::AddFocusButtonPrompt(
    uint32_t index, const char *text, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    if (index < 10) {
        Str_CopySafe(m_focusButtonLabels[index], 64, text);
        m_focusButtonRects[index].m_a = a;
        m_focusButtonRects[index].m_b = b;
        m_focusButtonRects[index].m_c = c;
        m_focusButtonRects[index].m_d = d;
        m_focusButtonStates[index] = 0;
        ++m_focusButtonCount;
    }
}

// FUNCTION: DRIVER 0x006CE850
void SingleplayerHUD::AdvanceFocusButtonIndex() {
    if (m_focusButtonIndex < m_focusButtonCount - 1) {
        ++m_focusButtonIndex;
    }
}

// FUNCTION: DRIVER 0x006CE870
void SingleplayerHUD::ClearFocusButtons() {
    m_focusButtonIndex = 0;
    m_focusButtonCount = 0;
}

// FUNCTION: DRIVER 0x006CE880
void SingleplayerHUD::SetFocusButtonIndex(uint32_t index) {
    if (index < m_focusButtonCount) {
        m_focusButtonIndex = index;
    }
}

// FUNCTION: DRIVER 0x006CE8A0
void SingleplayerHUD::QueueWorldNumericMarker(Mat44f transform, uint32_t value) {
    if (m_worldNumericMarkerCount < 9) {
        m_worldNumericMarkers[m_worldNumericMarkerCount].m_transform = transform;
        m_worldNumericMarkers[m_worldNumericMarkerCount].m_value = value;
        ++m_worldNumericMarkerCount;
    }
}

// FUNCTION: DRIVER 0x006CE8F0
void SingleplayerHUD::SetHeliCursorPos(Vec4f pos) {
    if (m_helicopterCursorObj != 0) {
        SetObjectPosX(m_helicopterCursorObj, pos.x);
        SetObjectPosY(m_helicopterCursorObj, pos.y);
    }
}

// FUNCTION: DRIVER 0x006CE930
bool SingleplayerHUD::IsGoogleMapVisible() const {
    if (m_mmdkMenu != 0) {
        return (*m_menuVars.iGoogleMap_Display) != 0 ? true : false;
    }
    return false;
}

// FUNCTION: DRIVER 0x006CE950
void SingleplayerHUD::SetGoogleMapVisible(bool visible) {
    if (visible) {
        *m_menuVars.iGoogleMap_Display = 1;
    } else {
        *m_menuVars.iGoogleMap_Display = 0;
    }
}

// FUNCTION: DRIVER 0x006CEC00
void SingleplayerHUD::SetMaxVisibleDares(uint32_t maxVisible) {
    if (maxVisible <= 5) {
        m_maxVisibleDares = maxVisible;
        if (maxVisible > 0) {
            *m_dareSlots[maxVisible - 1].m_progressVar = 0;
            *m_dareSlots[m_maxVisibleDares - 1].m_stateVar = -1;
        }
        for (uint32_t i = m_maxVisibleDares; i <= 5; ++i) {
            *m_dareSlots[i].m_progressVar = 0;
            *m_dareSlots[i].m_stateVar = -1;
        }
    }
}

// FUNCTION: DRIVER 0x006CEC80
void SingleplayerHUD::SetCreditsDisplayEnabled(bool enabled) {
    int32_t visibleInt = enabled ? 1 : 0;
    bool hasAny = false;
    m_creditsDisplayEnabled = enabled;
    for (HudCreditEntry *it = m_creditHashTable.m_listHead; it != 0; it = it->m_listNext) {
        if (it->m_slotIndex != -1) {
            *m_creditLineSlots[it->m_slotIndex].m_visibleVar = visibleInt;
        }
        hasAny = true;
    }
    *m_menuVars.iCredits_Bank = (enabled && hasAny) ? 1 : 0;
}

// FUNCTION: DRIVER 0x006CEF20
void SingleplayerHUD::SetDareProgress(uint32_t dareId, float progress) {
    HudDareIter it = FindDareIter(dareId);
    if (it.m_node != 0) {
        it.m_node->m_progress = progress;
        *m_dareSlots[it.m_node->m_slotIndex].m_progressVar = static_cast<int32_t>(progress);
    }
}

// FUNCTION: DRIVER 0x006CEFC0
uint32_t SingleplayerHUD::AllocDareId() {
    uint32_t id = m_nextDareId + 1;
    while (true) {
        if (id == 0xFFFFFFFFu) {
            id = 0;
            continue;
        }
        if (FindDare(id) == 0) {
            m_nextDareId = id;
            return id;
        }
        ++id;
    }
}

// FUNCTION: DRIVER 0x006CF010
void SingleplayerHUD::ClearCreditsQueue() {
    if (!m_creditsDisplayEnabled) {
        m_creditPoolHead = &m_creditPoolStorage[0];
        m_creditPoolCount1 = 0;
        m_creditPoolCount2 = 0;
        m_creditHashTable.Clear(&m_creditHashTable);
        m_creditsTimer = 0.0f;
        m_fieldCEC = 0;
        m_creditsTransferActive = 0;
        m_activeCreditLineCount = 0;
    }
}

// FUNCTION: DRIVER 0x006CF070 SIZE 0x45
uint32_t SingleplayerHUD::AllocCreditEntryId() {
    uint32_t id = m_nextCreditId;
    do {
        ++id;
        if (id == 0xFFFFFFFFu) {
            id = 0;
        }
    } while (FindCreditEntry(id) != 0);
    m_nextCreditId = id;
    return id;
}

// FUNCTION: DRIVER 0x0071C6D0
int32_t GameResMesh3D::RegisterPageBinding(uint32_t name, uint32_t parameter, MenuScreen *screen) {
    for (int32_t i = 0; i < 1; ++i) {
        if (!m_bindings[i].name) {
            m_bindings[i].name = name;
            m_bindings[i].screen = screen;
            m_bindings[i].parameter = parameter;
            return i;
        }
    }
    return -1;
}

// FUNCTION: DRIVER 0x004B7860
MmDkPage *MmDkMenu::GetTransitionPage() const {
    if (m_transition == 1 || m_transition == 4) return m_nextPage;
    return m_activePage;
}

// FUNCTION: DRIVER 0x00839BE0
bool8_t PreviewIconList::Contains(int32_t id) const {
    for (const Link *it = sentinel.next; it != &sentinel; it = it->next) {
        if (static_cast<const Node *>(it)->iconId == id) return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0083AA20
uint32_t __stdcall CompetitiveImage_MapGrid3x4ToId(uint32_t row, uint32_t column) {
    uint32_t ids[12] = {
        0x33, 0x2B, 0x2C, 0x2D,
        0x31, 0x1D, 0x1E, 0x1F,
        0x35, 0x3B, 0x3C, 0x3D
    };
    return ids[row * 4 + column];
}

// FUNCTION: DRIVER 0x006C4330 SIZE 28
bool8_t GarageManager::IsMenuActive(uint32_t id) {
    MenuController *menu = MenuRegistry_GetControllerById(id);
    if (menu) return menu->m_isActive;
    return 0;
}

// FUNCTION: DRIVER 0x006C4350 SIZE 27
void GarageManager::SetMenuActive(uint32_t id, bool active) {
    MenuController *menu = MenuRegistry_GetControllerById(id);
    if (menu) menu->m_isActive = active;
}

// FUNCTION: DRIVER 0x006C4520 SIZE 37
void GarageManager::SetDareProgress(uint32_t id, float progress) {
    SingleplayerHUD *hud = static_cast<SingleplayerHUD *>(MenuRegistry_GetControllerById(2));
    if (hud) hud->SetDareProgress(id, progress);
}

// FUNCTION: DRIVER 0x006C45F0 SIZE 27
void GarageManager::SetHudFlagD30(bool8_t value) {
    SingleplayerHUD *hud = static_cast<SingleplayerHUD *>(MenuRegistry_GetControllerById(2));
    if (hud) hud->m_flagD30 = value;
}

const char *g_FrontEnd_InitialPageName = "Press_start"; // 0x00F1186C

const char *const g_DialogStr_FooterYesNo = "ID:219952"; // 0x00E29154
const char *const g_DialogStr_Cancel = "ID:219951"; // 0x00E29158
const char *const g_DialogStr_Ok = "ID:219333"; // 0x00E2915C
const char *const g_DialogStr_FooterSelect = "ID:219345"; // 0x00E29160
const char *const g_DialogStr_Yes = "ID:219966"; // 0x00E29164
const char *const g_DialogStr_No = "ID:219965"; // 0x00E29168

uint32_t g_FrontEnd_LastReturnPageHash = 0xFFFFFFFFu; // 0x00F118D8
