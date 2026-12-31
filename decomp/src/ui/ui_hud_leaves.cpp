#include "ui/UiHudLeaves.h"

// =========================================================================
// MultiplayerHUD & EventFeed Fixed Queues (4 functions)
// =========================================================================

// FUNCTION: DRIVER 0x006D4120
void MultiplayerHUD::ResetState() {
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
    m_zapThumbnailSuppressed = 0;
    m_minimapSlots[0].Reset();
    m_minimapSlots[1].Reset();
    m_varSuppressNameplates = 0;
    m_varSpeedometerKm = 0;
}

// FUNCTION: DRIVER 0x006D6D90
template <>
FixedEventQueue4::Iterator FixedEventQueue4::Erase(FixedEventQueue4::Iterator pos) {
    EventFeedEntry *it = pos.m_ptr;
    EventFeedEntry *src = it + 1;
    EventFeedEntry *end = m_entries + m_count;
    if (src != end) {
        EventFeedEntry *dst = it;
        do {
            *dst = *src;
            ++src;
            ++dst;
        } while (src != end);
    }
    --m_count;
    return pos;
}

// FUNCTION: DRIVER 0x006D6DF0
template <>
FixedEventQueue4::Iterator FixedEventQueue4::Insert(
    FixedEventQueue4::Iterator pos, const EventFeedEntry &val)
{
    if (pos.m_ptr == m_entries + m_count) {
        EventFeedEntry *e = m_entries + m_count;
        if (e != 0) {
            new (e) EventFeedEntry(val);
        }
        ++m_count;
        return pos;
    }
    EventFeedEntry *p = pos.m_ptr;
    EventFeedEntry *end = m_entries + m_count;
    if (end != 0) {
        new (end) EventFeedEntry(*(end - 1));
    }
    ++m_count;
    EventFeedEntry *dst = end - 1;
    EventFeedEntry *src = dst - 1;
    EventFeedEntry *stop = p - 1;
    for (; src != stop; --src, --dst) {
        *dst = *src;
    }
    *p = val;
    return pos;
}

// FUNCTION: DRIVER 0x006D6EA0
template <>
FixedEventQueue64::Iterator FixedEventQueue64::Erase(FixedEventQueue64::Iterator pos) {
    EventFeedEntry *it = pos.m_ptr;
    EventFeedEntry *src = it + 1;
    EventFeedEntry *end = m_entries + m_count;
    if (src != end) {
        EventFeedEntry *dst = it;
        do {
            *dst = *src;
            ++src;
            ++dst;
        } while (src != end);
    }
    --m_count;
    return pos;
}

// =========================================================================
// PauseMapScreen & PauseMapHashTable (3 functions)
// =========================================================================

// FUNCTION: DRIVER 0x006D71C0 SIZE 0xF7
void PauseMapScreen::Reset() {
    m_flag5D6D = 0;
    m_camTargetPos = Vec4fInit(0.0f, 0.0f, 0.0f, 1.0f);
    m_flag5D6C = 0;
    m_flag5D70 = 0;
    m_flag5D71 = 0;
    m_flag5D6F = 0;
    m_flag5D6E = 1;
    m_camZoomDistance = 7500.0f;
    for (int32_t i = 0; i < 16; ++i) {
        m_garageCoords[i] = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
        m_garageMarkerIds[i] = -1;
    }
    m_pad1E = 0;
    m_hiddenMarkerCount = 0;
}

// FUNCTION: DRIVER 0x006D72C0
void PauseMapScreen::ResetMenuVarFlags() {
    *m_varAction568C = 0;
    *m_varAction5668 = 0;
    *m_varAction5674 = 0;
    *m_varAction5664 = 0;
    *m_varAction5660 = 0;
    *m_varAction565C = 0;
    *m_varAction5658 = 0;
    *m_varAction5654 = 0;
    if (m_varActionOpt566C != 0) {
        *m_varActionOpt566C = 0;
    }
    if (m_varActionOpt5670 != 0) {
        *m_varActionOpt5670 = 0;
    }
    *m_varAvail5688 = 1;
    *m_varAvail5678 = 1;
    *m_varAvail567C = 1;
    *m_varAvail5680 = 1;
    *m_varAvail5684 = 1;
}


// =========================================================================
// ReplayDirectorHUD & ReplayDirectorMenuVars (13 functions)
// =========================================================================

// FUNCTION: DRIVER 0x006D9780
void ReplayDirectorHUD::Reset() {
    m_savingFlag = 0;
    m_timelineFlag = 0;
    m_labelMode = 1;
    m_labelEnabled = 0;
    m_isActive = 0;
    m_totalPlayTime = 0.0f;
    m_labelMinScale = 0.3f;
    m_labelMaxScale = 0.7f;
    m_labelMaxDist = 280.0f;
    m_labelOffscreenDist = 50.0f;
    m_labelFadeStartDist = 100.0f;
    m_labelBaseAlpha = 0.7f;
}

