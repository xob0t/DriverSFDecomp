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
    int32_t        m_queuedTrackId;       // +0x030
    int32_t        m_playbackState;       // +0x034
    uint8_t        m_pad_038[0x424];      // +0x038..+0x45B
    void          *m_completionCallback;  // +0x45C
    SpeechChannel *m_completionChannel;   // +0x460

    uint8_t        m_pad_464[0x1147 - 0x464];
    uint8_t        m_isDisplayActive;

    void StopTrack(uint32_t trackCrc32);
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

struct CommentarySpoolSlot {
    uint32_t m_state;
    int32_t m_curBankType;
    int32_t m_reqBankType;
    int32_t m_curBankId;
    int32_t m_reqBankId;
    int16_t m_activeEntityId;
    int16_t m_pendingEntityId;
    uint8_t m_locked;
    uint8_t m_pad19[3];
    void *m_completionCallback;
    void *m_callbackUserdata;

    bool QueueMissionBank(int32_t id, void *callback, void *userdata);
    bool QueueChapterBank(int32_t id, void *callback, void *userdata);

    void Stop();
};

struct OneShotSoundVehicleService {
    bool8_t m_isActive;
    uint8_t m_pad01[0x7B];
    int32_t m_vehicleEntryCount;

    void Start();
};

DSF_LAYOUT_ASSERT(offsetof(CommentarySpoolSlot, m_state) == 0, commentary_slot_state);
DSF_LAYOUT_ASSERT(offsetof(OneShotSoundVehicleService, m_isActive) == 0, oneshot_active);
DSF_LAYOUT_ASSERT(offsetof(OneShotSoundVehicleService, m_vehicleEntryCount) == 0x7C, oneshot_count);

DSF_LAYOUT_ASSERT(offsetof(SubtitleManager, m_queuedTrackId) == 0x30, subtitle_queued);
DSF_LAYOUT_ASSERT(offsetof(SubtitleManager, m_isDisplayActive) == 0x1147, subtitle_display);

DSF_LAYOUT_ASSERT(offsetof(CommentarySpoolSlot, m_reqBankType) == 8, commentary_req_type);
DSF_LAYOUT_ASSERT(offsetof(CommentarySpoolSlot, m_reqBankId) == 0x10, commentary_req_id);
DSF_LAYOUT_ASSERT(offsetof(CommentarySpoolSlot, m_pendingEntityId) == 0x16, commentary_pending);
DSF_LAYOUT_ASSERT(offsetof(CommentarySpoolSlot, m_locked) == 0x18, commentary_locked);
DSF_LAYOUT_ASSERT(offsetof(CommentarySpoolSlot, m_completionCallback) == 0x1C, commentary_callback);
DSF_LAYOUT_ASSERT(offsetof(CommentarySpoolSlot, m_callbackUserdata) == 0x20, commentary_userdata);

#endif // DSF_AUDIOSMALLLEAVES_H
