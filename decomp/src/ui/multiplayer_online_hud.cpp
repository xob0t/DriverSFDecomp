#include "ui/MultiplayerOnlineHud.h"

// =========================================================================
// OnlineMenuController Tail
// =========================================================================

// FUNCTION: DRIVER 0x006D37B0
uint8_t OnlineMenuController::GetSelectedPlayerIndex() const {
    return m_selectedPlayerIdx;
}

// FUNCTION: DRIVER 0x006D37C0
void OnlineMenuController::BindPlayerIconSprites() {
    char buf[64];
    char ch = 'a';
    for (int32_t i = 0; i < 8; ++ch, ++i) {
        Game_Snprintf(buf, 0x40, "player_icon_%c", ch);
        MmDkResourceEntry *entry = m_mmdkMenu->m_resourceManager->FindResource(buf, 1, -1);
        m_playerIconSprites[i] = 0;
        m_playerIconSprites[i] = static_cast<MmDkCResSprite *>(entry->m_resource);
    }
}

// FUNCTION: DRIVER 0x006D3830
bool OnlineMenuController::IsVoiceChatOutroPlaying(int32_t slotIndex) {
    char buf[32];
    Game_Snprintf(buf, 0x20, "%s%02d", g_VoiceChatOutroPrefix, slotIndex + 1);
    void *timeline = MenuRegistry_GetControllerByName("Online_HUD")->FindTimeline(buf, 0);
    return static_cast<MmDkAnimation *>(timeline)->GetState() == 0;
}

// FUNCTION: DRIVER 0x006D3B10
void OnlineMenuController::StopVoiceChatSlot(int32_t playerId) {
    for (int32_t i = 0; i < 3; ++i) {
        if (m_voiceChatSlots[i].m_active &&
            m_voiceChatSlots[i].m_playerId == playerId &&
            m_voiceChatSlots[i].m_state == 1)
        {
            m_voiceChatSlots[i].m_state = 2;
            m_voiceChatSlots[i].m_stopTimeSec = Engine::Get()->GetNetworkClockRefVolatile()->m_simTimeSec;
            break;
        }
    }
}

// FUNCTION: DRIVER 0x006D3B80
void OnlineMenuController::StopAllVoiceChatSlots() {
    for (int32_t i = 0; i < 3; ++i) {
        if (m_voiceChatSlots[i].m_active && m_voiceChatSlots[i].m_state == 1) {
            m_voiceChatSlots[i].m_state = 2;
            m_voiceChatSlots[i].m_stopTimeSec = Engine::Get()->m_networkClock->m_simTimeSec;
        }
    }
}

// FUNCTION: DRIVER 0x006D3BD0
void OnlineMenuController::SetSelectedPlayerIndex(uint8_t playerIdx) {
    Engine *eng = Engine::Get();
    if (GetPartyBusManagerRef(eng)->m_field15C6 != 0) {
        if (GetPlayerGamePlayRef(eng)->m_playerActive[m_selectedPlayerIdx] == 0) {
            LobbyPlayerOptionsScreen *screen =
                static_cast<LobbyPlayerOptionsScreen *>(FindScreen("Options_playlist"));
            if (screen != 0) {
                screen->DisableAllActions();
            }
        }
    }
    m_selectedPlayerIdx = playerIdx;
}

// FUNCTION: DRIVER 0x006D3C50
void OnlineMenuController::BindPlayerAvatarIcon(uint8_t playerIdx) {
    OnlineIconSpooler *spooler = Engine::Get()->m_onlineIconSpooler;
    uint32_t iconId = spooler->FindIconIdForPlayer(playerIdx);
    TextureSlotRef slot(m_playerIconSprites[playerIdx]->GetTextureSlot());
    spooler->BindIconToTextureSlot(slot, iconId);
}

// FUNCTION: DRIVER 0x006D3E00
void OnlineMenuController::SetUseLuaTalkingStatus(bool8_t enabled) {
    m_useLuaTalkingStatus = enabled;
    if (enabled != 0) {
        StopAllVoiceChatSlots();
    }
}

// FUNCTION: DRIVER 0x006D3F90
MenuController *OnlineMenuDescriptor::GetController() {
    if (m_controller == 0) {
        m_controller = new OnlineMenuController(this);
    }
    return m_controller;
}

// =========================================================================
// MmDk Accessors & OnlineNameplateManager
// =========================================================================

