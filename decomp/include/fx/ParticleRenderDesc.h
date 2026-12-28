#ifndef DSF_FX_PARTICLE_RENDER_DESC_H
#define DSF_FX_PARTICLE_RENDER_DESC_H

#include "dsf_decomp.h"

struct ParticleRenderDesc {
    uint8_t  pad_000[0x40];                 // +0x000 (desc +0x2A0)
    Mat44f   color_variance;                // +0x040 (desc +0x2E0)
    Vec4f    color_time;                    // +0x080 (desc +0x320)
    Vec4f    intensity;                     // +0x090 (desc +0x330)
    Vec4f    rotation;                      // +0x0A0 (desc +0x340)
    Vec4f    rotation_variance;             // +0x0B0 (desc +0x350)
    Vec4f    rotation_time;                 // +0x0C0 (desc +0x360)
    Vec4f    scale_x;                       // +0x0D0 (desc +0x370)
    Vec4f    scale_xvariance;               // +0x0E0 (desc +0x380)
    Vec4f    scale_xtime;                   // +0x0F0 (desc +0x390)
    Vec4f    scale_y;                       // +0x100 (desc +0x3A0)
    Vec4f    scale_yvariance;               // +0x110 (desc +0x3B0)
    Vec4f    scale_ytime;                   // +0x120 (desc +0x3C0)
    Vec4f    animation_frame;               // +0x130 (desc +0x3D0)
    Vec4f    animation_frame_variance;      // +0x140 (desc +0x3E0)
    Vec4f    animation_frame_time;          // +0x150 (desc +0x3F0)
    uint32_t field_400[4];                  // +0x160 (desc +0x400)
    uint32_t pad_170[4];                    // +0x170 (desc +0x410)
    uint64_t material_uid;                  // +0x180 (desc +0x420)
    uint64_t texture_uid;                   // +0x188 (desc +0x428)
    int32_t  axial_billboards;              // +0x190 (desc +0x430)
    uint32_t enable_trails;                 // +0x194 (desc +0x434)
    int32_t  blend_func;                    // +0x198 (desc +0x438)
    int32_t  src_blend;                     // +0x19C (desc +0x43C)
    int32_t  dest_blend;                    // +0x1A0 (desc +0x440)
    int32_t  soft_particle;                 // +0x1A4 (desc +0x444)
    int32_t  low_res_particle;              // +0x1A8 (desc +0x448)
    int32_t  env_map_particle;              // +0x1AC (desc +0x44C)
    int32_t  lit_particle;                  // +0x1B0 (desc +0x450)
    int32_t  animation_random_start;        // +0x1B4 (desc +0x454)
    int32_t  animate_when_resting;          // +0x1B8 (desc +0x458)
    float    ambient_occlusion_power;       // +0x1BC (desc +0x45C)
    float    shadow_range;                  // +0x1C0 (desc +0x460)
    float    shadow_factor;                 // +0x1C4 (desc +0x464)
    float    field_468;                     // +0x1C8 (desc +0x468)
    uint32_t pad_1CC;                       // +0x1CC (desc +0x46C)
};

#define PARTICLE_RENDER_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]
PARTICLE_RENDER_STATIC_ASSERT(sizeof(ParticleRenderDesc) == 0x1D0, sz_render_desc);
#undef PARTICLE_RENDER_STATIC_ASSERT

#endif
