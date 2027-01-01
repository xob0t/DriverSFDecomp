#ifndef DSF_VEHICLE_COMPONENT_MGR_H
#define DSF_VEHICLE_COMPONENT_MGR_H

#include "common/dsf_base.h"

class VehicleLightsComponent;
class VehicleTrailComponent;
class VehiclePulseOverlayComponent;
class VehicleRenderDamageComponent;
class VehicleZapFlashComponent;
struct VehicleAlertFxComponent;

struct LightsComponentHandle {
    VehicleLightsComponent *ptr;
    LightsComponentHandle() : ptr(0) {}
    LightsComponentHandle(VehicleLightsComponent *p) : ptr(p) {}
};
DSF_LAYOUT_ASSERT(sizeof(LightsComponentHandle) == 4, lch_size);

struct TrailComponentAllocHandle {
    VehicleTrailComponent *ptr;
    TrailComponentAllocHandle() : ptr(0) {}
    TrailComponentAllocHandle(VehicleTrailComponent *p) : ptr(p) {}
};
DSF_LAYOUT_ASSERT(sizeof(TrailComponentAllocHandle) == 4, tcah_size);

struct PulseOverlayHandle {
    VehiclePulseOverlayComponent *ptr;
    PulseOverlayHandle() : ptr(0) {}
    PulseOverlayHandle(VehiclePulseOverlayComponent *p) : ptr(p) {}
};
DSF_LAYOUT_ASSERT(sizeof(PulseOverlayHandle) == 4, poh_size);

struct ZapFlashComponentHandle {
    VehicleZapFlashComponent *ptr;
    ZapFlashComponentHandle() : ptr(0) {}
    ZapFlashComponentHandle(VehicleZapFlashComponent *p) : ptr(p) {}
};
DSF_LAYOUT_ASSERT(sizeof(ZapFlashComponentHandle) == 4, zfch_size);

struct AlertFxComponentHandle {
    VehicleAlertFxComponent *ptr;
    AlertFxComponentHandle() : ptr(0) {}
    AlertFxComponentHandle(VehicleAlertFxComponent *p) : ptr(p) {}
};
DSF_LAYOUT_ASSERT(sizeof(AlertFxComponentHandle) == 4, afch_size);

struct RenderDamageHandle {
    VehicleRenderDamageComponent *ptr;
    RenderDamageHandle() : ptr(0) {}
    RenderDamageHandle(VehicleRenderDamageComponent *p) : ptr(p) {}
};
DSF_LAYOUT_ASSERT(sizeof(RenderDamageHandle) == 4, render_damage_handle_size);

class VehicleComponentMgr {
public:
    LightsComponentHandle AllocLightsComponent();
    TrailComponentAllocHandle AllocTrailComponent();
    PulseOverlayHandle AllocPulseOverlayComponent();
    ZapFlashComponentHandle AllocZapFlashComponent();
    AlertFxComponentHandle AllocAlertFxComponent();
    RenderDamageHandle AllocRenderDamageComponent();
    void FreeTrailComponent(VehicleTrailComponent **trail);
};

#endif