// FUNCTION: DRIVER 0x006D4010
bool MmDkObject::IsA(uint32_t typeId) {
    return IsAInline(typeId);
}

// FUNCTION: DRIVER 0x006D4050
uint32_t __cdecl MmDk_GetRuntimeContext() {
    return g_MmDk_RuntimeContext;
}

// FUNCTION: DRIVER 0x006D4060
void *MmDkObject::GetActiveTarget() {
    return GetActiveTargetInline();
}

// FUNCTION: DRIVER 0x006D4080
float MmDkAnimation::GetCurrentTime() {
    return m_currentTime;
}

// FUNCTION: DRIVER 0x006D4090
uint32_t MmDkPage::IsActiveFlagBit0() {
    return m_activeFlags & 1u;
}

// FUNCTION: DRIVER 0x006D40A0
bool8_t OnlineNameplateManager::RecomputeSlotWidthIfDirty(int32_t slotIdx) {
    bool8_t dirty = m_slots[slotIdx].m_nameOrColourDirty;
    if (dirty == 1) {
        float w = (static_cast<float>(strlen(m_slots[slotIdx].m_name)) * 16.0f + 32.0f) * (1.0f / 1280.0f);
        m_slots[slotIdx].m_computedWidth = w;
        if (w < 0.0625f) {
            m_slots[slotIdx].m_computedWidth = 0.0625f;
        }
    }
    return dirty;
}

// =========================================================================
// MultiplayerHUD / OnlineHUD Setters & Methods
// =========================================================================

// FUNCTION: DRIVER 0x006D42C0
void MultiplayerHUD::SetZapThumbnailSuppressed(bool8_t suppressed) {
    m_zapThumbnailSuppressed = suppressed;
}

// FUNCTION: DRIVER 0x006D42D0
void MultiplayerHUD::SetNameplateMinScale(float val) {
    m_nameplateMinScale = val;
}

// FUNCTION: DRIVER 0x006D42F0
void MultiplayerHUD::SetNameplateMaxScale(float val) {
    m_nameplateMaxScale = val;
}

// FUNCTION: DRIVER 0x006D4310
void MultiplayerHUD::SetNameplateOnscreenMaxDist(float val) {
    m_nameplateOnscreenMaxDist = val;
}

// FUNCTION: DRIVER 0x006D4330
void MultiplayerHUD::SetNameplateOffscreenMaxDist(float val) {
    m_nameplateOffscreenMaxDist = val;
}

// FUNCTION: DRIVER 0x006D4350
void MultiplayerHUD::SetNameplateFadeStartDist(float val) {
    m_nameplateFadeStartDist = val;
}

// FUNCTION: DRIVER 0x006D4370
void MultiplayerHUD::SetNameplateBaseAlpha(float val) {
    m_nameplateBaseAlpha = val;
}

// FUNCTION: DRIVER 0x006D4390
void MultiplayerHUD::SetMarkerScaleNearDist(float val) {
    m_markerScaleNearDist = val;
}

// FUNCTION: DRIVER 0x006D43B0
void MultiplayerHUD::SetMarkerScaleFarDist(float val) {
    m_markerScaleFarDist = val;
}

// FUNCTION: DRIVER 0x006D43D0
void MultiplayerHUD::SetMarkerScaleFar(float val) {
    m_markerScaleFar = val;
}

// FUNCTION: DRIVER 0x006D43F0
void MultiplayerHUD::SetMarkerScaleNear(float val) {
    m_markerScaleNear = val;
}

// FUNCTION: DRIVER 0x006D4410
void MultiplayerHUD::SetWorldYOffsetNear(float val) {
    m_worldYOffsetNear = val;
}

// FUNCTION: DRIVER 0x006D4430
void MultiplayerHUD::SetWorldYOffsetFar(float val) {
    m_worldYOffsetFar = val;
}

// FUNCTION: DRIVER 0x006D4450
void MultiplayerHUD::SetWorldYOffsetMinDist(float val) {
    m_worldYOffsetMinDist = val;
}

// FUNCTION: DRIVER 0x006D4470
void MultiplayerHUD::SetWorldYOffsetMaxDist(float val) {
    m_worldYOffsetMaxDist = val;
}

// FUNCTION: DRIVER 0x006D4490
void MultiplayerHUD::SetNameplatesEnabled(bool8_t enabled) {
    m_enableNameplates = enabled;
    if (enabled == 0) {
        for (int32_t i = 0; i < 8; ++i) {
            if (m_nameplateContainerObjs[i] != 0) {
                m_nameplateContainerObjs[i]->SetVisibility(0, 1, 1);
            }
        }
    }
}

