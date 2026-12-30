#ifndef DSF_VEHICLE_DEFORM_SNAPSHOT_H
#define DSF_VEHICLE_DEFORM_SNAPSHOT_H

#include "common/dsf_base.h"

struct VehicleDeformSnapshot {
    uint8_t m_data[0x69];

    void Clear();
    VehicleDeformSnapshot();
    bool8_t IsValid() const;
};

DSF_LAYOUT_ASSERT(sizeof(VehicleDeformSnapshot) == 0x69, VehicleDeformSnapshot_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeformSnapshot, m_data) == 0, VehicleDeformSnapshot_data);

#endif
