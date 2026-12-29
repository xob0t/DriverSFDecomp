#ifndef DSF_DECOMP_REPLAY_CORE_H
#define DSF_DECOMP_REPLAY_CORE_H

#include "profile/ProfilePath.h"
#include "common/FileLayer.h"
#include "dsf_decomp.h"
#include "replay/ReplaySaveBuffer.h"
#include <stddef.h>

class Camera;
class CameraSystem;
class Engine;
class ReplayStream;
class ReplaySystem;
class SpoolSystem;
class VehicleManager;

struct SimClock120Hz {
    uint32_t m_frameTickAccumulatorReset; // +0x00
    float    m_interpAlpha;               // +0x04
    int32_t  m_tickCount120Hz;            // +0x08
};

class IPlatformHost {
public:
    virtual void vslot0() = 0;
    virtual void vslot1() = 0;
    virtual void vslot2() = 0;
    virtual void vslot3() = 0;
    virtual bool IsLoggingEnabled() = 0; // +0x10
};

class SpoolSystem {
public:
    uint32_t IsStalled();
};

class VehicleManager {
public:
    void Update(bool stepSim);
};

class Camera {
public:
    virtual void vslot0() = 0;
    virtual void vslot1() = 0;
    virtual void vslot2() = 0;
    virtual void vslot3() = 0;
    virtual void vslot4() = 0;
    virtual void vslot5() = 0;
    virtual void vslot6() = 0;
    virtual void Update() = 0; // +0x1C

    uint8_t m_pad_04[0x1F8];
    bool8_t m_flag1FC; // +0x1FC
    bool8_t m_flag1FD; // +0x1FD

    void SetMatrix(const Mat44f &mat);
    void SetPrevMatrix(const Mat44f &mat);
    void SetFov(float fovRad);
};

struct FixedString68 {
    char     m_buf[68]; // +0x00
    uint32_t m_len;     // +0x44

    const char *c_str() {
        m_buf[m_len] = '\0';
        return m_buf;
    }
};
typedef char assert_FixedString68_size[sizeof(FixedString68) == 0x48 ? 1 : -1];
typedef char assert_FixedString68_len[offsetof(FixedString68, m_len) == 0x44 ? 1 : -1];

class __declspec(align(8)) ProfileManager {
public:
    void **m_vftable; // +0x00
    FixedString68 *GetName();
};

extern Engine *g_EngineSingleton;
extern Engine *__cdecl Engine_GetSingleton();

inline Engine *GetEngineSingleton() {
    if (g_EngineSingleton == 0) {
        g_EngineSingleton = Engine_GetSingleton();
    }
    return g_EngineSingleton;
}

extern const char *g_ReplayLiveFileFormat;
extern uint8_t g_ReplayCameraNonBumperFlag;

extern int __cdecl Game_Snprintf(char *buf, uint32_t cap, const char *fmt, ...);
extern void __cdecl ReplayLog_WriteError(const char *fileCtx, const char *fmt, ...);

struct ReplayMat44f : public Mat44f {
    void SetIdentity();
};

class ReplaySaveBufferRef {
public:
    ReplaySaveBuffer *m_ptr;

    ReplaySaveBufferRef() : m_ptr(0) {}
    ~ReplaySaveBufferRef() {
        if (m_ptr != 0) {
            m_ptr->Release();
        }
    }

    void Reset() {
        if (m_ptr != 0) {
            m_ptr->Release();
            m_ptr = 0;
        }
    }

    void Assign(ReplaySaveBuffer *other) {
        if (m_ptr != other) {
            if (m_ptr != 0) {
                m_ptr->Release();
            }
            m_ptr = other;
            if (m_ptr != 0) {
                ++m_ptr->m_refCount;
            }
        }
    }
};

struct ReplaySeekPoint {
    float    m_time;         // +0x00
    uint32_t m_streamOffset; // +0x04
};

