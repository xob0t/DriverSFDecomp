#ifndef DSF_VEHICLERENDERAI_MATH_LEAVES_H
#define DSF_VEHICLERENDERAI_MATH_LEAVES_H

#include "dsf_decomp.h"
#include "ai/AIVec4.h"
#include "common/Vec4fInit.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

struct VehicleVfxConfig {
    float m_param_00; // +0x00
    float m_param_04; // +0x04
    float m_param_08; // +0x08
    float m_param_0C; // +0x0C
    float m_param_10; // +0x10
    float m_param_14; // +0x14
    float m_param_18; // +0x18
    float m_param_1C; // +0x1C
    float m_param_20; // +0x20
    float m_param_24; // +0x24
    float m_param_28; // +0x28
    float m_param_2C; // +0x2C
    float m_param_30; // +0x30
    float m_param_34; // +0x34
    float m_param_38; // +0x38
    float m_param_3C; // +0x3C
    float m_param_40; // +0x40
    float m_param_44; // +0x44
    float m_param_48; // +0x48
    float m_param_4C; // +0x4C
    float m_param_50; // +0x50

    void InitDefaults();
};

float __cdecl Math_LerpClamped(float a, float b, float t);

DSF_LAYOUT_ASSERT(sizeof(VehicleVfxConfig) == 0x54, VehicleVfxConfig_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleVfxConfig, m_param_50) == 0x50, VehicleVfxConfig_param_50);

class AIVehicleDynamicsModel {
public:
    uint8_t m_pad_00[0xB0];       // +0x00..+0xAF
    bool8_t m_useConstantForce;   // +0xB0
    uint8_t m_pad_B1[0x07];       // +0xB1..+0xB7
    float   m_speedOffset;        // +0xB8
    float   m_invSpeedRange;      // +0xBC
    float   m_forceTable[64];     // +0xC0..+0x1BF

    float LookupDriveForce(float speed) const;
};

// Base rollout state (0x84 bytes) embedded at +0x00 of AIVehicleSimState (sizeof == 0x9C)
struct AIVehicleSimStateBase {
    Vec4f   m_orientationQuat;  // +0x00..+0x0F
    Vec4f   m_vecs[4];          // +0x10..+0x4F
    uint8_t m_pad_50[0x20];     // +0x50..+0x6F
    float   m_throttle;         // +0x70
    float   m_brake;            // +0x74
    float   m_steer;            // +0x78
    float   m_gripScale;        // +0x7C
    float   m_handbrake;        // +0x80

    AIVehicleSimStateBase();
};

struct VehicleRenderPanelDesc {
    uint8_t m_pad_00[0x1E];  // +0x00..+0x1D
    int16_t m_panelIndex;    // +0x1E
    uint8_t m_pad_20[0x07];  // +0x20..+0x26
    int8_t  m_detachedSlot;  // +0x27
};

struct VehiclePanelDamageSlot {
    float   m_prevPrimary0;   // +0x00
    float   m_prevPrimary1;   // +0x04
    float   m_currPrimary0;   // +0x08
    float   m_currPrimary1;   // +0x0C
    float   m_secondary0;     // +0x10
    float   m_secondary1;     // +0x14
    uint8_t m_damageStage;    // +0x18
    uint8_t m_pad_19[0x03];   // +0x19..+0x1B
};

struct VehicleDynamicsSpecFloat {
    float value;
};

static __forceinline float operator*(VehicleDynamicsSpecFloat lhs, VehicleDynamicsSpecFloat rhs) {
    return lhs.value * rhs.value;
}

struct VehicleDynamicsSpec {
    uint8_t m_pad_0000[0x2960];                // +0x0000..+0x295F
    VehicleDynamicsSpecFloat m_mass;           // +0x2960
    uint8_t m_pad_2964[0x22C];                 // +0x2964..+0x2B8F
    VehicleDynamicsSpecFloat m_groundGravity;  // +0x2B90
    VehicleDynamicsSpecFloat m_airGravity;     // +0x2B94
    uint8_t m_pad_2B98[0xD8];                  // +0x2B98..+0x2C6F
    VehicleDynamicsSpecFloat m_massFactorA;    // +0x2C70
    uint8_t m_pad_2C74[0x22C];                 // +0x2C74..+0x2E9F
    VehicleDynamicsSpecFloat m_massFactorB;    // +0x2EA0
    uint8_t m_pad_2EA4[0x64];                  // +0x2EA4..+0x2F07
    VehicleDynamicsSpecFloat m_pedalOverlapTh; // +0x2F08
    uint8_t m_pad_2F0C[0x318];                 // +0x2F0C..+0x3223
    VehicleDynamicsSpecFloat m_brakeIdleA;     // +0x3224
    VehicleDynamicsSpecFloat m_brakeIdleB;     // +0x3228
    uint8_t m_pad_322C[0x324];                 // +0x322C..+0x354F
    VehicleDynamicsSpecFloat m_trailerRatioK;  // +0x3550

    __forceinline VehicleDynamicsSpecFloat GetMass() const { return m_mass; }
    __forceinline VehicleDynamicsSpecFloat GetGroundGravity() const { return m_groundGravity; }
    __forceinline VehicleDynamicsSpecFloat GetAirGravity() const { return m_airGravity; }
    __forceinline VehicleDynamicsSpecFloat GetMassFactorA() const { return m_massFactorA; }
    __forceinline VehicleDynamicsSpecFloat GetMassFactorB() const { return m_massFactorB; }
    __forceinline VehicleDynamicsSpecFloat GetPedalOverlapThreshold() const { return m_pedalOverlapTh; }
    __forceinline VehicleDynamicsSpecFloat GetBrakeIdleA() const { return m_brakeIdleA; }
    __forceinline VehicleDynamicsSpecFloat GetBrakeIdleB() const { return m_brakeIdleB; }
    __forceinline VehicleDynamicsSpecFloat GetTrailerRatioScale() const { return m_trailerRatioK; }
};

