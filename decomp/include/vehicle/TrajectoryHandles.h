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

#endif
