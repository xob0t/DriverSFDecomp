#ifndef DSF_AUDIOSMALLLEAVES_H
#define DSF_AUDIOSMALLLEAVES_H

#include "common/dsf_integer_types.h"
#include "audio/AudioManagerService.h"
#include "audio/MusicManager.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

struct SpeechChannel;
class IRenderTarget;

class GameSoundManager {
public:
    int32_t       m_cameraTypeOverride;  // +0x00
    uint8_t       m_pad_04[0x02];        // +0x04..+0x05
    bool8_t       m_isInitialized;       // +0x06
    uint8_t       m_pad_07[0x05];        // +0x07..+0x0B
    bool8_t       m_pauseMapFlag0C;      // +0x0C
    uint8_t       m_pad_0D[0x07];        // +0x0D..+0x13
    float         m_simTimeScale;        // +0x14
    uint8_t       m_pad_18[0x0C];        // +0x18..+0x23
    uint32_t      m_frontendStopEventId; // +0x24
    uint8_t       m_pad_28[0xC8];        // +0x28..+0xEF
    AudioManager *m_audioManager;        // +0xF0

    void SetSimTimeScale(float scale);
    void StopFrontendEvent();
};

class SubtitleManager {
public:
    uint8_t        m_pad_000[0x02C];      // +0x000..+0x02B
    uint32_t       m_activeTrackCrc32;    // +0x02C
    uint32_t       m_pad_030;             // +0x030
    int32_t        m_playbackState;       // +0x034
    uint8_t        m_pad_038[0x424];      // +0x038..+0x45B
    void          *m_completionCallback;  // +0x45C
    SpeechChannel *m_completionChannel;   // +0x460

    void ClearCompletionCallback(SpeechChannel *channel);
    bool IsMovieTrackPlaying(uint32_t trackCrc32);
};

struct RenderTargetHandle {
    IRenderTarget *ptr;
    RenderTargetHandle() {}
    RenderTargetHandle(const RenderTargetHandle &o) : ptr(o.ptr) {}
};

class ShiftRenderOwner {
public:
    uint8_t            m_pad_00[0x24];       // +0x00..+0x23
    RenderTargetHandle m_primaryColorTarget; // +0x24

    RenderTargetHandle GetPrimaryColorTarget();
};

DSF_LAYOUT_ASSERT(offsetof(GameSoundManager, m_cameraTypeOverride) == 0x00, GameSoundManager_camOverride);
DSF_LAYOUT_ASSERT(offsetof(GameSoundManager, m_isInitialized) == 0x06, GameSoundManager_isInit);
DSF_LAYOUT_ASSERT(offsetof(GameSoundManager, m_pauseMapFlag0C) == 0x0C, GameSoundManager_pauseFlag);
DSF_LAYOUT_ASSERT(offsetof(GameSoundManager, m_simTimeScale) == 0x14, GameSoundManager_simTimeScale);
DSF_LAYOUT_ASSERT(offsetof(GameSoundManager, m_frontendStopEventId) == 0x24, GameSoundManager_frontendEvent);
DSF_LAYOUT_ASSERT(offsetof(GameSoundManager, m_audioManager) == 0xF0, GameSoundManager_audioMgr);
DSF_LAYOUT_ASSERT(offsetof(SubtitleManager, m_activeTrackCrc32) == 0x02C, SubtitleManager_trackCrc);
DSF_LAYOUT_ASSERT(offsetof(SubtitleManager, m_playbackState) == 0x034, SubtitleManager_state);
DSF_LAYOUT_ASSERT(offsetof(SubtitleManager, m_completionCallback) == 0x45C, SubtitleManager_cb);
DSF_LAYOUT_ASSERT(offsetof(SubtitleManager, m_completionChannel) == 0x460, SubtitleManager_channel);
DSF_LAYOUT_ASSERT(sizeof(RenderTargetHandle) == 0x04, RenderTargetHandle_size);
DSF_LAYOUT_ASSERT(offsetof(ShiftRenderOwner, m_primaryColorTarget) == 0x24, ShiftRenderOwner_colorTarget);

#endif // DSF_AUDIOSMALLLEAVES_H