// FUNCTION: DRIVER 0x006D44D0
void MultiplayerHUD::SetEventBarDurationMs(int32_t durationMs) {
    m_eventBarDurationMs = durationMs;
}

// FUNCTION: DRIVER 0x006D44E0
void MultiplayerHUD::UpdateAlertTimers(int32_t currentTimeMs) {
    if (m_sessionAlertExpiryMs > 0 && currentTimeMs > m_sessionAlertExpiryMs) {
        SetVarInt("iMulti_Session_Alert_Display", 0);
        m_sessionAlertExpiryMs = 0;
    }
    if (m_alertExpiryMs > 0 && currentTimeMs > m_alertExpiryMs) {
        SetVarInt("iMulti_Alert_Display", 0);
        m_alertExpiryMs = 0;
    }
}

// FUNCTION: DRIVER 0x006D4540
bool8_t MultiplayerHUD::AreEventBarAnimsIdle() {
    bool8_t idle = 1;
    for (int32_t i = 0; i < 3; ++i) {
        if (m_eventBarAnims[i]->GetState() == 0 &&
            m_eventBarAnims[i]->m_currentTime > m_eventBarAnims[i]->m_startTime)
        {
            idle = 0;
        }
    }
    return idle;
}

// FUNCTION: DRIVER 0x006D4610
void MultiplayerHUD::SetZapReticuleState(bool8_t visible, bool8_t blocked, int32_t unusedPlayerIdx) {
    (void)unusedPlayerIdx;
    if (m_varZapReticule != 0) {
        *m_varZapReticule = (visible != 0) ? 1 : 0;
    }
    if (m_varZapBlocked != 0) {
        *m_varZapBlocked = (visible != 0 && blocked != 0) ? 1 : 0;
    }
}

// FUNCTION: DRIVER 0x006D4660
void MultiplayerHUD::BindMinimapSprites() {
    MmDkResourceManager *resMgr = m_mmdkMenu->m_resourceManager;
    if (m_masterPage != 0) {
        *reinterpret_cast<MmDkObject * volatile *>(&m_minimapPageObj) = m_masterPage->FindObject("minimap", -1);
        m_minimapMaskObj = (*reinterpret_cast<MmDkPage * volatile *>(&m_masterPage))->FindObject("minimap_mask", -1);
    }
    MmDkResourceEntry *entry = resMgr->FindResource("minimap", 1, -1);
    m_minimapSpriteRes = (entry != 0) ? static_cast<MmDkCResSprite *>(entry->m_resource) : 0;
}

// FUNCTION: DRIVER 0x006D46D0
MultiplayerHUD::MultiplayerHUD(MenuDescriptor *descriptor)
    : MenuController(descriptor, 0)
    , m_activeEvents()
    , m_pendingEvents()
    , m_dummyVehicleTexSlot()
{
    MenuController *base = this;
    base->ResetState();
}

// FUNCTION: DRIVER 0x006D48B0
void MultiplayerHUD::SyncParentTransform(MmDkObject *obj) {
    MmDkObject *parent = obj->m_parent;
    if (obj->IsAInline(MmDk_GetRuntimeContext())) {
        if (parent != 0 && parent->IsAInline(MmDk_GetRuntimeContext())) {
            void *target = parent->GetActiveTargetInline();
            parent->SyncTransform(target, parent->GetTransformMask(), 0x21);
            return;
        }
        obj->SyncTransform(0, 0, 0x21);
    }
}

// FUNCTION: DRIVER 0x006D4AA0
void MultiplayerHUD::UpdateWillpowerBarVisibility() {
    bool8_t shouldShow = (m_willpowerShowAnim->GetState() != 2);
    if (m_willpowerMaskVisible != shouldShow) {
        if (shouldShow != 0) {
            m_willpowerMaskObj->SetVisibility(1, 0, 0);
        } else {
            m_willpowerMaskObj->SetVisibility(0, 1, 0);
        }
        m_willpowerMaskVisible = shouldShow;
    }
}

