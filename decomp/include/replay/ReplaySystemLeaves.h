#ifndef DSF_REPLAYSYSTEMLEAVES_H
#define DSF_REPLAYSYSTEMLEAVES_H

#include "dsf_decomp.h"
#include "replay/ReplayStreamHeader.h"
#include "replay/ReplayCamera.h"
#include <stddef.h>
#include <intrin.h>

class Camera {
public:
    virtual void vslot0() = 0;
    virtual void vslot1() = 0;
    virtual void vslot2() = 0;
    virtual void vslot3() = 0;
    virtual void vslot4() = 0;
    virtual void vslot5() = 0;
    virtual void vslot6() = 0;
    virtual void Update() = 0;

    uint8_t m_pad_04[0x1F8];
    bool8_t m_flag1FC;       // +0x1FC
    bool8_t m_flag1FD;       // +0x1FD
    uint8_t m_pad_1FE[0x0A]; // +0x1FE..+0x207

    void SetMatrix(const Mat44f &mat);
    void SetPrevMatrix(const Mat44f &mat);
    void SetFov(float fovRad);
};

class ReplayStream {
public:
    void              **m_vftable;            // +0x00
    int32_t             m_mode;               // +0x04
    uint32_t            m_endianFlag;         // +0x08
    uint32_t            m_validEndOffset;     // +0x0C
    ReplayStreamHeader  m_header;             // +0x10..+0x8007
    uint8_t             m_pad_8008[0x590];
};

class ReplayDirectorTrack {
public:
    uint8_t m_data[0xA644];

    void DeserializeRecordedEntries(const void *headerMeta, float baseTime);
};

class IReplayClient;

struct ReplayClientKeyValue {
    uint32_t       first;  // +0x00
    IReplayClient *second; // +0x04
};

struct ReplayClientMapNode {
    ReplayClientMapNode *m_bucketNext; // +0x00
    ReplayClientMapNode *m_iterNext;   // +0x04
    ReplayClientKeyValue m_entry;      // +0x08..+0x0F
};

struct ReplayClientHashMap {
    struct Iterator {
        ReplayClientMapNode *m_node;
        Iterator() : m_node(0) {}
        Iterator(ReplayClientMapNode *n) : m_node(n) {}
    };

    struct InsertResult {
        Iterator first;
        bool     second;

        InsertResult(Iterator it, bool inserted) : first(it), second(inserted) {}
    };

    void                *m_poolFreeHead; // +0x00
    uint32_t             m_poolFreeCount;// +0x04
    uint32_t             m_activeCount;  // +0x08
    ReplayClientMapNode  m_nodes[12];    // +0x0C..+0xCB
    ReplayClientMapNode *m_buckets[13];  // +0xCC..+0xFF
    ReplayClientMapNode *m_iterHead;     // +0x100..+0x103

    ReplayClientMapNode *AllocNode(const ReplayClientKeyValue &val);
    InsertResult Insert(const ReplayClientKeyValue &val);
};

#pragma pack(push, 4)
class ReplaySystem {
public:
    uint8_t             m_pad_00000[0x43B54];
    ReplayCamera        m_camera;            // +0x43B54
    ReplayDirectorTrack m_directorTrack;     // +0x43D18
    uint8_t             m_pad_4E35C[0x124];
    ReplayClientHashMap m_clientMap;         // +0x4E480..+0x4E583 (iterHead @ +0x4E580)
    uint8_t             m_pad_4E584[4];
    int32_t             m_mode;              // +0x4E588
    ReplayStream       *m_activeStream;      // +0x4E58C
    uint8_t             m_pad_4E590[0x478];
    uint32_t            m_trimStartSeekIdx;  // +0x4EA08
    uint32_t            m_trimEndSeekIdx;    // +0x4EA0C

    __forceinline ReplayStreamHeader *GetActiveStreamHeaderInline() const {
        if (m_activeStream != 0) {
            return &m_activeStream->m_header;
        }
        return 0;
    }

    __forceinline uint32_t GetActiveSeekPointCount() const {
        return (m_trimEndSeekIdx - m_trimStartSeekIdx) + 1;
    }

    float GetStreamStartTime() const;
    float GetStreamEndTime() const;
    uint32_t GetSeekPointCount() const;
    float GetSeekPointTime(uint32_t index) const;
    void ResetTrimToFullStream();
    void SetTrimStartSeekIndexForTime(float targetTime);
};
#pragma pack(pop)

DSF_LAYOUT_ASSERT(sizeof(Camera) == 0x208, Camera_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayStream) == 0x8598, ReplayStream_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayStream, m_header) == 0x10, ReplayStream_header);
DSF_LAYOUT_ASSERT(sizeof(ReplayClientMapNode) == 0x10, ReplayClientMapNode_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayClientHashMap, m_buckets) == 0xCC, ReplayClientHashMap_buckets);
DSF_LAYOUT_ASSERT(offsetof(ReplayClientHashMap, m_iterHead) == 0x100, ReplayClientHashMap_iterHead);
DSF_LAYOUT_ASSERT(sizeof(ReplayClientHashMap) == 0x104, ReplayClientHashMap_size);
DSF_LAYOUT_ASSERT(offsetof(ReplaySystem, m_camera) == 0x43B54, ReplaySystem_camera);
DSF_LAYOUT_ASSERT(offsetof(ReplaySystem, m_directorTrack) == 0x43D18, ReplaySystem_directorTrack);
DSF_LAYOUT_ASSERT(offsetof(ReplaySystem, m_clientMap) == 0x4E480, ReplaySystem_clientMap);
DSF_LAYOUT_ASSERT(offsetof(ReplaySystem, m_activeStream) == 0x4E58C, ReplaySystem_activeStream);
DSF_LAYOUT_ASSERT(offsetof(ReplaySystem, m_trimStartSeekIdx) == 0x4EA08, ReplaySystem_trimStart);
DSF_LAYOUT_ASSERT(offsetof(ReplaySystem, m_trimEndSeekIdx) == 0x4EA0C, ReplaySystem_trimEnd);

#endif // DSF_REPLAYSYSTEMLEAVES_H
