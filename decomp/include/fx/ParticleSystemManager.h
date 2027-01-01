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

    uint8_t m_pad_9D210[0xA01E8 - 0x9D210];
    int32_t m_allocatedCount;
    uint8_t m_pad_A01EC[0x84];
    int32_t m_releasedCount;

    bool8_t HasCapacity(uint32_t requested) const;
    bool IsSystemActive(uint32_t handle);
    void ApplySystemDesc(uint32_t handle, const ParticleSystemDesc *desc);
    void OverwriteEffectDescByUid(uint64_t uid, const ParticleSystemDesc *desc);
    ParticleSystemDesc GetSystemDesc(uint32_t handle);
    bool IsSystemActiveHandle(ParticleHandle handle);

};

DSF_LAYOUT_ASSERT(offsetof(ParticleSystemManager, m_emitters) == 0x9D110, ParticleSystemManager_m_emitters);

DSF_LAYOUT_ASSERT(offsetof(ParticleSystemManager, m_allocatedCount) == 0xA01E8, particle_allocated);
DSF_LAYOUT_ASSERT(offsetof(ParticleSystemManager, m_releasedCount) == 0xA0270, particle_released);

struct ParticleSpawnRequest {
    ParticleSystemDesc desc;
    Vec4f groundPlane;
    void *attachment;
    uint32_t reserved;
    uint32_t eventLo, eventHi;
    float scale;
    uint32_t param7, param8;
    uint8_t flagA, flagC, flagB;

    void Construct(const ParticleSystemDesc *source, void *object, uint32_t lo, uint32_t hi,
                   uint8_t a, float size, uint32_t p7, uint32_t p8, uint8_t b,
                   const Vec4f *plane, uint8_t c);
};

DSF_LAYOUT_ASSERT(offsetof(ParticleSpawnRequest, groundPlane) == 0x490, ParticleSpawnRequest_groundPlane);
DSF_LAYOUT_ASSERT(offsetof(ParticleSpawnRequest, attachment) == 0x4A0, ParticleSpawnRequest_attachment);
DSF_LAYOUT_ASSERT(offsetof(ParticleSpawnRequest, eventLo) == 0x4A8, ParticleSpawnRequest_eventLo);
DSF_LAYOUT_ASSERT(offsetof(ParticleSpawnRequest, eventHi) == 0x4AC, ParticleSpawnRequest_eventHi);
DSF_LAYOUT_ASSERT(offsetof(ParticleSpawnRequest, scale) == 0x4B0, ParticleSpawnRequest_scale);
DSF_LAYOUT_ASSERT(offsetof(ParticleSpawnRequest, param7) == 0x4B4, ParticleSpawnRequest_param7);
DSF_LAYOUT_ASSERT(offsetof(ParticleSpawnRequest, param8) == 0x4B8, ParticleSpawnRequest_param8);
DSF_LAYOUT_ASSERT(offsetof(ParticleSpawnRequest, flagA) == 0x4BC, ParticleSpawnRequest_flagA);
DSF_LAYOUT_ASSERT(offsetof(ParticleSpawnRequest, flagC) == 0x4BD, ParticleSpawnRequest_flagC);
DSF_LAYOUT_ASSERT(offsetof(ParticleSpawnRequest, flagB) == 0x4BE, ParticleSpawnRequest_flagB);
DSF_LAYOUT_ASSERT(sizeof(ParticleSpawnRequest) == 0x4C0, spawn_request_size);

struct ParticleRecord {
    uint32_t words[25];
    float values[4];
    uint8_t flags[4];

    ParticleRecord &Copy(const ParticleRecord &src);
};

DSF_LAYOUT_ASSERT(offsetof(ParticleRecord, values) == 0x64, particle_values);
DSF_LAYOUT_ASSERT(offsetof(ParticleRecord, flags) == 0x74, particle_flags);
DSF_LAYOUT_ASSERT(sizeof(ParticleRecord) == 0x78, particle_record_size);

#endif
