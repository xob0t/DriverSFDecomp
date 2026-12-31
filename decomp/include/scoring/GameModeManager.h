#ifndef DSF_SCORING_GAME_MODE_MANAGER_H
#define DSF_SCORING_GAME_MODE_MANAGER_H

#include "common/dsf_base.h"

// Observed prefix of the manager in engine slot +0x670.
class GameModeManager {
public:
    int32_t m_gameModeId;
    int32_t m_subMode;
    bool8_t m_skipModeInitFlag;
    bool8_t m_gameplayModeFlag09;
    bool8_t m_cleanupPhase;
    uint8_t m_pad0B;
    uint32_t m_splitscreenMissionMode;

    void StopCleanupPhase();
    uint32_t GetSplitScreenMissionMode() const;
    void SetSplitScreenMissionMode(uint32_t mode);
};

DSF_LAYOUT_ASSERT(offsetof(GameModeManager, m_cleanupPhase) == 0xA, game_mode_cleanup_phase);
DSF_LAYOUT_ASSERT(offsetof(GameModeManager, m_splitscreenMissionMode) == 0xC, game_mode_split_mission);

#endif
