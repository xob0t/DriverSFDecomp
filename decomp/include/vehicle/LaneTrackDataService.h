#ifndef DSF_DECOMP_VEHICLE_LANE_TRACK_DATA_SERVICE_H
#define DSF_DECOMP_VEHICLE_LANE_TRACK_DATA_SERVICE_H

#include "common/LaggedFibRng.h"
#include "vehicle/TrajectoryHandles.h"
#include "vehicle/TrajectoryVector.h"
#include <stddef.h>

#define DSF_LTDS_STATIC_ASSERT(cond, name) typedef char dsf_ltds_assert_##name[(cond) ? 1 : -1]

class LaneTrackData;

struct Vec4ZeroInit : public Vec4 {
    Vec4ZeroInit() {
        *static_cast<Vec4 *>(this) = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    }
};

struct Mat44 {
    Vec4 row0;
    Vec4 row1;
    Vec4 row2;
    Vec4 row3;
};

DSF_LTDS_STATIC_ASSERT(sizeof(Mat44) == 0x40, mat44_size);

extern void __cdecl Mat4_SetZero(Mat44 *mat);

struct Mat44ZeroInit : public Mat44 {
    Mat44ZeroInit() {
        Mat4_SetZero(this);
    }
};

DSF_LTDS_STATIC_ASSERT(sizeof(Mat44ZeroInit) == 0x40, mat44zero_size);

// ============================================================================
// WorkerThreadBase (0x2C bytes, +0x48..+0x73 inside LaneTrackDataService)
// ============================================================================
typedef void (__cdecl *WorkerThreadProc)(void *arg);

class LaneTrackWorkerThread {
public:
    uint32_t m_field_00;              // +0x00 (+0x48)
    uint32_t m_field_04;              // +0x04 (+0x4C)
    void    *m_wakeupSemaphore;       // +0x08 (+0x50)
    void    *m_doneHandle;            // +0x0C (+0x54)
    uint8_t  m_pad_10[0x18];          // +0x10..+0x27 (+0x58..+0x6F)
    bool8_t  m_signaled;              // +0x28 (+0x70)
    uint8_t  m_pad_29[3];             // +0x29..+0x2B (+0x71..+0x73)

    LaneTrackWorkerThread();
    ~LaneTrackWorkerThread();

    void Start(WorkerThreadProc proc, void *userData, int32_t affinity, uint32_t stackSize, int32_t priority, const char *name);
    void Stop();
};

DSF_LTDS_STATIC_ASSERT(sizeof(LaneTrackWorkerThread) == 0x2C, worker_size);

// ============================================================================
// RoadLocationTracker (0xA0 bytes)
// ============================================================================
struct RoadSegment;

class RoadLocationTracker {
public:
    float        m_distanceAlongRoad;         // +0x00
    float        m_lateralOffset;             // +0x04
    uint8_t      m_pad_08[0x10];              // +0x08..+0x17
    Vec4         m_roadPoint;                 // +0x18
    Mat44        m_roadBasisMatrix;           // +0x28
    Vec4         m_lastQueryWorldPos;         // +0x68
    RoadSegment *m_currentRoadSegment;        // +0x78
    int32_t      m_currentLaneIndex;          // +0x7C
    int32_t      m_roadDirection;             // +0x80
    int32_t      m_headingDirection;          // +0x84
    int32_t      m_junctionEndFlag;           // +0x88
    int32_t      m_roadSegmentIndex;          // +0x8C
    bool8_t      m_isWithTrafficDirection;    // +0x90
    uint8_t      m_pad_91[3];                 // +0x91..+0x93
    float        m_maxSameDirSpeedLimit;      // +0x94
    float        m_maxOppositeDirSpeedLimit;  // +0x98
    uint16_t     m_roadZoneId;                // +0x9C
    uint8_t      m_pad_9E[2];                 // +0x9E..+0x9F

    RoadLocationTracker();
    ~RoadLocationTracker();
};

DSF_LTDS_STATIC_ASSERT(sizeof(RoadLocationTracker) == 0xA0, rlt_size);

struct LaneTrackDataHandle {
    LaneTrackData *m_ptr;
    LaneTrackDataHandle() {}
    LaneTrackDataHandle(LaneTrackData *p) : m_ptr(p) {}
    LaneTrackDataHandle(const LaneTrackDataHandle &other) : m_ptr(other.m_ptr) {}
};

// ============================================================================
// LaneTrackDataJobInput (0x108 bytes = 0x42 dwords)
// ============================================================================
struct LaneTrackDataJobInput {
    float               m_simTime;      // +0x000
    Mat44ZeroInit       m_worldMat;     // +0x004
    Vec4ZeroInit        m_velocity;     // +0x044
    Vec4ZeroInit        m_extents;      // +0x054
    float               m_radius;       // +0x064
    RoadLocationTracker m_roadTracker;  // +0x068..+0x107

