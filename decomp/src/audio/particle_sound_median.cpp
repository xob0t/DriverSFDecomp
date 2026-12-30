#include "audio/SpeechParticleCommentary.h"

extern void __cdecl StdSort_ParticleSound_Med3(
    ParticleSoundIter first,
    ParticleSoundIter mid,
    ParticleSoundIter last,
    ParticleSoundDistanceLess pred);

// FUNCTION: DRIVER 0x00730360
void __cdecl StdSort_ParticleSound_Median(
    ParticleSoundIter first,
    ParticleSoundIter mid,
    ParticleSoundIter last,
    ParticleSoundDistanceLess pred) {
    ptrdiff_t count = last - first;
    if (40 < count) {
        ptrdiff_t step = (count + 1) / 8;
        StdSort_ParticleSound_Med3(first, first + step, first + 2 * step, pred);
        StdSort_ParticleSound_Med3(mid - step, mid, mid + step, pred);
        StdSort_ParticleSound_Med3(last - 2 * step, last - step, last, pred);
        StdSort_ParticleSound_Med3(first + step, mid, last - step, pred);
    } else {
        StdSort_ParticleSound_Med3(first, mid, last, pred);
    }
}