struct ReplayStreamHeader {
    uint32_t        m_version;                  // +0x00 (ReplayStream+0x10)
    uint32_t        m_seekPointCount;           // +0x04 (ReplayStream+0x14)
    float           m_metaFloats[4];            // +0x08 (ReplayStream+0x18)
    ReplaySeekPoint m_seekPoints[64];           // +0x18 (ReplayStream+0x28)
    uint8_t         m_metadataPayload[0x7DE0];  // +0x218 (ReplayStream+0x228)
};

class ReplayStream {
public:
    void              **m_vftable;            // +0x00
    int32_t             m_mode;               // +0x04
    uint32_t            m_endianFlag;         // +0x08
    uint32_t            m_validEndOffset;     // +0x0C
    ReplayStreamHeader  m_header;             // +0x10..+0x8008
    uint8_t             m_pad_8008[0x57C];
    uint32_t            m_pendingIoBytes;     // +0x8584
    uint32_t            m_seekSkipBytes;      // +0x8588
    bool8_t             m_reachedEndOfStream; // +0x858C
    uint8_t             m_pad_858D[0x0B];

    uint32_t ComputeAndRegisterSeekPoint();
    void WriteEvent(uint16_t clientId, bool isKeyframe, float timestamp, const void *payload, uint32_t payloadSize);
};

struct ReplayCameraKeyframe {
    Vec4f m_pos;  // +0x00
    Vec4f m_rot;  // +0x10
    float m_fov;  // +0x20
    float m_time; // +0x24
};

class ReplayFreeCamController {
public:
    Mat44f  m_worldMatrix;    // +0x00
    Vec4f   m_linearVelocity; // +0x40
    float   m_pitchVelocity;  // +0x50
    float   m_yawVelocity;    // +0x54
    float   m_fov;            // +0x58
    uint8_t m_pad_5C[0x70];   // +0x5C..+0xCC

    ~ReplayFreeCamController();
    uint32_t Update();
};

class ReplayCamera {
public:
    int32_t                 m_mode;              // +0x00
    uint32_t                m_cameraHandle;      // +0x04
    Camera                 *m_currentCamera;     // +0x08
    bool8_t                 m_cameraFlag1FD;     // +0x0C
    uint8_t                 m_pad_0D[3];
    ReplayCameraKeyframe    m_primaryKf0;        // +0x10
    ReplayCameraKeyframe    m_primaryKf1;        // +0x38
    ReplayCameraKeyframe    m_secondaryKf0;      // +0x60
    ReplayCameraKeyframe    m_secondaryKf1;      // +0x88
    ReplayMat44f            m_cachedMatrix;      // +0xB0
    float                   m_cachedFov;         // +0xF0
    bool8_t                 m_snapPrevTransform; // +0xF4
    bool8_t                 m_pendingCutFlush;   // +0xF5
    uint8_t                 m_pad_F6[2];
    ReplayFreeCamController m_freeCamController; // +0xF8..+0x1C4

    void SetPrimaryKeyframes(const ReplayCameraKeyframe *kf0, const ReplayCameraKeyframe *kf1);
    void SetSecondaryKeyframes(const ReplayCameraKeyframe *kf0, const ReplayCameraKeyframe *kf1);
    void RequestSnapCut();
    void ResetToElevatedIdentity();
    void ApplyTransform(const Mat44f *mat, float fov);
    void UpdateFreeCam(float dt);
    void DestroyActiveCamera();
};

struct ReplayRecordedCamEntry {
    float    m_time;    // +0x00
    int32_t  m_camMode; // +0x04
    uint32_t m_extra;   // +0x08
};

struct ReplayRecordedCamNode {
    ReplayRecordedCamNode *m_prev;  // +0x00
    ReplayRecordedCamNode *m_next;  // +0x04
    ReplayRecordedCamEntry m_entry; // +0x08
};

// Both links point back to the sentinel when the list is empty (0x0073E360).
struct ReplayRecordedCamSentinel {
    ReplayRecordedCamNode *m_recListTail; // +0x00
    ReplayRecordedCamNode *m_recListHead; // +0x04
};

