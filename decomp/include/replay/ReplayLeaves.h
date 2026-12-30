#ifndef DSF_REPLAYLEAVES_H
#define DSF_REPLAYLEAVES_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "dsf_decomp.h"
#include "common/PoolListBase.h"
#include <algorithm>
#include <stddef.h>
#include <new>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class ReplaySFXClient;
class IReplayClient;

// =========================================================================
// Camera (matching decomp/include/camera/CameraSystem.h & camera.cpp)
// =========================================================================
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
    bool8_t m_flag1FC;        // +0x1FC
    bool8_t m_flag1FD;        // +0x1FD
    uint8_t m_pad_1FE[0x0A];  // +0x1FE..+0x207 (sizeof == 0x208)

    void SetMatrix(const Mat44f &mat);
    void SetPrevMatrix(const Mat44f &mat);
    void SetFov(float fovRad);
    void SetPrevFov(float prevFovRad);
};

// =========================================================================
// ReplayStream / ReplaySeekPoint (matching decomp/include/replay/ReplaySystem.h)
// =========================================================================
struct ReplaySeekPoint {
    float    m_timeKey;      // +0x00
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
    ReplayStreamHeader  m_header;             // +0x10..+0x8007
    uint8_t             m_pad_8008[0x57C];
    uint32_t            m_pendingIoBytes;     // +0x8584
    uint32_t            m_seekSkipBytes;      // +0x8588
    bool8_t             m_reachedEndOfStream; // +0x858C
    uint8_t             m_pad_858D[0x0B];
};

#include "replay/ReplayCamera.h"

// =========================================================================
// DirectorShot / DirectorShotRef / FloatRange (matching FilmDirectorUI.h)
// =========================================================================
#include "replay/DirectorShot.h"

struct __declspec(align(8)) FloatRange {
    float m_min;
    float m_max;

    FloatRange() {}
    FloatRange(float minVal, float maxVal) : m_min(minVal), m_max(maxVal) {}
};

// =========================================================================
// Fixed-capacity intrusive pool list used by ReplayDirectorTrack
// =========================================================================
template <typename T, int Capacity>
struct ReplayFixedPoolList {
    typedef PoolListNode<T> Node;
    struct Iterator {
        typedef std::bidirectional_iterator_tag iterator_category;
        typedef T value_type;
        typedef ptrdiff_t difference_type;
        typedef T *pointer;
        typedef T &reference;

        Node *m_node;

        Iterator() : m_node(0) {}
        Iterator(Node *n) : m_node(n) {}
        T &operator*() const { return m_node->value; }
        T *operator->() const { return &m_node->value; }
        Iterator &operator++() { m_node = m_node->next; return *this; }
        Iterator &operator--() { m_node = m_node->prev; return *this; }
        bool operator==(const Iterator &o) const { return m_node == o.m_node; }
        bool operator!=(const Iterator &o) const { return m_node != o.m_node; }
    };

    void                   *m_freeHead;
    uint32_t                m_freeCount;
    uint32_t                m_count;
    Node                    m_nodes[Capacity];
    PoolListSentinelBase<T> m_sentinel;

    Iterator begin() { return Iterator(m_sentinel.next); }
    Iterator end() { return Iterator(reinterpret_cast<Node *>(&m_sentinel)); }

    void Clear() {
        m_freeHead = m_nodes;
        m_freeCount = 0;
        m_count = 0;
        Node *endNode = reinterpret_cast<Node *>(&m_sentinel);
        m_sentinel.next = endNode;
        m_sentinel.prev = endNode;
    }

    __forceinline void PushBack(const T &val) {
        if (m_count == static_cast<uint32_t>(Capacity)) {
            return;
        }
        Node *node = static_cast<Node *>(m_freeHead);
        if (m_freeCount != 0) {
            void *nextFree = node->prev;
            new (&node->value) T(val);
            --m_freeCount;
            m_freeHead = nextFree;
        } else {
            new (&node->value) T(val);
            m_freeHead = static_cast<uint8_t *>(m_freeHead) + sizeof(Node);
        }
        Node *endNode = reinterpret_cast<Node *>(&m_sentinel);
        Node *tail = endNode->prev;
        ++m_count;
        node->prev = tail;
        node->next = endNode;
        endNode->prev->next = node;
        endNode->prev = node;
    }
};

