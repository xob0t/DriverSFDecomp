#ifndef DSF_DECOMP_COMMON_GAME_WORLD_COORDINATOR_H
#define DSF_DECOMP_COMMON_GAME_WORLD_COORDINATOR_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

// Known prefix of Engine slot 0xED (+0x3B4). 0x00499F40 resets the clock.
class GameWorldCoordinator {
public:
    uint8_t _pad_00[0x20];
    float   m_simTime; // +0x20

    void TickPausedClock();
    ~GameWorldCoordinator(); // 0x00499F10
};

#define GAME_WORLD_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
GAME_WORLD_STATIC_ASSERT(offsetof(GameWorldCoordinator, m_simTime) == 0x20, assert_game_world_sim_time_offset);
#undef GAME_WORLD_STATIC_ASSERT

#endif
