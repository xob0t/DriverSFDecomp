#ifndef DSF_PROFILE_PROFILESECTION7_H
#define DSF_PROFILE_PROFILESECTION7_H

#include "common/dsf_base.h"

struct ProfileSection7 {
    uint16_t wide_str_0[64];
    uint16_t wide_str_1[64];
    void SetWideString0(const uint16_t *source);
    void SetWideString1(const uint16_t *source);
};

DSF_LAYOUT_ASSERT(offsetof(ProfileSection7, wide_str_1) == 0x80, profile_section7_second);

int32_t __cdecl WStr_CopySafe(uint16_t *dst, uint32_t dstCount, const uint16_t *src);

#endif
