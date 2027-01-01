#include "lua/ParticleBlend.h"
#include "lua/LuaParticleSystemPool.h"

struct lua_State;
extern "C" void *__cdecl luaL_checkudata(lua_State *, int, const char *);
extern "C" float __cdecl lua_tonumber(lua_State *, int);
extern "C" int __cdecl lua_tointeger(lua_State *, int);
extern "C" const char *__cdecl lua_tolstring(lua_State *, int, size_t *);

template <float ParticleSystemDesc::*Field>
static __forceinline int SetParticleNumber(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    desc.*Field = lua_tonumber(L, 2);
    index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    g_LuaParticleSystemPool.ApplySlotDesc(*index, &desc);
    return 0;
}

template <int32_t ParticleSystemDesc::*Field>
static __forceinline int SetParticleFlag(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    desc.*Field = lua_tointeger(L, 2);
    index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    g_LuaParticleSystemPool.ApplySlotDesc(*index, &desc);
    return 0;
}

template <int32_t ParticleRenderDesc::*Field>
static __forceinline int SetParticleRenderFlag(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    desc.render.*Field = lua_tointeger(L, 2);
    index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    g_LuaParticleSystemPool.ApplySlotDesc(*index, &desc);
    return 0;
}

template <float ParticleRenderDesc::*Field>
static __forceinline int SetParticleRenderNumber(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    desc.render.*Field = lua_tonumber(L, 2);
    index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    g_LuaParticleSystemPool.ApplySlotDesc(*index, &desc);
    return 0;
}

// FUNCTION: DRIVER 0x0061E750
int __cdecl LuaWrap_particleSystem_Set_doubleDensityDt(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::double_density_dt>(L);
}

// FUNCTION: DRIVER 0x0061E840
int __cdecl LuaWrap_particleSystem_Set_doubleDensityK(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::double_density_k>(L);
}

// FUNCTION: DRIVER 0x0061E930
int __cdecl LuaWrap_particleSystem_Set_doubleDensityKNear(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::double_density_k_near>(L);
}

// FUNCTION: DRIVER 0x0061EA20
int __cdecl LuaWrap_particleSystem_Set_doubleDensityH(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::double_density_h>(L);
}

// FUNCTION: DRIVER 0x0061EB10
int __cdecl LuaWrap_particleSystem_Set_doubleDensityRho0(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::double_density_rho0>(L);
}

// FUNCTION: DRIVER 0x0061EFF0
int __cdecl LuaWrap_particleSystem_Set_vortexMaxRadius(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::vortex_max_radius>(L);
}

// FUNCTION: DRIVER 0x0061F0E0
int __cdecl LuaWrap_particleSystem_Set_vortexMaxIntensity(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::vortex_max_intensity>(L);
}

// FUNCTION: DRIVER 0x0061F1D0
int __cdecl LuaWrap_particleSystem_Set_vortexSteepness(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::vortex_steepness>(L);
}

// FUNCTION: DRIVER 0x0061F2C0
int __cdecl LuaWrap_particleSystem_Set_vortexAxisAttraction(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::vortex_axis_attraction>(L);
}

// FUNCTION: DRIVER 0x0061F3B0
int __cdecl LuaWrap_particleSystem_Set_vortexCenterAttraction(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::vortex_center_attraction>(L);
}

// FUNCTION: DRIVER 0x0061F930
int __cdecl LuaWrap_particleSystem_Set_visibleDistance(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::visible_distance>(L);
}

// FUNCTION: DRIVER 0x0061FA20
int __cdecl LuaWrap_particleSystem_Set_particleElasticity(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::particle_elasticity>(L);
}

// FUNCTION: DRIVER 0x0061FB10
int __cdecl LuaWrap_particleSystem_Set_particleLifeTime(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::particle_lifetime>(L);
}

// FUNCTION: DRIVER 0x0061FC00
int __cdecl LuaWrap_particleSystem_Set_particleLifeTimeVariance(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::particle_lifetime_variance>(L);
}

// FUNCTION: DRIVER 0x0061FCF0
int __cdecl LuaWrap_particleSystem_Set_particleMass(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::particle_mass>(L);
}

// FUNCTION: DRIVER 0x0061FDE0
int __cdecl LuaWrap_particleSystem_Set_particleMassVariance(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::particle_mass_variance>(L);
}