// FUNCTION: DRIVER 0x006D4F80
void MultiplayerHUD::UpdateSpeedometer() {
    GamerTagManager *gtm = Engine::Get()->m_gamerTagManager;
    if (gtm != 0 && gtm->IsHudSpeedActive() != 0 && m_varCarSpeed != 0) {
        if (Engine::Get()->m_zapController->IsInZapOrTransitioning(0) == 0) {
            *m_varCarSpeed = static_cast<int32_t>(gtm->GetVehicleSpeed(0));
        }
    }
}

// FUNCTION: DRIVER 0x006D5000
void MultiplayerHUD::SyncDirtyPlayerNameplates() {
    OnlineNameplateManager *mgr = Engine::Get()->m_onlineNameplateManager;
    if (Engine::Get()->m_networkController != 0) {
        mgr->Update();
    }

    bool anyDirty = false;
    for (uint32_t i = 0; i < 8; ++i) {
        if (mgr->RecomputeSlotWidthIfDirty(i) != 0) {
            if (m_enable3DMarkers != 0) {
                for (int32_t p = 0; ; ++p) {
                    Engine *eng = Engine::Get();
                    const volatile uint32_t &slot = eng->m_localPlayerCount;
                    LocalPlayerCountService *lpc = LocalPlayerCountService::FromSlot(slot);
                    if (p >= lpc->m_count) {
                        break;
                    }
                    MinimapMarkerManager *mm =
                        *reinterpret_cast<MinimapMarkerManager * volatile *>(&eng->m_minimapMarkerManager);
                    uint32_t handle = *reinterpret_cast<uint32_t volatile *>(&m_nameplateMarkerHandles[p][i]);
                    mm->SetTargetMarkerText(handle, mgr->m_slots[i].m_name);
                }
            }
            mgr->m_slots[i].m_nameOrColourDirty = 0;
            anyDirty = true;
        }
    }

    if (anyDirty) {
        MenuRegistry_GetControllerByName("Online");
        OnlinePlayerListScreen *screen =
            static_cast<OnlinePlayerListScreen *>(FindScreen("Player_list"));
        if (screen != 0) {
            screen->Refresh();
        }
    }
}

// FUNCTION: DRIVER 0x006D60F0 SIZE 0x86
void MultiplayerHUD::SetPlayerMarkerIcons(uint32_t playerId, uint32_t iconA, uint32_t iconB) {
    OnlineNameplateManager *mgr = Engine::Get()->m_onlineNameplateManager;
    for (uint32_t i = 0; i < 8; ++i) {
        if (mgr->m_slots[i].m_playerId == playerId) {
            for (int32_t p = 0; p < 2; ++p) {
                uint32_t handle = m_nameplateMarkerHandles[p][i];
                Engine::Get()->GetMinimapMarkerManagerVolatile()->SetTargetMarkerIcons(handle, iconA, iconB);
            }
            return;
        }
    }
}

// FUNCTION: DRIVER 0x006D6180
void MultiplayerHUD::SetPlayerMarkerStyle(uint32_t playerId, bool8_t flag) {
    OnlineNameplateManager *mgr = Engine::Get()->m_onlineNameplateManager;
    for (uint32_t i = 0; i < 8; ++i) {
        if (mgr->m_slots[i].m_playerId == playerId) {
            uint32_t style = 8u;
            if (flag != 0) {
                style = 9u;
            }
            for (uint32_t p = 0; p < 2; ++p) {
                if (p != i) {
                    uint32_t handle = m_nameplateMarkerHandles[p][i];
                    Engine::Get()->GetMinimapMarkerManagerVolatile()->SetTargetMarkerStyle(handle, style);
                }
            }
            return;
        }
    }
}

// FUNCTION: DRIVER 0x006D6220
void MultiplayerHUD::PushEventFeedMessage(const char *title, const char *fmt, va_list args) {
    EventFeedEntry entry;
    int32_t now = Engine::Get()->m_frontendOverlayManager->GetTimeMs();
    int32_t dur = *reinterpret_cast<int32_t volatile *>(&m_eventBarDurationMs);
    va_list a = *reinterpret_cast<va_list volatile *>(&args);
    entry.m_expiryMs = dur + now;
    UiText_FormatLocalized(entry.m_message, 64, fmt, a);
    if (title != 0) {
        UiText_CopyAsciiToWide(entry.m_title, 64, title);
    } else {
        UiText_CopyAsciiToWide(entry.m_title, 64, "");
    }
    m_pendingEvents.PushBack(entry);
}

