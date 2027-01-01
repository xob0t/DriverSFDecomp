#define _HAS_EXCEPTIONS 0
#include "common/RoadSegment.h"
#include "common/RoadAtlas.h"
#include "ai/AITrackedTarget.h"

// FUNCTION: DRIVER 0x0047B120
RoadSegment * __stdcall AIRoadNetwork_GetRoadRecordByIndex(uint16_t roadIndex) {
    return &g_TrafficSettingsTable->m_roads[roadIndex];
}

// FUNCTION: DRIVER 0x0047E2F0
void AIRoadHandle::SetRoadPtr(const RoadSegment *roadPtr) {
    if (roadPtr == 0) {
        m_raw |= 0x3FFF;
        return;
    }
    uint16_t idx = static_cast<uint16_t>(roadPtr - g_TrafficSettingsTable->m_roads);
    m_raw = static_cast<uint16_t>(idx | (m_raw & 0xC000));
}
