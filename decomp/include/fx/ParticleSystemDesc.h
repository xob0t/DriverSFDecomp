#ifndef DSF_PARTICLE_SYSTEM_DESC_SHARED_H
#define DSF_PARTICLE_SYSTEM_DESC_SHARED_H
#include "common/dsf_base.h"
#include "fx/ParticleRenderDesc.h"
#include <string.h>

struct ParticleEmitterDesc {
    Mat44f   emission_velocity;                    // +0x000
    Mat44f   emission_velocity_variance;           // +0x040
    Vec4f    position;                             // +0x080
    Vec4f    position_variance;                    // +0x090
    Vec4f    spherical_emission_coords;            // +0x0A0
    Vec4f    spherical_emission_coords_variance;   // +0x0B0
    Vec4f    emission_velocity_time;               // +0x0C0
    Vec4f    emission_rate;                        // +0x0D0
    Vec4f    emission_rate_variance;               // +0x0E0
    Vec4f    emission_rate_time;                   // +0x0F0
    float    particle_mass;                        // +0x100
    float    particle_mass_variance;               // +0x104
    float    particle_size;                        // +0x108
    float    particle_size_variance;               // +0x10C
    float    particle_lifetime;                    // +0x110
    float    particle_lifetime_variance;           // +0x114
    float    particle_elasticity;                  // +0x118
    float    particle_temperature;                 // +0x11C
    float    particle_temperature_variance;        // +0x120
    float    global_wind_factor;                   // +0x124
    float    local_wind_factor;                    // +0x128
    float    emitter_lifetime;                     // +0x12C
    float    emitter_initial_lifetime;             // +0x130
    int32_t  emitter_loop_counter;                 // +0x134
    uint32_t max_particles;                        // +0x138
    int32_t  spherical_emission;                   // +0x13C
    int32_t  use_spherical_emission_velocity;      // +0x140
    float    spherical_emission_velocity;          // +0x144
    float    spherical_emission_velocity_variance; // +0x148
    int32_t  emit_evenly_spaced;                   // +0x14C
    uint32_t is_visible;                           // +0x150
    float    visible_distance;                     // +0x154
    uint8_t  pad_158[0x18];                        // +0x158
    int32_t  attached_event;                       // +0x170
    uint8_t  attach_mode;                          // +0x174
    uint8_t  pad_175[0x1B];                        // +0x175 .. +0x18F
};
DSF_LAYOUT_ASSERT(sizeof(ParticleEmitterDesc) == 0x190, sz_emitter_desc);

struct ParticleVortexParams {
    Vec4f vortex_position;          // +0x00
    Vec4f vortex_axis;              // +0x10
    float vortex_max_radius;        // +0x20
    float vortex_max_intensity;     // +0x24
    float vortex_steepness;         // +0x28
    float vortex_axis_attraction;   // +0x2C
    float vortex_center_attraction; // +0x30
    uint32_t pad[3];                // +0x34 .. +0x3F
};
DSF_LAYOUT_ASSERT(sizeof(ParticleVortexParams) == 0x40, sz_vortex_params);

struct ParticleDoubleDensityParams {
    float rho0;      // +0x00
    float k;         // +0x04
    float k_near;    // +0x08
    float h;         // +0x0C
    float dt;        // +0x10
    float pad[3];    // +0x14 .. +0x1F
};
DSF_LAYOUT_ASSERT(sizeof(ParticleDoubleDensityParams) == 0x20, sz_dd_params);

struct ParticleGenericSolverParams {
    uint32_t words[0x44]; // 0x110 bytes (+0x190 .. +0x29F)
};
DSF_LAYOUT_ASSERT(sizeof(ParticleGenericSolverParams) == 0x110, sz_generic_params);