// FUNCTION: DRIVER 0x006D62E0
void MultiplayerHUD::ShowSessionAlert(const char *playerName, const char *action) {
    Engine *eng = Engine::Get();
    SplitScreenManager *ssm = *reinterpret_cast<SplitScreenManager * volatile *>(&eng->m_splitScreenManager);
    if (ssm->m_splitscreenEnabled == 0) {
        FrontendOverlayManager *ovl =
            *reinterpret_cast<FrontendOverlayManager * volatile *>(&eng->m_frontendOverlayManager);
        m_sessionAlertExpiryMs = ovl->GetTimeMs() + 5000;
        SetTextWidgetText("multi_session_alert_action", action);
        SetTextWidgetText("multi_session_alert_player_name", playerName);
        SetVarInt("iMulti_Session_Alert_Display", 1);
    }
}

// FUNCTION: DRIVER 0x006D6360
void MultiplayerHUD::ShowTopAlert(const char *upperText, const char *lowerText, bool8_t useAltBg) {
    m_alertExpiryMs = Engine::Get()->m_frontendOverlayManager->GetTimeMs() + 5000;
    SetTextWidgetText("multi_alert_text_upper", upperText);
    SetTextWidgetText("multi_alert_text_lower", lowerText);
    if (useAltBg != 0) {
        SetVarInt("iMulti_Top_Alert_Background_Colour", 1);
    } else {
        SetVarInt("iMulti_Top_Alert_Background_Colour", 0);
    }
    SetVarInt("iMulti_Alert_Display", 1);
}

// FUNCTION: DRIVER 0x006D6B10
void MultiplayerHUD::UpdateMinimapTexture() {
    if (m_minimapRtBound == 0 && m_minimapSpriteRes != 0) {
        Engine *eng = Engine::Get();
        if (eng->m_minimapManager != 0) {
            RenderTarget *rt;
            eng->GetMinimapManagerVolatile()->GetActiveRenderTarget(&rt, 0);
            if (rt != 0) {
                TextureSlot *slot = m_minimapSpriteRes->GetTextureSlot();
                slot->SetUid(rt->GetTextureUid(0, 0));
                m_minimapRtBound = 1;
            }
        }
    }
    UpdateMinimapViewportRect(0);
}

// FUNCTION: DRIVER 0x006D6CC0
void MultiplayerHUD::UpdateImpl(uint32_t timeMs, bool8_t useOverlayMgr) {
    (void)useOverlayMgr;
    UpdateVehicleAndZapHUD();
    UpdateMinimapTexture();
    SyncDirtyPlayerNameplates();
    CreatePlayerTargetMarkers();
    UpdateEventFeed(timeMs);
    UpdateAlertTimers(static_cast<int32_t>(timeMs));
    UpdateWillpowerBarVisibility();
    MenuController::UpdateImpl(timeMs, 1);
}

// FUNCTION: DRIVER 0x00846C90
int32_t SplitScreenManager::GetPlayerCharacterIndex(int32_t playerIdx) const {
    if (playerIdx == 1) {
        return (m_splitscreenMode != 1) + 2;
    }
    return 1;
}

// FUNCTION: DRIVER 0x00846CB0
int32_t SplitScreenManager::GetPlayerOccupantModelId(int32_t playerIdx) const {
    int32_t modelId = 0;
    if (playerIdx == 1) {
        modelId = (m_splitscreenMode == 1) ? 0x1D : 1;
    }
    return modelId;
}

// FUNCTION: DRIVER 0x00846CD0
const char *SplitScreenManager::GetPlayerName(int32_t playerIdx) const {
    const char *name = "ID:184130";
    if (playerIdx == 1) {
        name = "ID:214487";
        if (m_splitscreenMode != 1) {
            name = "ID:244008";
        }
    }
    return name;
}

// FUNCTION: DRIVER 0x00846D00
void SplitScreenManager::SetMode(int32_t value) {
    m_splitscreenMode = value;
}

// FUNCTION: DRIVER 0x00846D10
int32_t SplitScreenManager::GetMode() const {
    return m_splitscreenMode;
}

const char *g_VoiceChatOutroPrefix = "multi_voicechat_outro_"; // 0x00F11B7C

// FUNCTION: DRIVER 0x004905F0
int32_t OnlineNameplateManager::FindSlotByPlayerId(uint32_t playerId) const {
    for (int32_t i = 0; i < 8; ++i) {
        if (m_slots[i].m_playerId == playerId) {
            return i;
        }
    }
    return -1;
}
