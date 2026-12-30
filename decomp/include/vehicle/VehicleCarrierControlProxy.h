#ifndef DSF_VEHICLE_CARRIER_CONTROL_PROXY_H
#define DSF_VEHICLE_CARRIER_CONTROL_PROXY_H

#include "common/dsf_base.h"

class VehicleTrajectoryBuffer;

struct TrajectoryHandle {
    VehicleTrajectoryBuffer *ptr;
    TrajectoryHandle() : ptr(0) {}
    TrajectoryHandle(VehicleTrajectoryBuffer *p) : ptr(p) {}
    VehicleTrajectoryBuffer *operator->() const { return ptr; }
};

DSF_LAYOUT_ASSERT(sizeof(TrajectoryHandle) == 4, trajectory_handle_size);
DSF_LAYOUT_ASSERT(offsetof(TrajectoryHandle, ptr) == 0, trajectory_handle_ptr);

class VehicleCarrierControlProxy {
public:
    VehicleTrajectoryBuffer *m_trajectory;    // +0x00
    bool8_t                  m_carrierFlag04; // +0x04
    uint8_t                  m_pad_05[3];

    ~VehicleCarrierControlProxy();
    void SetFlag04(bool8_t value);
    void SetTrajectory(TrajectoryHandle trajectory);
    TrajectoryHandle GetTrajectory() const;
    float GetSpeedAtTime(float time) const;
};

DSF_LAYOUT_ASSERT(offsetof(VehicleCarrierControlProxy, m_trajectory) == 0x00, vccp_traj);
DSF_LAYOUT_ASSERT(offsetof(VehicleCarrierControlProxy, m_carrierFlag04) == 4, vccp_flag);
DSF_LAYOUT_ASSERT(sizeof(VehicleCarrierControlProxy) == 8, vccp_size);

#endif
