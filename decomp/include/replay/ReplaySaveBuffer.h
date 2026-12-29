#ifndef DSF_DECOMP_REPLAY_SAVE_BUFFER_H
#define DSF_DECOMP_REPLAY_SAVE_BUFFER_H

#include "common/dsf_integer_types.h"

struct ReplaySaveBuffer {
    int32_t m_refCount; // +0x00

    void Release();
};

#endif // DSF_DECOMP_REPLAY_SAVE_BUFFER_H