// FUNCTION: DRIVER 0x0061FED0
int __cdecl LuaWrap_particleSystem_Set_particleSize(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::particle_size>(L);
}

// FUNCTION: DRIVER 0x0061FFC0
int __cdecl LuaWrap_particleSystem_Set_particleSizeVariance(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::particle_size_variance>(L);
}

// FUNCTION: DRIVER 0x006200B0
int __cdecl LuaWrap_particleSystem_Set_particleTemperature(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::particle_temperature>(L);
}

// FUNCTION: DRIVER 0x006201A0
int __cdecl LuaWrap_particleSystem_Set_particleTemperatureVariance(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::particle_temperature_variance>(L);
}

// FUNCTION: DRIVER 0x00620290
int __cdecl LuaWrap_particleSystem_Set_globalWindFactor(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::global_wind_factor>(L);
}

// FUNCTION: DRIVER 0x00620380
int __cdecl LuaWrap_particleSystem_Set_localWindFactor(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::local_wind_factor>(L);
}

// FUNCTION: DRIVER 0x00620470
int __cdecl LuaWrap_particleSystem_Set_buoyancyConstant(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::buoyancy_constant>(L);
}

// FUNCTION: DRIVER 0x00620560
int __cdecl LuaWrap_particleSystem_Set_confinement(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::confinement>(L);
}

// FUNCTION: DRIVER 0x00620650
int __cdecl LuaWrap_particleSystem_Set_emissionBatchTime(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::emission_batch_time>(L);
}

// FUNCTION: DRIVER 0x00620740
int __cdecl LuaWrap_particleSystem_Set_impulseScaleFactor(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::impulse_scale_factor>(L);
}

// FUNCTION: DRIVER 0x00620830
int __cdecl LuaWrap_particleSystem_Set_minSplitMass(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::min_split_mass>(L);
}

// FUNCTION: DRIVER 0x00620920
int __cdecl LuaWrap_particleSystem_Set_minSplitSize(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::min_split_size>(L);
}

// FUNCTION: DRIVER 0x00620A10
int __cdecl LuaWrap_particleSystem_Set_pressureAdvection(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::pressure_advection>(L);
}

// FUNCTION: DRIVER 0x00620B00
int __cdecl LuaWrap_particleSystem_Set_restArea(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::rest_area>(L);
}

// FUNCTION: DRIVER 0x00620BF0
int __cdecl LuaWrap_particleSystem_Set_restSpeed(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::rest_speed>(L);
}

// FUNCTION: DRIVER 0x00620CE0
int __cdecl LuaWrap_particleSystem_Set_thermalExchange(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::thermal_exchange>(L);
}

// FUNCTION: DRIVER 0x00620DD0
int __cdecl LuaWrap_particleSystem_Set_viscosityConstant(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::viscosity_constant>(L);
}

// FUNCTION: DRIVER 0x00620EC0
int __cdecl LuaWrap_particleSystem_Set_elasticConstant(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::elastic_constant>(L);
}

// FUNCTION: DRIVER 0x00620FB0
int __cdecl LuaWrap_particleSystem_Set_restLength(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::rest_length>(L);
}

// FUNCTION: DRIVER 0x006210A0
int __cdecl LuaWrap_particleSystem_Set_breakoutForce(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::breakout_force>(L);
}

// FUNCTION: DRIVER 0x00621190
int __cdecl LuaWrap_particleSystem_Set_enableBuoyancy(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::enable_buoyancy>(L);
}

// FUNCTION: DRIVER 0x00621280
int __cdecl LuaWrap_particleSystem_Set_enableCyclicBuffer(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::enable_cyclic_buffer>(L);
}

// FUNCTION: DRIVER 0x00621370
int __cdecl LuaWrap_particleSystem_Set_enableDoubleDensity(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::enable_double_density>(L);
}

// FUNCTION: DRIVER 0x00621460
int __cdecl LuaWrap_particleSystem_Set_enableDynamicTurbulence(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::enable_dynamic_turbulence>(L);
}

// FUNCTION: DRIVER 0x00621550
int __cdecl LuaWrap_particleSystem_Set_enableEmissionInBatches(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::enable_emission_in_batches>(L);
}