// FUNCTION: DRIVER 0x006D9820
void ReplayDirectorHUD::SetLoadingIconVisible(bool8_t visible) {
    if (m_hudMenuVars.m_varLoadingIconVisible != 0) {
        *m_hudMenuVars.m_varLoadingIconVisible = (visible != 0);
    }
}

// FUNCTION: DRIVER 0x006D9840
bool8_t ReplayDirectorHUD::ConsumeTrimmingTrianglePressed() {
    if (m_hudMenuVars.m_varTrimmingTrianglePressed != 0 && *m_hudMenuVars.m_varTrimmingTrianglePressed != 0) {
        *m_hudMenuVars.m_varTrimmingTrianglePressed = 0;
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x006D9860
bool8_t ReplayDirectorHUD::ConsumeTrimmingSquarePressed() {
    if (m_hudMenuVars.m_varTrimmingSquarePressed != 0 && *m_hudMenuVars.m_varTrimmingSquarePressed != 0) {
        *m_hudMenuVars.m_varTrimmingSquarePressed = 0;
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x006D9B30
bool8_t ReplayDirectorHUD::ConsumeSaveSlotTrianglePressed() {
    if (m_hudMenuVars.m_varSaveSlotTrianglePressed != 0 && *m_hudMenuVars.m_varSaveSlotTrianglePressed != 0) {
        *m_hudMenuVars.m_varSaveSlotTrianglePressed = 0;
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x006D9B50
bool8_t ReplayDirectorHUD::ConsumeSaveSlotSquarePressed() {
    if (m_hudMenuVars.m_varSaveSlotSquarePressed != 0 && *m_hudMenuVars.m_varSaveSlotSquarePressed != 0) {
        *m_hudMenuVars.m_varSaveSlotTrianglePressed = 0;
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x006D9B80
bool8_t ReplayDirectorHUD::IsTransportControlsPageActive() {
    const char *pageName = GetCurrentPage()->m_name;
    if (strcmp(pageName, "showControls") == 0 ||
        strcmp(pageName, "showControls_dropcam") == 0 ||
        strcmp(pageName, "showControls_trimming") == 0)
    {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x006D9DD0
void ReplayDirectorHUD::SetPlayerLabelActive(int32_t slotIndex, bool8_t active) {
    m_hudPlayerLabels[slotIndex].m_active = active;
}

// FUNCTION: DRIVER 0x006D9EB0
void ReplayDirectorHUD::SetPlayerLabelWorldPos(int32_t slotIndex, const Vec4f *worldPos) {
    m_hudPlayerLabels[slotIndex].m_worldPos = *worldPos;
}

// FUNCTION: DRIVER 0x006D9EE0
void ReplayDirectorHUD::SetPlayerLabelColor(int32_t slotIndex, const Vec4f *rgba) {
    m_hudPlayerLabels[slotIndex].m_color = *rgba;
}

// FUNCTION: DRIVER 0x006D9F10
void ReplayDirectorHUD::SetPlayerLabelHeightOffset(int32_t slotIndex, float yOffset) {
    m_hudPlayerLabels[slotIndex].m_heightOffset = yOffset;
}

// FUNCTION: DRIVER 0x006D9F40
void ReplayDirectorHUD::SetPlayerLabelVisible(int32_t slotIndex, bool8_t visible) {
    m_hudPlayerLabels[slotIndex].m_visible = visible;
}

// FUNCTION: DRIVER 0x006DA0C0
ReplayDirectorMenuVars::ReplayDirectorMenuVars() {
    m_var00 = 0;
    m_var04 = 0;
    m_var08 = 0;
    m_var0C = 0;
    m_var10 = 0;
    m_var14 = 0;
    m_var18 = 0;
    m_var1C = 0;
    m_var20 = 0;
    m_var24 = 0;
    m_var28 = 0;
    m_var2C = 0;
    m_var30 = 0;
    m_var34 = 0;
    m_var3C = 0;
    m_var40 = 0;
    m_varLoadingIconVisible = 0;
    m_varTrimmingTrianglePressed = 0;
    m_varTrimmingSquarePressed = 0;
    m_var58 = 0;
    m_var5C = 0;
    m_var60 = 0;
    m_var64 = 0;
    m_var68 = 0;
    m_varSaveSlotTrianglePressed = 0;
    m_varSaveSlotSquarePressed = 0;
    m_var78 = 0;
    m_var7C = 0;
}

// FUNCTION: DRIVER 0x006D7170
void PauseMapScreen::SetZoomedIn(bool8_t zoomedIn) {
    *m_varMapZoomedIn = zoomedIn;
}
