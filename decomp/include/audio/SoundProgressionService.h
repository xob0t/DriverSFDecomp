#ifndef DSF_SOUND_PROGRESSION_SERVICE_H
#define DSF_SOUND_PROGRESSION_SERVICE_H

#include "common/dsf_base.h"

struct AudioEmitter;

class SoundProgressionService {
public:
    uint8_t m_pad_00[0x2C];
    AudioEmitter *m_emitter; // +0x2C

    void PlayBoundaryPushbackEvent();
};

DSF_LAYOUT_ASSERT(offsetof(SoundProgressionService, m_emitter) == 0x2C, SoundProgressionService_emitter);

#endif
