#ifndef DSF_VEHICLE_PULSE_OVERLAY_COMPONENT_H
#define DSF_VEHICLE_PULSE_OVERLAY_COMPONENT_H

#include "common/dsf_base.h"

class VehiclePulseOverlayComponent {
public:
    uint32_t m_effectId;  // +0x00
    float    m_timer;     // +0x04

    void Trigger(uint32_t effectId);
    float GetIntensity() const;
};

DSF_LAYOUT_ASSERT(offsetof(VehiclePulseOverlayComponent, m_effectId) == 0x00, VehiclePulseOverlayComponent_id);
DSF_LAYOUT_ASSERT(offsetof(VehiclePulseOverlayComponent, m_timer) == 0x04, VehiclePulseOverlayComponent_timer);
DSF_LAYOUT_ASSERT(sizeof(VehiclePulseOverlayComponent) == 8, VehiclePulseOverlayComponent_size);

#endif
