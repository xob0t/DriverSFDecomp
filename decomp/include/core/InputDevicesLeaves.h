#ifndef DSF_CORE_INPUT_DEVICES_LEAVES_H
#define DSF_CORE_INPUT_DEVICES_LEAVES_H

#include "common/dsf_base.h"
#include <stddef.h>
#include <math.h>

#pragma intrinsic(fabs)

struct IDirectInputDevice8A;

// Only the two device focus slots are used here.
struct DirectInputDeviceFocusVtable {
    void *m_beforeRelease[2];
    uint32_t (__stdcall *Release)(IDirectInputDevice8A *);
    void *m_beforeAcquire[4];
    int32_t (__stdcall *Acquire)(IDirectInputDevice8A *);
    int32_t (__stdcall *Unacquire)(IDirectInputDevice8A *);
};

struct IDirectInputDevice8A {
    DirectInputDeviceFocusVtable *lpVtbl;
};

DSF_LAYOUT_ASSERT(offsetof(DirectInputDeviceFocusVtable, Release) == 0x08, di_release);
DSF_LAYOUT_ASSERT(offsetof(DirectInputDeviceFocusVtable, Acquire) == 0x1C, di_acquire);
DSF_LAYOUT_ASSERT(offsetof(DirectInputDeviceFocusVtable, Unacquire) == 0x20, di_unacquire);
DSF_LAYOUT_ASSERT(offsetof(IDirectInputDevice8A, lpVtbl) == 0, di_device_vtable);

#ifndef GUID_DEFINED
#define GUID_DEFINED
typedef struct _GUID {
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t  Data4[8];
} GUID;
#endif

struct XINPUT_CAPABILITIES {
    uint8_t m_raw[20];
};

struct XINPUT_STATE {
    uint8_t m_raw[16];
};

DSF_LAYOUT_ASSERT(sizeof(GUID) == 0x10, GUID_size);
DSF_LAYOUT_ASSERT(sizeof(XINPUT_CAPABILITIES) == 0x14, XINPUT_CAPABILITIES_size);
DSF_LAYOUT_ASSERT(sizeof(XINPUT_STATE) == 0x10, XINPUT_STATE_size);

class DIJoystick {
public:
    __declspec(noinline) void Unacquire();
    __declspec(noinline) void Acquire();

    uint32_t              m_deviceIndex;      // +0x0000
    IDirectInputDevice8A *m_diDevice;         // +0x0004
    uint8_t               m_ffbEffectMap[32]; // +0x0008
    wchar_t               m_productName[64];  // +0x0028
    bool8_t               m_isConnected;      // +0x00A8
    uint8_t               m_padA9[3];         // +0x00A9
    float                 m_currAxes[8];      // +0x00AC
    float                 m_prevAxes[8];      // +0x00CC
    uint8_t               m_currButtons[48];  // +0x00EC
    uint8_t               m_prevButtons[48];  // +0x011C
    int32_t               m_defaultDeadzone;  // +0x014C
    GUID                  m_productGuid;      // +0x0150
    uint16_t              m_vendorId;         // +0x0160
    uint16_t              m_productId;        // +0x0162
    uint32_t              m_pedalAxisMode;    // +0x0164
    bool8_t               m_hasForceFeedback; // +0x0168
    uint8_t               m_pad169[3];        // +0x0169

    __declspec(noinline) uint16_t GetVendorId() const;
    __declspec(noinline) uint16_t GetProductId() const;
    float GetAxisValue(int32_t axisIdx) const;
    bool FindNewlyPressedButton(int32_t *outCode) const;
    float GetButtonValue(uint32_t buttonCode) const;
    bool FindMovedAxis(uint32_t *outAxis, uint8_t *outPositive) const;
    int32_t HasAxisChanged(int32_t axisIdx) const;
    bool8_t IsButtonDown(uint32_t code) const;
    bool8_t WasButtonDown(uint32_t code) const;
    void Release();
};

