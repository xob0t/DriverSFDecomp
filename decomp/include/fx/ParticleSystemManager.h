#ifndef DSF_PARTICLE_SYSTEM_MANAGER_SHARED_H
#define DSF_PARTICLE_SYSTEM_MANAGER_SHARED_H
#include "common/dsf_base.h"
#include "fx/ParticleSystemDesc.h"

struct ParticleHandle {
    uint32_t m_id;
    ParticleHandle() : m_id(0) {}
    ParticleHandle(uint32_t v) : m_id(v) {}
};

DSF_LAYOUT_ASSERT(sizeof(ParticleHandle) == 0x04, ParticleHandle_size);

class ParticleSystemManager {
public:
    uint8_t  m_pad_00000[0x9D110]; // +0x00000..+0x9D10F
    void    *m_emitters[64];       // +0x9D110..+0x9D20F

    bool IsSystemActive(uint32_t handle);
    ParticleSystemDesc GetSystemDesc(uint32_t handle);
    bool IsSystemActiveHandle(ParticleHandle handle);
    ParticleSystemDesc GetSystemDescHandle(ParticleHandle handle);
};

DSF_LAYOUT_ASSERT(offsetof(ParticleSystemManager, m_emitters) == 0x9D110, ParticleSystemManager_m_emitters);

#endif