// FUNCTION: DRIVER 0x00621640
int __cdecl LuaWrap_particleSystem_Set_enableGravity(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::enable_gravity>(L);
}

// FUNCTION: DRIVER 0x00621730
int __cdecl LuaWrap_particleSystem_Set_enableImpulseExchange(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::enable_impulse_exchange>(L);
}

// FUNCTION: DRIVER 0x00621820
int __cdecl LuaWrap_particleSystem_Set_enablePileUp(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::enable_pile_up>(L);
}

// FUNCTION: DRIVER 0x00621910
int __cdecl LuaWrap_particleSystem_Set_enablePressureAdvection(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::enable_pressure_advection>(L);
}

// FUNCTION: DRIVER 0x00621A00
int __cdecl LuaWrap_particleSystem_Set_enableRestPositionUpdate(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::enable_rest_position_update>(L);
}

// FUNCTION: DRIVER 0x00621AF0
int __cdecl LuaWrap_particleSystem_Set_enableSplitting(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::enable_splitting>(L);
}

// FUNCTION: DRIVER 0x00621BE0
int __cdecl LuaWrap_particleSystem_Set_enableThermalExchange(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::enable_thermal_exchange>(L);
}

// FUNCTION: DRIVER 0x00621CD0
int __cdecl LuaWrap_particleSystem_Set_enableViscosity(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::enable_viscosity>(L);
}

// FUNCTION: DRIVER 0x00621DC0
int __cdecl LuaWrap_particleSystem_Set_enableVortexForce(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::enable_vortex_force>(L);
}

// FUNCTION: DRIVER 0x00621EB0
int __cdecl LuaWrap_particleSystem_Set_enableElasticForce(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::enable_elastic_force>(L);
}

// FUNCTION: DRIVER 0x00621FA0
int __cdecl LuaWrap_particleSystem_Set_enableFixedParticles(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::enable_fixed_particles>(L);
}

// FUNCTION: DRIVER 0x006227F0
int __cdecl LuaWrap_particleSystem_Set_emitterLifeTime(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::emitter_lifetime>(L);
}

// FUNCTION: DRIVER 0x006228E0
int __cdecl LuaWrap_particleSystem_Set_emitterInitialLifeTime(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::emitter_initial_lifetime>(L);
}

// FUNCTION: DRIVER 0x00622F20
int __cdecl LuaWrap_particleSystem_Set_sphericalEmissionVelocity(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::spherical_emission_velocity>(L);
}

// FUNCTION: DRIVER 0x00623010
int __cdecl LuaWrap_particleSystem_Set_sphericalEmissionVelocityVariance(lua_State *L) {
    return SetParticleNumber<&ParticleSystemDesc::spherical_emission_velocity_variance>(L);
}

// FUNCTION: DRIVER 0x0061EC00
int __cdecl LuaWrap_particleSystem_Set_enableCollisions(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    desc.enable_collisions = lua_tointeger(L, 2) != 0;
    index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    g_LuaParticleSystemPool.ApplySlotDesc(*index, &desc);
    return 0;
}

// FUNCTION: DRIVER 0x0061F600
int __cdecl LuaWrap_particleSystem_Set_blendFunc(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    desc.render.blend_func = ParticleSystem_ParseBlendFunc(lua_tolstring(L, 2, 0));
    index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    g_LuaParticleSystemPool.ApplySlotDesc(*index, &desc);
    return 0;
}

// FUNCTION: DRIVER 0x0061F710
int __cdecl LuaWrap_particleSystem_Set_srcBlend(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    desc.render.src_blend = ParticleSystem_ParseBlendFactor(lua_tolstring(L, 2, 0));
    index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    g_LuaParticleSystemPool.ApplySlotDesc(*index, &desc);
    return 0;
}

// FUNCTION: DRIVER 0x0061F820
int __cdecl LuaWrap_particleSystem_Set_destBlend(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    desc.render.dest_blend = ParticleSystem_ParseBlendFactor(lua_tolstring(L, 2, 0));
    index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    g_LuaParticleSystemPool.ApplySlotDesc(*index, &desc);
    return 0;
}

// FUNCTION: DRIVER 0x006229D0
int __cdecl LuaWrap_particleSystem_Set_emitterLoopCounter(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::emitter_loop_counter>(L);
}

