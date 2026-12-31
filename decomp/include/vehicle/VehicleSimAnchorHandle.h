#ifndef DSF_VEHICLE_SIM_ANCHOR_HANDLE_H
#define DSF_VEHICLE_SIM_ANCHOR_HANDLE_H

#include "common/dsf_base.h"
#include <stddef.h>

class VehicleSimAnchor;

struct VehicleSimAnchorHandle {
    VehicleSimAnchor *m_ptr;
    VehicleSimAnchorHandle() {}
    VehicleSimAnchorHandle(VehicleSimAnchor *p) : m_ptr(p) {}
    VehicleSimAnchorHandle(const VehicleSimAnchorHandle &o) : m_ptr(o.m_ptr) {}
};
DSF_LAYOUT_ASSERT(sizeof(VehicleSimAnchorHandle) == 4, VehicleSimAnchorHandle_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleSimAnchorHandle, m_ptr) == 0, VehicleSimAnchorHandle_ptr);

#endif // DSF_VEHICLE_SIM_ANCHOR_HANDLE_H
