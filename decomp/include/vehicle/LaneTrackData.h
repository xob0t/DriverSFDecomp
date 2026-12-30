#ifndef DSF_LANE_TRACK_DATA_H
#define DSF_LANE_TRACK_DATA_H

#include "common/dsf_base.h"
#include "vehicle/LaneTrackDataService.h"

struct LaneTrackDataEntry {
    uint8_t m_pad_00[0x34];         // +0x00..+0x33
    void   *m_laneTrack;            // +0x34
    uint8_t m_pad_38[0x10];         // +0x38..+0x47
    float   m_laneDistance;         // +0x48
    uint8_t m_pad_4C[0x10];         // +0x4C..+0x5B
    float   m_laneDirectionSign;    // +0x5C
    float   m_signedSpeedAlongLane; // +0x60
    uint8_t m_pad_64[0x12];         // +0x64..+0x75
    bool8_t m_isDominantBlocker;    // +0x76
    uint8_t m_pad_77;               // +0x77

    // Declared extern (defined out-of-TU) so VC9 does not dead-eliminate loop calls in Clear().
    ~LaneTrackDataEntry();
};

DSF_LAYOUT_ASSERT(sizeof(LaneTrackDataEntry) == 0x78, ltde_size);

struct LaneTrackDataEntryArray {
    LaneTrackDataEntry m_entries[26]; // +0x000..+0xC2F
    uint32_t           m_count;       // +0xC30

    void Clear();
};

DSF_LAYOUT_ASSERT(sizeof(LaneTrackDataEntryArray) == 0xC34, ltdea_size);

class LaneTrackData {
public:
    float                   m_lastUpdateTime;       // +0x000
    Vec4                    m_lastVelocity;         // +0x004
    LaneTrackDataEntry      m_entries[26];          // +0x014..+0xC43
    uint32_t                m_entryCount;           // +0xC44
    bool8_t                 m_isValid;              // +0xC48
    bool8_t                 m_asyncJobPending;      // +0xC49
    bool8_t                 m_isPriorityOrOnline;   // +0xC4A
    uint8_t                 m_pad_C4B;              // +0xC4B

    __forceinline LaneTrackData()
        : m_lastUpdateTime(-1.0f)
    {
        m_lastVelocity = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
        m_entryCount = 0;
        m_isValid = 0;
        m_asyncJobPending = 0;
        m_isPriorityOrOnline = 0;
    }

    ~LaneTrackData();

    void RebuildOccupancy(
        float simTime,
        const Mat44 *worldMat,
        const Vec4 *velocity,
        const Vec4 *extents,
        float radius,
        const RoadLocationTracker *roadTracker
    );

    bool UpdateOrDispatchAsync(
        int32_t async,
        float simTime,
        const Mat44 *worldMat,
        const Vec4 *velocity,
        const Vec4 *extents,
        float radius,
        const RoadLocationTracker *roadTracker
    );
};

DSF_LAYOUT_ASSERT(offsetof(LaneTrackData, m_entries) == 0x14, ltd_entries);
DSF_LAYOUT_ASSERT(offsetof(LaneTrackData, m_entryCount) == 0xC44, ltd_entry_count);
DSF_LAYOUT_ASSERT(offsetof(LaneTrackData, m_isValid) == 0xC48, ltd_valid);
DSF_LAYOUT_ASSERT(offsetof(LaneTrackData, m_asyncJobPending) == 0xC49, ltd_pending);
DSF_LAYOUT_ASSERT(offsetof(LaneTrackData, m_isPriorityOrOnline) == 0xC4A, ltd_prio);
DSF_LAYOUT_ASSERT(sizeof(LaneTrackData) == 0xC4C, ltd_size);

#endif
