#ifndef DSF_DECOMP_VEHICLE_COLLISION_CONFIG_H
#define DSF_DECOMP_VEHICLE_COLLISION_CONFIG_H

#include "dsf_decomp.h"

class VehicleCollisionConfigMgr {
public:
    uint8_t m_pad_00[0x82F8];
    float   m_minSpeedMps;  // +0x82F8
    uint8_t m_pad_82FC[4];
    float   m_damageScale;  // +0x8300
    uint8_t m_pad_8304[8];
    float   m_kneeScaled;   // +0x830C

    float ComputePrimaryDamage(float speedMps) const;
    float InvertPrimaryDamageToDeltaV(float damage) const;
};

#endif // DSF_DECOMP_VEHICLE_COLLISION_CONFIG_H
