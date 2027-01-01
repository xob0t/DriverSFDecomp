#ifndef DSF_SPIKE_000F07DF_ABILITY_LEAVES_H
#define DSF_SPIKE_000F07DF_ABILITY_LEAVES_H

#include "common/dsf_base.h"
#include "ai/AIMat44.h"
#include "common/Vec4fInit.h"
#include <stddef.h>

class GameVehicle {
public:
    void *m_vftable; // +0x00

    // Matched in game_vehicle_ext.cpp (0x008D2680, 0x008D26E0) & game_vehicle_core.cpp (0x008D0040, 0x008D0070)
    void SetSoftness(float softness);
    void ResetSoftness();
    void SetDamageDealtMultiplier(float mult);
    void ResetDamageDealtMultiplier();
};

class AbilityPhysicsSnapshot {
public:
    AIMat44      m_worldMatrix;           // +0x00..+0x3F
    Vec4f        m_impulseForce;          // +0x40..+0x4F
    Vec4f        m_impulseTorque;         // +0x50..+0x5F
    Vec4f        m_linearVelocity;        // +0x60..+0x6F
    Vec4f        m_angularVelocity;       // +0x70..+0x7F
    float        m_signedForwardSpeed;    // +0x80
    float        m_vehicleMass;           // +0x84
    float        m_vehicleInertiaDiag[3]; // +0x88..+0x93
    float        m_captureSimTime;        // +0x94
    GameVehicle *m_vehicle;               // +0x98
    bool8_t      m_nitroExhaustActive;    // +0x9C
    bool8_t      m_isAirborne;            // +0x9D
    bool8_t      m_isUpsideDown;          // +0x9E
    uint8_t      m_tickCounter;           // +0x9F

    AbilityPhysicsSnapshot();
    __declspec(noinline) void Reset();
};

struct NitroAbilitySettings {
    float m_nitroThrust;           // +0x00 (NitroAbility +0x08)
    float m_topSpeedIncrement;     // +0x04 (NitroAbility +0x0C)
    float m_heatUpTime;            // +0x08 (NitroAbility +0x10)
    float m_attackTime;            // +0x0C (NitroAbility +0x14)
    float m_decayTime;             // +0x10 (NitroAbility +0x18)
    float m_releaseTime;           // +0x14 (NitroAbility +0x1C)
    float m_coolDownTime;          // +0x18 (NitroAbility +0x20)
    float m_nitroTemperature;      // +0x1C (NitroAbility +0x24)
    float m_pressureMax;           // +0x20 (NitroAbility +0x28)
    float m_cameraDistanceMax;     // +0x24 (NitroAbility +0x2C)
    float m_cameraDistanceSustain; // +0x28 (NitroAbility +0x30)
    float m_cameraFovMax;          // +0x2C (NitroAbility +0x34)
    float m_cameraShakeScale;      // +0x30 (NitroAbility +0x38)
    float m_field3C;               // +0x34 (NitroAbility +0x3C)
    float m_tractionTweak;         // +0x38 (NitroAbility +0x40)

    NitroAbilitySettings()
        : m_nitroThrust(0.0f)
        , m_topSpeedIncrement(0.0f)
        , m_heatUpTime(0.0f)
        , m_attackTime(0.0f)
        , m_decayTime(0.0f)
        , m_releaseTime(0.0f)
        , m_coolDownTime(0.0f)
        , m_nitroTemperature(0.0f)
        , m_pressureMax(0.0f)
        , m_cameraDistanceMax(0.0f)
        , m_cameraDistanceSustain(0.0f)
        , m_cameraFovMax(0.0f)
        , m_cameraShakeScale(0.0f)
        , m_field3C(1.0f)
        , m_tractionTweak(0.2f) {}
};

class NitroAbility {
public:
    virtual void vslot0() {} // Emits ??_7NitroAbility@@6B@ (0x00E2D864) with 0 unresolved externals

