#ifndef DSF_REPLAY_TRAFFIC_SPOOLER_PROXY_H
#define DSF_REPLAY_TRAFFIC_SPOOLER_PROXY_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

struct TrafficSpoolerSnapshot {
    int32_t m_trafficVehicleCount;     // +0x000
    int32_t m_trafficVehicleIds[50];   // +0x004
    int32_t m_missionVehicleCount;     // +0x0CC
    int32_t m_missionVehicleRefs[100]; // +0x0D0
    int32_t m_playerVehicleModelId;    // +0x260
}; // sizeof == 0x264 (0x99 dwords)

class IReplaySpoolerObserver {
public:
    virtual ~IReplaySpoolerObserver() = 0;
};

inline IReplaySpoolerObserver::~IReplaySpoolerObserver() {}

class ReplayTrafficSpoolerProxy : public IReplaySpoolerObserver {
public:
    uint32_t               m_field_04;        // +0x004
    int32_t                m_restoreState;    // +0x008 (0=idle, 1=wait_idle, 2=restoring)
    TrafficSpoolerSnapshot m_pendingSnapshot; // +0x00C (0x264 bytes)

    ReplayTrafficSpoolerProxy();
    virtual ~ReplayTrafficSpoolerProxy();

    int32_t IsBusy() const;
    // LTCG return-range elision alias for 0x0074B760 (returns only 0 or 1 in eax;
    // bound via /alternatename in replay_spooler_snap.cpp).
    bool IsBusyBool() const;
    bool IsRequestedOrLoaded(int32_t modelId);
    bool IsMissionVehicleLoaded(int32_t modelId);
    void RequestTrafficVehicles(const uint32_t *modelIds, int32_t count);
    void RequestMissionVehicle(int32_t modelId);
    void ReleaseMissionVehicle(int32_t modelId);
    void SetAsPlayerVehicle(int32_t modelId);

    static bool __cdecl IsSpoolerIdle();
    void ExecuteRestore();
    void Update();
    void BeginRestore(const TrafficSpoolerSnapshot *snapshot);
    ReplayTrafficSpoolerProxy *ScalarDeletingDtor(uint32_t flags);
};

typedef char assert_rtsp_size[sizeof(ReplayTrafficSpoolerProxy) == 0x270 ? 1 : -1];

#endif // DSF_REPLAY_TRAFFIC_SPOOLER_PROXY_H