struct DirectorShot;
struct DirectorShotRef;
struct FloatRange;

class ReplayDirectorTrack {
public:
    uint8_t                m_pad_0000[0xA00C];
    ReplayRecordedCamSentinel m_recListSentinel;   // +0xA00C
    uint8_t                m_pad_A014[0x62C];
    bool8_t                m_scriptedCamActive;     // +0xA640
    bool8_t                m_preserveTrackOnReload; // +0xA641
    uint8_t                m_pad_A642[2];

    DirectorShotRef GetShotAtTime(float time);
    bool SplitShotAtTime(float time);
    void ResetPlaybackShotState();
    uint32_t SerializeCustomShots(void *outBuf, float clipStartTime);
    FloatRange GetShotResizeBounds(DirectorShotRef shot, float clipStart, float clipEnd);
    void RemoveShot(DirectorShot **shotPtr);
    void DeserializeRecordedEntries(const void *headerMeta, float baseTime);
    void TrimStart(float startTime);
    void TrimEnd(float endTime);
    void RecordCameraModeChange(int32_t camMode);
    void StartScriptedCamera();
};

#define REPLAY_TRACK_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
REPLAY_TRACK_STATIC_ASSERT(sizeof(ReplayRecordedCamSentinel) == 8, assert_rec_sentinel_size);
REPLAY_TRACK_STATIC_ASSERT(offsetof(ReplayRecordedCamSentinel, m_recListTail) == 0, assert_rec_tail_offset);
REPLAY_TRACK_STATIC_ASSERT(offsetof(ReplayRecordedCamSentinel, m_recListHead) == 4, assert_rec_head_offset);
REPLAY_TRACK_STATIC_ASSERT(offsetof(ReplayDirectorTrack, m_recListSentinel) == 0xA00C, assert_rec_sentinel_offset);
REPLAY_TRACK_STATIC_ASSERT(offsetof(ReplayDirectorTrack, m_pad_A014) == 0xA014, assert_rec_sentinel_end);
REPLAY_TRACK_STATIC_ASSERT(offsetof(ReplayDirectorTrack, m_scriptedCamActive) == 0xA640, assert_scripted_cam_offset);
REPLAY_TRACK_STATIC_ASSERT(sizeof(ReplayDirectorTrack) == 0xA644, assert_director_track_size);
#undef REPLAY_TRACK_STATIC_ASSERT

class IReplayClient {
public:
    virtual void vslot0() = 0;
    virtual void vslot1() = 0;
    virtual void vslot2() = 0;
    virtual void OnPauseRecording() = 0; // +0x0C
};

struct ReplayClientMapNode {
    ReplayClientMapNode *m_bucketNext; // +0x00
    ReplayClientMapNode *m_iterNext;   // +0x04
    uint32_t             m_clientId;   // +0x08
    IReplayClient       *m_client;     // +0x0C
};

struct RepeatTimer {
    int64_t m_intervalTicks;   // +0x00
    int64_t m_baselineTicks;   // +0x08
    int64_t m_lastSampleTicks; // +0x10

    RepeatTimer();
    RepeatTimer(float intervalSeconds);
    void Reset(bool immediate);
    bool Tick();
};

struct ReplayEventEnvelope;

class ReplayEventClient {
public:
    ReplayEventClient();
    virtual ~ReplayEventClient();

    uint32_t m_clientState; // +0x04
};

class ReplayGameStateClient : public ReplayEventClient {
public:
    RepeatTimer m_keyframeTimer;    // +0x08..+0x1F
    int32_t     m_seekSpoolPending; // +0x20
    bool8_t     m_flag24;           // +0x24
    uint8_t     m_pad_25[3];

    ReplayGameStateClient();
    virtual ~ReplayGameStateClient();

    void ResetKeyframeTimer();
    static bool __cdecl IsEndMarkerEvent(const ReplayEventEnvelope *env);
    void CaptureWorldKeyframe();
    void WriteEndMarker();
    void StepRecord();
};

