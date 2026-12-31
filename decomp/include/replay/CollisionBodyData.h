#ifndef DSF_REPLAY_COLLISIONBODYDATA_H
#define DSF_REPLAY_COLLISIONBODYDATA_H

#include "common/dsf_base.h"

struct CollisionBodyData {
    struct Body {
        uint8_t unknown00[0x124];
        float scale;
        uint8_t unknown128[8];
        uint8_t enabled;
        uint8_t index;
        uint8_t unknown132[2];
    };

    uint8_t header[0x60];
    Body bodies[2];
    uint8_t unknown2C8[0x34];
    uint32_t flags;
    uint8_t unknown300[0x10];

    CollisionBodyData();
};

DSF_LAYOUT_ASSERT(sizeof(CollisionBodyData::Body) == 0x134, collision_body_stride);
DSF_LAYOUT_ASSERT(offsetof(CollisionBodyData, bodies) == 0x60, collision_body_start);
DSF_LAYOUT_ASSERT(offsetof(CollisionBodyData::Body, scale) == 0x124, collision_body_scale);
DSF_LAYOUT_ASSERT(offsetof(CollisionBodyData::Body, enabled) == 0x130, collision_body_enabled);
DSF_LAYOUT_ASSERT(offsetof(CollisionBodyData::Body, index) == 0x131, collision_body_index);
DSF_LAYOUT_ASSERT(offsetof(CollisionBodyData, flags) == 0x2FC, collision_body_flags);
DSF_LAYOUT_ASSERT(sizeof(CollisionBodyData) == 0x310, collision_body_size);

#endif
