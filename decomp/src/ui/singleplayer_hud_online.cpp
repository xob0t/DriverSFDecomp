#include "ui/SingleplayerHudOnline.h"

// Compile-time layout assertions
typedef char assert_size_MenuController[sizeof(MenuController) == 0x30 ? 1 : -1];
typedef char assert_size_SingleplayerHUD[sizeof(SingleplayerHUD) == 0x15B0 ? 1 : -1];
typedef char assert_off_m_dareMap[offsetof(SingleplayerHUD, m_dareMap) == 0x814 ? 1 : -1];
typedef char assert_off_m_creditMap[offsetof(SingleplayerHUD, m_creditMap) == 0xA14 ? 1 : -1];
typedef char assert_off_m_unlockItemList[offsetof(SingleplayerHUD, m_unlockItemList) == 0xD40 ? 1 : -1];
typedef char assert_off_m_unlockBatchList[offsetof(SingleplayerHUD, m_unlockBatchList) == 0xE94 ? 1 : -1];
typedef char assert_off_m_unlockProgressList[offsetof(SingleplayerHUD, m_unlockProgressList) == 0x1470 ? 1 : -1];
typedef char assert_size_LoadingHintScreenBase[sizeof(LoadingHintScreenBase) == 0x20 ? 1 : -1];
typedef char assert_size_LoadingHintScreenRotating[sizeof(LoadingHintScreenRotating) == 0x20 ? 1 : -1];

// =========================================================================
// SingleplayerHUD Methods
// =========================================================================

// FUNCTION: DRIVER 0x006CF0C0
void SingleplayerHUD::QueueWorldIconMarker(Mat44f marker) {
    if (m_worldIconMarkers.m_count != 1) {
        m_worldIconMarkers.PushBack(marker);
    }
}

// FUNCTION: DRIVER 0x006CF100
void SingleplayerHUD::ShowProgressUnlockBanner(HudUnlockProgressList::Iterator it) {
    *m_varUnlockProgressState = it.m_node->value.m_field08;
    *m_varUnlockProgressType = it.m_node->value.m_field04;

    char bufCurrent[0x20];
    Game_Snprintf(bufCurrent, 0x20, "%d", it.m_node->value.m_currentVal);
    m_unlockProgressCurrentText->SetString(bufCurrent);

    char bufTarget[0x20];
    Game_Snprintf(bufTarget, 0x20, "%d", it.m_node->value.m_targetVal);
    m_unlockProgressTargetText->SetString(bufTarget);

    m_unlockProgressSlashText->SetString("/");
    HudUnlockProgressList::Node *node = it.m_node;
    m_unlockProgressList.EraseNodeInline(node);
}

// FUNCTION: DRIVER 0x006CF1D0
void SingleplayerHUD::FindAndShowProgressUnlock(HudUnlockProgressItem *item) {
    HudUnlockProgressList::Node *end = m_unlockProgressList.EndNode();
    for (HudUnlockProgressList::Node *it = m_unlockProgressList.m_sentinel.next; it != end; it = it->next) {
        if (&it->value == item) {
            ShowProgressUnlockBanner(HudUnlockProgressList::Iterator(it));
            return;
        }
    }
}

// FUNCTION: DRIVER 0x006CF4D0
void SingleplayerHUD::EnqueueUnlockItem(const HudUnlockItem &item) {
    if (m_unlockItemList.m_activeCount < 5) {
        HudUnlockItemList::Node *end = m_unlockItemList.EndNode();
        HudUnlockItemList::Node *pos = end;
        for (HudUnlockItemList::Node *it = m_unlockItemList.m_sentinel.next; it != end; it = it->next) {
            if (item.m_priority < it->value.m_priority) {
                pos = it;
                break;
            }
        }
        m_unlockItemList.InsertBefore(pos, item);
    }
}

// FUNCTION: DRIVER 0x006CF560
void SingleplayerHUD::EnqueueUnlockBatch(const HudUnlockBatchItem &batch) {
    if (m_unlockBatchList.m_activeCount < 5) {
        HudUnlockBatchList::Node *end = m_unlockBatchList.EndNode();
        HudUnlockBatchList::Node *pos = end;
        for (HudUnlockBatchList::Node *it = m_unlockBatchList.m_sentinel.next; it != end; it = it->next) {
            if (batch.m_priority < it->value.m_priority) {
                pos = it;
                break;
            }
        }
        m_unlockBatchList.InsertBefore(pos, batch);
    }
}