struct ReplayTrafficSpoolerTracker {
    uint32_t m_unk00;
};

// Keep the system's 4-byte alignment while embedding the 8-byte-aligned timer.
#pragma pack(push, 4)
class ReplaySystem {
public:
    uint8_t                     m_pad_00000[0x12B68];
    uint8_t                     m_multiplayerStateSlots[0x200]; // +0x12B68
    uint8_t                     m_pad_12D68[0x30B7C];
    ReplayTrafficSpoolerTracker m_trafficSpoolerTracker;        // +0x438E4
    uint8_t                     m_pad_438E8[0x26C];

    ReplayCamera          m_camera;              // +0x43B54
    ReplayDirectorTrack   m_directorTrack;       // +0x43D18
    uint8_t               m_pad_4E35C[0x04];
    ReplayGameStateClient m_gameStateClient;     // +0x4E360 (seekSpoolPending @ +0x4E380)
    uint8_t               m_pad_4E388[0x1F8];
    ReplayClientMapNode  *m_clientListHead;      // +0x4E580
    uint8_t               m_pad_4E584[4];
    int32_t               m_mode;                // +0x4E588
    ReplayStream         *m_activeStream;        // +0x4E58C
    uint8_t               m_pad_4E590[0x40C];
    float                 m_playbackSpeed;       // +0x4E99C
    float                 m_playbackTime;        // +0x4E9A0
    ReplayStream         *m_saveStream;          // +0x4E9A4
    uint8_t               m_pad_4E9A8[0x10];
    ReplaySaveBufferRef   m_saveBufferRef;       // +0x4E9B8
    int32_t               m_saveTargetSlot;      // +0x4E9BC
    uint32_t              m_savedStreamSizes[5]; // +0x4E9C0 (idx 1 @ +4E9C4, idx 4 @ +4E9D0)
    float                 m_trimDeltaSec;        // +0x4E9D4
    uint32_t              m_state4E9D8;          // +0x4E9D8
    bool8_t               m_flag4E9DC;           // +0x4E9DC
    bool8_t               m_isFileDestination;   // +0x4E9DD
    bool8_t               m_saveCompleteFlag;    // +0x4E9DE
    uint8_t               m_pad_4E9DF[1];
    uint32_t              m_pauseRefCount;       // +0x4E9E0
    float                 m_pauseStartTime;      // +0x4E9E4
    float                 m_recordTimeOrigin;    // +0x4E9E8
    bool8_t               m_skipAutoFilmDirectorUi; // +0x4E9EC
    uint8_t               m_pad_4E9ED[3];
    uint32_t              m_seekSettleCountdown; // +0x4E9F0
    int32_t               m_seekState;           // +0x4E9F4
    uint8_t               m_pad_4E9F8[0x10];
    uint32_t              m_trimStartSeekIdx;    // +0x4EA08
    uint32_t              m_trimEndSeekIdx;      // +0x4EA0C

    void SetTrimEndSeekIndexForTime(float targetTime);
    ReplayStreamHeader *GetActiveStreamHeader() const;
    bool IsAnyClientSpooling();
    void ApplyDirectorCamera(bool8_t forceCut);
    void ResumeRecordingInternal();
    void SetMode(int32_t mode);

    uint32_t GetActiveSeekPointCount() const {
        return (m_trimEndSeekIdx - m_trimStartSeekIdx) + 1;
    }

    float GetActiveStartTime() const {
        if (m_activeStream != 0 && GetActiveSeekPointCount() != 0) {
            return m_activeStream->m_header.m_seekPoints[m_trimStartSeekIdx].m_time;
        }
        return 0.0f;
    }

    float GetActiveEndTime() const {
        if (m_activeStream != 0 && GetActiveSeekPointCount() != 0) {
            return m_activeStream->m_header.m_seekPoints[m_trimEndSeekIdx].m_time;
        }
        return 0.0f;
    }

