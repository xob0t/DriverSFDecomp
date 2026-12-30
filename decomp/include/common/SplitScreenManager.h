#ifndef DSF_COMMON_SPLIT_SCREEN_MANAGER_H
#define DSF_COMMON_SPLIT_SCREEN_MANAGER_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace SplitScreenManager view (Engine+0x3B0).
class SplitScreenManager {
public:
    bool8_t m_splitscreenEnabled;   // +0x00
    bool8_t m_splitscreenSubflag01; // +0x01
    bool8_t m_loadingScreenActive;  // +0x02
    uint8_t m_pad03;                // +0x03
    int32_t m_splitscreenMode;      // +0x04

    bool IsSplitScreenActive();
    void SetMode(int32_t mode);
    int32_t GetMode() const;
    int32_t GetPlayerCharacterIndex(int32_t playerIdx) const;
    int32_t GetPlayerOccupantModelId(int32_t playerIdx) const;
    const char *GetPlayerName(int32_t playerIdx) const;
};

DSF_LAYOUT_ASSERT(sizeof(SplitScreenManager) == 0x08, SplitScreenManager_size);
DSF_LAYOUT_ASSERT(offsetof(SplitScreenManager, m_splitscreenEnabled) == 0x00, SplitScreenManager_m_splitscreenEnabled);
DSF_LAYOUT_ASSERT(offsetof(SplitScreenManager, m_splitscreenSubflag01) == 0x01, SplitScreenManager_m_splitscreenSubflag01);
DSF_LAYOUT_ASSERT(offsetof(SplitScreenManager, m_loadingScreenActive) == 0x02, SplitScreenManager_m_loadingScreenActive);
DSF_LAYOUT_ASSERT(offsetof(SplitScreenManager, m_splitscreenMode) == 0x04, SplitScreenManager_m_splitscreenMode);

#endif // DSF_COMMON_SPLIT_SCREEN_MANAGER_H
