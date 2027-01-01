#ifndef DSF_RENDER_DRSP_STREAMER_H
#define DSF_RENDER_DRSP_STREAMER_H

#include "common/dsf_base.h"

struct DrspStreamer {
    uint8_t m_pad_00000[0x66921]; // +0x00000..+0x66920
    bool    m_syncMode;           // +0x66921

    void TickActiveJobs();
    void SetSyncMode(bool enable_sync);
};

DSF_LAYOUT_ASSERT(offsetof(DrspStreamer, m_syncMode) == 0x66921, drsp_streamer_sync);
extern DrspStreamer *g_DrspStreamer;

#endif
