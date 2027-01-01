#ifndef DSF_VEHICLEDYNAMICSLEAVES_H
#define DSF_VEHICLEDYNAMICSLEAVES_H

#include "dsf_decomp.h"
#include "common/Vec4fInit.h"
#include "ai/AIMat44.h"
#include "vehicle/VehiclePowertrain.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

struct VehicleDynamicsSpec;
struct VehicleWheelSpec;

struct VehicleStepForces {
    float   m_powerScale;            // +0x00
    Vec4f   m_linearImpulse;         // +0x04..+0x13
    Vec4f   m_angularImpulse;        // +0x14..+0x23
    Vec4f   m_extraAccel;            // +0x24..+0x33
    Vec4f   m_wheelReactionForces[8];// +0x34..+0xB3
    float   m_quadrantLoadWeights[4];// +0xB4..+0xC3
    float   m_boostMultipliers[3];   // +0xC4..+0xCF
    float   m_brakePressures[2];     // +0xD0..+0xD7
    float   m_arbitratedPedals[2];   // +0xD8..+0xDF
};

struct PhysicsMaterialProperty {
    float    m_restitution;            // +0x00
    float    m_friction;               // +0x04
    float    m_auxScale;               // +0x08
    float    m_gripMultiplier;         // +0x0C
    uint32_t m_dustColorRgba;          // +0x10
    float    m_roughnessAmplitude;     // +0x14
    float    m_rollingResistanceScale; // +0x18
    float    m_softnessFactor;         // +0x1C
};

extern const PhysicsMaterialProperty g_PhysicsMaterialPropertyTable[128];

struct WheelInitDesc {
    Vec4f   m_mountPos;        // +0x00..+0x0F
    int32_t m_wheelSlotFlags;  // +0x10
    bool8_t m_isSteered;       // +0x14
    bool8_t m_isDriven;        // +0x15
    bool8_t m_hasHandbrake;    // +0x16
    uint8_t m_pad_17;          // +0x17
    float   m_restCompression; // +0x18

    WheelInitDesc();
};

class VehicleWheel {
public:
    float    m_rayHitFraction;            // +0x000
    float    m_field_004;                 // +0x004
    float    m_field_008;                 // +0x008
    Vec4f    m_rayStartWorld;             // +0x00C..+0x01B
    Vec4f    m_contactPointWorld;         // +0x01C..+0x02B
    Vec4f    m_contactNormalWorld;        // +0x02C..+0x03B
    int32_t  m_surfaceMaterialId;         // +0x03C
    void    *m_contactRigidBody;          // +0x040
    AIMat44  m_contactFrame;              // +0x044..+0x083
    Vec4f    m_contactOffset84;           // +0x084..+0x093
    float    m_field_094;                 // +0x094
    int32_t  m_field_098;                 // +0x098
    bool8_t  m_isOnMovingBody;            // +0x09C
    bool8_t  m_field_09D;                 // +0x09D
    uint8_t  m_pad_09E[0x02];             // +0x09E..+0x09F
    Vec4f    m_suspensionForce;           // +0x0A0..+0x0AF
    Vec4f    m_lateralTireForce;          // +0x0B0..+0x0BF
    Vec4f    m_longitudinalTireForce;     // +0x0C0..+0x0CF
    Vec4f    m_rollingResistanceForce;    // +0x0D0..+0x0DF
    float    m_prevSuspensionCompression; // +0x0E0
    float    m_suspensionCompression;     // +0x0E4
    Vec4f    m_localMountPos;             // +0x0E8..+0x0F7
    Vec4f    m_contactVelocity;           // +0x0F8..+0x107
    Vec4f    m_surfaceVelocity;           // +0x108..+0x117
    Vec4f    m_microSlipDisplacement;     // +0x118..+0x127
    float    m_groundLongitudinalSpeed;   // +0x128
    float    m_slipAngleRad;              // +0x12C
    float    m_field_130;                 // +0x130
    float    m_wheelSurfaceSpeed;         // +0x134
    float    m_longitudinalSlipRatio;     // +0x138
    float    m_field_13C;                 // +0x13C
    float    m_tireHeat;                  // +0x140
    float    m_field_144;                 // +0x144
    float    m_drivenReactionForce;       // +0x148
    float    m_maxSuspensionDrop;         // +0x14C
    void    *m_physicalWheelBody;         // +0x150
    float    m_field_154;                 // +0x154
    float    m_field_158;                 // +0x158
    bool8_t  m_isSteered;                 // +0x15C
    bool8_t  m_isDriven;                  // +0x15D
    bool8_t  m_hasHandbrake;              // +0x15E
    bool8_t  m_parkLocked;                // +0x15F
    uint32_t m_pad_160;                   // +0x160..+0x163

