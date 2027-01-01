#ifndef DSF_REPLAY_DIRECTOR_TRACK_H
#define DSF_REPLAY_DIRECTOR_TRACK_H

#include "dsf_decomp.h"
#include "replay/DirectorShot.h"
#include "replay/ReplayFixedPoolList.h"
#include <stddef.h>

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

struct ReplayRecordedCamSentinel {
    ReplayRecordedCamNode *m_recListTail; // +0x00
    ReplayRecordedCamNode *m_recListHead; // +0x04
};

struct __declspec(align(8)) FloatRange {
    float m_min;
    float m_max;

    FloatRange() {}
    FloatRange(float minVal, float maxVal) : m_min(minVal), m_max(maxVal) {}
};

typedef ReplayFixedPoolList<ReplayRecordedCamEntry, 2048> ReplayRecordedEntryList;
typedef ReplayFixedPoolList<DirectorShotRef, 128>         ReplayDirectorShotList;

class ReplayDirectorTrack {
public:
    ReplayRecordedEntryList m_recordedEntries;          // +0x0000..+0xA013
    ReplayDirectorShotList  m_customShots;              // +0xA014..+0xA627
    int32_t                 m_recordedBaseCamMode;      // +0xA628
    uint32_t                m_playbackShotPtr;          // +0xA62C
    uint32_t                m_playbackShotTime;         // +0xA630
    uint32_t                m_fieldA634;                // +0xA634
    bool8_t                 m_playbackShotActive;       // +0xA638
    uint8_t                 m_pad_A639[3];              // +0xA639..+0xA63B
    int32_t                 m_shiftOrCutsceneCamOverride;// +0xA63C
    bool8_t                 m_scriptedCamActive;        // +0xA640
    bool8_t                 m_preserveTrackOnReload;    // +0xA641
    uint8_t                 m_pad_A642[2];              // +0xA642..+0xA643

    ReplayDirectorTrack();
    void SerializeToHeader(void *headerMeta, float baseTime);
    __declspec(noinline) bool IsTimeEditable(float time) const;
    bool HasShotAtTime(float time) const;
    bool CanInsertShotAtTime(float time) const;


    static bool IsRestrictedCamMode(int32_t camMode) {
        return camMode == 8 || camMode == 9 || camMode == 11;
    }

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
    __declspec(noinline) void StartScriptedCamera();
    void StopScriptedCamera();
    void SetOverrideCameraState(int32_t overrideState, bool force);

    void SerializeRecordedEntries(void *headerMeta, float baseTime) const;
    int32_t GetRecordedCameraModeAtTime(float time) const;
    void SetRecordedCameraModeAtTime(float time, int32_t mode);
    ReplayRecordedEntryList::Iterator FindRecordedEntryAtTime(float time);
    ReplayRecordedEntryList::ConstIterator FindRecordedEntryAtTime(float time) const;
    __declspec(noinline) ReplayDirectorShotList::ConstIterator FindShotAtTime(float time) const;
    ReplayDirectorShotList::ConstIterator FindFirstShotAfterTime(float time) const;
    void ClearRecordedEntries(bool resetCamState);
    void SetLastRecordedSpeedPreset(int32_t speedPreset);
    ReplayDirectorShotList::ConstIterator FindPrevShotNode(float time) const;
    void TrimRecordedStart(float trimStartTime);
    void TrimRecordedEnd(float trimEndTime);
    void PushBackRecordedEntry(const ReplayRecordedCamEntry &entry);
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_RDT_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(ReplayRecordedCamEntry) == 0x0C, rdt_entry_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayRecordedCamSentinel) == 0x08, rdt_sent_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrack, m_customShots) == 0xA014, rdt_shots);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrack, m_scriptedCamActive) == 0xA640, rdt_scripted);
DSF_LAYOUT_ASSERT(sizeof(ReplayDirectorTrack) == 0xA644, rdt_size);
#ifdef DSF_LOCAL_RDT_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_RDT_ASSERT
#endif

#endif // DSF_REPLAY_DIRECTOR_TRACK_H
