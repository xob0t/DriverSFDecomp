#ifndef DSF_SHIFT_RENDER_STATE_H
#define DSF_SHIFT_RENDER_STATE_H

#include "common/dsf_base.h"

struct FixedByteVector1000 {
    uint8_t data[1000];
    uint32_t size;

    void Resize(uint32_t newSize, const uint8_t *value);
};

DSF_LAYOUT_ASSERT(offsetof(FixedByteVector1000, data) == 0x00, FixedByteVector1000_data);
DSF_LAYOUT_ASSERT(offsetof(FixedByteVector1000, size) == 0x3E8, FixedByteVector1000_size);
DSF_LAYOUT_ASSERT(sizeof(FixedByteVector1000) == 0x3EC, FixedByteVector1000_size);

struct LightmapVolumeManager {
    uint8_t pad00[0xC814];
    uint32_t state;
    uint8_t debug_flag;

    void Reset();
    void SetDebugFlag(uint8_t enabled);
};

DSF_LAYOUT_ASSERT(offsetof(LightmapVolumeManager, state) == 0xC814, LightmapVolumeManager_state);
DSF_LAYOUT_ASSERT(offsetof(LightmapVolumeManager, debug_flag) == 0xC818, LightmapVolumeManager_debug_flag);

#endif
