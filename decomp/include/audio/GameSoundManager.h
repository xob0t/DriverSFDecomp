#ifndef DSF_AUDIO_GAME_SOUND_MANAGER_H
#define DSF_AUDIO_GAME_SOUND_MANAGER_H

#include "common/dsf_integer_types.h"

struct Mat44fOps;

class GameSoundManager {
public:
    int32_t m_cameraTypeOverride; // +0x00
    void EnterSimulationPause(int32_t param1, uint32_t param2);
    void ClearCameraTypeOverride();
    void SetCameraOverrideMatrix(bool8_t active, const Mat44fOps *mat, int32_t arg3, int32_t arg4);
    void StopFrontendEvent();
    void OnMenuExitStub();
    void EnterFrontendAudio();
};

#endif
