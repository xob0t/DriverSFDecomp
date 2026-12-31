#ifndef DSF_VEHICLE_POWERTRAIN_H
#define DSF_VEHICLE_POWERTRAIN_H

#include "common/dsf_base.h"

class VehiclePowertrain {
public:
    float maxTorque;
    float idleRpm;
    float redlineRpm;
    int32_t numForwardGears;
    float gearRatios[7];
    uint8_t m_pad_2c[0x18];
    float finalDriveRatio;
    float wheelRadiusScaled;
    uint8_t m_pad_4c[0x2c];
    float torqueCurveParams[3];
    uint8_t m_pad_84[8];
    bool8_t isInitialized;
    bool8_t clutchDisengaged;
    uint8_t m_pad_8e[2];
    float clutchEngagement;
    float engineRpm;
    int32_t currentGear;
    float drivetrainRpm;
    float throttleInput;
    bool8_t isReverseRequested;
    uint8_t m_pad_a5[3];
    float smoothedLoad;
    uint8_t m_pad_ac[0x0c];
    float wheelGroundSpeed;
    float engineAngularAccel;
    uint8_t m_pad_c0[4];
    bool8_t isShifting;
    uint8_t m_pad_c5[3];
    uint32_t lockFlags;

    VehiclePowertrain();
    ~VehiclePowertrain();
    void ResetState();
    void SetGearAndClutch(int gear, bool8_t clutch);
    float ComputeClutchSlipNorm() const;
    float GetEngineRpm() const;
    void SetEngineRpm(float rpm);
    float GetSmoothedLoad() const;
    float GetMinFirstGearSpeed() const;
    void SetSmoothedLoad(float load);
    float GetDrivetrainSpeed() const;
    float ComputeSpeedForGearAndRpm(int gear, float rpm) const;
    float GetEngineAngularAccel() const;
};

DSF_LAYOUT_ASSERT(sizeof(VehiclePowertrain) == 0xCC, vehicle_powertrain_size);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, maxTorque) == 0x0, pt_max_torque);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, idleRpm) == 0x4, pt_idle_rpm);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, redlineRpm) == 0x8, pt_redline_rpm);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, numForwardGears) == 0xC, pt_num_forward_gears);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, gearRatios) == 0x10, pt_gear_ratios);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, finalDriveRatio) == 0x44, pt_final_drive_ratio);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, wheelRadiusScaled) == 0x48, pt_wheel_radius_scaled);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, torqueCurveParams) == 0x78, pt_torque_curve_params);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, isInitialized) == 0x8C, pt_is_initialized);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, clutchDisengaged) == 0x8D, pt_clutch_disengaged);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, clutchEngagement) == 0x90, pt_clutch_engagement);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, engineRpm) == 0x94, pt_engine_rpm);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, currentGear) == 0x98, pt_current_gear);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, drivetrainRpm) == 0x9C, pt_drivetrain_rpm);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, throttleInput) == 0xA0, pt_throttle_input);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, isReverseRequested) == 0xA4, pt_is_reverse_requested);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, smoothedLoad) == 0xA8, pt_smoothed_load);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, wheelGroundSpeed) == 0xB8, pt_wheel_ground_speed);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, engineAngularAccel) == 0xBC, pt_engine_angular_accel);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, isShifting) == 0xC4, pt_is_shifting);
DSF_LAYOUT_ASSERT(offsetof(VehiclePowertrain, lockFlags) == 0xC8, pt_lock_flags);

#endif