    void Init(const WheelInitDesc *desc);
    void ResetContactFrame();
    Vec4f GetNegatedLateralAxis() const;
    void SetTireHeat(float heat);
    Vec4f GetSuspensionForce() const;
    Vec4f GetLateralTireForce() const;
    Vec4f GetLongitudinalTireForce() const;
    Vec4f GetRollingResistanceForce() const;
    void ZeroStepForces();
    void ComputeForceLeverArm(Vec4f *outArm, const Mat44f *chassisWorld, const VehicleWheelSpec *spec) const;
    float GetSurfaceGripMultiplier() const;
    float GetSurfaceSoftnessFactor() const;
    float GetSurfaceRoughnessAmplitude() const;
    bool IsGroundedOnStaticSurface() const;
    void UpdateSuspensionCompressionFromRay(const Mat44f *chassisWorld);
    float EstimateLateralCorneringForce(const VehicleWheelSpec *spec) const;
    void UpdateStandaloneSpinAndHeat(float groundSpeed);
    void SolveRollingResistance(
        const VehicleWheelSpec *spec,
        const VehicleStepForces *stepForces,
        uint32_t wheelCount);
    int32_t GetSurfaceMaterialId() const;
    float GetGroundLongitudinalSpeed() const;
    void SetDrivenFlag(bool8_t driven);
    void SetSurfaceSpeed(float speed);
    void *GetContactFrame();
};

class VehicleDynamics {
public:
    Mat44f       m_cachedWorldMatrix;         // +0x0000..+0x003F
    Vec4f        m_cachedLinearVelocity;      // +0x0040..+0x004F
    Vec4f        m_cachedAngularVelocity;     // +0x0050..+0x005F
    Vec4f        m_cachedBodyProp60;          // +0x0060..+0x006F
    Vec4f        m_cachedInertiaDiag;         // +0x0070..+0x007F
    float        m_cachedMass;                // +0x0080
    float        m_frontBrakeBudget;          // +0x0084
    float        m_rearBrakeBudget;           // +0x0088
    uint8_t      m_pad_008C[0x1C];            // +0x008C..+0x00A7
    int32_t      m_boostState;                // +0x00A8
    float        m_boostIntensity;            // +0x00AC
    float        m_boostTimer;                // +0x00B0
    float        m_boostMeter;                // +0x00B4
    uint32_t     m_airborneStepCount;         // +0x00B8
    float        m_steerAngleScaled;          // +0x00BC
    float        m_throttleMinusBrake;        // +0x00C0
    float        m_dualPedalOverlap;          // +0x00C4
    float        m_throttleInput;             // +0x00C8
    float        m_brakeInput;                // +0x00CC
    bool8_t      m_handbrakeInput;            // +0x00D0
    bool8_t      m_parkLockActive;            // +0x00D1
    uint8_t      m_pad_00D2[2];
    float        m_effectiveDriveCmd;         // +0x00D4
    float        m_effectiveBrakeCmd;         // +0x00D8
    float        m_steeringInput;             // +0x00DC
    VehiclePowertrain m_powertrain;            // +0x00E0..+0x01AB
    VehicleWheel m_wheels[8];                 // +0x01AC..+0x0CCB
    uint8_t      m_pad_0CCC[0x20];            // +0x0CCC..+0x0CEB
    bool8_t      m_wheelBurstOrMissing[8];    // +0x0CEC..+0x0CF3
    bool8_t      m_wheelValidFlags[8];        // +0x0CF4..+0x0CFB
    int8_t       m_safeGroundPlaneCountdown;  // +0x0CFC
    uint8_t      m_pad_0CFD[0x03];            // +0x0CFD..+0x0CFF
    Vec4f        m_safeGroundNormal;          // +0x0D00..+0x0D0F
    Vec4f        m_safeGroundPoint;           // +0x0D10..+0x0D1F
    uint8_t      m_pad_0D20[0x14];            // +0x0D20..+0x0D33
    Vec4f        m_prevLinearVelocity;        // +0x0D34..+0x0D43
    Vec4f        m_worldAcceleration;         // +0x0D44..+0x0D53
    Vec4f        m_filteredLocalAcceleration; // +0x0D54..+0x0D63
    uint8_t      m_pad_0D64[0x14];            // +0x0D64..+0x0D77
    float        m_trailerMassRatio;          // +0x0D78
    uint8_t      m_wheelSkidMask;             // +0x0D7C
    uint8_t      m_pad_0D7D[0x03];            // +0x0D7D..+0x0D7F
    uint32_t     m_wheelCount;                // +0x0D80
    float        m_normalizedDamage;          // +0x0D84
    uint8_t      m_pad_0D88[0x28];
    uint32_t     m_wheelsInContactCount;     // +0x0DB0
    uint32_t     m_wheelsOnMovingBodyCount;            // +0x0DB4..+0x0DB7
    uint32_t     m_loadedWheelsCount;         // +0x0DB8
    uint8_t      m_pad_0DBC[0x4B4];           // +0x0DBC..+0x126F
    void        *m_vehicleSpec;               // +0x1270
    uint8_t      m_pad_1274[0xB8];
    void        *m_havokRigidBody;            // +0x132C
    int32_t      m_dynamicsSimState;          // +0x1330
    int32_t      m_savedSimState;             // +0x1334
    uint8_t      m_pad_1338[0x08];
    float        m_substepAccumDt;            // +0x1340
    bool8_t      m_flag1344;                  // +0x1344
    uint8_t      m_pad_1345[0x03];            // +0x1345..+0x1347
    Mat44f       m_prevWorldMatrix;           // +0x1348..+0x1387