struct ParticleSystemDesc {
    Mat44f   emission_velocity;                    // +0x000
    Mat44f   emission_velocity_variance;           // +0x040
    Vec4f    position;                             // +0x080
    Vec4f    position_variance;                    // +0x090
    Vec4f    spherical_emission_coords;            // +0x0A0
    Vec4f    spherical_emission_coords_variance;   // +0x0B0
    Vec4f    emission_velocity_time;               // +0x0C0
    Vec4f    emission_rate;                        // +0x0D0
    Vec4f    emission_rate_variance;               // +0x0E0
    Vec4f    emission_rate_time;                   // +0x0F0
    float    particle_mass;                        // +0x100
    float    particle_mass_variance;               // +0x104
    float    particle_size;                        // +0x108
    float    particle_size_variance;               // +0x10C
    float    particle_lifetime;                    // +0x110
    float    particle_lifetime_variance;           // +0x114
    float    particle_elasticity;                  // +0x118
    float    particle_temperature;                 // +0x11C
    float    particle_temperature_variance;        // +0x120
    float    global_wind_factor;                   // +0x124
    float    local_wind_factor;                    // +0x128
    float    emitter_lifetime;                     // +0x12C
    float    emitter_initial_lifetime;             // +0x130
    int32_t  emitter_loop_counter;                 // +0x134
    uint32_t max_particles;                        // +0x138
    int32_t  spherical_emission;                   // +0x13C
    int32_t  use_spherical_emission_velocity;      // +0x140
    float    spherical_emission_velocity;          // +0x144
    float    spherical_emission_velocity_variance; // +0x148
    int32_t  emit_evenly_spaced;                   // +0x14C
    uint32_t is_visible;                           // +0x150
    float    visible_distance;                     // +0x154
    uint8_t  pad_158[0x18];                        // +0x158
    int32_t  attached_event;                       // +0x170
    uint8_t  attach_mode;                          // +0x174
    uint8_t  pad_175[0x1B];                        // +0x175 .. +0x18F

    Vec4f vortex_position; // +0x190
    Vec4f vortex_axis; // +0x1A0
    float vortex_max_radius; // +0x1B0
    float vortex_max_intensity; // +0x1B4
    float vortex_steepness; // +0x1B8
    float vortex_axis_attraction; // +0x1BC
    float vortex_center_attraction; // +0x1C0
    uint8_t pad_1c4[0xc];
    float double_density_rho0; // +0x1D0
    float double_density_k; // +0x1D4
    float double_density_k_near; // +0x1D8
    float double_density_h; // +0x1DC
    float double_density_dt; // +0x1E0
    uint8_t pad_1e4[0xc];
    Vec4f gravity_vector; // +0x1F0
    Vec4f additional_force; // +0x200
    Vec4f last_particle_position; // +0x210
    float viscosity_constant; // +0x220
    float pressure_advection; // +0x224
    float confinement; // +0x228
    float buoyancy_constant; // +0x22C
    float thermal_exchange; // +0x230
    float rest_area; // +0x234
    float rest_speed; // +0x238
    float min_split_mass; // +0x23C
    float min_split_size; // +0x240
    float impulse_scale_factor; // +0x244
    float emission_batch_time; // +0x248
    float rest_length; // +0x24C
    float elastic_constant; // +0x250
    float breakout_force; // +0x254
    int32_t enable_viscosity; // +0x258
    int32_t enable_gravity; // +0x25C
    int32_t enable_pressure_advection; // +0x260
    int32_t enable_buoyancy; // +0x264
    int32_t enable_thermal_exchange; // +0x268
    int32_t enable_pile_up; // +0x26C
    int32_t enable_vortex_force; // +0x270
    int32_t enable_double_density; // +0x274
    int32_t enable_splitting; // +0x278
    int32_t enable_impulse_exchange; // +0x27C
    int32_t enable_emission_in_batches; // +0x280
    int32_t enable_elastic_force; // +0x284
    int32_t enable_fixed_particles; // +0x288
    int32_t enable_cyclic_buffer; // +0x28C
    int32_t enable_dynamic_turbulence; // +0x290
    int32_t enable_rest_position_update; // +0x294
    uint8_t pad_298[0x8];
    ParticleRenderDesc render;                     // +0x2A0 .. +0x46F
    int32_t            solver_type;                // +0x470
    uint32_t           enable_collisions;          // +0x474
    uint32_t           extra_478;                  // +0x478
    uint32_t           start_sound_event_id;        // +0x47C
    uint32_t           stop_sound_event_id;         // +0x480
    uint32_t           pad_484[3];                 // +0x484 .. +0x48F

