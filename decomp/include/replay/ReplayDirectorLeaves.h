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

#include "replay/ReplayDirectorTrack.h"

struct ReplayDirectorTrackMetadata {
    uint32_t m_recordedEntryCount;      // +0x0000
    uint32_t m_customShotCount;         // +0x0004
    uint8_t  m_customShotsRaw[0x1400];  // +0x0008..+0x1407
    uint16_t m_recordedTimes50Hz[2048]; // +0x1408..+0x2407
    uint8_t  m_recordedCamModes[2048];  // +0x2408..+0x2C07
    uint8_t  m_recordedExtras[2048];    // +0x2C08..+0x3407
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