    __declspec(noinline) uint32_t GetWheelsInContactCount() const;
    __declspec(noinline) uint32_t GetWheelsInContactCountThunk() const;
    Mat44f GetPrevWorldMatrix() const;
    void ResetAccelCache();
    void SetSafeGroundPlane(const Vec4f *normal, const Vec4f *point);
    bool GetSafeGroundPlane(Vec4f *outNormal, Vec4f *outPoint) const;
    void ClearTrailerMassRatio();
    void ClearWheelSkidBit(uint32_t wheelIdx, bool8_t clearFlag);
    Vec4f GetWorldAcceleration() const;
    Vec4f GetFilteredWorldAccel() const;
    void ResetBoostState();
    int32_t GetBoostStatus(float *outIntensity, float *outTimer, float *outMeter, int32_t *outState) const;
    float GetEffectiveThrottleDisplay() const;
    int32_t IsBrakingHardAtIdle() const;
    __declspec(noinline) uint32_t GetWheelCount() const;
    __declspec(noinline) VehicleWheel *GetWheelThunk(uint32_t wheelIdx);
    VehicleWheel *GetWheel(uint32_t wheelIdx);
    const VehicleWheel *GetWheelConst(uint32_t wheelIdx) const;
    float GetAverageActiveWheelSpeed() const;
    float GetDamagePowerScale() const;
    float GetForwardSpeed() const;
    void ApplyGravityOrAirborneAccel(const VehicleDynamicsSpec *spec, VehicleStepForces *stepForces) const;
    void SetSimState(int32_t state);
    void WakeFromSleep();
    float GetEngineRpm() const;
    const VehicleWheel *ForwardWheelConst(uint32_t wheelIdx) const;
    float ForwardSpeed() const;
    void *GetRigidBody() const;
    int32_t GetSimState() const;
    void *GetPowertrain();
    const void *GetPowertrainConst() const;
    float GetThrottleMinusBrake() const;
    float GetSteeringInput() const;
    float GetThrottleInput() const;
    float GetThrottleMinusBrakeConst() const;
    uint32_t GetWheelsOnMovingBodyCount() const;
    float GetSubstepInterpAlpha() const;
    int32_t GetCurrentGear() const;
    bool IsInReverseGear() const;
    float GetSteerAngleRadThunk() const;
    float GetSteerAngleRad() const;
    float GetSteerAngleScaled() const;
};

