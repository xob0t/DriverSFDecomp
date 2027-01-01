#include "ai/AiShuffle.h"

// FUNCTION: DRIVER 0x00467530
void __cdecl StlRandomShuffle4_Uint32(Uint32ShuffleIter first, Uint32ShuffleIter last, ShuffleRngFn rng) {
    Uint32ShuffleIter next = first;
    for (uint32_t index = 2; ++next != last; ++index) {
        Uint32ShuffleIter target = first + (rng(index) % index);
        if (next != target) {
            uint32_t tmp = *next;
            *next = *target;
            *target = tmp;
        }
    }
}
