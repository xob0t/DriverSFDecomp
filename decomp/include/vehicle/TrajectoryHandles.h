#ifndef DSF_DECOMP_VEHICLE_TRAJECTORY_HANDLES_H
#define DSF_DECOMP_VEHICLE_TRAJECTORY_HANDLES_H

class VehicleSpatialRoadProxy;
class VehicleTrajectoryBuffer;

struct SpatialRoadProxyHandle {
    VehicleSpatialRoadProxy *m_ptr;
    SpatialRoadProxyHandle() {}
    SpatialRoadProxyHandle(VehicleSpatialRoadProxy *p) : m_ptr(p) {}
};

struct VehicleTrajectoryBufferHandle {
    VehicleTrajectoryBuffer *m_ptr;
    VehicleTrajectoryBufferHandle() {}
    VehicleTrajectoryBufferHandle(VehicleTrajectoryBuffer *p) : m_ptr(p) {}
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(SpatialRoadProxyHandle) == 4, spatial_road_proxy_handle_size);
DSF_LAYOUT_ASSERT(offsetof(SpatialRoadProxyHandle, m_ptr) == 0, spatial_road_proxy_handle_m_ptr);
DSF_LAYOUT_ASSERT(sizeof(VehicleTrajectoryBufferHandle) == 4, veh_traj_buf_handle_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrajectoryBufferHandle, m_ptr) == 0, veh_traj_buf_handle_m_ptr);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
