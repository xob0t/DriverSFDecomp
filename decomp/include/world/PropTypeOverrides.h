#ifndef DSF_WORLD_PROP_TYPE_OVERRIDES_H
#define DSF_WORLD_PROP_TYPE_OVERRIDES_H

#include "dsf_decomp.h"
#include <stddef.h>

struct PropTypeOverrides {
    float   m_mass;              // +0x00
    float   m_breakThreshold;    // +0x04
    float   m_shatterThreshold;  // +0x08
    uint8_t m_mask;              // +0x0C
    uint8_t m_flags;             // +0x0D
    uint8_t m_field0E;           // +0x0E
    uint8_t m_smashByPlayerOnly; // +0x0F
};

typedef char assert_prop_overrides_size[sizeof(PropTypeOverrides) == 0x10 ? 1 : -1];
typedef char assert_prop_overrides_mask[offsetof(PropTypeOverrides, m_mask) == 0x0C ? 1 : -1];

#endif