// FUNCTION: DRIVER 0x006CF5F0
HudUnlockProgressItem *SingleplayerHUD::EnqueueProgressUnlock(const HudUnlockProgressItem &item) {
    if (m_unlockProgressList.m_activeCount < 5) {
        m_unlockProgressList.PushBack(item);
        return &m_unlockProgressList.m_sentinel.prev->value;
    }
    return 0;
}

// FUNCTION: DRIVER 0x006CF650
void SingleplayerHUD::InitMetricAndOfflineVars() {
    int32_t useMetric = 1;
    PlatformHost *host = Engine::Get()->m_platformHost;
    if (host != 0 && host->UseMetricUnits() == 0) {
        useMetric = 0;
    }
    *m_menuVars.iSpeedometer_Km = useMetric;
    *m_menuVars.iZap_Reticule = 0;
    *m_menuVars.iZap_Blocked = 0;
    bool8_t offline = OnlineSessionService_Get()->IsOfflineMode();
    *m_menuVars.PC_OfflineMode = (offline != 0);
}

// FUNCTION: DRIVER 0x006CF6C0
void SingleplayerHUD::UpdateSpeedometers() {
    GamerTagManager *gtm = Engine::Get()->m_gamerTagManager;
    if (gtm == 0 || !gtm->IsHudSpeedActive()) {
        return;
    }
    if (m_menuVars.iCarSpeed != 0) {
        if (!Engine::GetServiceRef(&Engine::m_zapController).ptr->IsInZapOrTransitioning(0)) {
            *m_menuVars.iCarSpeed = static_cast<int32_t>(gtm->GetVehicleSpeed(0));
        }
    }
    if (Engine::GetLocalPlayerCountRef().ptr->m_count <= 1) {
        return;
    }
    if (m_menuVars.iCarSpeed_p2 != 0) {
        if (!Engine::GetServiceRef(&Engine::m_zapController).ptr->IsInZapOrTransitioning(1)) {
            *m_menuVars.iCarSpeed_p2 = static_cast<int32_t>(gtm->GetVehicleSpeed(1));
        }
    }
}

// FUNCTION: DRIVER 0x006CFCD0
void SingleplayerHUD::UpdateCreditsBankIdleAndHide() {
    if (*m_menuVars.iCredits_Bank == 0) {
        m_displayedCreditsBank = Engine::GetProfileManagerProxy()->m_activeWillpower;
        char buf[16];
        Engine::Get()->m_gamerTagManager->FormatCredits(m_displayedCreditsBank, buf, 0);
        m_creditsBankTextObj->SetString(buf);
        return;
    }
    if (m_creditsHideTimerActive) {
        float elapsed = Engine::GetGameWorldCoordinatorProxy()->m_simTime - m_creditsHideStartTime;
        if (elapsed > m_creditsBankHideDelaySec) {
            m_creditsHideStartTime = 0.0f;
            m_creditsHideTimerActive = 0;
            *m_menuVars.iCredits_Bank = 0;
        }
    }
}

// FUNCTION: DRIVER 0x006CFDF0
void SingleplayerHUD::SetZapReticuleState(bool visible, bool blocked, int32_t playerIdx) {
    if (Engine::Get()->GetLocalPlayerCount() < 2) {
        if (m_menuVars.iZap_Reticule != 0) {
            *m_menuVars.iZap_Reticule = visible ? 1 : 0;
        }
        if (m_menuVars.iZap_Blocked != 0) {
            *m_menuVars.iZap_Blocked = (visible && blocked) ? 1 : 0;
        }
    } else {
        SetSplitScreenZapReticule(visible, blocked, playerIdx);
    }
}

// FUNCTION: DRIVER 0x006D0170
void SingleplayerHUD::RemoveCreditEntryAndArmHideTimer(CreditHashMap::Iterator it) {
    m_creditMap.Erase(it);
    if (m_creditMap.m_activeCount == 0) {
        m_creditsHideStartTime = Engine::GetGameWorldCoordinatorProxy()->m_simTime;
        m_creditsHideTimerActive = 1;
    }
}

// FUNCTION: DRIVER 0x006D01C0
void SingleplayerHUD::UpdateCreditEntryAmount(uint32_t id, int32_t amount) {
    CreditHashMap::Iterator it = m_creditMap.Find(id);
    if (it.m_node != 0) {
        it.m_node->pair.second.m_amount = amount;
        char buf[16];
        Engine::Get()->m_gamerTagManager->FormatCredits(it.m_node->pair.second.m_amount, buf, 1);
        m_creditLineSlots[it.m_node->pair.second.m_slotIndex].m_amountTextObj->SetString(buf);
    }
}

