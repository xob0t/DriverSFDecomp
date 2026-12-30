#ifndef DSF_STAT_VARIANT_H
#define DSF_STAT_VARIANT_H

#include "common/dsf_base.h"

union StatVariantValue {
    int32_t i;
    float f;
};

DSF_LAYOUT_ASSERT(sizeof(StatVariantValue) == 4, stat_variant_value_size);
DSF_LAYOUT_ASSERT(offsetof(StatVariantValue, i) == 0, stat_variant_int);
DSF_LAYOUT_ASSERT(offsetof(StatVariantValue, f) == 0, stat_variant_float);

// Binary operations require the same active member on both sides. Integer
// results must fit int32_t and division requires a nonzero divisor.
struct StatVariant {
    int32_t type_tag;
    StatVariantValue value;

    explicit StatVariant(int32_t v);
    StatVariant(const StatVariant &other);
    ~StatVariant();
    StatVariant &operator=(const StatVariant &other);
    void GetInt(int32_t *out) const;
    void GetFloat(float *out) const;
    bool GreaterThan(const StatVariant *rhs) const;
    bool GreaterOrEqual(const StatVariant *rhs) const;
    bool LessThan(const StatVariant *rhs) const;
    bool LessOrEqual(const StatVariant *rhs) const;
    bool Equals(const StatVariant *rhs) const;
    float DivideToFloat(const StatVariant *rhs) const;
    StatVariant *Subtract(StatVariant *out, const StatVariant *rhs) const;
    StatVariant *AbsDiff(StatVariant *out, const StatVariant *rhs) const;
};

DSF_LAYOUT_ASSERT(offsetof(StatVariant, type_tag) == 0, stat_variant_tag);
DSF_LAYOUT_ASSERT(offsetof(StatVariant, value) == 4, stat_variant_value);
DSF_LAYOUT_ASSERT(sizeof(StatVariant) == 8, stat_variant_size);

#endif
