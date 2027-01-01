#ifndef DSF_AI_SHUFFLE_H
#define DSF_AI_SHUFFLE_H
#include "common/dsf_base.h"
typedef uint32_t (__cdecl *ShuffleRngFn)(uint32_t);

struct Uint32ShuffleIter {
    uint32_t *ptr;
    Uint32ShuffleIter() {}
    Uint32ShuffleIter(uint32_t *p) : ptr(p) {}
    Uint32ShuffleIter(const Uint32ShuffleIter &o) : ptr(o.ptr) {}
    uint32_t &operator*() const { return *ptr; }
    Uint32ShuffleIter &operator++() { ++ptr; return *this; }
    Uint32ShuffleIter operator+(uint32_t n) const { return Uint32ShuffleIter(ptr + n); }
    bool operator!=(const Uint32ShuffleIter &o) const { return ptr != o.ptr; }
};
DSF_LAYOUT_ASSERT(sizeof(Uint32ShuffleIter) == 4, shuffle_iterator_size);

void __cdecl StlRandomShuffle4_Uint32(Uint32ShuffleIter first, Uint32ShuffleIter last, ShuffleRngFn rng);
#endif