    // The solver records share a byte range with the individual settings.
    // Copy within the complete descriptor, including the reserved bytes.
    void CopyEmitter(const ParticleEmitterDesc &value) {
        memcpy(this, &value, sizeof(value));
    }

    void CopyVortex(const ParticleVortexParams &value) {
        memcpy(reinterpret_cast<unsigned char *>(this) + offsetof(ParticleSystemDesc, vortex_position),
               &value, sizeof(value));
    }

    void CopyDoubleDensity(const ParticleDoubleDensityParams &value) {
        memcpy(reinterpret_cast<unsigned char *>(this) + offsetof(ParticleSystemDesc, double_density_rho0),
               &value, sizeof(value));
    }

    void CopyGenericSolver(const ParticleGenericSolverParams &value) {
        memcpy(reinterpret_cast<unsigned char *>(this) + offsetof(ParticleSystemDesc, vortex_position),
               &value, sizeof(value));
    }

    ParticleSystemDesc();

    // GetSlotDesc writes the complete output before the caller reads it.
    enum Initialization { OutputBuffer };
    explicit ParticleSystemDesc(Initialization) {}
};

DSF_LAYOUT_ASSERT(offsetof(ParticleEmitterDesc, position) == 0x80, off_particle_position);
DSF_LAYOUT_ASSERT(sizeof(ParticleSystemDesc) == 0x490, sz_particle_system_desc);
DSF_LAYOUT_ASSERT(offsetof(ParticleSystemDesc, emission_velocity) == 0x000, off_desc_emitter);
DSF_LAYOUT_ASSERT(offsetof(ParticleSystemDesc, position) == 0x080, off_desc_position);
DSF_LAYOUT_ASSERT(offsetof(ParticleSystemDesc, vortex_position) == 0x190, off_desc_solver);
DSF_LAYOUT_ASSERT(offsetof(ParticleSystemDesc, double_density_rho0) == 0x1d0, off_desc_density);
DSF_LAYOUT_ASSERT(offsetof(ParticleSystemDesc, gravity_vector) == 0x1f0, off_desc_gravity);
DSF_LAYOUT_ASSERT(offsetof(ParticleSystemDesc, enable_viscosity) == 0x258, off_desc_flags);
DSF_LAYOUT_ASSERT(offsetof(ParticleSystemDesc, render) == 0x2a0, off_desc_render);
DSF_LAYOUT_ASSERT(offsetof(ParticleSystemDesc, start_sound_event_id) == 0x47c, off_particle_start_sound);
DSF_LAYOUT_ASSERT(offsetof(ParticleSystemDesc, stop_sound_event_id) == 0x480, off_particle_stop_sound);
DSF_LAYOUT_ASSERT(sizeof(ParticleEmitterDesc) == offsetof(ParticleSystemDesc, vortex_position), emitter_span);
DSF_LAYOUT_ASSERT(offsetof(ParticleSystemDesc, vortex_position) + sizeof(ParticleVortexParams) == offsetof(ParticleSystemDesc, double_density_rho0), vortex_span);
DSF_LAYOUT_ASSERT(offsetof(ParticleSystemDesc, double_density_rho0) + sizeof(ParticleDoubleDensityParams) == offsetof(ParticleSystemDesc, gravity_vector), density_span);
DSF_LAYOUT_ASSERT(offsetof(ParticleSystemDesc, vortex_position) + sizeof(ParticleGenericSolverParams) == offsetof(ParticleSystemDesc, render), solver_span);

#endif