struct VehicleWheelSpecFloat {
    float value;
};

struct VehicleWheelSpec {
    uint8_t               m_pad_0000[0x2970];    // +0x0000..+0x296F
    VehicleWheelSpecFloat m_leverArmDropLimit;   // +0x2970
    uint8_t               m_pad_2974[0x20];      // +0x2974..+0x2993
    VehicleWheelSpecFloat m_rollingDragCoeff;    // +0x2994
    uint8_t               m_pad_2998[0x584];     // +0x2998..+0x2F1B
    VehicleWheelSpecFloat m_corneringStiffness;  // +0x2F1C
    VehicleWheelSpecFloat m_maxLateralForce;     // +0x2F20
    uint8_t               m_pad_2F24[0x1C];      // +0x2F24..+0x2F3F
    VehicleWheelSpecFloat m_peakSlipScale;       // +0x2F40
    VehicleWheelSpecFloat m_peakSlipBase;        // +0x2F44
    VehicleWheelSpecFloat m_peakSlipGain;        // +0x2F48

    __forceinline VehicleWheelSpecFloat GetLeverArmDropLimit() const { return m_leverArmDropLimit; }
    __forceinline VehicleWheelSpecFloat GetRollingDragCoeff() const { return m_rollingDragCoeff; }
    __forceinline VehicleWheelSpecFloat GetCorneringStiffness() const { return m_corneringStiffness; }
    __forceinline VehicleWheelSpecFloat GetMaxLateralForce() const { return m_maxLateralForce; }
    __forceinline VehicleWheelSpecFloat GetPeakSlipScale() const { return m_peakSlipScale; }
    __forceinline VehicleWheelSpecFloat GetPeakSlipBase() const { return m_peakSlipBase; }
    __forceinline VehicleWheelSpecFloat GetPeakSlipGain() const { return m_peakSlipGain; }
};

float __cdecl VehicleRender_ComputeWheelSpinBlur(float wheelAngularVel);

Vec4f __cdecl FastMath_RsqrtVec4(const Vec4f *inVec);

void __cdecl VehicleRender_PackPanelDamageVec4(
    const VehicleRenderPanelDesc *partDesc,
    AIVec4 *outVec4,
    float interpT,
    bool8_t detachedFlag,
    const VehiclePanelDamageSlot *damageSlot);

DSF_LAYOUT_ASSERT(offsetof(AIVehicleDynamicsModel, m_useConstantForce) == 0xB0, aivdm_const);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleDynamicsModel, m_speedOffset) == 0xB8, aivdm_offset);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleDynamicsModel, m_invSpeedRange) == 0xBC, aivdm_invrange);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleDynamicsModel, m_forceTable) == 0xC0, aivdm_table);
DSF_LAYOUT_ASSERT(sizeof(AIVehicleSimStateBase) == 0x84, aivss_size);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleSimStateBase, m_throttle) == 0x70, aivss_throttle);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleSimStateBase, m_gripScale) == 0x7C, aivss_grip);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleSimStateBase, m_handbrake) == 0x80, aivss_handbrake);
DSF_LAYOUT_ASSERT(offsetof(VehicleRenderPanelDesc, m_panelIndex) == 0x1E, vrpd_panelIndex);
DSF_LAYOUT_ASSERT(offsetof(VehicleRenderPanelDesc, m_detachedSlot) == 0x27, vrpd_detachedSlot);
DSF_LAYOUT_ASSERT(sizeof(VehiclePanelDamageSlot) == 0x1C, vpds_size);
DSF_LAYOUT_ASSERT(offsetof(VehiclePanelDamageSlot, m_damageStage) == 0x18, vpds_stage);
DSF_LAYOUT_ASSERT(sizeof(VehicleDynamicsSpecFloat) == 0x04, vdsf_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSpec, m_mass) == 0x2960, vds_mass);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSpec, m_groundGravity) == 0x2B90, vds_groundGrav);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSpec, m_airGravity) == 0x2B94, vds_airGrav);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSpec, m_massFactorA) == 0x2C70, vds_massFactorA);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSpec, m_massFactorB) == 0x2EA0, vds_massFactorB);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSpec, m_pedalOverlapTh) == 0x2F08, vds_pedalOverlap);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSpec, m_brakeIdleA) == 0x3224, vds_brakeIdleA);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSpec, m_brakeIdleB) == 0x3228, vds_brakeIdleB);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSpec, m_trailerRatioK) == 0x3550, vds_trailerRatioK);
DSF_LAYOUT_ASSERT(sizeof(VehicleWheelSpecFloat) == 0x04, vwsf_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheelSpec, m_leverArmDropLimit) == 0x2970, vws_dropLimit);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheelSpec, m_rollingDragCoeff) == 0x2994, vws_rollDrag);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheelSpec, m_corneringStiffness) == 0x2F1C, vws_stiff);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheelSpec, m_maxLateralForce) == 0x2F20, vws_maxLat);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheelSpec, m_peakSlipScale) == 0x2F40, vws_peakScale);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheelSpec, m_peakSlipBase) == 0x2F44, vws_peakBase);
DSF_LAYOUT_ASSERT(offsetof(VehicleWheelSpec, m_peakSlipGain) == 0x2F48, vws_peakGain);

#endif // DSF_VEHICLERENDERAI_MATH_LEAVES_H
