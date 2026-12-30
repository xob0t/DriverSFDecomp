#ifndef DSF_UI_HUD_MENU_VARS_H
#define DSF_UI_HUD_MENU_VARS_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace HudMenuVars (SingleplayerHUD+0x30, size 0x68).
struct HudMenuVars {
    int32_t *iCarSpeed;               // +0x00
    int32_t *iCarSpeed_p2;            // +0x04
    int32_t *iCar_Damage;             // +0x08
    int32_t *iSpeedometer_Km;         // +0x0C
    int32_t *L_iMinimap_Display;      // +0x10
    int32_t *L_iMinimap_SS_Display;   // +0x14
    int32_t *iDare_Accept;            // +0x18
    int32_t *iShowPIP;                // +0x1C
    int32_t *iShowPreviewPIP;         // +0x20
    int32_t *iWillpower_Reward;       // +0x24
    int32_t *L_Dare_Complete_Playing; // +0x28
    int32_t *iCredits_Bank;           // +0x2C
    int32_t *iCredits_Bank_Flash;     // +0x30
    int32_t *iZapThumbnail;           // +0x34
    int32_t *L_iZapThumbnail;         // +0x38
    int32_t *iSS_zap_stats_show[2];   // +0x3C..+0x43
    int32_t *iZap_Reticule;           // +0x44
    int32_t *iZap_Blocked;            // +0x48
    int32_t *iSS_zap_blocked[2];      // +0x4C..+0x53
    int32_t *iGoogleMap_Display;      // +0x54
    int32_t *iSS_p1_zap_cursor;       // +0x58
    int32_t *iSS_p2_zap_cursor;       // +0x5C
    int32_t *PC_OfflineMode;          // +0x60
    bool8_t  m_flags64[2];            // +0x64..+0x65
    uint8_t  _pad_66[0x02];           // sizeof = 0x68

    HudMenuVars();
};

DSF_LAYOUT_ASSERT(sizeof(HudMenuVars) == 0x68, HudMenuVars_size);
DSF_LAYOUT_ASSERT(offsetof(HudMenuVars, iCarSpeed) == 0x00, HudMenuVars_iCarSpeed);
DSF_LAYOUT_ASSERT(offsetof(HudMenuVars, iSS_zap_stats_show) == 0x3C, HudMenuVars_iSS_zap_stats_show);
DSF_LAYOUT_ASSERT(offsetof(HudMenuVars, PC_OfflineMode) == 0x60, HudMenuVars_PC_OfflineMode);
DSF_LAYOUT_ASSERT(offsetof(HudMenuVars, m_flags64) == 0x64, HudMenuVars_m_flags64);

#endif // DSF_UI_HUD_MENU_VARS_H
