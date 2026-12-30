#ifndef DSF_WORLD_SPATIAL_ROAD_PROXY_H
#define DSF_WORLD_SPATIAL_ROAD_PROXY_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class RoadSegment;

// Shared global-namespace spatial road proxy (size 0x7C, m_roadSegment @ +0x78).
struct SpatialRoadProxy {
    uint8_t      m_pad_00[0x78];
    RoadSegment *m_roadSegment; // +0x78
};

DSF_LAYOUT_ASSERT(sizeof(SpatialRoadProxy) == 0x7C, SpatialRoadProxy_size);
DSF_LAYOUT_ASSERT(offsetof(SpatialRoadProxy, m_roadSegment) == 0x78, SpatialRoadProxy_m_roadSegment);

#endif // DSF_WORLD_SPATIAL_ROAD_PROXY_H
