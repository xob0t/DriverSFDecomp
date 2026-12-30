#ifndef DSF_VEHICLE_GAME_VEHICLE_TUNING_OVERRIDES_H
#define DSF_VEHICLE_GAME_VEHICLE_TUNING_OVERRIDES_H

#include "dsf_decomp.h"
#include "vehicle/BitFlags16.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace GameVehicleTuningOverrides (GameVehicle+0xB0, size 0x40).
struct GameVehicleTuningOverrides {
    float      m_softnessOverride;                // +0x00 (+0xB0)
    float      m_damageReceivedMultiplier;        // +0x04 (+0xB4)
    float      m_damageDealtMultiplier;           // +0x08 (+0xB8)
    float      m_criticalDamageThresholdOverride; // +0x0C (+0xBC)
    float      m_maxAllowedDamage;                // +0x10 (+0xC0)
    float      m_singleImpactDamageCap;           // +0x14 (+0xC4)
    float      m_forcedSteeringOverride;          // +0x18 (+0xC8)
    float      m_forwardSpeedCap;                 // +0x1C (+0xCC)
    float      m_performanceMultiplier;           // +0x20 (+0xD0)
    float      m_physicsParam1;                   // +0x24 (+0xD4)
    float      m_physicsParam2;                   // +0x28 (+0xD8)
    float      m_emergencyBrakeDecelTime;         // +0x2C (+0xDC)
    float      m_emergencyBrakePrevSpeed;         // +0x30 (+0xE0)
    float      m_collisionDampingScale;           // +0x34 (+0xE4)
    float      m_postCollisionSpinDamping;        // +0x38 (+0xE8)
    BitFlags16 m_flags;                           // +0x3C (+0xEC)
    uint8_t    m_pad_3E[0x02];

    bool HasMaxAllowedDamage() const { return m_flags.GetBit(2); }
};

DSF_LAYOUT_ASSERT(sizeof(GameVehicleTuningOverrides) == 0x40, GameVehicleTuningOverrides_size);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleTuningOverrides, m_softnessOverride) == 0x00, GameVehicleTuningOverrides_m_softnessOverride);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleTuningOverrides, m_postCollisionSpinDamping) == 0x38, GameVehicleTuningOverrides_m_postCollisionSpinDamping);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleTuningOverrides, m_flags) == 0x3C, GameVehicleTuningOverrides_m_flags);

#endif // DSF_VEHICLE_GAME_VEHICLE_TUNING_OVERRIDES_H
