#ifndef DSF_MINIMAP_TRAFFIC_ROAD_OVERLAY_H
#define DSF_MINIMAP_TRAFFIC_ROAD_OVERLAY_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace per-road traffic overlay state record (size 0x1C).
struct TrafficRoadOverlay {
    bool8_t          m_isInitialized;      // +0x00
    uint8_t          m_pad_01[3];          // +0x01
    void            *m_directionNodes[2];  // +0x04
    mutable uint32_t m_overlayState[2];    // +0x0C
    float            m_directionParams[2]; // +0x14

    void *GetDirectionNode(int32_t dir) const;
};

DSF_LAYOUT_ASSERT(sizeof(TrafficRoadOverlay) == 0x1C, TrafficRoadOverlay_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficRoadOverlay, m_isInitialized) == 0x00, TrafficRoadOverlay_m_isInitialized);
DSF_LAYOUT_ASSERT(offsetof(TrafficRoadOverlay, m_directionNodes) == 0x04, TrafficRoadOverlay_m_directionNodes);
DSF_LAYOUT_ASSERT(offsetof(TrafficRoadOverlay, m_overlayState) == 0x0C, TrafficRoadOverlay_m_overlayState);
DSF_LAYOUT_ASSERT(offsetof(TrafficRoadOverlay, m_directionParams) == 0x14, TrafficRoadOverlay_m_directionParams);

#endif // DSF_MINIMAP_TRAFFIC_ROAD_OVERLAY_H