DSF_LAYOUT_ASSERT(sizeof(VehicleStepForces) == 0xE0, vsf_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleStepForces, m_linearImpulse) == 0x04, vsf_linImp);
DSF_LAYOUT_ASSERT(offsetof(VehicleStepForces, m_extraAccel) == 0x24, vsf_extraAccel);
DSF_LAYOUT_ASSERT(sizeof(PhysicsMaterialProperty) == 0x20, pmp_size);
DSF_LAYOUT_ASSERT(offsetof(PhysicsMaterialProperty, m_gripMultiplier) == 0x0C, pmp_grip);
DSF_LAYOUT_ASSERT(offsetof(PhysicsMaterialProperty, m_roughnessAmplitude) == 0x14, pmp_rough);
DSF_LAYOUT_ASSERT(offsetof(PhysicsMaterialProperty, m_rollingResistanceScale) == 0x18, pmp_roll);
DSF_LAYOUT_ASSERT(offsetof(PhysicsMaterialProperty, m_softnessFactor) == 0x1C, pmp_soft);
DSF_LAYOUT_ASSERT(sizeof(WheelInitDesc) == 0x1C, wid_size);
DSF_LAYOUT_ASSERT(offsetof(WheelInitDesc, m_restCompression) == 0x18, wid_rest);
DSF_LAYOUT_ASSERT(sizeof(VehicleWheel) == 0x164, vw_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_rayStartWorld) == 0x00C, vw_rayStart);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_contactPointWorld) == 0x01C, vw_contactPt);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_surfaceMaterialId) == 0x03C, vw_matId);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_contactFrame) == 0x044, vw_fwdAxis);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_contactFrame) + offsetof(AIMat44, row2) == 0x064, vw_upAxis);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_contactFrame) + offsetof(AIMat44, row3) == 0x074, vw_framePos);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_contactFrame) + offsetof(AIMat44, row1) == 0x054, vw_latAxis);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_contactOffset84) == 0x084, vw_off84);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_isOnMovingBody) == 0x09C, vw_moving);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_suspensionForce) == 0x0A0, vw_suspForce);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_rollingResistanceForce) == 0x0D0, vw_rollForce);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_suspensionCompression) == 0x0E4, vw_comp);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_contactVelocity) == 0x0F8, vw_contactVel);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_surfaceVelocity) == 0x108, vw_surfVel);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_microSlipDisplacement) == 0x118, vw_microSlip);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_groundLongitudinalSpeed) == 0x128, vw_groundSpd);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_wheelSurfaceSpeed) == 0x134, vw_surfSpd);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_tireHeat) == 0x140, vw_heat);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_maxSuspensionDrop) == 0x14C, vw_maxDrop);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_isDriven) == 0x15D, vw_driven);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheel, m_field_158) == 0x158, vw_f158);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_cachedLinearVelocity) == 0x0040, vd_linVel);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_frontBrakeBudget) == 0x0084, vd_frontBrake);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_boostState) == 0x00A8, vd_boostState);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_boostIntensity) == 0x00AC, vd_boostIntensity);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_boostTimer) == 0x00B0, vd_boostTimer);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_boostMeter) == 0x00B4, vd_boostMeter);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_throttleMinusBrake) == 0x00C0, vd_throtBrake);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_dualPedalOverlap) == 0x00C4, vd_dualPedal);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_throttleInput) == 0x00C8, vd_throttleIn);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_wheels) == 0x01AC, vd_wheels);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_wheelValidFlags) == 0x0CF4, vd_wheelValid);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_safeGroundPlaneCountdown) == 0x0CFC, vd_safeCnt);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_safeGroundNormal) == 0x0D00, vd_safeNorm);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_safeGroundPoint) == 0x0D10, vd_safePt);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_prevLinearVelocity) == 0x0D34, vd_prevVel);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_worldAcceleration) == 0x0D44, vd_worldAcc);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_filteredLocalAcceleration) == 0x0D54, vd_localAcc);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_trailerMassRatio) == 0x0D78, vd_trailerRatio);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_wheelSkidMask) == 0x0D7C, vd_skidMask);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_wheelCount) == 0x0D80, vd_wheelCount);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_normalizedDamage) == 0x0D84, vd_damage);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_wheelsInContactCount) == 0x0DB0, vd_contact_count);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_loadedWheelsCount) == 0x0DB8, vd_loadedWheels);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_vehicleSpec) == 0x1270, vd_spec);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_flag1344) == 0x1344, vd_flag1344);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_prevWorldMatrix) == 0x1348, vd_prevMat);

DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_dynamicsSimState) == 0x1330, vd_m_dynamicsSimState);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_savedSimState) == 0x1334, vd_savedSimState);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_havokRigidBody) == 0x132C, vd_m_havokRigidBody);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_wheelsOnMovingBodyCount) == 0xDB4, vd_m_wheelsOnMovingBodyCount);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_powertrain) == 0xE0, vd_m_powertrain);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_steeringInput) == 0xDC, vd_m_steeringInput);

struct VehicleSpecWheelMask {
    uint8_t pad00[0x4937];
    bool8_t present[8];
};

DSF_LAYOUT_ASSERT(offsetof(VehicleSpecWheelMask, present) == 0x4937, vehicle_spec_present);

DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_substepAccumDt) == 0x1340, VehicleDynamics_m_substepAccumDt);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamics, m_steerAngleScaled) == 0xBC, VehicleDynamics_m_steerAngleScaled);

#endif // DSF_VEHICLEDYNAMICSLEAVES_H
