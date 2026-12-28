#ifndef DSF_DECOMP_AI_DRIVING_PARAMS_H
#define DSF_DECOMP_AI_DRIVING_PARAMS_H

#include "common/dsf_integer_types.h"

struct AIDrivingParams {
    uint32_t m_wanderType;         // +0x00
    float    m_driveOnPavements;   // +0x04
    float    m_driveOnOncoming;    // +0x08
    float    m_corneringAccuracy;  // +0x0C
    uint8_t  m_pad_10[0xC4];       // +0x10..+0xD3
};

#define DSF_DRIVING_PARAMS_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
DSF_DRIVING_PARAMS_STATIC_ASSERT(sizeof(AIDrivingParams) == 0xD4, dsf_ai_static_assert_driving_params_size);
#undef DSF_DRIVING_PARAMS_STATIC_ASSERT

#endif
