#ifndef DSF_DECOMP_UI_TEXT_FORMAT_H
#define DSF_DECOMP_UI_TEXT_FORMAT_H

#include "common/dsf_integer_types.h"
#include <stdarg.h>

extern void __cdecl UiText_FormatLocalized(uint16_t *outBuf, int32_t maxChars, const char *fmt, va_list args);

#endif // DSF_DECOMP_UI_TEXT_FORMAT_H
