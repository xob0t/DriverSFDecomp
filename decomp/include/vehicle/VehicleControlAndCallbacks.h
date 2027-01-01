#ifndef DSF_VEHICLE_CONTROL_AND_CALLBACKS_H
#define DSF_VEHICLE_CONTROL_AND_CALLBACKS_H
#include "common/dsf_base.h"

// Exact record shape from types/include/PhysicsAndInput.h. Names reflect that
// record; proxy accessor names below reflect observed byte stores only.
struct VehicleControlInput {
    float throttle_minus_brake;
    float steering;
    float dual_pedal_overlap;
    float aux_axis;
    bool8_t handbrake_or_action_51;
    bool8_t digital_action_4e;
    bool8_t reserved_flags[5];
    uint8_t m_pad_17;
};

struct VehicleManualControlProxy {
    VehicleControlInput input;
    void SetThrottle(float value);
    void SetSteering(float value);
    void SetBrakeOrBurnout(float value);
    void SetHandbrake(bool8_t value);
    void SetActionFlag10(bool8_t value);
    void SetActionFlag12(bool8_t value);
    void CopyInput(const VehicleControlInput *value);
    VehicleControlInput *GetInputPtr();
};

struct VehicleDeletionCallbackNode {
    uint32_t callback_type;
    int32_t lua_ref;
    void *native_listener;
    VehicleDeletionCallbackNode *next, *prev;
    VehicleDeletionCallbackNode();
    void InitLuaRef(int32_t ref);
    void InitNativeListener(void *listener);
    void ReleaseLuaRef();
};

struct VehicleLightSlot {
    uint32_t flags;
    float current_intensity, pattern_timer;
    uint8_t light_type, pattern_index, color_index, pad;
    VehicleLightSlot();
    bool Break();
    void InitCapabilityFlags();
    void Configure(uint8_t lightType, uint8_t patternIndex, uint8_t colorIndex);
    void Reset();
};
DSF_LAYOUT_ASSERT(sizeof(VehicleControlInput) == 0x18, vehicle_control_input_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleControlInput, handbrake_or_action_51) == 0x10, vehicle_control_input_flag10);
DSF_LAYOUT_ASSERT(offsetof(VehicleControlInput, digital_action_4e) == 0x11, vehicle_control_input_flag11);
DSF_LAYOUT_ASSERT(offsetof(VehicleControlInput, reserved_flags) == 0x12, vehicle_control_input_flags12);
DSF_LAYOUT_ASSERT(offsetof(VehicleControlInput, m_pad_17) == 0x17, vehicle_control_input_tail);
DSF_LAYOUT_ASSERT(sizeof(VehicleManualControlProxy) == 0x18, vehicle_control_proxy_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleManualControlProxy, input) == 0, vehicle_control_proxy_input);
DSF_LAYOUT_ASSERT(sizeof(VehicleDeletionCallbackNode) == 0x14, vehicle_control_node_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeletionCallbackNode, prev) == 0x10, vehicle_control_node_prev);
DSF_LAYOUT_ASSERT(sizeof(VehicleLightSlot) == 0x10, vehicle_control_light_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleLightSlot, color_index) == 0x0e, vehicle_control_light_color);
#endif
