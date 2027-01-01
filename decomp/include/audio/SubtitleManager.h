#ifndef DSF_SUBTITLE_MANAGER_H
#define DSF_SUBTITLE_MANAGER_H

#include "common/dsf_base.h"

struct SpeechChannel;
struct SubtitleTocEntry;
typedef void (__cdecl *SubtitleCompletionCallback)(uint32_t, SpeechChannel *);

class SubtitleManager {
public:
    uint8_t m_pad_000[0x10];
    int64_t m_lastUnpausedTicks;
    uint8_t m_pad_018[0x14];
    uint32_t m_activeTrackCrc32;
    int32_t m_queuedTrackId;
    int32_t m_playbackState;
    uint8_t m_pad_038[0x424];
    SubtitleCompletionCallback m_completionCallback;
    SpeechChannel *m_completionChannel;
    uint8_t m_pad_464[0x1144 - 0x464];
    bool8_t m_moviePending;
    bool8_t m_movieActive;
    uint8_t m_paused;
    uint8_t m_isDisplayActive;
    bool8_t m_renderEnabled;
    bool8_t m_callbackPending;
    bool8_t m_immediateStart;
    // The complete native extent and alignment remain unverified.

    void Initialize();
    void Shutdown();
    void ClearCompletionCallback(SpeechChannel *channel);
    SubtitleTocEntry *FindCueIndexEntry(uint32_t id) const;
    void SubmitCueSpoolRead();
    bool RequestMovieSubtitle(uint32_t id);
    bool RequestSpeechSubtitle(uint32_t id, bool immediate, SubtitleCompletionCallback callback, SpeechChannel *channel);
    void Update();
    bool IsMovieTrackPlaying(uint32_t trackCrc32);
    void StopTrack(uint32_t trackCrc32);
    void SetPaused(bool paused);
    void Render(void *renderCtx);
};

DSF_LAYOUT_ASSERT(offsetof(SubtitleManager, m_activeTrackCrc32) == 0x2C, SubtitleManager_track_offset);
DSF_LAYOUT_ASSERT(offsetof(SubtitleManager, m_completionChannel) == 0x460, SubtitleManager_channel_offset);
DSF_LAYOUT_ASSERT(offsetof(SubtitleManager, m_renderEnabled) == 0x1148, SubtitleManager_render_offset);
DSF_LAYOUT_ASSERT(offsetof(SubtitleManager, m_isDisplayActive) == 0x1147, SubtitleManager_display_offset);
DSF_LAYOUT_ASSERT(offsetof(SubtitleManager, m_immediateStart) == 0x114A, subtitle_immediate_start);

DSF_LAYOUT_ASSERT(offsetof(SubtitleManager, m_lastUnpausedTicks) == 0x10, subtitle_clock);
DSF_LAYOUT_ASSERT(offsetof(SubtitleManager, m_moviePending) == 0x1144, subtitle_movie_pending);
DSF_LAYOUT_ASSERT(offsetof(SubtitleManager, m_paused) == 0x1146, subtitle_pause);
#endif