// FUNCTION: DRIVER 0x006D0380
void SingleplayerHUD::FlushWorldNumericMarkers() {
    if (m_worldNumericMarkers.m_count != 0) {
        GamerTagManager *gtm = Engine::Get()->m_gamerTagManager;
        void *font = gtm->GetHudFont();
        UiTextRenderer *renderer = gtm->GetTextRenderer();
        for (int32_t i = 0; i < static_cast<int32_t>(m_worldNumericMarkers.m_count); ++i) {
            ColorRGBA color(0, 0, 0, 255);
            renderer->DrawWorldAsciiText(
                &m_worldNumericMarkers.Data()[i].m_transform,
                0.009f,
                0.009f,
                font,
                TempFormatString("%d", m_worldNumericMarkers.Data()[i].m_value),
                color,
                1,
                0.1f,
                1);
        }
        m_worldNumericMarkers.Clear();
    }
}

// FUNCTION: DRIVER 0x006D0450 SIZE 0xE4
void SingleplayerHUD::FlushWorldIconMarkers() {
    if (m_worldIconMarkers.m_count != 0) {
        GamerTagManager *gtm = Engine::Get()->m_gamerTagManager;
        const uint16_t *iconStr = gtm->GetWorldIconString();
        void *font = gtm->GetHudFont();
        UiTextRenderer *renderer = gtm->GetTextRenderer();
        for (Mat44f *it = m_worldIconMarkers.Begin(); it != m_worldIconMarkers.End(); ++it) {
            ColorRGBA color(255, 255, 255, 255);
            renderer->DrawWorldUtf16Text(it, 0.015f, 0.015f, font, iconStr, color, 1, 0.1f, 1);
        }
        m_worldIconMarkers.Clear();
    }
}

// FUNCTION: DRIVER 0x006D07B0
void SingleplayerHUD::NotifyNewVehicleUnlocked() {
    m_newVehicleBannerExpiryMs = Engine::Get()->m_frontendOverlayManager->GetTimeMs() + 2000;
    MenuRegistry_GetControllerById(2)->SetMasterVar("iZap_New_Vehicle", 1);
}

// FUNCTION: DRIVER 0x006D0800
void SingleplayerHUD::RequestUnlockImageTexture(uint64_t textureUid) {
    GamerTagManager *gtm = Engine::Get()->m_gamerTagManager;
    gtm->CancelPendingUnlockTexture();
    gtm->RequestUnlockTexture(&textureUid);
    m_unlockTextureSpoolPending = 1;
    m_pendingUnlockTextureUid = textureUid;
}

// FUNCTION: DRIVER 0x006D14C0
void SingleplayerHUD::UpdateMinimap() {
    int32_t playerCount = 1;
    LocalPlayerCountService *lp = LocalPlayerCountService::FromSlot(Engine::Get()->m_localPlayerCount);
    if (lp != 0) {
        playerCount = lp->m_count;
    }
    if (m_boundLocalPlayerCount != playerCount) {
        BindMinimapSprites();
        SyncMinimapViewportRects(1);
        m_minimapSlots[0].m_textureBound = 0;
    }
    for (int32_t i = 0; i < playerCount; ++i) {
        if (!m_minimapSlots[i].m_textureBound && m_minimapSlots[i].m_sprite != 0) {
            if (Engine::Get()->m_minimapManager != 0) {
                RenderTarget *rt;
                Engine::GetMinimapManagerProxy()->GetActiveRenderTarget(&rt, i);
                if (rt != 0) {
                    TextureSlot *slot = m_minimapSlots[i].m_sprite->GetTextureSlot();
                    slot->SetUid(rt->GetTextureUid(0, 0));
                    m_minimapSlots[i].m_textureBound = 1;
                }
            }
        }
    }
    SyncMinimapViewportRects(0);
}

// FUNCTION: DRIVER 0x006D1D30
void SingleplayerHUD::CompleteCreditEntryById(uint32_t id, bool8_t flag) {
    CreditHashMap::Iterator it = m_creditMap.Find(id);
    if (it.m_node != 0) {
        DismissOrStartCreditBankAnim(it, flag);
    }
}

