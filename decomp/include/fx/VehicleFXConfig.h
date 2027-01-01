#ifndef DSF_FX_VEHICLE_FX_CONFIG_H
#define DSF_FX_VEHICLE_FX_CONFIG_H

#include "common/dsf_base.h"

#include <stddef.h>

// Tuning prefix accessed by the vehicle effects properties.
struct VehicleFXConfig {
    uint8_t m_pad_00[0x1C];
    float burnoutMainTempThreshold; // +0x1C
    float burnoutArchTempThreshold; // +0x20
    float burnoutSpeedFadeMinSpeed; // +0x24
    float burnoutSpeedFadeMaxSpeed; // +0x28
    float burnoutSpeedFadeMinAlpha; // +0x2C
    float collisionImpulseFragmentSmall; // +0x30
    float collisionImpulseFragmentMedium; // +0x34
    float collisionFragEmitConstant; // +0x38
    float collisionFragEmitLinear; // +0x3C
    float collisionDustEmitConstant; // +0x40
    float collisionDustEmitLinear; // +0x44
    float landingImpactSpeedThreshold; // +0x48
    float landingVelocityCoef; // +0x4C
    float landingTimeout; // +0x50
};
extern VehicleFXConfig *__cdecl VehicleFXConfig_GetSingleton();

DSF_LAYOUT_ASSERT(offsetof(VehicleFXConfig, burnoutMainTempThreshold) == 0x1C, vehicle_fx_burnoutMainTempThreshold);
DSF_LAYOUT_ASSERT(offsetof(VehicleFXConfig, burnoutArchTempThreshold) == 0x20, vehicle_fx_burnoutArchTempThreshold);
DSF_LAYOUT_ASSERT(offsetof(VehicleFXConfig, burnoutSpeedFadeMinSpeed) == 0x24, vehicle_fx_burnoutSpeedFadeMinSpeed);
DSF_LAYOUT_ASSERT(offsetof(VehicleFXConfig, burnoutSpeedFadeMaxSpeed) == 0x28, vehicle_fx_burnoutSpeedFadeMaxSpeed);
DSF_LAYOUT_ASSERT(offsetof(VehicleFXConfig, burnoutSpeedFadeMinAlpha) == 0x2C, vehicle_fx_burnoutSpeedFadeMinAlpha);
DSF_LAYOUT_ASSERT(offsetof(VehicleFXConfig, collisionImpulseFragmentSmall) == 0x30, vehicle_fx_collisionImpulseFragmentSmall);
DSF_LAYOUT_ASSERT(offsetof(VehicleFXConfig, collisionImpulseFragmentMedium) == 0x34, vehicle_fx_collisionImpulseFragmentMedium);
DSF_LAYOUT_ASSERT(offsetof(VehicleFXConfig, collisionFragEmitConstant) == 0x38, vehicle_fx_collisionFragEmitConstant);
DSF_LAYOUT_ASSERT(offsetof(VehicleFXConfig, collisionFragEmitLinear) == 0x3C, vehicle_fx_collisionFragEmitLinear);
DSF_LAYOUT_ASSERT(offsetof(VehicleFXConfig, collisionDustEmitConstant) == 0x40, vehicle_fx_collisionDustEmitConstant);
DSF_LAYOUT_ASSERT(offsetof(VehicleFXConfig, collisionDustEmitLinear) == 0x44, vehicle_fx_collisionDustEmitLinear);
DSF_LAYOUT_ASSERT(offsetof(VehicleFXConfig, landingImpactSpeedThreshold) == 0x48, vehicle_fx_landingImpactSpeedThreshold);
DSF_LAYOUT_ASSERT(offsetof(VehicleFXConfig, landingVelocityCoef) == 0x4C, vehicle_fx_landingVelocityCoef);
DSF_LAYOUT_ASSERT(offsetof(VehicleFXConfig, landingTimeout) == 0x50, vehicle_fx_landingTimeout);

#endif
