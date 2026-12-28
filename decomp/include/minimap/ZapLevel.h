#ifndef DSF_DECOMP_MINIMAP_ZAP_LEVEL_H
#define DSF_DECOMP_MINIMAP_ZAP_LEVEL_H

#include "dsf_decomp.h"

struct ZapLevel {
    static const ZapLevel Zero;
    static const ZapLevel One;
    static const ZapLevel Two;
    static const ZapLevel Three;
    static const ZapLevel Four;
    static const ZapLevel Five;
    static const ZapLevel Six;
    static const ZapLevel Seven;
    static const ZapLevel Eight;

    int32_t m_value;

    ZapLevel() {}
    ZapLevel(const ZapLevel &rhs) : m_value(rhs.m_value) {}
    explicit ZapLevel(int32_t v) : m_value(v) {}

    static bool IsValidValue(int32_t v) {
        return (v >= 0 && v <= Five.m_value) ||
               v == Six.m_value ||
               v == Seven.m_value ||
               v == Eight.m_value;
    }

    __forceinline ZapLevel &operator=(const ZapLevel &rhs) {
        if (this != &rhs) {
            if (IsValidValue(rhs.m_value)) {
                m_value = rhs.m_value;
            }
        }
        return *this;
    }

    bool operator==(const ZapLevel &rhs) const { return m_value == rhs.m_value; }
    bool operator!=(const ZapLevel &rhs) const { return m_value != rhs.m_value; }
};

#endif
