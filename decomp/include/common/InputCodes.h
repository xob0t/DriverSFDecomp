#ifndef DSF_COMMON_INPUT_CODES_H
#define DSF_COMMON_INPUT_CODES_H
#include "common/dsf_base.h"
class InputCode {
public:
    bool8_t IsKeyboard(uint32_t);
    bool8_t IsJoystick(uint32_t);
    bool8_t IsXInput(uint32_t);
    bool8_t IsMouse(uint32_t);
};

class XInputProbe {
public:
    int32_t DecodeButton(int32_t);
    int32_t DecodeAxis(int32_t);
};

DSF_LAYOUT_ASSERT(sizeof(InputCode) == 1, input_code_size);
DSF_LAYOUT_ASSERT(sizeof(XInputProbe) == 1, xinput_probe_size);
#endif
