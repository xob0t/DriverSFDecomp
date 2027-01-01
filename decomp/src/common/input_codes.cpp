#include "common/InputCodes.h"

// FUNCTION: DRIVER 0x00850840 SIZE 14
bool8_t InputCode::IsKeyboard(uint32_t value) {
    return (value & 0xf000) == 0;
}

// FUNCTION: DRIVER 0x00850850 SIZE 20
bool8_t InputCode::IsJoystick(uint32_t value) {
    return (value & 0xf000) == 0x1000;
}

// FUNCTION: DRIVER 0x00850870 SIZE 20
bool8_t InputCode::IsXInput(uint32_t value) {
    return (value & 0xf000) == 0x4000;
}

// FUNCTION: DRIVER 0x00850890 SIZE 20
bool8_t InputCode::IsMouse(uint32_t value) {
    return (value & 0xf000) == 0x2000;
}

// FUNCTION: DRIVER 0x00856100 SIZE 42
int32_t XInputProbe::DecodeButton(int32_t value) {
    if (value == 0x8000) return 17;
    if (value == 0x8001) return 18;
    return value - 0x4000;
}

// FUNCTION: DRIVER 0x00856130 SIZE 10
int32_t XInputProbe::DecodeAxis(int32_t value) {
    return value - 11;
}
