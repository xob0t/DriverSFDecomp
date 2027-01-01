#ifndef DSF_CORE_INPUT_MANAGER_H
#define DSF_CORE_INPUT_MANAGER_H

#include "core/InputDevicesLeaves.h"

struct PadBindingInfo {
    uint32_t m_field00; // +0x00
    int32_t  m_userId;  // +0x04
};

struct InputDeviceSlot { int16_t type; int16_t index; };
DSF_LAYOUT_ASSERT(sizeof(InputDeviceSlot) == 4, input_slot_size);
DSF_LAYOUT_ASSERT(offsetof(InputDeviceSlot, index) == 2, input_slot_index);

class InputManager {
public:
    void UnacquireAllDevices(int32_t);
    void AcquireAllDevices(int32_t);

    void   **m_vftable;       // +0x000
    bool8_t  m_initialized;   // +0x004
    uint8_t  m_pad_005[0xB];
    DIKeyboard m_keyboard;
    DIMouse m_mouse;          // +0x318
    // Enumeration stops after one successful CreateDevice (0x00851447).
    DIJoystick m_diJoysticks[1]; // +0x348
    XInputPad m_xinputPads[1]; // +0x4B4
    uint8_t m_pad_628[0x1C];
    InputDeviceSlot m_deviceSlots[4]; // +0x644
    uint16_t m_diCount;       // +0x654
    uint16_t m_xiCount;       // +0x656

    bool FindNewlyPressedKeyboardKey(int32_t padIndex, uint32_t *outCode);
    bool FindNewlyPressedMouseButton(int32_t padIndex, uint32_t *outCode);
    bool HasXInputAxisMoved(int32_t padIndex, int32_t axis);
    bool HasDIAxisMoved(int32_t padIndex, int32_t axis);
    bool FindNewlyPressedXInputButton(int32_t padIndex, int32_t *outCode);
    bool FindNewlyPressedDIButton(int32_t padIndex, int32_t *outCode);
    void SetSyntheticKeyState(int32_t padIndex, uint32_t code, float value);
    bool GetPadBindingForUser(int32_t padIndex, PadBindingInfo *outInfo);
    uint16_t GetDeviceVendorId(int32_t deviceIndex);
    uint16_t GetDeviceProductId(int32_t deviceIndex);
    void ApplyDeadzonesFromProfile();
    bool HasDirectInput() const { return m_diCount > 0; }
    bool HasXInput() const { return m_xiCount > 0; }
};

DSF_LAYOUT_ASSERT(sizeof(PadBindingInfo) == 0x08, pad_binding_size);
DSF_LAYOUT_ASSERT(offsetof(InputManager, m_initialized) == 0x004, input_mgr_init);
DSF_LAYOUT_ASSERT(offsetof(InputManager, m_diJoysticks) == 0x348, input_mgr_di_joysticks);
DSF_LAYOUT_ASSERT(offsetof(InputManager, m_deviceSlots) == 0x644, input_mgr_device_slots);
DSF_LAYOUT_ASSERT(offsetof(InputManager, m_diCount) == 0x654, input_mgr_di);

DSF_LAYOUT_ASSERT(offsetof(InputManager, m_mouse) == 0x318, InputManager_m_mouse);
DSF_LAYOUT_ASSERT(offsetof(InputManager, m_keyboard) == 0x10, InputManager_m_keyboard);
DSF_LAYOUT_ASSERT(offsetof(InputManager, m_xinputPads) == 0x4B4, InputManager_m_xinputPads);

#endif
