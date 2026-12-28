#ifndef DSF_TRAFFIC_SPLINE_EVAL_CACHE_H
#define DSF_TRAFFIC_SPLINE_EVAL_CACHE_H

#include "dsf_decomp.h"

class RoadOffsetCurve;
class TrafficLaneConnector;

struct RoadSplineSpanCache {
    void    *m_ptr0;
    uint32_t m_val1;
    void    *m_ptr2;
    uint32_t m_val3;
};

class TrafficLaneTrack;

struct TrafficSplineIter {
    const RoadOffsetCurve      *m_roadLane;      // +0x00
    const TrafficLaneConnector *m_connector;     // +0x04
    const RoadOffsetCurve      *m_trackStartLane;// +0x08
    uint32_t                    m_directionFlags;// +0x0C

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

#endif
