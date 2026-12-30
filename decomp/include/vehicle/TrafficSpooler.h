#ifndef DSF_VEHICLE_TRAFFIC_SPOOLER_H
#define DSF_VEHICLE_TRAFFIC_SPOOLER_H

#include <stddef.h>
#include "common/dsf_integer_types.h"

class ReplayTrafficSpoolerProxy;

class TrafficSpooler {
public:
    uint32_t                   m_queuedTrafficModels[50]; // +0x000
    int32_t                    m_pendingQueueA;           // +0x0C8
    uint8_t                    m_pad_0CC[0x8DC];          // +0x0CC..+0x9A7
    int32_t                    m_pendingOpCount;          // +0x9A8
    uint8_t                    m_pad_9AC[0x400];          // +0x9AC..+0xDAB
    int32_t                    m_playerSwapState;         // +0xDAC
    uint8_t                    m_pad_DB0[0xB8];           // +0xDB0..+0xE67
    ReplayTrafficSpoolerProxy *m_replaySpoolerProxy;      // +0xE68

    bool AllTrafficVehiclesLoaded();
    bool HasPendingWork() const;
    bool IsRequestedOrLoaded(int32_t modelId);
    bool IsMissionVehicleLoaded(int32_t modelId);
    void RequestTrafficVehicles(const uint32_t *modelIds, int32_t count);
    void RequestMissionVehicle(int32_t modelId);
    void ReleaseMissionVehicle(int32_t modelId);
    void SetAsPlayerVehicle(int32_t modelId);
};

#define TRAFFIC_SPOOLER_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]
TRAFFIC_SPOOLER_STATIC_ASSERT(sizeof(TrafficSpooler) == 0xE6C, ts_size);
TRAFFIC_SPOOLER_STATIC_ASSERT(__alignof(TrafficSpooler) == 4, ts_align);
TRAFFIC_SPOOLER_STATIC_ASSERT(offsetof(TrafficSpooler, m_queuedTrafficModels) == 0, ts_models);
TRAFFIC_SPOOLER_STATIC_ASSERT(offsetof(TrafficSpooler, m_pendingQueueA) == 0xC8, ts_pending_a);
TRAFFIC_SPOOLER_STATIC_ASSERT(offsetof(TrafficSpooler, m_pendingOpCount) == 0x9A8, ts_pending_count);
TRAFFIC_SPOOLER_STATIC_ASSERT(offsetof(TrafficSpooler, m_playerSwapState) == 0xDAC, ts_swap_state);
TRAFFIC_SPOOLER_STATIC_ASSERT(offsetof(TrafficSpooler, m_replaySpoolerProxy) == 0xE68, ts_replay_proxy);
#undef TRAFFIC_SPOOLER_STATIC_ASSERT

#endif // DSF_VEHICLE_TRAFFIC_SPOOLER_H
