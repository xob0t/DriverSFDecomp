#ifndef DSF_TRAFFIC_SPLINE_EVAL_CACHE_H
#define DSF_TRAFFIC_SPLINE_EVAL_CACHE_H

#include "dsf_decomp.h"

class RoadLane;
class TrafficLaneConnector;

struct RoadSplineSpanCache {
    void    *m_ptr0;
    uint32_t m_val1;
    void    *m_ptr2;
    uint32_t m_val3;
};

class TrafficLaneTrack;

struct TrafficSplineIter {
    const RoadLane      *m_roadLane;      // +0x00
    const TrafficLaneConnector *m_connector;     // +0x04
    const RoadLane      *m_trackStartLane;// +0x08
    uint32_t                    m_directionFlags;// +0x0C

    float GetSegmentStartDist() const;
    float GetSegmentEndDist() const;
};

struct TrafficSplineEvalCache {
    const TrafficLaneTrack *m_track;     // +0x00
    TrafficSplineIter       m_iter;      // +0x04 .. +0x14
    RoadSplineSpanCache     m_spanCache; // +0x14 .. +0x24

    void SetLane(const TrafficLaneTrack *track, const TrafficSplineIter &iter, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
    void SetConnector(const TrafficLaneTrack *track, const TrafficSplineIter &iter);
    void SetWithExtra(const TrafficLaneTrack *track, const TrafficSplineIter &iter, const RoadSplineSpanCache &span);
};

typedef char TrafficSplineEvalCache_size[(sizeof(TrafficSplineEvalCache) == 0x24) ? 1 : -1];

#include <stddef.h>
#define DSF_TRAFFIC_SPLINE_CACHE_STATIC_ASSERT(cond, name) typedef char dsf_traffic_spline_cache_sa_##name[(cond) ? 1 : -1]
DSF_TRAFFIC_SPLINE_CACHE_STATIC_ASSERT(sizeof(TrafficSplineEvalCache) == 0x24, TrafficSplineEvalCache_size);
DSF_TRAFFIC_SPLINE_CACHE_STATIC_ASSERT(offsetof(TrafficSplineEvalCache, m_track) == 0, TrafficSplineEvalCache_m_track);
DSF_TRAFFIC_SPLINE_CACHE_STATIC_ASSERT(offsetof(TrafficSplineEvalCache, m_iter) == 0x04, TrafficSplineEvalCache_m_iter);
DSF_TRAFFIC_SPLINE_CACHE_STATIC_ASSERT(offsetof(TrafficSplineEvalCache, m_spanCache) == 0x14, TrafficSplineEvalCache_m_spanCache);
#undef DSF_TRAFFIC_SPLINE_CACHE_STATIC_ASSERT

#endif
