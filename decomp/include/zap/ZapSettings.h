#ifndef DSF_DECOMP_ZAP_SETTINGS_H
#define DSF_DECOMP_ZAP_SETTINGS_H

#include <stddef.h>
#include "zap/ZapLevelSettings.h"

class PlayerZapController;

class ZapSettings {
public:
    ZapLevelSettings     m_levels[9];       // +0x000..+0x2F3
    float                m_param2F4;        // +0x2F4
    float                m_param2F8;        // +0x2F8
    uint8_t              m_pad_2FC[8];      // +0x2FC..+0x303
    float                m_param304;        // +0x304
    float                m_param308;        // +0x308
    float                m_param30C;        // +0x30C
    float                m_param310;        // +0x310
    float                m_param314;        // +0x314
    float                m_param318;        // +0x318
    bool8_t              m_flag31C;         // +0x31C
    uint8_t              m_pad_31D[0x43];   // +0x31D..+0x35F
    float                m_leaveLevel0Param;// +0x360
    float                m_param364;        // +0x364
    float                m_angleRateClamp;  // +0x368
    PlayerZapController *m_ownerPlayerZap;  // +0x36C
    float                m_boostVelScale;   // +0x370
    float                m_boostVelFactor;  // +0x374
    float                m_boostDotMin;     // +0x378
    float                m_boostDotGain;    // +0x37C

    void  PopulateDefaultLevelTable();
    void  Initialize(PlayerZapController *owner);
    float GetInterpolatedMinHeight() const;
    float GetInterpolatedPanSpeed() const;
    float GetInterpolatedZoomRate34() const;
    float GetInterpolatedZoomRate38() const;
    float GetInterpolatedMaxRange3C() const;
    float GetInterpolatedPitchAngle() const;
    float GetInterpolatedReticleScale() const;
};

#define ZAP_TABLE_STATIC_ASSERT(cond, name) typedef char assert_zap_table_##name[(cond) ? 1 : -1]
ZAP_TABLE_STATIC_ASSERT(sizeof(ZapSettings) == 0x380, size);
ZAP_TABLE_STATIC_ASSERT(offsetof(ZapSettings, m_param2F4) == 0x2F4, after_levels);
ZAP_TABLE_STATIC_ASSERT(offsetof(ZapSettings, m_ownerPlayerZap) == 0x36C, owner);
#undef ZAP_TABLE_STATIC_ASSERT

#endif // DSF_DECOMP_ZAP_SETTINGS_H
