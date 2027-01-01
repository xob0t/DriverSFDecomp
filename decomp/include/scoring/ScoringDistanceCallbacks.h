#ifndef DSF_SCORING_DISTANCE_CALLBACKS_H
#define DSF_SCORING_DISTANCE_CALLBACKS_H

#include "common/dsf_base.h"
#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif
#include <new>

// Thresholds are registered once. Dispatch order follows registration order.
struct ScoringDistanceCallbacks {
    float   data[15];
    int32_t count;

    __forceinline float *Begin() { return data; }
    __forceinline float *End() { return data + count; }

    __forceinline void PushBack(float value) {
        float *slot = data + count;
        new (slot) float(value);
        ++count;
    }

    __forceinline void Erase(float *pos) {
        float *dst = pos;
        float *src = pos + 1;
        float *end = data + count;
        for (; src != end; ++src, ++dst) {
            *dst = *src;
        }
        --count;
    }
};

DSF_LAYOUT_ASSERT(offsetof(ScoringDistanceCallbacks, data) == 0, thresholds_data);
DSF_LAYOUT_ASSERT(offsetof(ScoringDistanceCallbacks, count) == 0x3C, thresholds_count);
DSF_LAYOUT_ASSERT(sizeof(ScoringDistanceCallbacks) == 0x40, thresholds_size);
#endif
