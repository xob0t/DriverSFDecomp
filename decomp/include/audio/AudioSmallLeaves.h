#ifndef DSF_AUDIOSMALLLEAVES_H
#define DSF_AUDIOSMALLLEAVES_H

#include "common/dsf_integer_types.h"
#include "audio/AudioManagerService.h"
#include "audio/MusicManager.h"
#include "audio/SoundTransitionAmbienceService.h"
#include "audio/AudioOverrideSettings.h"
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
    uint8_t       m_pad_28[0x0C];
    int32_t       m_chapterLoadState;
    uint8_t       m_pad_38[0xB8];
    AudioManager *m_audioManager;        // +0xF0

    void SetSimTimeScale(float scale);
    void StopFrontendEvent();
    void ClearCameraTypeOverride();
    bool8_t IsChapterLoadIdle() const;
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

    uint8_t            m_pad_28[4];
    RenderTargetHandle m_secondaryColorTarget;
    RenderTargetHandle m_tertiaryColorTarget;
    RenderTargetHandle m_quarterResTarget;

    RenderTargetHandle GetSecondaryColorTarget();
    RenderTargetHandle GetTertiaryColorTarget();
    RenderTargetHandle GetQuarterResTarget();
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

    bool IsIdleAndEmpty() const;
    bool IsRequestingMissionBank(int32_t id) const;
    bool IsRequestingChapterBank(int32_t id) const;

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

DSF_LAYOUT_ASSERT(offsetof(GameSoundManager, m_chapterLoadState) == 0x34, GameSoundManager_m_chapterLoadState);

class GameVehicle;

struct VehiclePassBySlot {
    GameVehicle *vehicle;
    uint8_t emitter[8];
};

DSF_LAYOUT_ASSERT(sizeof(VehiclePassBySlot) == 12, VehiclePassBySlot_stride);

class VehiclePassByAudioService {
public:
    VehiclePassBySlot m_slots[8];
    int32_t m_pruneCountdown;
    bool8_t m_isActive;
    bool8_t m_allowAttach;

    void Start();
};

DSF_LAYOUT_ASSERT(offsetof(VehiclePassByAudioService, m_slots) == 0x0, VehiclePassByAudioService_m_slots);
DSF_LAYOUT_ASSERT(offsetof(VehiclePassByAudioService, m_pruneCountdown) == 0x60, VehiclePassByAudioService_m_pruneCountdown);
DSF_LAYOUT_ASSERT(offsetof(VehiclePassByAudioService, m_isActive) == 0x64, VehiclePassByAudioService_m_isActive);
DSF_LAYOUT_ASSERT(offsetof(VehiclePassByAudioService, m_allowAttach) == 0x65, VehiclePassByAudioService_m_allowAttach);

class EngineRevBank {
public:
    uint8_t m_pad00[0x8278];
    uint8_t m_limiterActive;
    bool8_t m_limiterDirty;
    uint8_t m_pad827A[2];
    int32_t m_grainIndex;
    int32_t m_maxGrainIndex;
    int32_t m_limiterMode;

    void SetRevLimiterParams(uint8_t active, int32_t grain, int32_t maxGrain, int32_t mode);
};

DSF_LAYOUT_ASSERT(offsetof(EngineRevBank, m_limiterActive) == 0x8278, EngineRevBank_m_limiterActive);
DSF_LAYOUT_ASSERT(offsetof(EngineRevBank, m_limiterDirty) == 0x8279, EngineRevBank_m_limiterDirty);
DSF_LAYOUT_ASSERT(offsetof(EngineRevBank, m_grainIndex) == 0x827C, EngineRevBank_m_grainIndex);
DSF_LAYOUT_ASSERT(offsetof(EngineRevBank, m_maxGrainIndex) == 0x8280, EngineRevBank_m_maxGrainIndex);
DSF_LAYOUT_ASSERT(offsetof(EngineRevBank, m_limiterMode) == 0x8284, EngineRevBank_m_limiterMode);

class EngineRevSlot {
public:
    uint8_t m_pad00[0x1058C];
    float m_vehicleRpmBounds[2];
    float m_rpmScale;

    void SetVehicleRpmBounds(float minRpm, float maxRpm, float scale);
};

DSF_LAYOUT_ASSERT(offsetof(EngineRevSlot, m_vehicleRpmBounds) == 0x1058C, EngineRevSlot_m_vehicleRpmBounds);
DSF_LAYOUT_ASSERT(offsetof(EngineRevSlot, m_rpmScale) == 0x10594, EngineRevSlot_m_rpmScale);

DSF_LAYOUT_ASSERT(offsetof(RenderTargetHandle, ptr) == 0x0, RenderTargetHandle_ptr);
DSF_LAYOUT_ASSERT(offsetof(ShiftRenderOwner, m_secondaryColorTarget) == 0x2C, ShiftRenderOwner_m_secondaryColorTarget);
DSF_LAYOUT_ASSERT(offsetof(ShiftRenderOwner, m_tertiaryColorTarget) == 0x30, ShiftRenderOwner_m_tertiaryColorTarget);
DSF_LAYOUT_ASSERT(offsetof(ShiftRenderOwner, m_quarterResTarget) == 0x34, ShiftRenderOwner_m_quarterResTarget);

#endif // DSF_AUDIOSMALLLEAVES_H
