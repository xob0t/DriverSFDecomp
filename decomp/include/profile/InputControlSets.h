#ifndef DSF_DECOMP_INPUT_CONTROL_SETS_H
#define DSF_DECOMP_INPUT_CONTROL_SETS_H

#include "profile/InputControlSetManager.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common/IPlatformHost.h"

class Engine {
public:
    uint8_t        m_pad_00[0x1C];
    IPlatformHost *m_platformHost; // +0x1C

    static Engine *GetSingleton();
};

extern Engine *g_Engine;

extern const InputKeyNameEntry g_DefaultKeyboardKeyTable[143];
extern const InputKeyNameEntry g_MouseButtonKeyTable[8];
extern const InputKeyNameEntry g_XInputButtonKeyTable[16];
extern const InputKeyNameEntry g_DirectInputButtonKeyTable[48];
extern const InputKeyNameEntry g_MouseAxisKeyTable[3];
extern const InputKeyNameEntry g_XInputAxisKeyTable[4];
extern const InputKeyNameEntry g_DirectInputAxisKeyTable[8];

extern const char *g_InputAxisPlaceholderNames[1];
extern const char *g_InputActionNameTable[168];

extern int __cdecl Game_Snprintf(char *buf, size_t size, const char *fmt, ...);

extern InputControlSetManager g_InputControlSetManagerA;

#include <stddef.h>
#define DSF_INPUT_CONTROL_SETS_STATIC_ASSERT(cond, name) typedef char dsf_input_control_sets_sa_##name[(cond) ? 1 : -1]
DSF_INPUT_CONTROL_SETS_STATIC_ASSERT(offsetof(Engine, m_platformHost) == 0x1C, Engine_m_platformHost);
#undef DSF_INPUT_CONTROL_SETS_STATIC_ASSERT

#endif // DSF_DECOMP_INPUT_CONTROL_SETS_H
