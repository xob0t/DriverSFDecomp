#ifndef DSF_DECOMP_WORLD_PROP_SMASH_CONTEXT_H
#define DSF_DECOMP_WORLD_PROP_SMASH_CONTEXT_H

#include "dsf_decomp.h"
#include <stddef.h>
#include <string.h>

struct PropSmashContext {
    Vec4f    m_hitPos;     // +0x00
    Vec4f    m_impulse;    // +0x10
    float    m_field20;    // +0x20
    uint32_t m_field24;    // +0x24
    int32_t  m_field28;    // +0x28
    bool8_t  m_forceSmash; // +0x2C
    uint8_t  m_flag2D;     // +0x2D
    uint8_t  m_flag2E;     // +0x2E
    uint8_t  m_flag2F;     // +0x2F
    uint32_t m_field30;    // +0x30
    float    m_field34;    // +0x34
    bool     m_flag38;     // +0x38
    uint8_t  m_pad39[3];   // +0x39
    uint32_t m_field3C;    // +0x3C

    __declspec(noinline) PropSmashContext();
};

class SceneResource;

struct StaticPropHandle {
    SceneResource *m_sector;
    uint32_t       m_propIndex;
};

struct StaticPropSmashContext : public PropSmashContext {
    StaticPropHandle m_handle; // +0x40

    StaticPropSmashContext();
    explicit StaticPropSmashContext(const StaticPropHandle *handle) {
        if (handle) {
            m_handle = *handle;
        } else {
            memset(&m_handle, 0, sizeof(m_handle));
        }
    }
};

typedef char assert_prop_smash_force[offsetof(PropSmashContext, m_forceSmash) == 0x2C ? 1 : -1];
typedef char assert_prop_smash_size[sizeof(PropSmashContext) == 0x40 ? 1 : -1];
typedef char assert_static_prop_sector[offsetof(StaticPropSmashContext, m_handle.m_sector) == 0x40 ? 1 : -1];
typedef char assert_static_prop_index[offsetof(StaticPropSmashContext, m_handle.m_propIndex) == 0x44 ? 1 : -1];
typedef char assert_static_prop_smash_size[sizeof(StaticPropSmashContext) == 0x48 ? 1 : -1];

#define DSF_PROP_SMASH_CTX_STATIC_ASSERT(cond, name) typedef char dsf_prop_smash_ctx_sa_##name[(cond) ? 1 : -1]
DSF_PROP_SMASH_CTX_STATIC_ASSERT(sizeof(PropSmashContext) == 0x40, PropSmashContext_size);
DSF_PROP_SMASH_CTX_STATIC_ASSERT(offsetof(PropSmashContext, m_hitPos) == 0, PropSmashContext_m_hitPos);
DSF_PROP_SMASH_CTX_STATIC_ASSERT(offsetof(PropSmashContext, m_impulse) == 0x10, PropSmashContext_m_impulse);
DSF_PROP_SMASH_CTX_STATIC_ASSERT(offsetof(PropSmashContext, m_forceSmash) == 0x2C, PropSmashContext_m_forceSmash);
DSF_PROP_SMASH_CTX_STATIC_ASSERT(offsetof(PropSmashContext, m_flag38) == 0x38, PropSmashContext_m_flag38);
DSF_PROP_SMASH_CTX_STATIC_ASSERT(offsetof(PropSmashContext, m_field3C) == 0x3C, PropSmashContext_m_field3C);
DSF_PROP_SMASH_CTX_STATIC_ASSERT(sizeof(StaticPropSmashContext) == 0x48, StaticPropSmashContext_size);
#undef DSF_PROP_SMASH_CTX_STATIC_ASSERT

#endif