DSF_LAYOUT_ASSERT(offsetof(DIJoystick, m_productName) == 0x28, DIJoystick_productName);
DSF_LAYOUT_ASSERT(offsetof(DIJoystick, m_currAxes) == 0xAC, DIJoystick_currAxes);
DSF_LAYOUT_ASSERT(offsetof(DIJoystick, m_prevAxes) == 0xCC, DIJoystick_prevAxes);
DSF_LAYOUT_ASSERT(offsetof(DIJoystick, m_currButtons) == 0xEC, DIJoystick_currButtons);
DSF_LAYOUT_ASSERT(offsetof(DIJoystick, m_prevButtons) == 0x11C, DIJoystick_prevButtons);
DSF_LAYOUT_ASSERT(offsetof(DIJoystick, m_defaultDeadzone) == 0x14C, DIJoystick_defaultDeadzone);
DSF_LAYOUT_ASSERT(offsetof(DIJoystick, m_productGuid) == 0x150, DIJoystick_productGuid);
DSF_LAYOUT_ASSERT(offsetof(DIJoystick, m_hasForceFeedback) == 0x168, DIJoystick_hasForceFeedback);
DSF_LAYOUT_ASSERT(offsetof(DIJoystick, m_vendorId) == 0x160, DIJoystick_vendor);
DSF_LAYOUT_ASSERT(offsetof(DIJoystick, m_productId) == 0x162, DIJoystick_product);
DSF_LAYOUT_ASSERT(sizeof(DIJoystick) == 0x16C, DIJoystick_size);

class XInputPad {
public:
    XINPUT_CAPABILITIES m_capabilities;          // +0x0000
    XINPUT_STATE        m_state;                 // +0x0014
    uint32_t            m_userIndex;             // +0x0024
    uint32_t            m_lastError;             // +0x0028
    wchar_t             m_deviceName[64];        // +0x002C
    uint32_t            m_controllerType;        // +0x00AC
    uint32_t            m_padB0;                 // +0x00B0
    float               m_buttonValues[19];      // +0x00B4
    float               m_thumbAxes[4];          // +0x0100
    uint16_t            m_prevWButtons;          // +0x0110
    uint16_t            m_newlyPressedWButtons;  // +0x0112
    bool8_t             m_prevButtons[19];       // +0x0114
    bool8_t             m_currButtons[19];       // +0x0127
    uint8_t             m_pad13A[2];             // +0x013A
    uint32_t            m_xinputButtonMasks[14]; // +0x013C

    bool FindNewlyPressedButton(int32_t *outCode) const;
    float ApplyThumbstickDeadzone20(float rawAxis) const;
    float ApplyThumbstickDeadzone40(float rawAxis) const;
    bool FindMovedAxis(int32_t *outAxis, uint8_t *outPositive) const;
    int32_t IsAxisMoved(int32_t axisCode) const;
    bool8_t IsButtonDown(int32_t buttonCode) const;
    bool WasButtonDown(int32_t buttonCode) const;
    float GetButtonValue(int32_t buttonCode) const;
    float GetAxisValue(int32_t axis) const;
};

DSF_LAYOUT_ASSERT(offsetof(XInputPad, m_state) == 0x14, XInputPad_state);
DSF_LAYOUT_ASSERT(offsetof(XInputPad, m_deviceName) == 0x2C, XInputPad_deviceName);
DSF_LAYOUT_ASSERT(offsetof(XInputPad, m_controllerType) == 0xAC, XInputPad_controllerType);
DSF_LAYOUT_ASSERT(offsetof(XInputPad, m_buttonValues) == 0xB4, XInputPad_buttonValues);
DSF_LAYOUT_ASSERT(offsetof(XInputPad, m_thumbAxes) == 0x100, XInputPad_thumbAxes);
DSF_LAYOUT_ASSERT(offsetof(XInputPad, m_prevButtons) == 0x114, XInputPad_prevButtons);
DSF_LAYOUT_ASSERT(offsetof(XInputPad, m_currButtons) == 0x127, XInputPad_currButtons);
DSF_LAYOUT_ASSERT(offsetof(XInputPad, m_xinputButtonMasks) == 0x13C, XInputPad_buttonMasks);
DSF_LAYOUT_ASSERT(sizeof(XInputPad) == 0x174, XInputPad_size);

class DIKeyboard {
public:
    __declspec(noinline) void Unacquire();
    __declspec(noinline) void Acquire();

    bool8_t               m_isConnected;            // +0x0000
    bool8_t               m_capsLockToggle;         // +0x0001
    bool8_t               m_syntheticOverrideDirty; // +0x0002
    uint8_t               m_pad03;                  // +0x0003
    IDirectInputDevice8A *m_diDevice;               // +0x0004
    uint8_t               m_currKeys[256];          // +0x0008
    uint8_t               m_prevKeys[256];          // +0x0108
    uint8_t               m_hardwareKeys[256];      // +0x0208

