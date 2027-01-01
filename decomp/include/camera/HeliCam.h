#ifndef DSF_CAMERA_HELICAM_H
#define DSF_CAMERA_HELICAM_H

#include "common/dsf_base.h"

class HeliCam {
public:
    uint8_t pad0000[0x2898];
    float scan_rate_per_tick;
    uint8_t pad289C[4];
    uint32_t in_vehicle_ticks;
    uint32_t max_time_in_vehicle_ticks;
    uint8_t pad28A8[4];
    uint32_t max_time_before_losing_vehicle_ticks;
    uint8_t pad28B0[0x0C];
    int32_t state;
    float cursor_friction;
    float cursor_accel_scale;
    float cursor_max_step;
    Vec4f cursor_accel;
    Vec4f cursor_vel;
    Vec4f cursor_screen_pos;
    uint8_t pad28FC[4];
    bool8_t in_vehicle_timer_paused;
    uint8_t pad2901[4];
    bool8_t scan_locked_out;

    void SoundStarted();
    void SoundStopped();
    void BlockScan(bool8_t locked);
    void TickInVehicleTimer();
    void ResetCursorState();
    void SetScanSpeed(float value);
    void SetCursorAcceleration(float value);
    void SetCursorFriction(float value);
    void SetCursorMaxVelocity(float value);
    void DisableUserControl();

    void SetMaxTimeInVehicle(float seconds);
    void SetMaxTimeBeforeLosingVehicle(float seconds);
};

DSF_LAYOUT_ASSERT(offsetof(HeliCam, max_time_in_vehicle_ticks) == 0x28A4, heli_time_in_vehicle);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, max_time_before_losing_vehicle_ticks) == 0x28AC, heli_time_to_loss);

DSF_LAYOUT_ASSERT(offsetof(HeliCam, scan_rate_per_tick) == 0x2898, HeliCam_scan_rate_per_tick);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, state) == 0x28BC, HeliCam_state);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, cursor_friction) == 0x28C0, HeliCam_cursor_friction);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, cursor_accel_scale) == 0x28C4, HeliCam_cursor_accel_scale);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, cursor_max_step) == 0x28C8, HeliCam_cursor_max_step);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, in_vehicle_timer_paused) == 0x2900, HeliCam_in_vehicle_timer_paused);

DSF_LAYOUT_ASSERT(offsetof(HeliCam, in_vehicle_ticks) == 0x28A0, HeliCam_in_vehicle_ticks);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, cursor_accel) == 0x28CC, HeliCam_cursor_accel);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, cursor_vel) == 0x28DC, HeliCam_cursor_vel);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, cursor_screen_pos) == 0x28EC, HeliCam_cursor_screen_pos);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, scan_locked_out) == 0x2905, HeliCam_scan_locked_out);

#endif