// FUNCTION: DRIVER 0x00622AC0
int __cdecl LuaWrap_particleSystem_Set_attachedEvent(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::attached_event>(L);
}

// FUNCTION: DRIVER 0x00622E30
int __cdecl LuaWrap_particleSystem_Set_sphericalEmission(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::spherical_emission>(L);
}

// FUNCTION: DRIVER 0x00623100
int __cdecl LuaWrap_particleSystem_Set_useSphericalEmissionVelocity(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::use_spherical_emission_velocity>(L);
}

// FUNCTION: DRIVER 0x006231F0
int __cdecl LuaWrap_particleSystem_Set_emitEvenlySpaced(lua_State *L) {
    return SetParticleFlag<&ParticleSystemDesc::emit_evenly_spaced>(L);
}

// FUNCTION: DRIVER 0x006241E0
int __cdecl LuaWrap_particleSystem_set_animationRandomStart(lua_State *L) {
    return SetParticleRenderFlag<&ParticleRenderDesc::animation_random_start>(L);
}

// FUNCTION: DRIVER 0x006242D0
int __cdecl LuaWrap_particleSystem_set_animateWhenResting(lua_State *L) {
    return SetParticleRenderFlag<&ParticleRenderDesc::animate_when_resting>(L);
}

// FUNCTION: DRIVER 0x006243C0
int __cdecl LuaWrap_particleSystem_set_ambientOcclusionPower(lua_State *L) {
    return SetParticleRenderNumber<&ParticleRenderDesc::ambient_occlusion_power>(L);
}

// FUNCTION: DRIVER 0x006244B0
int __cdecl LuaWrap_particleSystem_set_shadowRange(lua_State *L) {
    return SetParticleRenderNumber<&ParticleRenderDesc::shadow_range>(L);
}

// FUNCTION: DRIVER 0x006245A0
int __cdecl LuaWrap_particleSystem_set_shadowFactor(lua_State *L) {
    return SetParticleRenderNumber<&ParticleRenderDesc::shadow_factor>(L);
}

// FUNCTION: DRIVER 0x00624690
int __cdecl LuaWrap_particleSystem_set_litParticle(lua_State *L) {
    return SetParticleRenderFlag<&ParticleRenderDesc::lit_particle>(L);
}

// FUNCTION: DRIVER 0x00624780
int __cdecl LuaWrap_particleSystem_set_axialBillboards(lua_State *L) {
    return SetParticleRenderFlag<&ParticleRenderDesc::axial_billboards>(L);
}

// FUNCTION: DRIVER 0x00624870
int __cdecl LuaWrap_particleSystem_set_enableTrails(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    desc.render.enable_trails = lua_tointeger(L, 2);
    index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    g_LuaParticleSystemPool.ApplySlotDesc(*index, &desc);
    return 0;
}

// FUNCTION: DRIVER 0x00624960
int __cdecl LuaWrap_particleSystem_set_softParticle(lua_State *L) {
    return SetParticleRenderFlag<&ParticleRenderDesc::soft_particle>(L);
}

// FUNCTION: DRIVER 0x00624A50
int __cdecl LuaWrap_particleSystem_set_lowResParticle(lua_State *L) {
    return SetParticleRenderFlag<&ParticleRenderDesc::low_res_particle>(L);
}

// FUNCTION: DRIVER 0x00624B40
int __cdecl LuaWrap_particleSystem_set_envMapParticle(lua_State *L) {
    return SetParticleRenderFlag<&ParticleRenderDesc::env_map_particle>(L);
}

// FUNCTION: DRIVER 0x0061E6F0 SIZE 0x3
int __cdecl LuaWrap_ParticleSystem_getDebugEventPosition(lua_State *) {
    return 0;
}

// FUNCTION: DRIVER 0x0061E700 SIZE 0x18
int __cdecl LuaWrap_ParticleSystem_stopDebugEvents(lua_State *) {
    for (int i = 0; i < 64; ++i)
        g_LuaParticleSystemPool.RemoveSlot(i);
    return 0;
}

// FUNCTION: DRIVER 0x0061E720 SIZE 0x24
int __cdecl LuaWrap_particleSystem_remove(lua_State *L) {
    int32_t *slot = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    g_LuaParticleSystemPool.RemoveSlot(*slot);
    return 0;
}
