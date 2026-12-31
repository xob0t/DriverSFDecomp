#ifndef DSF_UI_STRING_MANAGER_H
#define DSF_UI_STRING_MANAGER_H

#include "common/dsf_integer_types.h"

class StringManager {
public:
    const uint16_t *LookupById(uint32_t stringId);
    const wchar_t *LookupByStr(const char *str);
    bool8_t ParseIdStr(const char *str, int32_t *outId) const;
};

#endif // DSF_UI_STRING_MANAGER_H
