#ifndef DSF_VEHICLE_BIT_FLAGS_16_H
#define DSF_VEHICLE_BIT_FLAGS_16_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace 16-bit vehicle flag container preserving VC9 COMDAT mangling.
struct BitFlags16 {
    uint16_t m_bits;

    bool GetBit(uint8_t bit) const {
        return (m_bits & (1u << bit)) != 0;
    }

    bool GetBit2Shift() const {
        return ((m_bits >> 2) & 1) != 0;
    }

    void SetBit(uint32_t bit, bool value) {
        uint16_t v = static_cast<uint16_t>(static_cast<uint8_t>(value) & 1);
        m_bits = static_cast<uint16_t>((v << bit) | (m_bits & static_cast<uint16_t>(~(1 << bit))));
    }
};

DSF_LAYOUT_ASSERT(sizeof(BitFlags16) == 0x02, BitFlags16_size);
DSF_LAYOUT_ASSERT(offsetof(BitFlags16, m_bits) == 0x00, BitFlags16_m_bits);

#endif // DSF_VEHICLE_BIT_FLAGS_16_H
