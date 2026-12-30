#ifndef DSF_CITYLOCK_RACE_ROUTE_H
#define DSF_CITYLOCK_RACE_ROUTE_H

#include "common/dsf_integer_types.h"
#include "citylock/RouteProjectionHint.h"
#include <stddef.h>

struct Vec4f;

struct RaceRouteSegment {
    void     *m_roadSegment;       // +0x00
    uint16_t *m_junctionLinkEntry; // +0x04
    void     *m_prevRoadSegment;   // +0x08
    float     m_length;            // +0x0C
    float     m_startDistance;     // +0x10
    int32_t   m_segmentIndex;      // +0x14
    uint32_t  m_flags;             // +0x18
    uint32_t GetKind();
};

class RaceRoute {
public:
    RaceRouteSegment m_segments[256]; // +0x0000
    int32_t          m_segmentCount;  // +0x1C00
    float            m_totalLength;   // +0x1C04
    bool8_t          m_isLoop;        // +0x1C08
    uint8_t          m_pad_1C09[3];

    RaceRoute();
    ~RaceRoute();
    float GetTotalLength();
    bool8_t IsLoop();
    RaceRouteSegment *GetNextSegment(RaceRouteSegment *segment);
    RaceRouteSegment *GetPrevSegment(RaceRouteSegment *segment);
    void Clear();
    bool IsEmpty() const;
    float ProjectPointGlobalOriented(
        const Vec4f *worldPos,
        const Vec4f *forwardDir,
        float *outDistSq,
        RouteProjectionHint *inoutHint);
};

#define DSF_RACE_ROUTE_STATIC_ASSERT(cond, name) typedef char dsf_race_route_assert_##name[(cond) ? 1 : -1]
DSF_RACE_ROUTE_STATIC_ASSERT(sizeof(RaceRouteSegment) == 0x1C, segment_size);
DSF_RACE_ROUTE_STATIC_ASSERT(offsetof(RaceRouteSegment, m_roadSegment) == 0, segment_road);
DSF_RACE_ROUTE_STATIC_ASSERT(offsetof(RaceRouteSegment, m_length) == 12, segment_length);
DSF_RACE_ROUTE_STATIC_ASSERT(offsetof(RaceRouteSegment, m_flags) == 0x18, segment_flags);
DSF_RACE_ROUTE_STATIC_ASSERT(sizeof(RaceRoute) == 0x1C0C, route_size);
DSF_RACE_ROUTE_STATIC_ASSERT(offsetof(RaceRoute, m_segments) == 0, route_segments);
DSF_RACE_ROUTE_STATIC_ASSERT(offsetof(RaceRoute, m_segmentCount) == 0x1C00, route_count);
DSF_RACE_ROUTE_STATIC_ASSERT(offsetof(RaceRoute, m_totalLength) == 0x1C04, route_length);
DSF_RACE_ROUTE_STATIC_ASSERT(offsetof(RaceRoute, m_isLoop) == 0x1C08, route_loop);
#undef DSF_RACE_ROUTE_STATIC_ASSERT

#endif // DSF_CITYLOCK_RACE_ROUTE_H
