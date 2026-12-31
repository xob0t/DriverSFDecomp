#ifndef DSF_ZAP_LEVEL_H
#define DSF_ZAP_LEVEL_H

#include "common/dsf_integer_types.h"
#include "zap/ZapLevelConstants.h"
#include <stddef.h>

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

    union {
        int32_t value;
        int32_t m_value;
        int32_t m_level;
    };

    ZapLevel() {}
    ZapLevel(int32_t v) : value(v) {}
    ZapLevel(const ZapLevel &rhs) : value(rhs.value) {}

    static bool IsValidValue(int32_t v) {
        return (v >= 0 && v <= Five.value) ||
               v == Six.value ||
               v == Seven.value ||
               v == Eight.value;
    }

    __forceinline ZapLevel &operator=(const ZapLevel &rhs) {
        if (this != &rhs) {
            if ((rhs.value >= 0 && rhs.value <= Five.value) ||
                rhs.value == Six.value ||
                rhs.value == Seven.value ||
                rhs.value == Eight.value) {
                value = rhs.value;
            }
        }
        return *this;
    }

    ZapLevel &AssignValidated(const ZapLevel &rhs);

    bool operator==(const ZapLevel &other) const { return value == other.value; }
    bool operator!=(const ZapLevel &other) const { return value != other.value; }
    bool operator<(const ZapLevel &other) const { return value < other.value; }
    bool operator<=(const ZapLevel &other) const { return value <= other.value; }
    bool operator>(const ZapLevel &other) const { return value > other.value; }
    bool operator>=(const ZapLevel &other) const { return value >= other.value; }

    __declspec(noinline) ZapLevel operator++();
    __declspec(noinline) ZapLevel operator--();
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_ZL_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(ZapLevel) == 4, zap_level_size);
#ifdef DSF_LOCAL_ZL_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_ZL_ASSERT
#endif

#endif // DSF_ZAP_LEVEL_H
