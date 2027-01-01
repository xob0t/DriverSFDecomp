#ifndef DSF_AI_TRACKED_TARGET_H
#define DSF_AI_TRACKED_TARGET_H

#include "common/dsf_integer_types.h"
#include <algorithm>
#include <stddef.h>

class GameVehicle;
class RoadSegment;

#define DSF_AI_TRACKED_TARGET_STATIC_ASSERT(cond, name) typedef char dsf_ai_tracked_target_assert_##name[(cond) ? 1 : -1]

struct AIRoadHandle {
    uint16_t m_raw;

    AIRoadHandle() {}
    explicit AIRoadHandle(uint16_t raw) : m_raw(raw) {}

    void SetRoadPtr(const RoadSegment *roadPtr);
    RoadSegment *GetSegmentPtr() const;
    bool         operator==(const AIRoadHandle &other) const;
    bool         operator!=(const AIRoadHandle &other) const;
    float        GetSegmentLength() const;
    // Flag queries require a valid segment (index other than 0x3FFF).
    uint16_t     IsFlagBit6Set() const;
    uint16_t     HasFlagBit1() const;
    uint16_t     HasFlagBit8() const;
    uint16_t     HasFlagBit10() const;
    uint16_t     HasFlagBit2() const;
    uint8_t GetLaneStripCount() const;
    bool EqualsRoadSegment(const RoadSegment *segment) const;
    uint32_t IsDividedRoad() const;
    // Lane queries require a valid segment and a side of 0 or 1.
    uint8_t GetSideLaneCount(uint32_t side) const;
    uint32_t GetTotalLaneCount() const;
    bool         HasSameCarriageway(const AIRoadHandle *other) const;
};

struct AITrackedTarget {
    GameVehicle  *m_vehicle; // +0x00
    AIRoadHandle  m_road;    // +0x04
    uint16_t      m_pad_06;  // +0x06

    bool8_t MatchesVehicle(const GameVehicle *target) const;
};
DSF_AI_TRACKED_TARGET_STATIC_ASSERT(sizeof(AITrackedTarget) == 8, tracked_target_size);

struct AITrackedTargetArray {
    AITrackedTarget m_items[25]; // +0x00..+0xC7
    uint32_t        m_count;     // +0xC8

    AITrackedTarget *Begin() { return m_items; }
    const AITrackedTarget *Begin() const { return m_items; }
    AITrackedTarget *End() { return m_items + m_count; }
    const AITrackedTarget *End() const { return m_items + m_count; }

    AITrackedTarget *Erase(AITrackedTarget *it) {
        stdext::checked_array_iterator<AITrackedTarget *> dest =
            stdext::make_checked_array_iterator(m_items, sizeof(m_items) / sizeof(m_items[0])) + (it - m_items);
        std::copy(it + 1, End(), dest);
        m_count--;
        return it;
    }

    bool Contains(const GameVehicle *target) const;
};
DSF_AI_TRACKED_TARGET_STATIC_ASSERT(offsetof(AITrackedTargetArray, m_count) == 0xC8, tracked_target_arr_count);
DSF_AI_TRACKED_TARGET_STATIC_ASSERT(sizeof(AITrackedTargetArray) == 0xCC, tracked_target_arr_size);

#undef DSF_AI_TRACKED_TARGET_STATIC_ASSERT

#endif