    void TrimClipEnd(float endTime);
    void ReleaseSaveBuffer();
    bool ConsumeSavedBuffer(ReplaySaveBufferRef &outRef);
    static bool __cdecl HasValidLiveReplay();
    static void __cdecl InvalidateLiveReplayFile();
    float GetPrevSeekTime(float time, bool inclusive) const;
    float GetNextSeekTime(float time, bool inclusive) const;
    float GetCurrentTime() const;
    bool IsReadyForPlaybackTick();
    void RefreshCameraAndVehicles(bool8_t forceCut);
    void RecordSeekPoint();
    void WriteSyncMarkerEvent();
    void PauseRecordingInternal();
    void SetRecordingPaused(bool8_t paused);
    void RestartLiveRecording();
    float GetActiveDuration() const;
};
#pragma pack(pop)

float __cdecl ReplayMath_InverseLerpClamped(float minVal, float maxVal, float value);
int32_t __cdecl ReplayDirector_QuantizeSpeedPreset(float speed);

#define DSF_REPLAY_SYSTEM_STATIC_ASSERT(cond, name) typedef char dsf_replay_system_sa_##name[(cond) ? 1 : -1]
DSF_REPLAY_SYSTEM_STATIC_ASSERT(sizeof(FixedString68) == 0x48, FixedString68_size);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(FixedString68, m_buf) == 0, FixedString68_m_buf);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(FixedString68, m_len) == 0x44, FixedString68_m_len);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(sizeof(ReplayStreamHeader) == 0x7FF8, ReplayStreamHeader_size);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(ReplayStreamHeader, m_seekPoints) == 0x18, ReplayStreamHeader_m_seekPoints);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(ReplayStreamHeader, m_metadataPayload) == 0x218, ReplayStreamHeader_m_metadataPayload);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(sizeof(ReplayStream) == 0x8598, ReplayStream_size);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(ReplayStream, m_header) == 0x10, ReplayStream_m_header);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(ReplayStream, m_reachedEndOfStream) == 0x858C, ReplayStream_m_reachedEndOfStream);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(sizeof(ReplayCameraKeyframe) == 0x28, ReplayCameraKeyframe_size);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(ReplayCameraKeyframe, m_pos) == 0, ReplayCameraKeyframe_m_pos);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(ReplayCameraKeyframe, m_rot) == 0x10, ReplayCameraKeyframe_m_rot);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(ReplayCameraKeyframe, m_fov) == 0x20, ReplayCameraKeyframe_m_fov);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(ReplayCameraKeyframe, m_time) == 0x24, ReplayCameraKeyframe_m_time);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(sizeof(ReplayFreeCamController) == 0xCC, ReplayFreeCamController_size);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(ReplayFreeCamController, m_worldMatrix) == 0, ReplayFreeCamController_m_worldMatrix);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(ReplayFreeCamController, m_linearVelocity) == 0x40, ReplayFreeCamController_m_linearVelocity);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(ReplayFreeCamController, m_fov) == 0x58, ReplayFreeCamController_m_fov);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(sizeof(ReplayCamera) == 0x1C4, ReplayCamera_size);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(ReplayCamera, m_primaryKf0) == 0x10, ReplayCamera_m_primaryKf0);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(ReplayCamera, m_freeCamController) == 0xF8, ReplayCamera_m_freeCamController);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(sizeof(RepeatTimer) == 0x18, RepeatTimer_size);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(RepeatTimer, m_intervalTicks) == 0, RepeatTimer_m_intervalTicks);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(RepeatTimer, m_baselineTicks) == 8, RepeatTimer_m_baselineTicks);
DSF_REPLAY_SYSTEM_STATIC_ASSERT(offsetof(RepeatTimer, m_lastSampleTicks) == 0x10, RepeatTimer_m_lastSampleTicks);
#undef DSF_REPLAY_SYSTEM_STATIC_ASSERT

#endif // DSF_DECOMP_REPLAY_CORE_H
