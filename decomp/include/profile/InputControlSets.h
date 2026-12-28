#ifndef DSF_DECOMP_INPUT_CONTROL_SETS_H
#define DSF_DECOMP_INPUT_CONTROL_SETS_H

#include "profile/InputControlSetManager.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class IPlatformHost {
public:
    virtual void vslot00() = 0; // +0x00
    virtual void vslot04() = 0; // +0x04
    virtual void vslot08() = 0; // +0x08
    virtual void vslot0C() = 0; // +0x0C
    virtual void vslot10() = 0; // +0x10
    virtual void vslot14() = 0; // +0x14
    virtual void vslot18() = 0; // +0x18
    virtual void vslot1C() = 0; // +0x1C
    virtual void vslot20() = 0; // +0x20
    virtual void vslot24() = 0; // +0x24
    virtual void vslot28() = 0; // +0x28
    virtual void vslot2C() = 0; // +0x2C
    virtual void vslot30() = 0; // +0x30
    virtual void vslot34() = 0; // +0x34
    virtual void vslot38() = 0; // +0x38
    virtual void vslot3C() = 0; // +0x3C
    virtual void vslot40() = 0; // +0x40
    virtual void vslot44() = 0; // +0x44
    virtual void vslot48() = 0; // +0x48
    virtual void vslot4C() = 0; // +0x4C
    virtual void vslot50() = 0; // +0x50
    virtual void vslot54() = 0; // +0x54
    virtual void vslot58() = 0; // +0x58
    virtual void vslot5C() = 0; // +0x5C
    virtual void vslot60() = 0; // +0x60
    virtual int32_t GetLanguageId() = 0; // +0x64 (100)
};

class Engine {
public:
    uint8_t        m_pad_00[0x1C];
    IPlatformHost *m_platformHost; // +0x1C

    static Engine *GetSingleton();
};

extern Engine *g_EngineSingleton;

extern InputKeyNameEntry g_DefaultKeyboardKeyTable[143];
extern InputKeyNameEntry g_MouseButtonKeyTable[8];
extern InputKeyNameEntry g_XInputButtonKeyTable[16];
extern InputKeyNameEntry g_DirectInputButtonKeyTable[48];
extern InputKeyNameEntry g_MouseAxisKeyTable[3];
extern InputKeyNameEntry g_XInputAxisKeyTable[4];
extern InputKeyNameEntry g_DirectInputAxisKeyTable[8];

extern const char *g_InputAxisPlaceholderNames[1];
extern const char *g_InputActionNameTable[168];

extern int __cdecl Game_Snprintf(char *buf, size_t size, const char *fmt, ...);

extern InputControlSetManager g_InputControlSetManagerA;

#endif // DSF_DECOMP_INPUT_CONTROL_SETS_H
