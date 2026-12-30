#ifndef DSF_REPLAYDIRECTORLEAVES_H
#define DSF_REPLAYDIRECTORLEAVES_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "dsf_decomp.h"
#include "common/PoolListBase.h"
#include <stddef.h>
#include <string.h>
#include <intrin.h>
#include <new>

struct SerializedVec3 {
    float x;
    float y;
    float z;

    SerializedVec3() {}
    SerializedVec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
};

void __cdecl ReplayVec3_Assign(SerializedVec3 *dst, float x, float y, float z);
void __cdecl ReplayMath_UnpackVec3ToVec4(Vec4f *outVec4, const SerializedVec3 *inVec3);

#include "replay/DirectorShot.h"

struct ReplayRecordedCamEntry {
    float    m_time;    // +0x00
    int32_t  m_camMode; // +0x04
    uint32_t m_extra;   // +0x08
};

struct ReplayDirectorTrackMetadata {
    uint32_t m_recordedEntryCount;      // +0x0000
    uint32_t m_customShotCount;         // +0x0004
    uint8_t  m_customShotsRaw[0x1400];  // +0x0008..+0x1407
    uint16_t m_recordedTimes50Hz[2048]; // +0x1408..+0x2407
    uint8_t  m_recordedCamModes[2048];  // +0x2408..+0x2C07
    uint8_t  m_recordedExtras[2048];    // +0x2C08..+0x3407
};

template <typename T, int Capacity>
struct ReplayFixedPoolList {
    typedef PoolListNode<T> Node;

    struct Iterator {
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

    struct ConstIterator {
        const Node *m_node;
        ConstIterator() : m_node(0) {}
        ConstIterator(const Node *n) : m_node(n) {}
        const T &operator*() const { return m_node->value; }
        const T *operator->() const { return &m_node->value; }
        ConstIterator &operator++() { m_node = m_node->next; return *this; }
        ConstIterator &operator--() { m_node = m_node->prev; return *this; }
        bool operator==(const ConstIterator &o) const { return m_node == o.m_node; }
        bool operator!=(const ConstIterator &o) const { return m_node != o.m_node; }
    };

    void                   *m_freeHead;
    uint32_t                m_freeCount;
    uint32_t                m_count;
    Node                    m_nodes[Capacity];
    PoolListSentinelBase<T> m_sentinel;

    Iterator begin() { return Iterator(m_sentinel.next); }
    Iterator end() { return Iterator(reinterpret_cast<Node *>(&m_sentinel)); }
    ConstIterator begin() const { return ConstIterator(m_sentinel.next); }
    ConstIterator end() const { return ConstIterator(reinterpret_cast<const Node *>(&m_sentinel)); }

    void Clear() {
        m_freeHead = m_nodes;
        m_freeCount = 0;
        m_count = 0;
        Node *endNode = reinterpret_cast<Node *>(&m_sentinel);
        m_sentinel.next = endNode;
        m_sentinel.prev = endNode;
    }

    __forceinline void EraseRangeInline(Iterator first, Iterator last) {
        Node *lastNode = last.m_node;
        Node *prev = first.m_node->prev;
        prev->next = lastNode;
        lastNode->prev = prev;
        Node *cur = first.m_node;
        while (cur != lastNode) {
            Node *node = cur;
            cur = cur->next;
            node->prev = static_cast<Node *>(m_freeHead);
            ++m_freeCount;
            --m_count;
            m_freeHead = node;
        }
    }

    Node *AllocNode(const T &val);
    Iterator EraseRange(Iterator first, Iterator last);
    void PushBack(const T &val);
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
    DirectorShotRef GetShotAtTime(float time);

    void SerializeRecordedEntries(void *headerMeta, float baseTime) const;
    int32_t GetRecordedCameraModeAtTime(float time) const;
    void SetRecordedCameraModeAtTime(float time, int32_t mode);
    ReplayRecordedEntryList::Iterator FindRecordedEntryAtTime(float time);
    ReplayRecordedEntryList::ConstIterator FindRecordedEntryAtTime(float time) const;
    ReplayDirectorShotList::ConstIterator FindShotAtTime(float time) const;
    ReplayDirectorShotList::ConstIterator FindFirstShotAfterTime(float time) const;
    void ClearRecordedEntries(bool resetCamState);
    void SetLastRecordedSpeedPreset(int32_t speedPreset);
    ReplayDirectorShotList::ConstIterator FindPrevShotNode(float time) const;
    void TrimRecordedStart(float trimStartTime);
    void TrimRecordedEnd(float trimEndTime);
    void PushBackRecordedEntry(const ReplayRecordedCamEntry &entry);
};

struct KeyedIntrusiveLink {
    KeyedIntrusiveLink *m_prev; // +0x00
    KeyedIntrusiveLink *m_next; // +0x04
};

struct KeyedIntrusiveNode : KeyedIntrusiveLink {
    uint32_t m_key; // +0x08
};

struct KeyedIntrusiveList : KeyedIntrusiveLink {
    void MergeSortByKey();
};

struct ReplayZLibBlockDesc {
    bool8_t  m_isFree; // +0x00
    uint8_t  m_pad[3]; // +0x01..+0x03
    uint32_t m_ptr;    // +0x04
    uint32_t m_size;   // +0x08
};

class ReplayZLibScratchHeap {
public:
    ReplayZLibBlockDesc m_blocks[32]; // +0x000..+0x17F
    uint32_t            m_blockCount; // +0x180
    uint32_t            m_basePtr;    // +0x184
    uint32_t            m_totalSize;  // +0x188

    uint32_t AllocBestFit(uint32_t reqSize);
    void Init(void *basePtr, uint32_t totalSize);
};

DSF_LAYOUT_ASSERT(sizeof(SerializedVec3) == 0x0C, SerializedVec3_size);
DSF_LAYOUT_ASSERT(sizeof(DirectorShot) == 0x38, DirectorShot_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayRecordedCamEntry) == 0x0C, ReplayRecordedCamEntry_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrackMetadata, m_recordedTimes50Hz) == 0x1408, Meta_times);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrackMetadata, m_recordedCamModes) == 0x2408, Meta_camModes);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrackMetadata, m_recordedExtras) == 0x2C08, Meta_extras);
DSF_LAYOUT_ASSERT(sizeof(ReplayRecordedEntryList) == 0xA014, RecList_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayDirectorShotList) == 0x614, ShotList_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrack, m_customShots) == 0xA014, Track_customShots);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrack, m_recordedBaseCamMode) == 0xA628, Track_baseCam);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrack, m_shiftOrCutsceneCamOverride) == 0xA63C, Track_override);
DSF_LAYOUT_ASSERT(offsetof(ReplayDirectorTrack, m_scriptedCamActive) == 0xA640, Track_scripted);
DSF_LAYOUT_ASSERT(sizeof(ReplayDirectorTrack) == 0xA644, Track_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayZLibBlockDesc) == 0x0C, ZLibBlockDesc_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayZLibScratchHeap, m_blockCount) == 0x180, ZLibHeap_count);
DSF_LAYOUT_ASSERT(offsetof(ReplayZLibScratchHeap, m_basePtr) == 0x184, ZLibHeap_basePtr);
DSF_LAYOUT_ASSERT(offsetof(ReplayZLibScratchHeap, m_totalSize) == 0x188, ZLibHeap_totalSize);
DSF_LAYOUT_ASSERT(sizeof(ReplayZLibScratchHeap) == 0x18C, ZLibHeap_size);

#endif // DSF_REPLAYDIRECTORLEAVES_H
