#ifndef DSF_DECOMP_VEHICLE_COLLISION_CONFIG_H
#define DSF_DECOMP_VEHICLE_COLLISION_CONFIG_H

#include "dsf_decomp.h"
#include <intrin.h>
#include <new>
#include <stddef.h>

class VehicleCollisionConfigMgr {
public:
    uint8_t  m_pad_00[0x7090];
    float    m_roleImpulseMatrix[24][24]; // +0x7090..+0x798F
    float    m_roleDamageMatrix[24][24];  // +0x7990..+0x828F
    void    *m_eventListeners[2];         // +0x8290..+0x8297 (matches symbols/fields.jsonl:8317)
    uint32_t m_eventListenerCount;        // +0x8298..+0x829B
    uint8_t  m_pad_829C[0x5C];            // +0x829C..+0x82F7
    float    m_minSpeedMps;               // +0x82F8
    uint8_t  m_pad_82FC[4];
    float    m_damageScale;               // +0x8300
    float    m_secondaryDamageScale;      // +0x8304
    uint8_t  m_pad_8308[4];
    float    m_kneeScaled;                // +0x830C
    uint8_t  m_pad_8310[4];               // +0x8310..+0x8313 (PC 1.04 0x0089F9F0: new(0x8314))

    float ComputePrimaryDamage(float speedMps) const;
    float InvertPrimaryDamageToDeltaV(float damage) const;
    void SetPrimaryRoleMultipliers(float p1, float p2, float p3, float d1, float d2, float d3);
    void SetMissionRoleMultipliers(float p1, float p2, float d1, float d2);
    float ComputeSecondaryDamage(float deltaVMps) const;
    void RegisterListener(void *listener);
};

#define DSF_VEH_COLLISION_CFG_STATIC_ASSERT(cond, name) typedef char dsf_veh_collision_cfg_sa_##name[(cond) ? 1 : -1]
DSF_VEH_COLLISION_CFG_STATIC_ASSERT(offsetof(VehicleCollisionConfigMgr, m_roleImpulseMatrix) == 0x7090, VehicleCollisionConfigMgr_m_roleImpulseMatrix);
DSF_VEH_COLLISION_CFG_STATIC_ASSERT(offsetof(VehicleCollisionConfigMgr, m_roleDamageMatrix) == 0x7990, VehicleCollisionConfigMgr_m_roleDamageMatrix);
DSF_VEH_COLLISION_CFG_STATIC_ASSERT(offsetof(VehicleCollisionConfigMgr, m_eventListeners) == 0x8290, VehicleCollisionConfigMgr_m_eventListeners);
DSF_VEH_COLLISION_CFG_STATIC_ASSERT(offsetof(VehicleCollisionConfigMgr, m_eventListenerCount) == 0x8298, VehicleCollisionConfigMgr_m_eventListenerCount);
DSF_VEH_COLLISION_CFG_STATIC_ASSERT(offsetof(VehicleCollisionConfigMgr, m_minSpeedMps) == 0x82F8, VehicleCollisionConfigMgr_m_minSpeedMps);
DSF_VEH_COLLISION_CFG_STATIC_ASSERT(offsetof(VehicleCollisionConfigMgr, m_damageScale) == 0x8300, VehicleCollisionConfigMgr_m_damageScale);
DSF_VEH_COLLISION_CFG_STATIC_ASSERT(offsetof(VehicleCollisionConfigMgr, m_secondaryDamageScale) == 0x8304, VehicleCollisionConfigMgr_m_secondaryDamageScale);
DSF_VEH_COLLISION_CFG_STATIC_ASSERT(offsetof(VehicleCollisionConfigMgr, m_kneeScaled) == 0x830C, VehicleCollisionConfigMgr_m_kneeScaled);
DSF_VEH_COLLISION_CFG_STATIC_ASSERT(sizeof(VehicleCollisionConfigMgr) == 0x8314, VehicleCollisionConfigMgr_size);
#undef DSF_VEH_COLLISION_CFG_STATIC_ASSERT

#endif // DSF_DECOMP_VEHICLE_COLLISION_CONFIG_H