struct ReplayRecordedCamEntry {
    float    m_time;    // +0x00
    int32_t  m_camMode; // +0x04
    uint32_t m_extra;   // +0x08
};

struct SerializedVec3 {
    float x;
    float y;
    float z;

    SerializedVec3() {}
    SerializedVec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
};

struct SerializedVec4 {
    float x;
    float y;
    float z;
    float w;

    SerializedVec4() {}
    SerializedVec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
};

struct SerializedDirectorShot {
    SerializedVec3 m_position;         // +0x00
    SerializedVec4 m_orientation;      // +0x0C
    float          m_fov;              // +0x1C
    uint16_t       m_startTime50Hz;    // +0x20
    uint16_t       m_duration50Hz;     // +0x22
    uint8_t        m_cameraMode;       // +0x24
    uint8_t        m_speedPreset;      // +0x25
    uint8_t        m_cameraOptionFlag; // +0x26
    uint8_t        m_pad_27;           // +0x27
};

struct ReplayDirectorTrackMetadata {
    uint32_t               m_recordedEntryCount;     // +0x0000
    uint32_t               m_customShotCount;        // +0x0004
    SerializedDirectorShot m_customShots[128];       // +0x0008..+0x1407
    uint16_t               m_recordedTimes50Hz[2048];// +0x1408..+0x2407
    uint8_t                m_recordedCamModes[2048]; // +0x2408..+0x2C07
    uint8_t                m_recordedExtras[2048];   // +0x2C08..+0x3407
};

class ReplayDirectorTrack {
public:
    ReplayFixedPoolList<ReplayRecordedCamEntry, 2048> m_recordedEntries;       // +0x0000..+0xA013
    ReplayFixedPoolList<DirectorShotRef, 128>         m_customShots;           // +0xA014..+0xA627
    uint32_t                                          m_pad_A628;              // +0xA628
    uint32_t                                          m_playbackShotPtr;       // +0xA62C
    uint32_t                                          m_playbackShotTime;      // +0xA630
    uint32_t                                          m_pad_A634;              // +0xA634
    bool8_t                                           m_playbackShotActive;    // +0xA638
    uint8_t                                           m_pad_A639[7];           // +0xA639..+0xA63F
    bool8_t                                           m_scriptedCamActive;     // +0xA640
    bool8_t                                           m_preserveTrackOnReload; // +0xA641
    uint8_t                                           m_pad_A642[2];           // +0xA642..+0xA643

    static bool IsRestrictedCamMode(int32_t camMode) {
        return camMode == 8 || camMode == 9 || camMode == 11;
    }

    void ResetPlaybackShotState();
    uint32_t SerializeCustomShots(void *outBuf, float clipStartTime);
    FloatRange GetShotResizeBounds(DirectorShotRef shot, float clipStart, float clipEnd);
    void DeserializeRecordedEntries(const void *headerMeta, float baseTime);
};

// =========================================================================
// ReplaySystem & ReplaySystemFull (matching ReplaySystem.h / FilmDirectorUI.h)
// =========================================================================
struct ReplayClientMapNode {
    ReplayClientMapNode *m_bucketNext; // +0x00
    ReplayClientMapNode *m_iterNext;   // +0x04
    uint32_t             m_clientId;   // +0x08
    IReplayClient       *m_client;     // +0x0C
};

struct ReplayClientHashMap {
    struct Iterator {
        ReplayClientMapNode *m_node;
        Iterator() : m_node(0) {}
        Iterator(ReplayClientMapNode *n) : m_node(n) {}
        bool operator!=(const Iterator &o) const { return m_node != o.m_node; }
    };