    bool8_t              m_isActive;           // +0x04
    uint8_t              m_pad_05[3];          // +0x05..+0x07
    NitroAbilitySettings m_settings;           // +0x08..+0x43
    void                *m_effectListener;     // +0x44
    int32_t              m_luaCallbackRef;     // +0x48
    bool8_t              m_isTriggered;        // +0x4C
    bool8_t              m_pendingStart;       // +0x4D
    bool8_t              m_pendingCancelApply; // +0x4E
    uint8_t              m_pad_4F;             // +0x4F
    int32_t              m_localPlayerId;      // +0x50
    float                m_activeDurationSec;  // +0x54

    NitroAbility();
};

class RamAbility {
public:
    void                  *m_vftable;                 // +0x00
    int32_t                m_ramState;                // +0x04
    uint8_t                m_pad_08[0x10];            // +0x08
    float                  m_effectParamA;            // +0x18
    float                  m_effectParamB;            // +0x1C
    uint8_t m_pad_020[0x2C];
    float m_minimumCharge;
    float m_maxRamChargeTime;
    float m_targetDamageScale;
    float m_extraSpeed;
    float m_ramTime;
    float m_damageScale;
    float m_speedCoefficient;
    float m_cameraMaxZoomOutDistance;
    float m_cameraShakeScale;
    float m_stabilityDamping;
    float m_minSpeedToTrigger;
    float m_parachuteTime;
    float m_allowedHopDistance;
    uint8_t m_pad_080[0x4];
    float m_chargeAcceleration;
    uint8_t m_pad_088[0x4];
    AbilityPhysicsSnapshot m_embeddedSnapshot;        // +0x8C..+0x12B (m_vehicle @ +0x124)
    float                  m_savedSoftness;           // +0x12C
    float                  m_savedTargetDamageScale;  // +0x130
    float                  m_savedPerformance;        // +0x134
    uint8_t                m_pad_138[0x08];           // +0x138..+0x13F
    int32_t                m_localPlayerId;           // +0x140
    bool8_t                m_isActive;                // +0x144
    bool8_t                m_hitTargetVehicle;        // +0x145
    uint8_t                m_pad_146[2];              // +0x146..+0x147

    float GetEffectParamA();
    float GetEffectParamB();
    int32_t GetState();
    void RestoreVehicleOverrides();
};

DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_minimumCharge) == 0x4C, ram_m_minimumCharge);
DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_maxRamChargeTime) == 0x50, ram_m_maxRamChargeTime);
DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_targetDamageScale) == 0x54, ram_m_targetDamageScale);
DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_extraSpeed) == 0x58, ram_m_extraSpeed);
DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_ramTime) == 0x5C, ram_m_ramTime);
DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_damageScale) == 0x60, ram_m_damageScale);
DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_speedCoefficient) == 0x64, ram_m_speedCoefficient);
DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_cameraMaxZoomOutDistance) == 0x68, ram_m_cameraMaxZoomOutDistance);
DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_cameraShakeScale) == 0x6C, ram_m_cameraShakeScale);
DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_stabilityDamping) == 0x70, ram_m_stabilityDamping);
DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_minSpeedToTrigger) == 0x74, ram_m_minSpeedToTrigger);
DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_parachuteTime) == 0x78, ram_m_parachuteTime);
DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_allowedHopDistance) == 0x7C, ram_m_allowedHopDistance);
DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_chargeAcceleration) == 0x84, ram_m_chargeAcceleration);

class PlayerAbilityController {
public:
    uint8_t                m_pad_00[0x10];     // +0x00..+0x0F
    NitroAbility           m_nitroAbility;     // +0x10..+0x67
    RamAbility             m_ramAbility;       // +0x68..+0x1AF
    AbilityPhysicsSnapshot m_physicsSnapshot;  // +0x1B0..+0x24F
    uint8_t                m_pad_250[0x18];    // +0x250
    bool8_t                m_isAttached;       // +0x268
    uint8_t                m_pad_269[3];

