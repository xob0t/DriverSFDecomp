#ifndef DSF_DECOMP_COMMON_PERFORMANCE_COUNTER_H
#define DSF_DECOMP_COMMON_PERFORMANCE_COUNTER_H

#include "dsf_decomp.h"
#include "common/QpcFrequency.h"

// Minimal Win32 imports for TUs without the SDK. VC9 passes one pointer
// to eight bytes. Some callers seed the RNG from just the low word.
union LargeInteger {
    struct {
        uint32_t LowPart;
        int32_t  HighPart;
    };
    int64_t  QuadPart;
    uint64_t Ticks;
};

typedef char assert_large_integer_size[sizeof(LargeInteger) == 8 ? 1 : -1];

extern "C" {
    __declspec(dllimport) int __stdcall QueryPerformanceCounter(uint64_t *ticks);
    __declspec(dllimport) int __stdcall QueryPerformanceFrequency(LargeInteger *frequency);
}

#endif