    __declspec(noinline) LaneTrackDataJobInput();
};

DSF_LTDS_STATIC_ASSERT(sizeof(LaneTrackDataJobInput) == 0x108, job_input_size);

// ============================================================================
// LaneTrackDataService (0x194 bytes)
// ============================================================================
struct DeferredFreeArray {
    LaneTrackData *m_data[1]; // +0x00
    int32_t        m_count;   // +0x04

    DeferredFreeArray() : m_count(0) {}

    LaneTrackData **Begin() { return m_data; }
    LaneTrackData **End() { return m_data + m_count; }

    LaneTrackData **Erase(LaneTrackData **it) {
        LaneTrackData **src = it + 1;
        LaneTrackData **end = End();
        if (src != end) {
            LaneTrackData **dst = it;
            do {
                *dst = *src;
                ++dst;
                ++src;
            } while (src != end);
        }
        --m_count;
        return it;
    }

    void PushBack(LaneTrackData *ptr) {
        if (m_count != 1) {
            LaneTrackData **slot = &m_data[m_count];
            if (slot != 0) {
                *slot = ptr;
            }
            ++m_count;
        }
    }
};

DSF_LTDS_STATIC_ASSERT(sizeof(DeferredFreeArray) == 8, def_arr_size);

class LaneTrackDataService {
public:
    LaggedFibRng          m_rng;                 // +0x000..+0x047
    LaneTrackWorkerThread m_worker;              // +0x048..+0x073
    bool8_t               m_jobInFlight;         // +0x074
    uint8_t               m_pad_75[3];           // +0x075..+0x077
    LaneTrackData        *m_targetData;          // +0x078
    LaneTrackDataJobInput m_jobInput;            // +0x07C..+0x183
    LaneTrackData        *m_stagingData;         // +0x184
    LaneTrackData        *m_inFlightStaging;     // +0x188
    DeferredFreeArray     m_deferredFrees;       // +0x18C..+0x193

    LaneTrackDataService();
    ~LaneTrackDataService();

    bool SubmitAsyncJob(
        LaneTrackData *targetData,
        float simTime,
        const Mat44 *worldMat,
        const Vec4 *velocity,
        const Vec4 *extents,
        float radius,
        const RoadLocationTracker *roadTracker
    );

    __forceinline bool CancelPendingJobForInline(LaneTrackDataHandle targetData) {
        if (m_jobInFlight == 1 && m_targetData == targetData.m_ptr) {
            m_targetData = 0;
            return true;
        }
        return false;
    }

    bool TryFreeLaneTrackData(LaneTrackData *ptr);

    __declspec(noinline) bool CancelPendingJobFor(LaneTrackDataHandle targetData);
    __declspec(noinline) void StartWorkerThread();
    LaneTrackDataHandle *AllocLaneTrackData(LaneTrackDataHandle *outHandle);
    SpatialRoadProxyHandle AllocSpatialRoadProxy();
    __declspec(noinline) void FlushDeferredFrees();
    __declspec(noinline) void StopWorkerAndFreeStaging();
    bool FreeLaneTrackData(LaneTrackData **dataPtr);
    __declspec(noinline) bool WaitAndCommitJob();
    void FreeSpatialRoadProxy(VehicleSpatialRoadProxy **proxyPtr);
    bool PollAndFlush();
};

DSF_LTDS_STATIC_ASSERT(offsetof(LaneTrackDataService, m_worker) == 0x48, ltds_worker);
DSF_LTDS_STATIC_ASSERT(offsetof(LaneTrackDataService, m_jobInFlight) == 0x74, ltds_inflight);
DSF_LTDS_STATIC_ASSERT(offsetof(LaneTrackDataService, m_targetData) == 0x78, ltds_target);
DSF_LTDS_STATIC_ASSERT(offsetof(LaneTrackDataService, m_jobInput) == 0x7C, ltds_input);
DSF_LTDS_STATIC_ASSERT(offsetof(LaneTrackDataService, m_stagingData) == 0x184, ltds_staging);
DSF_LTDS_STATIC_ASSERT(offsetof(LaneTrackDataService, m_inFlightStaging) == 0x188, ltds_ifstaging);
DSF_LTDS_STATIC_ASSERT(offsetof(LaneTrackDataService, m_deferredFrees) == 0x18C, ltds_defarr);
DSF_LTDS_STATIC_ASSERT(sizeof(LaneTrackDataService) == 0x194, ltds_size);

#undef DSF_LTDS_STATIC_ASSERT

#endif
