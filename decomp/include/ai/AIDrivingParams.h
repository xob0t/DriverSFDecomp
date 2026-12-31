#ifndef DSF_DECOMP_AI_DRIVING_PARAMS_H
#define DSF_DECOMP_AI_DRIVING_PARAMS_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

struct AIDrivingParams {
    uint32_t m_wanderType;                         // +0x00
    float    m_driveOnPavements;                   // +0x04
    float    m_driveOnOncoming;                    // +0x08
    float    m_corneringAccuracy;                  // +0x0C
    uint8_t  m_pad_10[0x1E];                       // +0x10..+0x2D
    bool8_t  m_flag2E;                             // +0x2E
    bool8_t  m_forceHighLodAI;                             // +0x2F
    uint8_t  m_pad_30[0x24];                       // +0x30..+0x53
    float    m_rubberBandVelocity0;                // +0x54
    float    m_rubberBandVelocity1;                // +0x58
    uint8_t  m_pad_5C[0x0C];                       // +0x5C..+0x67
    float    m_rubberBandPlayerStrength;           // +0x68
    float    m_rubberBandPlayerFollowDistance;     // +0x6C
    float    m_rubberBandPlayerFollowRange;        // +0x70
    float    m_rubberBandCatchupPerformanceTweak;  // +0x74
    uint8_t  m_pad_78[0x5C];                       // +0x78..+0xD3
};

#define DSF_DRIVING_PARAMS_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
DSF_DRIVING_PARAMS_STATIC_ASSERT(sizeof(AIDrivingParams) == 0xD4, dsf_ai_static_assert_driving_params_size);
DSF_DRIVING_PARAMS_STATIC_ASSERT(offsetof(AIDrivingParams, m_forceHighLodAI) == 0x2F, dsf_ai_sa_dp_flag2f);
DSF_DRIVING_PARAMS_STATIC_ASSERT(offsetof(AIDrivingParams, m_flag2E) == 0x2E, dsf_ai_sa_dp_flag2e);
DSF_DRIVING_PARAMS_STATIC_ASSERT(offsetof(AIDrivingParams, m_rubberBandVelocity0) == 0x54, dsf_ai_sa_dp_rb_vel0);
DSF_DRIVING_PARAMS_STATIC_ASSERT(offsetof(AIDrivingParams, m_rubberBandVelocity1) == 0x58, dsf_ai_sa_dp_rb_vel1);
DSF_DRIVING_PARAMS_STATIC_ASSERT(offsetof(AIDrivingParams, m_rubberBandPlayerStrength) == 0x68, dsf_ai_sa_dp_rb_pstr);
DSF_DRIVING_PARAMS_STATIC_ASSERT(offsetof(AIDrivingParams, m_rubberBandPlayerFollowDistance) == 0x6C, dsf_ai_sa_dp_rb_pfdist);
DSF_DRIVING_PARAMS_STATIC_ASSERT(offsetof(AIDrivingParams, m_rubberBandPlayerFollowRange) == 0x70, dsf_ai_sa_dp_rb_pfrng);
DSF_DRIVING_PARAMS_STATIC_ASSERT(offsetof(AIDrivingParams, m_rubberBandCatchupPerformanceTweak) == 0x74, dsf_ai_sa_dp_rb_catchup);
#undef DSF_DRIVING_PARAMS_STATIC_ASSERT

#endif
