#ifndef DSF_DECOMP_COMMON_LOCAL_PLAYER_COUNT_SERVICE_H
#define DSF_DECOMP_COMMON_LOCAL_PLAYER_COUNT_SERVICE_H

#include "dsf_decomp.h"
#include <stddef.h>

// Engine +0x744 is a uint32_t address in the PC directory. At 0x007A8916
// the game reads that word, then reads the count through it at 0x007A891C.
class LocalPlayerCountService {
public:
    int32_t m_count; // +0x00

    ~LocalPlayerCountService();
    int32_t GetActiveViewportIndexClamped(void *renderCtx);

    static LocalPlayerCountService *FromSlot(uint32_t address) {
        return reinterpret_cast<LocalPlayerCountService *>(address);
    }
};

typedef char assert_player_count_offset[offsetof(LocalPlayerCountService, m_count) == 0 ? 1 : -1];

#endif
