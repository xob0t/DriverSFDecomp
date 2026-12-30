#ifndef DSF_COMMON_IPLATFORM_HOST_H
#define DSF_COMMON_IPLATFORM_HOST_H

#include "common/dsf_integer_types.h"

class IPlatformHost {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void vslot0C() = 0;
    virtual bool IsLoggingEnabled() = 0;      // +0x10
    virtual void vslot14() = 0;
    virtual void vslot18() = 0;
    virtual void vslot1C() = 0;
    virtual void vslot20() = 0;
    virtual void vslot24() = 0;
    virtual void vslot28() = 0;
    virtual void vslot2C() = 0;
    virtual void vslot30() = 0;
    virtual void vslot34() = 0;
    virtual void vslot38() = 0;
    virtual void vslot3C() = 0;
    virtual void vslot40() = 0;
    virtual void vslot44() = 0;
    virtual void vslot48() = 0;
    virtual void vslot4C() = 0;
    virtual void vslot50() = 0;
    virtual void vslot54() = 0;
    virtual void vslot58() = 0;
    virtual void vslot5C() = 0;
    virtual void vslot60() = 0;
    virtual int32_t GetLanguageId() = 0;      // +0x64
    virtual void vslot68() = 0;
    virtual void vslot6C() = 0;
    virtual void vslot70() = 0;
    virtual void OnInitDefaultProfile() = 0;  // +0x74
};

#endif // DSF_COMMON_IPLATFORM_HOST_H
