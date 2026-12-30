#ifndef DSF_COMMON_SIM_CLOCK_120HZ_H
#define DSF_COMMON_SIM_CLOCK_120HZ_H

#include "dsf_decomp.h"

// Shared global-namespace 120Hz simulation clock preserving VC9 COMDAT mangling.
struct SimClock120Hz {
    uint32_t m_frameTickAccumulatorReset; // +0x00
    float    m_interpAlpha;               // +0x04
    int32_t  m_tickCount120Hz;            // +0x08

    float GetTime() const {
        return static_cast<float>(m_tickCount120Hz) * (1.0f / 120.0f);
    }
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(SimClock120Hz) == 0x0C, sim_clock_120hz_size);
DSF_LAYOUT_ASSERT(offsetof(SimClock120Hz, m_frameTickAccumulatorReset) == 0, sim_clock_120hz_accum);
DSF_LAYOUT_ASSERT(offsetof(SimClock120Hz, m_interpAlpha) == 4, sim_clock_120hz_alpha);
DSF_LAYOUT_ASSERT(offsetof(SimClock120Hz, m_tickCount120Hz) == 8, sim_clock_120hz_ticks);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