// FUNCTION: DRIVER 0x006D1D70
void SingleplayerHUD::UpdateCreditTransfers() {
    if (m_creditsTransferActive) {
        CreditHashMap::Node *head = m_creditMap.m_table.head;
        bool keepActive = false;
        CreditHashMap::Iterator it = CreditHashMap::MakeIter(head);
        bool anyActive = keepActive;
        float deltaCredits = 0.0f;
        float simTime = Engine::GetGameWorldCoordinatorProxy()->m_simTime;
        if (head != 0) {
            do {
                TickCreditEntryTransferAnim(&it, &anyActive, &deltaCredits, simTime);
            } while (it.m_node != 0);
            keepActive = anyActive;
            _ReadWriteBarrier();
            if (keepActive) {
                char buf[16];
                Engine::Get()->m_gamerTagManager->FormatCredits(
                    static_cast<int32_t>(static_cast<float>(m_displayedCreditsBank) + deltaCredits),
                    buf,
                    0);
                m_creditsBankTextObj->SetString(buf);
            }
        }
        m_creditsTransferActive = keepActive;
    }
}

// =========================================================================
// MenuDescriptor & HashMap / List Template Methods
// =========================================================================

// FUNCTION: DRIVER 0x006D2520
MenuController *MenuDescriptor::GetController() {
    return m_controller;
}

// FUNCTION: DRIVER 0x006D2540
template <>
CreditHashMapBase::Iterator CreditHashMapBase::Erase(CreditHashMapBase::Iterator it) {
    return EraseImpl(it);
}

// FUNCTION: DRIVER 0x006D25F0
template <>
DareHashMapBase::Iterator DareHashMapBase::Erase(DareHashMapBase::Iterator it) {
    return EraseImpl(it);
}

// FUNCTION: DRIVER 0x006D26B0
template <>
void DareHashMapBase::Clear() {
    ClearImpl();
}

// FUNCTION: DRIVER 0x006D2710
template <>
HudUnlockItemList::Iterator HudUnlockItemList::Erase(HudUnlockItemList::Iterator it) {
    return EraseImpl(it);
}

// FUNCTION: DRIVER 0x006D2740
template <>
CreditHashMapBase::Node *CreditHashMapBase::AllocNode(const MapPair<uint32_t, CreditEntry> &val) {
    return AllocNodeImpl(val);
}

// FUNCTION: DRIVER 0x006D2790
template <>
DareHashMapBase::Node *DareHashMapBase::AllocNode(const MapPair<uint32_t, DareEntry> &val) {
    return AllocNodeImpl(val);
}

// FUNCTION: DRIVER 0x006D27E0
template <>
CreditHashMapBase::InsertResult CreditHashMapBase::Insert(const MapPair<uint32_t, CreditEntry> &val) {
    return InsertImpl(val);
}

// FUNCTION: DRIVER 0x006D2890 SIZE 0xAC
template <>
DareHashMapBase::InsertResult DareHashMapBase::Insert(const MapPair<uint32_t, DareEntry> &val) {
    return InsertImpl(val);
}

// FUNCTION: DRIVER 0x006D2940
template <>
void HudUnlockProgressList::PushBack(const HudUnlockProgressItem &val) {
    PushBackImpl(val);
}

// =========================================================================
// SingleplayerHUD Lifecycle & Descriptor
// =========================================================================

// FUNCTION: DRIVER 0x006D29A0
void SingleplayerHUD::Destroy() {
    m_dareMap.DestroyEntries();
    this->MenuController::~MenuController();
}

