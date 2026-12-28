#ifndef DSF_WORLD_PROP_SPAWN_PARAMS_H
#define DSF_WORLD_PROP_SPAWN_PARAMS_H

#include "dsf_decomp.h"
#include <stddef.h>

struct Vec4fInit : public Vec4f {
    Vec4fInit() {}
    Vec4fInit(float x_, float y_, float z_, float w_) {
        x = x_;
        y = y_;
        z = z_;
        w = w_;
    }
};

// 0x0058B80C and 0x00596656 copy 0x22 dwords before spawning by UID.
// Replay writes all four bytes at +0x78..+0x7B (0x007526C7..0x007526FD).
struct PropSpawnParams {
    Mat44f    m_worldMat;      // +0x00
    Vec4fInit m_linearVel;     // +0x40
    Vec4fInit m_angularVel;    // +0x50
    uint64_t  m_propUid;       // +0x60
    int32_t   m_sectorId;      // +0x68
    uint32_t  m_field6C;       // +0x6C
    uint32_t  m_field70;       // +0x70
    uint32_t  m_field74;       // +0x74
    uint8_t   m_field78;       // +0x78
    uint8_t   m_field79;       // +0x79
    uint8_t   m_field7A;       // +0x7A
    uint8_t   m_field7B;       // +0x7B
    uint32_t  m_flags;         // +0x7C
    uint32_t  m_field80;       // +0x80
    uint32_t  m_field84;       // +0x84

    PropSpawnParams();
};

#define PROP_SPAWN_STATIC_ASSERT(cond, name) typedef char assert_prop_spawn_##name[(cond) ? 1 : -1]
PROP_SPAWN_STATIC_ASSERT(sizeof(PropSpawnParams) == 0x88, size);
PROP_SPAWN_STATIC_ASSERT(__alignof(PropSpawnParams) == 8, alignment);
PROP_SPAWN_STATIC_ASSERT(offsetof(PropSpawnParams, m_worldMat) == 0x00, worldMat);
PROP_SPAWN_STATIC_ASSERT(offsetof(PropSpawnParams, m_linearVel) == 0x40, linearVel);
PROP_SPAWN_STATIC_ASSERT(offsetof(PropSpawnParams, m_angularVel) == 0x50, angularVel);
PROP_SPAWN_STATIC_ASSERT(offsetof(PropSpawnParams, m_propUid) == 0x60, propUid);
PROP_SPAWN_STATIC_ASSERT(offsetof(PropSpawnParams, m_sectorId) == 0x68, sectorId);
PROP_SPAWN_STATIC_ASSERT(offsetof(PropSpawnParams, m_field6C) == 0x6C, field6C);
PROP_SPAWN_STATIC_ASSERT(offsetof(PropSpawnParams, m_field70) == 0x70, field70);
PROP_SPAWN_STATIC_ASSERT(offsetof(PropSpawnParams, m_field74) == 0x74, field74);
PROP_SPAWN_STATIC_ASSERT(offsetof(PropSpawnParams, m_field78) == 0x78, field78);
PROP_SPAWN_STATIC_ASSERT(offsetof(PropSpawnParams, m_field79) == 0x79, field79);
PROP_SPAWN_STATIC_ASSERT(offsetof(PropSpawnParams, m_field7A) == 0x7A, field7A);
PROP_SPAWN_STATIC_ASSERT(offsetof(PropSpawnParams, m_field7B) == 0x7B, field7B);
PROP_SPAWN_STATIC_ASSERT(offsetof(PropSpawnParams, m_flags) == 0x7C, flags);
PROP_SPAWN_STATIC_ASSERT(offsetof(PropSpawnParams, m_field80) == 0x80, field80);
PROP_SPAWN_STATIC_ASSERT(offsetof(PropSpawnParams, m_field84) == 0x84, field84);
#undef PROP_SPAWN_STATIC_ASSERT

#endif
