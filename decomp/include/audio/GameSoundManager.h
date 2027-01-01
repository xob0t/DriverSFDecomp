#ifndef DSF_AUDIO_GAME_SOUND_MANAGER_H
#define DSF_AUDIO_GAME_SOUND_MANAGER_H

#include "common/dsf_integer_types.h"

struct Mat44fOps;

class GameSoundManager {
public:
    void Dtor();
    int32_t  m_cameraTypeOverride;      // +0x000
    uint8_t  m_pad_004[0x08];
    bool8_t  m_pauseMapFlag0C;          // +0x00C
    uint8_t  m_pad_00D[0x123];
    uint32_t m_activeCameraWwiseState;  // +0x130

    void EnterSimulationPause(int32_t param1, uint32_t param2);
    void ClearCameraTypeOverride();
    void SetCameraOverrideMatrix(bool8_t active, const Mat44fOps *mat, int32_t arg3, int32_t arg4);
    void StopFrontendEvent();
    void OnMenuExitStub();
    void EnterFrontendAudio();
    void SetSimTimeScale(float scale);
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(offsetof(GameSoundManager, m_cameraTypeOverride) == 0x00, game_sound_mgr_cam_override);
DSF_LAYOUT_ASSERT(offsetof(GameSoundManager, m_pauseMapFlag0C) == 0x0C, game_sound_mgr_pause_map_flag);
DSF_LAYOUT_ASSERT(offsetof(GameSoundManager, m_activeCameraWwiseState) == 0x130, game_sound_mgr_cam_wwise_state);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
