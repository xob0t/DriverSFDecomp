#ifndef DSF_CITYLOCK_RADIUSCALLBACKENTRY_H
#define DSF_CITYLOCK_RADIUSCALLBACKENTRY_H

#include "common/dsf_base.h"

class GameVehicle;

struct RadiusTargetVehicle {
    GameVehicle *vehicle;
    bool8_t inside;
    int32_t remaining;
    bool8_t active;
};

struct RadiusTargetIter {
    RadiusTargetVehicle *ptr;
};

struct RadiusTargetArray {
    RadiusTargetVehicle targets[10];
    int32_t target_count;

    RadiusTargetIter Erase(RadiusTargetIter position);
    __forceinline void SetInside(GameVehicle *vehicle, bool8_t inside) {
        RadiusTargetVehicle *it = targets;
        RadiusTargetVehicle *end = it + target_count;
        if (it != end) {
            do {
                if (vehicle == it->vehicle) {
                    it->inside = inside;
                    it->remaining = 0;
                    return;
                }
                ++it;
            } while (it != end);
        }
    }
};

struct RadiusCallbackSpec {
    int32_t type;
    int32_t handle;
};

struct RadiusCallbackEntry {
    GameVehicle *center_vehicle;
    RadiusTargetArray targetArray;
    float radius_sq;
    int32_t callback_type;
    int32_t callback_handle;
    int32_t outside_timer_ticks;
    uint8_t update_countdown;
    bool8_t is_alive;

    void EvaluateTargets(bool8_t forceNotify);
    void ForceEvaluate();
    void Release();
    void SetAlive(bool8_t);
    void Tick();
    GameVehicle **GetAttachedVehicle(GameVehicle **out) const;
    RadiusCallbackSpec GetCallbackSpec() const;
    void SetRadius(float radius);
    void SetOutsideTimer(float seconds);
    bool8_t IsAlive() const;
    void SetTargetInsideState(GameVehicle *vehicle, bool8_t inside);
};

DSF_LAYOUT_ASSERT(sizeof(RadiusTargetVehicle) == 0x10, radius_target_vehicle_size);
DSF_LAYOUT_ASSERT(sizeof(RadiusTargetArray) == 0xA4, radius_target_array_size);
DSF_LAYOUT_ASSERT(sizeof(RadiusCallbackSpec) == 8, radius_callback_spec_size);
DSF_LAYOUT_ASSERT(offsetof(RadiusTargetVehicle, vehicle) == 0x0, RadiusTargetVehicle_vehicle);
DSF_LAYOUT_ASSERT(offsetof(RadiusTargetVehicle, inside) == 0x4, RadiusTargetVehicle_inside);
DSF_LAYOUT_ASSERT(offsetof(RadiusTargetVehicle, remaining) == 0x8, RadiusTargetVehicle_remaining);
DSF_LAYOUT_ASSERT(offsetof(RadiusTargetVehicle, active) == 0xC, RadiusTargetVehicle_active);
DSF_LAYOUT_ASSERT(offsetof(RadiusTargetArray, targets) == 0x0, RadiusTargetArray_targets);
DSF_LAYOUT_ASSERT(offsetof(RadiusTargetArray, target_count) == 0xA0, RadiusTargetArray_target_count);
DSF_LAYOUT_ASSERT(offsetof(RadiusCallbackEntry, center_vehicle) == 0x0, RadiusCallbackEntry_center_vehicle);
DSF_LAYOUT_ASSERT(offsetof(RadiusCallbackEntry, targetArray) == 0x4, RadiusCallbackEntry_targetArray);
DSF_LAYOUT_ASSERT(offsetof(RadiusCallbackEntry, radius_sq) == 0xA8, RadiusCallbackEntry_radius_sq);
DSF_LAYOUT_ASSERT(offsetof(RadiusCallbackEntry, callback_type) == 0xAC, RadiusCallbackEntry_callback_type);
DSF_LAYOUT_ASSERT(offsetof(RadiusCallbackEntry, callback_handle) == 0xB0, RadiusCallbackEntry_callback_handle);
DSF_LAYOUT_ASSERT(offsetof(RadiusCallbackEntry, outside_timer_ticks) == 0xB4, RadiusCallbackEntry_outside_timer_ticks);
DSF_LAYOUT_ASSERT(offsetof(RadiusCallbackEntry, update_countdown) == 0xB8, RadiusCallbackEntry_update_countdown);
DSF_LAYOUT_ASSERT(offsetof(RadiusCallbackEntry, is_alive) == 0xB9, RadiusCallbackEntry_is_alive);

DSF_LAYOUT_ASSERT(sizeof(RadiusTargetIter) == 4, radius_target_iter_size);

#endif