    __forceinline bool IsKeyDownInline(uint8_t dikCode) const {
        return (m_currKeys[dikCode] & 0x80) != 0;
    }
    __forceinline bool WasKeyDownInline(uint8_t dikCode) const {
        return (m_prevKeys[dikCode] & 0x80) != 0;
    }

    float GetKeyValue(uint8_t dikCode) const;
    __declspec(noinline) uint8_t *SetSyntheticKeyState(uint8_t dikCode, float value);
    bool FindNewlyPressedKey(uint32_t *outDikCode) const;
    uint8_t IsKeyDown(uint8_t key) const;
    uint8_t WasKeyDown(uint8_t key) const;
    void Release();
};

DSF_LAYOUT_ASSERT(offsetof(DIKeyboard, m_syntheticOverrideDirty) == 0x02, DIKeyboard_dirty);
DSF_LAYOUT_ASSERT(offsetof(DIKeyboard, m_diDevice) == 0x04, DIKeyboard_diDevice);
DSF_LAYOUT_ASSERT(offsetof(DIKeyboard, m_currKeys) == 0x08, DIKeyboard_currKeys);
DSF_LAYOUT_ASSERT(offsetof(DIKeyboard, m_prevKeys) == 0x108, DIKeyboard_prevKeys);
DSF_LAYOUT_ASSERT(offsetof(DIKeyboard, m_hardwareKeys) == 0x208, DIKeyboard_hardwareKeys);
DSF_LAYOUT_ASSERT(sizeof(DIKeyboard) == 0x308, DIKeyboard_size);

class DIMouse {
public:
    __declspec(noinline) void Unacquire();
    __declspec(noinline) void Acquire();

    bool8_t               m_isConnected;     // +0x0000
    uint8_t               m_pad01[3];        // +0x0001
    IDirectInputDevice8A *m_diDevice;        // +0x0004
    int32_t               m_currDeltaXYZ[3]; // +0x0008
    uint8_t               m_currButtons[8];  // +0x0014
    int32_t               m_prevDeltaXYZ[3]; // +0x001C
    uint8_t               m_prevButtons[8];  // +0x0028

    uint8_t IsButtonDown(int32_t buttonCode) const;
    uint8_t WasButtonDown(int32_t buttonCode) const;
    float GetButtonValue(int32_t buttonCode) const;
    float GetAxisValue(int32_t axisCode) const;
    bool FindNewlyPressedButton(uint32_t *outCode) const;
    DIMouse();
    void Release();
};

DSF_LAYOUT_ASSERT(offsetof(DIMouse, m_diDevice) == 0x04, DIMouse_diDevice);
DSF_LAYOUT_ASSERT(offsetof(DIMouse, m_currDeltaXYZ) == 0x08, DIMouse_currDeltaXYZ);
DSF_LAYOUT_ASSERT(offsetof(DIMouse, m_currButtons) == 0x14, DIMouse_currButtons);
DSF_LAYOUT_ASSERT(offsetof(DIMouse, m_prevDeltaXYZ) == 0x1C, DIMouse_prevDeltaXYZ);
DSF_LAYOUT_ASSERT(offsetof(DIMouse, m_prevButtons) == 0x28, DIMouse_prevButtons);
DSF_LAYOUT_ASSERT(sizeof(DIMouse) == 0x30, DIMouse_size);

class ForceFeedbackMgr {
public:
    void StopAndReleaseAllEffects_ThunkB();
    float   m_collisionDamageAccum;
    bool8_t m_isFfbActive;
    uint8_t m_pad05[3];

    void AddCollisionDamage(float damage);
    void StopAndReleaseAllEffects();
    void BuildAndUploadEffects();
    void ResetFromIni();
};
DSF_LAYOUT_ASSERT(offsetof(ForceFeedbackMgr, m_collisionDamageAccum) == 0x00, ForceFeedbackMgr_accum);
DSF_LAYOUT_ASSERT(offsetof(ForceFeedbackMgr, m_isFfbActive) == 0x04, ForceFeedbackMgr_active);

#endif // DSF_CORE_INPUT_DEVICES_LEAVES_H