    uint8_t              m_pad_00[0xFC];
    ReplayClientMapNode *m_buckets[13]; // +0xFC..+0x12F
    ReplayClientMapNode *m_iterHead;    // +0x130

    static Iterator MakeIter(ReplayClientMapNode *n) {
        Iterator it;
        it.m_node = n;
        return it;
    }

    Iterator end() const { return MakeIter(0); }

    Iterator find_inline(const uint32_t &key) const {
        uint32_t k = key;
        ReplayClientMapNode *node = m_buckets[k % 13u];
        while (node != 0) {
            if (node->m_clientId == k) {
                break;
            }
            node = node->m_bucketNext;
        }
        return MakeIter(node);
    }
};

#pragma pack(push, 4)
class ReplaySystem {
public:
    uint8_t              m_pad_00000[0x43B54];
    ReplayCamera         m_camera;           // +0x43B54
    ReplayDirectorTrack  m_directorTrack;    // +0x43D18
    uint8_t              m_pad_4E35C[0x0F4];
    ReplayClientHashMap  m_clientMap;        // +0x4E450..+0x4E583 (buckets @ +0x4E54C, iterHead @ +0x4E580)
    uint8_t              m_pad_4E584[4];
    int32_t              m_mode;             // +0x4E588
    ReplayStream        *m_activeStream;     // +0x4E58C
    uint8_t              m_pad_4E590[0x40C];
    float                m_playbackSpeed;    // +0x4E99C
    float                m_playbackTime;     // +0x4E9A0
    ReplayStream        *m_saveStream;       // +0x4E9A4
    uint8_t              m_pad_4E9A8[0x60];
    uint32_t             m_trimStartSeekIdx; // +0x4EA08
    uint32_t             m_trimEndSeekIdx;   // +0x4EA0C

    uint32_t GetActiveSeekPointCount() const {
        return (m_trimEndSeekIdx - m_trimStartSeekIdx) + 1;
    }

    ReplaySFXClient *FindClientById(uint32_t clientId);
    void SetTrimEndSeekIndexForTime(float targetTime);
};
#pragma pack(pop)

class ReplaySystemFull {
public:
    ReplaySystem m_system; // +0x00000

    float GetClipStartTime() const;
    float GetClipEndTime() const;
    void SetPlaybackSpeed(float speed);
};

// =========================================================================
// MenuController & ReplayDirectorHUD (matching FilmDirectorUI.h)
// =========================================================================
class MmdkMenu;

class MenuController {
public:
    uint8_t   m_pad_00[0x08];
    MmdkMenu *m_mmdkMenu;      // +0x08
    uint8_t   m_pad_0C[0x24];
};
DSF_LAYOUT_ASSERT(offsetof(MenuController, m_mmdkMenu) == 0x08, mc_mmdk_menu);
DSF_LAYOUT_ASSERT(sizeof(MenuController) == 0x30, mc_size);

class ReplayDirectorHUD : public MenuController {
public:
    int32_t  *m_var30;             // +0x30
    int32_t  *m_var34;             // +0x34
    uint8_t   m_pad_38[0x08];
    int32_t  *m_var40;             // +0x40
    uint8_t   m_pad_44[0x1C];
    uint32_t *m_currentSpeedVar;   // +0x60
    uint8_t   m_pad_64[0x0C];
    int32_t  *m_var70;             // +0x70
    uint8_t   m_pad_74[0x04];
    int32_t  *m_leftStickIconVar;  // +0x78
    int32_t  *m_rightStickIconVar; // +0x7C
    uint8_t   m_pad_80[0x28];
    float    *m_uploadCurrentMB;   // +0xA8
    float    *m_uploadTotalMB;     // +0xAC
    uint8_t   m_pad_B0[0x368];     // +0xB0..+0x417 (sizeof == 0x418)