// FUNCTION: DRIVER 0x006D29E0
SingleplayerHUD *SingleplayerHUD::ScalarDeletingDtor(uint8_t flags) {
    this->Destroy();
    if (flags & 1) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x006D2A00
MenuController *MenuDescriptor::GetOrCreateSingleplayerHUD() {
    if (m_controller == 0) {
        m_controller = new SingleplayerHUD(this);
    }
    return m_controller;
}

// =========================================================================
// LoadingScreenMenuController & SocialOverlayMenuController
// =========================================================================

// FUNCTION: DRIVER 0x006D2A70
void LoadingScreenMenuController::OnMenuLoaded() {
    ResetState();
    MmDkMenu *menu = *static_cast<MmDkMenu * const volatile *>(&m_mmdkMenu);
    m_varPercentLoaded = menu->m_varStore.FindVariable("percentLoaded", 0);
    *m_varPercentLoaded = 0;
    m_isActive = 0;
}

// FUNCTION: DRIVER 0x006D2B30
void SocialOverlayMenuController::OnMenuLoaded() {
    ResetState();
    m_varCharacterCheck = m_mmdkMenu->m_varStore.FindVariable("CharacterCheck", 0);
    m_varNumberOfCharacters = m_mmdkMenu->m_varStore.FindVariable("NumberOfCharacters", 0);
    m_varFromSPorMP = m_mmdkMenu->m_varStore.FindVariable("FromSPorMP", 0);
}

// FUNCTION: DRIVER 0x006D2B80
void SocialOverlayMenuController::UpdateCharacterCount() {
    if (m_varCharacterCheck != 0 && m_varNumberOfCharacters != 0 && *m_varCharacterCheck != 0) {
        *m_varNumberOfCharacters = GetTextLength("SocialMedia_SendUpdate_UpdateContent");
    }
}

// FUNCTION: DRIVER 0x006D2BB0
void SocialOverlayMenuController::SetFromSPorMP(int32_t val) {
    if (m_varFromSPorMP != 0) {
        *m_varFromSPorMP = val;
    }
}

// =========================================================================
// LoadingHintScreenBase & LoadingHintScreenRotating
// =========================================================================

// FUNCTION: DRIVER 0x006D2BC0
LoadingHintScreenBase::LoadingHintScreenBase(MenuController *ctrl, const char *pageName)
    : MenuScreen(ctrl, pageName), m_hintShown(0), m_field19(0) {
    LargeInteger qpc;
    QueryPerformanceCounter(&qpc.Ticks);
    m_lastHintQpc = qpc.QuadPart;
}

// FUNCTION: DRIVER 0x006D2D90
LoadingHintScreenRotating::LoadingHintScreenRotating(MenuController *ctrl, const char *pageName)
    : MenuScreen(ctrl, pageName), m_hintShown(0) {
    LargeInteger qpc;
    QueryPerformanceCounter(&qpc.Ticks);
    memcpy(&m_timer.m_start, &qpc.QuadPart, sizeof(m_timer.m_start));
}

// FUNCTION: DRIVER 0x006D2FA0
void LoadingHintScreenRotating::Update() {
    float elapsed = m_timer.GetElapsedSeconds();
    if (!m_hintShown || elapsed > 10.0f) {
        RequestHint();
    }
}

// FUNCTION: DRIVER 0x006D3150
LoadingHintScreenBase *LoadingHintScreenBaseDescriptor::GetOrCreate(MenuController *ctrl) {
    if (m_screen == 0) {
        m_screen = new LoadingHintScreenBase(ctrl, m_name);
    }
    return m_screen;
}

// FUNCTION: DRIVER 0x006D3190
LoadingHintScreenRotating *LoadingHintScreenRotatingDescriptor::GetOrCreate(MenuController *ctrl) {
    if (m_screen == 0) {
        m_screen = new LoadingHintScreenRotating(ctrl, m_name);
    }
    return m_screen;
}

// =========================================================================
// OverlayMenuController, MenuScreen & MenuDescriptor
// =========================================================================

// FUNCTION: DRIVER 0x006D3200
void OverlayMenuController::ClearVisibleFlag() {
    m_isActive = 0;
}

// FUNCTION: DRIVER 0x006D3230
void MenuScreen::ForwardMatchedWidgetEvent(uint32_t a1, uint32_t a2, WidgetEventInfo *info, uint32_t a4) {
    if (strcmp(info->m_name, "back") == 0) {
        OnBackEvent(a1, a2, info, a4);
    }
}

// FUNCTION: DRIVER 0x006D3570
void MenuDescriptor::DestroyController() {
    if (m_controller != 0) {
        delete m_controller;
        m_controller = 0;
    }
}

// =========================================================================
// OnlineMenuController
// =========================================================================

// FUNCTION: DRIVER 0x006D35A0
OnlineMenuController::OnlineMenuController(MenuScreenListProvider *provider)
    : MenuController(provider, 1) {
    CallVirtualResetState();
}

// FUNCTION: DRIVER 0x006D3600
void OnlineMenuController::ResetState() {
    m_selectedPlayerIdx = 0xFF;
    m_useLuaTalkingStatus = 0;
    m_fieldF7 = 0;
    m_fieldF8 = 0;
}

// FUNCTION: DRIVER 0x006D3620
void OnlineMenuController::SetJoinResult(bool8_t success) {
    if (success) {
        m_isActive = 1;
        return;
    }
    m_isActive = 0;
    if (m_mmdkMenu != 0) {
        m_mmdkMenu->TriggerEvent("JoinFailed", 1, 0, 0);
    }
}

// FUNCTION: DRIVER 0x006D36F0
void OnlineMenuController::HideVoiceChatSlot(int32_t slotIdx) {
    char buf[32];
    Game_Snprintf(buf, 0x20, "%s%02d", g_VoiceChatVarPrefix, slotIdx + 1);
    MenuRegistry_GetControllerByName("Online_HUD")->SetMasterVar(buf, 0);
}
