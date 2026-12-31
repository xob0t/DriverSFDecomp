#ifndef DSF_REPLAY_REPLAYCOLLISIONSUBSTRUCT_H
#define DSF_REPLAY_REPLAYCOLLISIONSUBSTRUCT_H

#include "common/dsf_base.h"

struct ReplayCollisionSubstruct {
    Vec4f blocks[3];

    ReplayCollisionSubstruct *Copy(const ReplayCollisionSubstruct &other);
};

DSF_LAYOUT_ASSERT(sizeof(ReplayCollisionSubstruct) == 0x30, replay_collision_copy_size);

#endif
