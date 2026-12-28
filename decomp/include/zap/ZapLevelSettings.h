#ifndef DSF_DECOMP_ZAP_LEVEL_SETTINGS_H
#define DSF_DECOMP_ZAP_LEVEL_SETTINGS_H

#include <stddef.h>
#include "common/dsf_integer_types.h"

struct ZapLevelSettings {
    float   m_camAltitudeParam00;    // +0x00
    float   m_camParam04;            // +0x04
    float   m_camParam08;            // +0x08
    float   m_transitionTime0C;      // +0x0C
    float   m_transitionTime10;      // +0x10
    float   m_transitionTime14;      // +0x14
    float   m_transitionTime18;      // +0x18
    float   m_fovRad;                // +0x1C
    bool8_t m_isLockedOrSkipped;     // +0x20
    bool8_t m_cameraCollisionEnabled; // +0x21
    bool8_t m_flag22;                // +0x22
    bool8_t m_flag23;                // +0x23
    float   m_minHeight;             // +0x24
    float   m_targetHeight;          // +0x28
    float   m_panSpeed;              // +0x2C
    float   m_fovOrSpool30;          // +0x30
    float   m_zoomRate34;            // +0x34
    float   m_zoomRate38;            // +0x38
    float   m_range3C;               // +0x3C
    float   m_reticleScale;          // +0x40
    float   m_panDamping;            // +0x44
    bool8_t m_canSelectVehicles;     // +0x48
    bool8_t m_flag49;                // +0x49
    bool8_t m_canZoomOut;            // +0x4A
    bool8_t m_canZoomIn;             // +0x4B
    bool8_t m_flag4C;                // +0x4C
    bool8_t m_flag4D;                // +0x4D
    bool8_t m_canAdjustZoom4E;       // +0x4E
    bool8_t m_isTopdownOrSpecial4F;  // +0x4F
    bool8_t m_flag50;                // +0x50
    uint8_t m_pad_51[3];             // +0x51..+0x53 (size = 0x54)
};

#define ZAP_LEVEL_RECORD_STATIC_ASSERT(cond, name) typedef char assert_zap_level_record_##name[(cond) ? 1 : -1]
ZAP_LEVEL_RECORD_STATIC_ASSERT(sizeof(ZapLevelSettings) == 0x54, stride);
ZAP_LEVEL_RECORD_STATIC_ASSERT(offsetof(ZapLevelSettings, m_cameraCollisionEnabled) == 0x21, collision);
#undef ZAP_LEVEL_RECORD_STATIC_ASSERT

#endif // DSF_DECOMP_ZAP_LEVEL_SETTINGS_H
