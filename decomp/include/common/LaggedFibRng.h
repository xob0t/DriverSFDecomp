#ifndef DSF_DECOMP_COMMON_LAGGED_FIB_RNG_H
#define DSF_DECOMP_COMMON_LAGGED_FIB_RNG_H

#include "dsf_decomp.h"
#include <stddef.h>

// Seed (0x00866370) initializes the index and all 17 state words.
class LaggedFibRng {
public:
    uint32_t m_index;
    uint32_t m_state[17];

    LaggedFibRng();
    LaggedFibRng(uint32_t seed);
    void Seed(uint32_t seed);
    bool NextBool();       // 0x008662A0
    float NextFloat01();
    uint32_t NextUInt32(); // 0x008662E0
    uint32_t Random();     // 0x00866260, unsigned view used by the playlist caller
};

typedef char assert_rng_index[offsetof(LaggedFibRng, m_index) == 0 ? 1 : -1];
typedef char assert_rng_state[offsetof(LaggedFibRng, m_state) == 4 ? 1 : -1];
typedef char assert_rng_size[sizeof(LaggedFibRng) == 0x48 ? 1 : -1];

#endif
