#ifndef DSF_VEHICLE_LIGHTS_COMPONENT_H
#define DSF_VEHICLE_LIGHTS_COMPONENT_H
#include "common/dsf_base.h"
#include <stddef.h>

class VehicleLightsComponent {
public:
    uint8_t m_pad_000[0x220];
    uint32_t m_activeLightMasks[2];
    uint8_t m_pad_228[0x94];
    bool8_t m_overrideActiveFlagA;
    bool8_t m_hasActiveFlares;
    bool8_t m_hasActiveBeams;
    bool8_t m_sirenLightsActive;

    void SetLights(uint32_t mask, bool enable);
    void SetAllLights(bool enable);
    bool HasActiveLights() const;
    void ResetAllLights();
};

DSF_LAYOUT_ASSERT(offsetof(VehicleLightsComponent, m_activeLightMasks) == 0x220, lights_masks);
DSF_LAYOUT_ASSERT(offsetof(VehicleLightsComponent, m_overrideActiveFlagA) == 0x2BC, lights_override_a);
DSF_LAYOUT_ASSERT(offsetof(VehicleLightsComponent, m_hasActiveFlares) == 0x2BD, lights_flares);
DSF_LAYOUT_ASSERT(offsetof(VehicleLightsComponent, m_hasActiveBeams) == 0x2BE, lights_beams);
DSF_LAYOUT_ASSERT(offsetof(VehicleLightsComponent, m_sirenLightsActive) == 0x2BF, lights_override_b);
DSF_LAYOUT_ASSERT(sizeof(VehicleLightsComponent) == 0x2C0, lights_component_size);

#endif
