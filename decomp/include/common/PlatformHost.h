#ifndef DSF_COMMON_PLATFORM_HOST_H
#define DSF_COMMON_PLATFORM_HOST_H

#include "common/dsf_integer_types.h"

struct SystemTimeInfo;

class PlatformHost {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot08() = 0;
    virtual void VSlot0C() = 0;
    virtual void VSlot10() = 0;
    virtual void VSlot14() = 0;
    virtual void VSlot18() = 0;
    virtual void VSlot1C() = 0;
    virtual int32_t IsWidescreen() = 0;                       // +0x20
    virtual void GetSystemTime(SystemTimeInfo *outTime) = 0;  // +0x24
    virtual void VSlot28() = 0;
    virtual void VSlot2C() = 0;
    virtual void VSlot30() = 0;
    virtual void VSlot34() = 0;
    virtual void VSlot38() = 0;
    virtual int32_t GetRegionCode() = 0;                      // +0x3C
    virtual void VSlot40() = 0;
    virtual int32_t UseMetricUnits() = 0;                     // +0x44
    virtual void VSlot48() = 0;
    virtual void VSlot4C() = 0;
    virtual void VSlot50() = 0;
    virtual int32_t GetAudioLanguageId() = 0;                 // +0x54
    virtual void VSlot58() = 0;
    virtual const char *GetAudioLanguageName() = 0;           // +0x5C
    virtual void VSlot60() = 0;
    virtual void VSlot64() = 0;
    virtual void VSlot68() = 0;
    virtual void VSlot6C() = 0;
    virtual void VSlot70() = 0;
    virtual void VSlot74() = 0;
    virtual void VSlot78() = 0;
    virtual void VSlot7C() = 0;
    virtual void VSlot80() = 0;
    virtual void VSlot84() = 0;
    virtual bool8_t GetDefaultVibrationEnabled() = 0;         // +0x88
};

#endif // DSF_COMMON_PLATFORM_HOST_H
