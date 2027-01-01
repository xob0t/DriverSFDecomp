#ifndef DSF_AUDIO_ONE_SHOT_SOUND_MANAGER_SERVICE_H
#define DSF_AUDIO_ONE_SHOT_SOUND_MANAGER_SERVICE_H

#include "common/dsf_integer_types.h"

struct Vec4f;

// Engine +0x728. Callers use only the manager pointer.
// Keep Zap's signed category and bool for PlayAtPositionByEventId.
class OneShotSoundManager {
public:
    void **m_vftable; // +0x00
    uint32_t PlayByEventId(uint32_t eventId, int32_t playerIndex, bool8_t preventDuplicate);
    void Stop(uint32_t playingId);
    void PostStopEvent(uint32_t handle, uint32_t eventHash);
    bool IsPlaying(uint32_t handle);
    uint32_t PlayGUIByEventId(uint32_t eventId, bool8_t preventDuplicate);
    uint32_t PlayMotionByEventId(uint32_t eventId, int32_t playerIndex, bool8_t preventDuplicate);
    uint32_t PlayUIOrCountdownByEventId(uint32_t eventId, bool8_t preventDuplicate);
    uint32_t PlayAtPositionByEventId(uint32_t eventId, const Vec4f *pos, const Vec4f *fwd, const Vec4f *vel, int32_t p5, bool p6);
    void UpdatePosition(uint32_t handle, const Vec4f *pos, const Vec4f *fwd, const Vec4f *vel);
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(offsetof(OneShotSoundManager, m_vftable) == 0, oneshot_sound_mgr_svc_vftable);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
