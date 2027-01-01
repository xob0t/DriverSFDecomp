#ifndef DSF_VEHICLE_DYNAMICS_SNAPSHOT_H
#define DSF_VEHICLE_DYNAMICS_SNAPSHOT_H

#include "common/dsf_base.h"
#include "common/Mat34f.h"

class VehicleDynamicsSnapshot {
public:
    VehicleDynamicsSnapshot();
    float GetSteerInput() const;
    float GetInitialSpeed() const;
    float GetEngineRpm() const;
    float GetSmoothedLoad() const;
    int32_t GetGearIndex() const;
    float GetThrottleInput() const;
    float GetBrakeInput() const;
    bool8_t GetHandbrakeFlag() const;
    bool8_t GetBoostStateFlag() const;
    bool8_t GetHornSirenInputFlag() const;

    Vec4f    m_position;         // +0x00 (valid_mask bit 0)
    Mat34f   m_rotation3x4;      // +0x10 (valid_mask bit 1)
    Vec4f    m_linearVelocity;   // +0x40 (valid_mask bit 2)
    Vec4f    m_angularVelocity;  // +0x50 (valid_mask bit 3)
    float    m_steerInput;       // +0x60 (valid_mask bit 4)
    float    m_initialSpeed;     // +0x64 (valid_mask bit 5)
    float    m_engineRpm;        // +0x68 (valid_mask bit 6)
    float    m_smoothedLoad;     // +0x6C (valid_mask bit 7)
    int32_t  m_gearIndex;        // +0x70 (valid_mask bit 8)
    float    m_throttleInput;    // +0x74 (valid_mask bit 9)
    float    m_brakeInput;       // +0x78 (valid_mask bit 10)
    bool8_t  m_handbrakeActive;  // +0x7C (valid_mask bit 11)
    bool8_t  m_boostStateActive; // +0x7D (valid_mask bit 12)
    bool8_t  m_hornSirenButton;  // +0x7E (valid_mask bit 13)
    uint8_t  m_pad_7F;           // +0x7F
    uint32_t m_validMask;        // +0x80

    Vec4f GetPosition() const;
    Mat34f *GetRotationMatrix(Mat34f *out) const;
    void SetPosition(const Vec4f *pos);           // 0x0086AEB0
    void SetRotationMatrix(const Mat34f *rot3x4); // 0x0086AEE0
    void SetLinearVelocity(const Vec4f *vel);     // 0x0086AF00
    void SetAngularVelocity(const Vec4f *angVel); // 0x0086AF30
    void SetSteerInput(float steer);              // 0x0086AF60
    void SetInitialSpeed(float speed);            // 0x0086AF80
    void SetEngineRpm(float rpm);                 // 0x0086AFA0
    void SetSmoothedLoad(float smoothedLoad);     // 0x0086AFC0
    void SetGearIndex(int32_t gear);              // 0x0086AFE0
    void SetThrottleInput(float throttle);        // 0x0086B000
    void SetBrakeInput(float brake);              // 0x0086B020
    void SetHandbrakeFlag(bool8_t active);        // 0x0086B040
    void SetBoostStateFlag(bool8_t active);       // 0x0086B060
    void SetHornSirenInputFlag(bool8_t active);   // 0x0086B080
    void SetRotationFromMat44(const Mat44f *mat); // 0x0086B1C0
};

DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_position) == 0x00, vds_position);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_rotation3x4) == 0x10, vds_rotation);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_linearVelocity) == 0x40, vds_lin_vel);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_angularVelocity) == 0x50, vds_ang_vel);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_steerInput) == 0x60, vds_steer);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_initialSpeed) == 0x64, vds_init_speed);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_engineRpm) == 0x68, vds_rpm);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_smoothedLoad) == 0x6C, vds_smoothed_load);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_gearIndex) == 0x70, vds_gear);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_throttleInput) == 0x74, vds_throttle);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_brakeInput) == 0x78, vds_brake);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_handbrakeActive) == 0x7C, vds_handbrake);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_boostStateActive) == 0x7D, vds_boost);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_hornSirenButton) == 0x7E, vds_horn);
DSF_LAYOUT_ASSERT(offsetof(VehicleDynamicsSnapshot, m_validMask) == 0x80, vds_valid_mask);
DSF_LAYOUT_ASSERT(sizeof(VehicleDynamicsSnapshot) == 0x84, vds_size);


#endif
