#ifndef DSF_CAMERA_EFFECT_COLLISION_H
#define DSF_CAMERA_EFFECT_COLLISION_H

#include "common/dsf_base.h"
#include "camera/CameraSystemService.h"

class CameraEffectCollision {
public:
    int32_t skip_countdown;                     // +0x00
    int32_t high_freq_frames;                   // +0x04
    float last_hit_result[11];                  // +0x08
    float probe_radius;                         // +0x34
    float near_z_override_timer;                // +0x38

    CameraEffectCollision();
    void UpdateParams(const CameraEffectParams *params);
    void Resume(CameraEffectParams params);
    void Start(CameraEffectParams params, void *camera);
};

DSF_LAYOUT_ASSERT(offsetof(CameraEffectCollision, skip_countdown) == 0x00, CameraEffectCollision_skip_countdown);
DSF_LAYOUT_ASSERT(offsetof(CameraEffectCollision, high_freq_frames) == 0x04, CameraEffectCollision_high_freq_frames);
DSF_LAYOUT_ASSERT(offsetof(CameraEffectCollision, last_hit_result) == 0x08, CameraEffectCollision_last_hit_result);
DSF_LAYOUT_ASSERT(offsetof(CameraEffectCollision, probe_radius) == 0x34, CameraEffectCollision_probe_radius);
DSF_LAYOUT_ASSERT(offsetof(CameraEffectCollision, near_z_override_timer) == 0x38, CameraEffectCollision_near_z_override_timer);
DSF_LAYOUT_ASSERT(sizeof(CameraEffectCollision) == 0x3C, CameraEffectCollision_size);

#endif
