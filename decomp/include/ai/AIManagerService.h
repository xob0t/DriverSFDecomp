#ifndef DSF_DECOMP_AI_MANAGER_SERVICE_H
#define DSF_DECOMP_AI_MANAGER_SERVICE_H

#include "common/dsf_integer_types.h"
#include "common/PointerArgHandle.h"
#include <stddef.h>

// Cutscene and player analysis access this partial view through the engine slot.
class AIManager {
public:
    void  **m_vftable;            // +0x00000
    uint8_t m_pad_00004[0x750FC];
    bool8_t m_isPaused;           // +0x75100

    void RegisterEvictionHandler(int32_t role, PointerArgHandle handler);
};

#define AI_SERVICE_STATIC_ASSERT(cond, name) typedef char assert_ai_service_##name[(cond) ? 1 : -1]
AI_SERVICE_STATIC_ASSERT(offsetof(AIManager, m_isPaused) == 0x75100, paused);
#undef AI_SERVICE_STATIC_ASSERT

#endif
