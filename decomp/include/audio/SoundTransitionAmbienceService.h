#ifndef DSF_AUDIO_SOUNDTRANSITIONAMBIENCESERVICE_H
#define DSF_AUDIO_SOUNDTRANSITIONAMBIENCESERVICE_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(cond, name) typedef char dsf_layout_assert_##name[(cond) ? 1 : -1]
#endif

class SoundTransitionAmbienceService {
public:
    uint8_t m_pad00[0x10];
    bool8_t m_zapAudioStateActive;
    uint8_t m_pad11[3];
    uint32_t m_zapBackPlayingId;
    uint8_t m_pad18[0x18];
    bool8_t m_scoringEnabled[5];

    void EnableScoring(int32_t channelIndex, bool8_t enabled);
    void PlayZapZoomDeniedSound(bool isZoomOut);
    void OnZapTargetLevelChanged(int32_t level, int32_t localId);
    void OnZapModeChanged(bool8_t isPointTracking, int32_t localId);

    bool IsZapBackActive() const;
    bool8_t IsZapAmbienceActive() const;
};

DSF_LAYOUT_ASSERT(offsetof(SoundTransitionAmbienceService, m_zapAudioStateActive) == 0x10, SoundTransitionAmbienceService_m_zapAudioStateActive);
DSF_LAYOUT_ASSERT(offsetof(SoundTransitionAmbienceService, m_zapBackPlayingId) == 0x14, SoundTransitionAmbienceService_m_zapBackPlayingId);

DSF_LAYOUT_ASSERT(offsetof(SoundTransitionAmbienceService, m_scoringEnabled) == 0x30, SoundTransitionAmbienceService_m_scoringEnabled);

#endif
