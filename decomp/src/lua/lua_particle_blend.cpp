#include "lua/ParticleBlend.h"
#include "common/SafeString.h"
#include <string.h>

// FUNCTION: DRIVER 0x0061D470
int32_t __cdecl ParticleSystem_ParseBlendFunc(const char *name) {
    if (!strcmp(name, "Add")) return 0;
    if (!strcmp(name, "Subtract")) return 1;
    if (!strcmp(name, "Reverse Subtract")) return 2;
    if (!strcmp(name, "Min")) return 3;
    return !strcmp(name, "Max") ? 4 : 0;
}

// FUNCTION: DRIVER 0x0061D5A0 SIZE 0x9C
void __cdecl ParticleSystem_FormatBlendFunc(int32_t blend_func, char *out_buf, size_t buf_size) {
    switch (blend_func) {
    case 0: Str_CopySafe(out_buf, buf_size, "Add"); return;
    case 1: Str_CopySafe(out_buf, buf_size, "Subtract"); return;
    case 2: Str_CopySafe(out_buf, buf_size, "Reverse Subtract"); return;
    case 3: Str_CopySafe(out_buf, buf_size, "Min"); return;
    case 4: Str_CopySafe(out_buf, buf_size, "Max"); return;
    }
}

// FUNCTION: DRIVER 0x0061D640
int32_t __cdecl ParticleSystem_ParseBlendFactor(const char *name) {
    if (!strcmp(name, "Zero")) return 0;
    if (!strcmp(name, "One")) return 1;
    if (!strcmp(name, "Source Colour")) return 2;
    if (!strcmp(name, "Inverse Source Colour")) return 3;
    if (!strcmp(name, "Source Alpha")) return 4;
    if (!strcmp(name, "Inverse Source Alpha")) return 5;
    if (!strcmp(name, "Destination Colour")) return 6;
    if (!strcmp(name, "Inverse Destination Colour")) return 7;
    if (!strcmp(name, "Destination Alpha")) return 8;
    if (!strcmp(name, "Inverse Destination Alpha")) return 9;
    if (!strcmp(name, "Source Alpha Sat")) return 10;
    if (!strcmp(name, "Constant Colour")) return 11;
    if (!strcmp(name, "Constant Alpha")) return 12;
    if (!strcmp(name, "Inverse Constant Colour")) return 13;
    return !strcmp(name, "Inverse Constant Alpha") ? 14 : 4;
}

// FUNCTION: DRIVER 0x0061D9A0 SIZE 0x1B8
void __cdecl ParticleSystem_FormatBlendFactor(int32_t blend_factor, char *out_buf, size_t buf_size) {
    switch (blend_factor) {
    case 0: Str_CopySafe(out_buf, buf_size, "Zero"); return;
    case 1: Str_CopySafe(out_buf, buf_size, "One"); return;
    case 2: Str_CopySafe(out_buf, buf_size, "Source Colour"); return;
    case 3: Str_CopySafe(out_buf, buf_size, "Inverse Source Colour"); return;
    case 4: Str_CopySafe(out_buf, buf_size, "Source Alpha"); return;
    case 5: Str_CopySafe(out_buf, buf_size, "Inverse Source Alpha"); return;
    case 6: Str_CopySafe(out_buf, buf_size, "Destination Colour"); return;
    case 7: Str_CopySafe(out_buf, buf_size, "Inverse Destination Colour"); return;
    case 8: Str_CopySafe(out_buf, buf_size, "Destination Alpha"); return;
    case 9: Str_CopySafe(out_buf, buf_size, "Inverse Destination Alpha"); return;
    case 10: Str_CopySafe(out_buf, buf_size, "Source Alpha Sat"); return;
    case 11: Str_CopySafe(out_buf, buf_size, "Constant Colour"); return;
    case 12: Str_CopySafe(out_buf, buf_size, "Constant Alpha"); return;
    // The formatter drops the s in Constant. The parser expects the full word.
    case 13: Str_CopySafe(out_buf, buf_size, "Inverse Contant Colour"); return;
    case 14: Str_CopySafe(out_buf, buf_size, "Inverse Constant Alpha"); return;
    }
}
