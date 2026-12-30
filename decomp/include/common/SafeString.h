#ifndef DSF_COMMON_SAFE_STRING_H
#define DSF_COMMON_SAFE_STRING_H

#include "common/dsf_integer_types.h"

// PC 1.04, 0x00903B70
extern int32_t __cdecl Str_CopySafe(char *dst, uint32_t cap, const char *src);

// PC 1.04, 0x00903C00
extern int32_t __cdecl Str_CatSafe(char *dst, uint32_t cap, const char *src);

#endif
