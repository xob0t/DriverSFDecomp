#ifndef DSF_MINIMAP_TRAFFIC_SPLINE_LANE_TRACK_H
#define DSF_MINIMAP_TRAFFIC_SPLINE_LANE_TRACK_H

#include <stddef.h>
#include "minimap/TrafficSplineEvalCache.h"

// TrafficLaneTrackPool indexes 0x16C-byte tracks. Network events hold a
// pointer and call EvaluatePositionInPlace (0x0076ADC0) on this view.
class TrafficLaneTrack {
public:
    float    m_zoneBoundaries[80]; // +0x000 .. +0x140
    uint32_t m_boundaryCount;      // +0x140
    uint32_t m_field144;           // +0x144
    bool8_t  m_field148;           // +0x148
    bool     m_initialZoneFlag;    // +0x149
    uint8_t  m_pad_14A[2];         // +0x14A
    float    m_totalLength;        // +0x14C
    float    m_invTotalLength;     // +0x150
    float    m_halfLength;         // +0x154
    uint32_t m_field158;           // +0x158
    uint32_t m_field15C;           // +0x15C
    uint32_t m_field160;           // +0x160
    void    *m_startLanePtr;       // +0x164
    uint32_t m_field168;           // +0x168 (total 0x16C)

    TrafficLaneTrack();

    // Both calls target 0x0064E340. Preserve the existing VC9 references
    // from GetPosition (non-const) and the spline methods (const).
    float WrapDistance(float distance);
    float WrapDistance(float dist) const;
    void BuildZoneBoundaries();
    TrafficSplineIter FindIterAtDistance(float dist, TrafficSplineEvalCache *inCache, TrafficSplineEvalCache *outCache) const;
    Mat44f EvaluateTransformAtDistance(float dist, TrafficSplineEvalCache *inCache, TrafficSplineEvalCache *outCache) const;
    Vec4f EvaluatePositionAtDistance(float dist, TrafficSplineEvalCache *inCache, TrafficSplineEvalCache *outCache) const;

    float ShortestCyclicDistance(float a, float b) const;
    void GetSurroundingIntervalBounds(float dist, float *outA, float *outB, float *outC, float *outD) const;
    void InitZoneBoundaries(uint32_t param);
    TrafficSplineIter FindIterAtDistanceInPlace(float dist, TrafficSplineEvalCache *cache) const;
    Mat44f EvaluateTransformInPlace(float dist, TrafficSplineEvalCache *cache) const;
    Vec4f EvaluatePositionInPlace(float dist, TrafficSplineEvalCache *cache) const;
    void RefreshSplineSpanCache(float dist, TrafficSplineEvalCache *cache) const;
};

#define SPLINE_TRACK_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
SPLINE_TRACK_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_boundaryCount) == 0x140, assert_spline_track_boundaryCount);
SPLINE_TRACK_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_initialZoneFlag) == 0x149, assert_spline_track_initialZoneFlag);
SPLINE_TRACK_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_totalLength) == 0x14C, assert_spline_track_totalLength);
SPLINE_TRACK_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_invTotalLength) == 0x150, assert_spline_track_invTotalLength);
SPLINE_TRACK_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_halfLength) == 0x154, assert_spline_track_halfLength);
SPLINE_TRACK_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_startLanePtr) == 0x164, assert_spline_track_startLanePtr);
SPLINE_TRACK_STATIC_ASSERT(sizeof(TrafficLaneTrack) == 0x16C, assert_spline_track_size);
SPLINE_TRACK_STATIC_ASSERT(__alignof(TrafficLaneTrack) == 4, assert_spline_track_alignment);
#undef SPLINE_TRACK_STATIC_ASSERT

#endif
