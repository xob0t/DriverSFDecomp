#ifndef DSF_DECOMP_ZAP_SETTINGS_H
#define DSF_DECOMP_ZAP_SETTINGS_H

#include <stddef.h>
#include "zap/ZapLevelSettings.h"
#include "zap/ZapHelperTypes.h"

class PlayerZapController;

struct ZapCameraShakeSub {
    float    m_param320;      // +0x00 (+0x320)
    float    m_param324;      // +0x04 (+0x324)
    float    m_param328;      // +0x08 (+0x328)
    float    m_param32C;      // +0x0C (+0x32C)
    float    m_param330;      // +0x10 (+0x330)
    float    m_param334;      // +0x14 (+0x334)
    float    m_param338;      // +0x18 (+0x338)
    float    m_param33C;      // +0x1C (+0x33C)
    float    m_param340;      // +0x20 (+0x340)
    float    m_param344;      // +0x24 (+0x344)
    float    m_param348;      // +0x28 (+0x348)
    float    m_param34C;      // +0x2C (+0x34C)
    float    m_param350;      // +0x30 (+0x350)
    uint32_t m_pad_354;       // +0x34 (+0x354)
    float    m_cameraShakeX;  // +0x38 (+0x358)
    float    m_cameraShakeY;  // +0x3C (+0x35C)

    void ResetShake() {
        m_cameraShakeX = 0.0f;
        m_cameraShakeY = 0.0f;
    }
};

class ZapSettings {
public:
    ZapSettings();

    ZapLevelSettings      m_levels[9];          // +0x000..+0x2F3
    ZapSelectorRangeTable m_selectorRangeTable; // +0x2F4..+0x30F
    float                 m_param310;           // +0x310
    float                 m_param314;           // +0x314
    float                 m_param318;           // +0x318
    bool8_t               m_flag31C;            // +0x31C
    uint8_t               m_pad_31D[3];         // +0x31D..+0x31F
    ZapCameraShakeSub     m_shakeSub;           // +0x320..+0x35F
    float                 m_leaveLevel0Param;   // +0x360
    float                 m_param364;           // +0x364
    float                 m_angleRateClamp;     // +0x368
    PlayerZapController  *m_ownerPlayerZap;     // +0x36C
    float                 m_boostVelScale;      // +0x370
    float                 m_boostVelFactor;     // +0x374
    float                 m_boostDotMin;        // +0x378
    float                 m_boostDotGain;       // +0x37C

    void  PopulateDefaultLevelTable();
    void  Initialize(PlayerZapController *owner);
    float GetInterpolatedMinHeight() const;
    float GetInterpolatedPanSpeed() const;
    float GetInterpolatedZoomRate34() const;
    float GetInterpolatedZoomRate38() const;
    float GetInterpolatedMaxRange3C() const;
    float GetInterpolatedPitchAngle() const;
    float GetInterpolatedReticleScale() const;

    const ZapLevelSettings *GetLevelPtr(int32_t lvl) const {
        return &m_levels[lvl];
    }
    void GetLevelHeights(int32_t lvl, float &outMin, float &outTarget) const {
        outMin = m_levels[lvl].m_minHeight;
        outTarget = m_levels[lvl].m_targetHeight;
    }
    float GetLevelMinHeight(int32_t lvl) const { return m_levels[lvl].m_minHeight; }
    float GetLevelTargetHeight(int32_t lvl) const { return m_levels[lvl].m_targetHeight; }
};

#define ZAP_TABLE_STATIC_ASSERT(cond, name) typedef char assert_zap_table_##name[(cond) ? 1 : -1]
ZAP_TABLE_STATIC_ASSERT(sizeof(ZapSettings) == 0x380, size);
ZAP_TABLE_STATIC_ASSERT(offsetof(ZapSettings, m_selectorRangeTable) == 0x2F4, after_levels);
ZAP_TABLE_STATIC_ASSERT(offsetof(ZapSettings, m_ownerPlayerZap) == 0x36C, owner);
#undef ZAP_TABLE_STATIC_ASSERT

#endif // DSF_DECOMP_ZAP_SETTINGS_H
