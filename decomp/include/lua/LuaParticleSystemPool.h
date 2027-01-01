#ifndef DSF_LUA_PARTICLE_SYSTEM_POOL_H
#define DSF_LUA_PARTICLE_SYSTEM_POOL_H

#include "fx/ParticleSystemDesc.h"

class LuaParticleSystemPool {
public:
    void *callback_list_next;
    void *callback_list_prev;
    void *reset_callback;
    int32_t active_handles[64];
    uint64_t effect_uids[64];

    void RemoveSlot(int32_t index);
    void ApplySlotDesc(int32_t index, const ParticleSystemDesc *desc);
    ParticleSystemDesc GetSlotDesc(int32_t index) const;
};

DSF_LAYOUT_ASSERT(offsetof(LuaParticleSystemPool, reset_callback) == 8, particle_reset_callback);
DSF_LAYOUT_ASSERT(offsetof(LuaParticleSystemPool, active_handles) == 0x0C, particle_handles);
DSF_LAYOUT_ASSERT(offsetof(LuaParticleSystemPool, effect_uids) == 0x110, particle_effect_uids);
DSF_LAYOUT_ASSERT(sizeof(LuaParticleSystemPool) == 0x310, particle_pool_size);

extern LuaParticleSystemPool g_LuaParticleSystemPool;

#endif
