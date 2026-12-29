#ifndef DSF_AUDIO_WWISE_MOTION_MANAGER_H
#define DSF_AUDIO_WWISE_MOTION_MANAGER_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

class WwiseMotionManager {
public:
    bool8_t m_isInitialized;          // +0x00
    bool8_t m_vibrationEnabled[2];    // +0x01..+0x02
    uint8_t m_pad03;                  // +0x03
    int32_t m_deviceDetachedState[2]; // +0x04..+0x0B
    float   m_motionTimers[2];        // +0x0C..+0x13
    bool8_t m_playerSuppressed[2];    // +0x14..+0x15
    uint8_t m_pad16[2];               // +0x16..+0x17
    int32_t m_controllerPort[2];      // +0x18..+0x1F
    bool    m_isDisabled;             // +0x20
    uint8_t m_pad21[3];               // +0x21..+0x23

    WwiseMotionManager();
    ~WwiseMotionManager();

    void Shutdown();
    void Init();
    void SetPlayerVibrationEnabled(bool8_t enabled, uint8_t playerIndex);
    void Disable();
    void Enable();
};

#define DSF_WWISEMOTIONMANAGER_STATIC_ASSERT(cond, name) typedef char assert_WwiseMotionManager_##name[(cond) ? 1 : -1]
DSF_WWISEMOTIONMANAGER_STATIC_ASSERT(offsetof(WwiseMotionManager, m_isDisabled) == 0x20, m_isDisabled);
DSF_WWISEMOTIONMANAGER_STATIC_ASSERT(sizeof(WwiseMotionManager) == 0x24, size);
#undef DSF_WWISEMOTIONMANAGER_STATIC_ASSERT

#endif
