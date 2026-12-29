#ifndef DSF_AUDIO_ONE_SHOT_SOUND_MANAGER_SERVICE_H
#define DSF_AUDIO_ONE_SHOT_SOUND_MANAGER_SERVICE_H

#include "common/dsf_integer_types.h"

struct Vec4f;

// Engine +0x728. Callers use only the manager pointer.
// Keep Zap's signed category and bool for PlayAtPositionByEventId.
class OneShotSoundManager {
public:
    void **m_vftable; // +0x00
    void Stop(uint32_t playingId);
    void PostStopEvent(uint32_t handle, uint32_t eventHash);
    bool IsPlaying(uint32_t handle);
    uint32_t PlayGUIByEventId(uint32_t eventId, bool8_t preventDuplicate);
    uint32_t PlayMotionByEventId(uint32_t eventId, int32_t playerIndex, bool8_t preventDuplicate);
    uint32_t PlayUIOrCountdownByEventId(uint32_t eventId, bool8_t preventDuplicate);
    uint32_t PlayAtPositionByEventId(uint32_t eventId, const Vec4f *pos, const Vec4f *fwd, const Vec4f *vel, int32_t p5, bool p6);
    void UpdatePosition(uint32_t handle, const Vec4f *pos, const Vec4f *fwd, const Vec4f *vel);
};

#endif
