#ifndef DSF_COMMON_SAFE_STRING_H
#define DSF_COMMON_SAFE_STRING_H

#include "common/dsf_integer_types.h"

// PC 1.04, 0x00903B70
extern int32_t __cdecl Str_CopySafe(char *dst, uint32_t cap, const char *src);

// PC 1.04, 0x00903C00
extern int32_t __cdecl Str_CatSafe(char *dst, uint32_t cap, const char *src);

#include <stdarg.h>
#include <stddef.h>

// PC 1.04, 0x00903E90, 0x00903F20, 0x00903F60
int32_t __cdecl Game_Snprintf(char *buf, size_t bufSize, const char *fmt, ...);
int32_t __cdecl Game_Vsnprintf(char *buf, size_t bufSize, const char *fmt, va_list args);
int32_t __cdecl Game_Snwprintf(uint16_t *buf, size_t bufCount, const uint16_t *fmt, ...);

#endif