    bool8_t IsAttached();
};

class AbilityController {
public:
    uint8_t                 m_pad_00[0x48];           // +0x00..+0x47
    PlayerAbilityController m_abilityControllers[2];  // +0x48..+0x51F

    NitroAbility *GetNitroSettings(int32_t localId);
    PlayerAbilityController *GetAbilityController(int32_t localId);
    RamAbility *GetRamSettings(int32_t localId);
};

DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_effectParamA) == 0x18, ram_effect_a);
DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_effectParamB) == 0x1C, ram_effect_b);
DSF_LAYOUT_ASSERT(offsetof(PlayerAbilityController, m_isAttached) == 0x268, player_ability_attached);
DSF_LAYOUT_ASSERT(sizeof(AbilityPhysicsSnapshot) == 0xA0, abil_snapshot_size);
DSF_LAYOUT_ASSERT(offsetof(AbilityPhysicsSnapshot, m_impulseForce) == 0x40, abil_snap_force);
DSF_LAYOUT_ASSERT(offsetof(AbilityPhysicsSnapshot, m_signedForwardSpeed) == 0x80, abil_snap_speed);
DSF_LAYOUT_ASSERT(offsetof(AbilityPhysicsSnapshot, m_captureSimTime) == 0x94, abil_snap_time);
DSF_LAYOUT_ASSERT(offsetof(AbilityPhysicsSnapshot, m_vehicle) == 0x98, abil_snap_vehicle);
DSF_LAYOUT_ASSERT(offsetof(AbilityPhysicsSnapshot, m_tickCounter) == 0x9F, abil_snap_tick);

DSF_LAYOUT_ASSERT(sizeof(NitroAbilitySettings) == 0x3C, abil_nitro_settings_size);
DSF_LAYOUT_ASSERT(offsetof(NitroAbilitySettings, m_field3C) == 0x34, abil_nitro_settings_3c);
DSF_LAYOUT_ASSERT(offsetof(NitroAbilitySettings, m_tractionTweak) == 0x38, abil_nitro_settings_traction);
DSF_LAYOUT_ASSERT(sizeof(NitroAbility) == 0x58, abil_nitro_size);
DSF_LAYOUT_ASSERT(offsetof(NitroAbility, m_isActive) == 0x04, abil_nitro_active);
DSF_LAYOUT_ASSERT(offsetof(NitroAbility, m_settings) == 0x08, abil_nitro_settings);
DSF_LAYOUT_ASSERT(offsetof(NitroAbility, m_luaCallbackRef) == 0x48, abil_nitro_lua_cb);
DSF_LAYOUT_ASSERT(offsetof(NitroAbility, m_activeDurationSec) == 0x54, abil_nitro_dur);

DSF_LAYOUT_ASSERT(sizeof(RamAbility) == 0x148, abil_ram_size);
DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_embeddedSnapshot) == 0x8C, abil_ram_snap);
DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_savedSoftness) == 0x12C, abil_ram_softness);
DSF_LAYOUT_ASSERT(offsetof(RamAbility, m_savedTargetDamageScale) == 0x130, abil_ram_dmg_scale);

DSF_LAYOUT_ASSERT(sizeof(PlayerAbilityController) == 0x26C, abil_player_ctrl_size);
DSF_LAYOUT_ASSERT(offsetof(PlayerAbilityController, m_nitroAbility) == 0x10, abil_pc_nitro);
DSF_LAYOUT_ASSERT(offsetof(PlayerAbilityController, m_ramAbility) == 0x68, abil_pc_ram);
DSF_LAYOUT_ASSERT(offsetof(PlayerAbilityController, m_physicsSnapshot) == 0x1B0, abil_pc_snap);
DSF_LAYOUT_ASSERT(offsetof(AbilityController, m_abilityControllers) == 0x48, abil_ctrl_arr);

#endif // DSF_SPIKE_000F07DF_ABILITY_LEAVES_H