    void SetCurrentSpeed(uint32_t speedIndex);
    void SetUploadProgressKB(uint32_t currentKB, uint32_t totalKB);
    void SetLeftStickIconVisible(bool8_t visible);
    void SetRightStickIconVisible(bool8_t visible);
};

// Layout assertions matching decomp/include/replay/{ReplaySystem,FilmDirectorUI}.h
DSF_LAYOUT_ASSERT(sizeof(Camera) == 0x208, Camera_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayStreamHeader) == 0x7FF8, ReplayStreamHeader_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayStreamHeader, m_seekPoints) == 0x18, ReplayStreamHeader_seekPoints);
DSF_LAYOUT_ASSERT(sizeof(ReplayStream) == 0x8598, ReplayStream_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayCamera, m_cachedMatrix) == 0xB0, ReplayCamera_cachedMatrix);
DSF_LAYOUT_ASSERT(offsetof(ReplayCamera, m_cachedFov) == 0xF0, ReplayCamera_cachedFov);
DSF_LAYOUT_ASSERT(offsetof(ReplayCamera, m_snapPrevTransform) == 0xF4, ReplayCamera_snapPrev);
DSF_LAYOUT_ASSERT(sizeof(DirectorShot) == 0x38, DirectorShot_size);
DSF_LAYOUT_ASSERT(sizeof(SerializedDirectorShot) == 0x28, SerializedDirectorShot_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrackMetadata, m_recordedTimes50Hz) == 0x1408, Meta_times);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrackMetadata, m_recordedCamModes) == 0x2408, Meta_camModes);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrackMetadata, m_recordedExtras) == 0x2C08, Meta_extras);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrack, m_recordedEntries) == 0x0000, Track_rec);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrack, m_customShots) == 0xA014, Track_custom);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrack, m_playbackShotPtr) == 0xA62C, Track_pbPtr);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrack, m_playbackShotTime) == 0xA630, Track_pbTime);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrack, m_playbackShotActive) == 0xA638, Track_pbActive);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrack, m_scriptedCamActive) == 0xA640, Track_scripted);
DSF_LAYOUT_ASSERT(sizeof(ReplayDirectorTrack) == 0xA644, Track_size);
DSF_LAYOUT_ASSERT(offsetof(ReplaySystem, m_camera) == 0x43B54, Sys_camera);
DSF_LAYOUT_ASSERT(offsetof(ReplaySystem, m_directorTrack) == 0x43D18, Sys_track);
DSF_LAYOUT_ASSERT(offsetof(ReplaySystem, m_clientMap) == 0x4E450, Sys_clientMap);
DSF_LAYOUT_ASSERT(offsetof(ReplayClientHashMap, m_buckets) == 0xFC, Map_buckets);
DSF_LAYOUT_ASSERT(offsetof(ReplayClientHashMap, m_iterHead) == 0x130, Map_iterHead);
DSF_LAYOUT_ASSERT(offsetof(ReplaySystem, m_activeStream) == 0x4E58C, Sys_activeStream);
DSF_LAYOUT_ASSERT(offsetof(ReplaySystem, m_playbackSpeed) == 0x4E99C, Sys_speed);
DSF_LAYOUT_ASSERT(offsetof(ReplaySystem, m_trimStartSeekIdx) == 0x4EA08, Sys_trimStart);
DSF_LAYOUT_ASSERT(offsetof(ReplaySystem, m_trimEndSeekIdx) == 0x4EA0C, Sys_trimEnd);
DSF_LAYOUT_ASSERT(sizeof(ReplayDirectorHUD) == 0x418, Hud_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorHUD, m_currentSpeedVar) == 0x60, Hud_speed);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorHUD, m_leftStickIconVar) == 0x78, Hud_leftStick);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorHUD, m_rightStickIconVar) == 0x7C, Hud_rightStick);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorHUD, m_uploadCurrentMB) == 0xA8, Hud_upCur);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorHUD, m_uploadTotalMB) == 0xAC, Hud_upTot);

#endif // DSF_REPLAYLEAVES_H
