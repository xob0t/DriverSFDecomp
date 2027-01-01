#include "lua/LuaParticleSystemPool.h"

struct lua_State;
extern "C" void *__cdecl luaL_checkudata(lua_State *, int, const char *);
extern "C" void __cdecl lua_pushnumber(lua_State *, float);

template <float ParticleSystemDesc::*Field>
static __forceinline int PushParticleNumber(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    lua_pushnumber(L, desc.*Field);
    return 1;
}

template <float ParticleRenderDesc::*Field>
static __forceinline int PushParticleRenderNumber(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    lua_pushnumber(L, desc.render.*Field);
    return 1;
}

// FUNCTION: DRIVER 0x0061E7D0
int __cdecl LuaWrap_particleSystem_Get_doubleDensityDt(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::double_density_dt>(L);
}

// FUNCTION: DRIVER 0x0061E8C0
int __cdecl LuaWrap_particleSystem_Get_doubleDensityK(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::double_density_k>(L);
}

// FUNCTION: DRIVER 0x0061E9B0
int __cdecl LuaWrap_particleSystem_Get_doubleDensityKNear(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::double_density_k_near>(L);
}

// FUNCTION: DRIVER 0x0061EAA0
int __cdecl LuaWrap_particleSystem_Get_doubleDensityH(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::double_density_h>(L);
}

// FUNCTION: DRIVER 0x0061EB90
int __cdecl LuaWrap_particleSystem_Get_doubleDensityRho0(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::double_density_rho0>(L);
}

// FUNCTION: DRIVER 0x0061F070
int __cdecl LuaWrap_particleSystem_Get_vortexMaxRadius(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::vortex_max_radius>(L);
}

// FUNCTION: DRIVER 0x0061F160
int __cdecl LuaWrap_particleSystem_Get_vortexMaxIntensity(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::vortex_max_intensity>(L);
}

// FUNCTION: DRIVER 0x0061F250
int __cdecl LuaWrap_particleSystem_Get_vortexSteepness(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::vortex_steepness>(L);
}

// FUNCTION: DRIVER 0x0061F340
int __cdecl LuaWrap_particleSystem_Get_vortexAxisAttraction(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::vortex_axis_attraction>(L);
}

// FUNCTION: DRIVER 0x0061F430
int __cdecl LuaWrap_particleSystem_Get_vortexCenterAttraction(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::vortex_center_attraction>(L);
}

// FUNCTION: DRIVER 0x0061F9B0
int __cdecl LuaWrap_particleSystem_Get_visibleDistance(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::visible_distance>(L);
}

// FUNCTION: DRIVER 0x0061FAA0
int __cdecl LuaWrap_particleSystem_Get_particleElasticity(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::particle_elasticity>(L);
}

// FUNCTION: DRIVER 0x0061FB90
int __cdecl LuaWrap_particleSystem_Get_particleLifeTime(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::particle_lifetime>(L);
}

// FUNCTION: DRIVER 0x0061FC80
int __cdecl LuaWrap_particleSystem_Get_particleLifeTimeVariance(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::particle_lifetime_variance>(L);
}

// FUNCTION: DRIVER 0x0061FD70
int __cdecl LuaWrap_particleSystem_Get_particleMass(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::particle_mass>(L);
}

// FUNCTION: DRIVER 0x0061FE60
int __cdecl LuaWrap_particleSystem_Get_particleMassVariance(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::particle_mass_variance>(L);
}

// FUNCTION: DRIVER 0x0061FF50
int __cdecl LuaWrap_particleSystem_Get_particleSize(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::particle_size>(L);
}

// FUNCTION: DRIVER 0x00620040
int __cdecl LuaWrap_particleSystem_Get_particleSizeVariance(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::particle_size_variance>(L);
}

// FUNCTION: DRIVER 0x00620130
int __cdecl LuaWrap_particleSystem_Get_particleTemperature(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::particle_temperature>(L);
}

// FUNCTION: DRIVER 0x00620220
int __cdecl LuaWrap_particleSystem_Get_particleTemperatureVariance(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::particle_temperature_variance>(L);
}

// FUNCTION: DRIVER 0x00620310
int __cdecl LuaWrap_particleSystem_Get_globalWindFactor(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::global_wind_factor>(L);
}

// FUNCTION: DRIVER 0x00620400
int __cdecl LuaWrap_particleSystem_Get_localWindFactor(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::local_wind_factor>(L);
}

// FUNCTION: DRIVER 0x006204F0
int __cdecl LuaWrap_particleSystem_Get_buoyancyConstant(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::buoyancy_constant>(L);
}

// FUNCTION: DRIVER 0x006205E0
int __cdecl LuaWrap_particleSystem_Get_confinement(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::confinement>(L);
}

// FUNCTION: DRIVER 0x006206D0
int __cdecl LuaWrap_particleSystem_Get_emissionBatchTime(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::emission_batch_time>(L);
}

// FUNCTION: DRIVER 0x006207C0
int __cdecl LuaWrap_particleSystem_Get_impulseScaleFactor(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::impulse_scale_factor>(L);
}

// FUNCTION: DRIVER 0x006208B0
int __cdecl LuaWrap_particleSystem_Get_minSplitMass(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::min_split_mass>(L);
}

// FUNCTION: DRIVER 0x006209A0
int __cdecl LuaWrap_particleSystem_Get_minSplitSize(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::min_split_size>(L);
}

// FUNCTION: DRIVER 0x00620A90
int __cdecl LuaWrap_particleSystem_Get_pressureAdvection(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::pressure_advection>(L);
}

// FUNCTION: DRIVER 0x00620B80
int __cdecl LuaWrap_particleSystem_Get_restArea(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::rest_area>(L);
}

// FUNCTION: DRIVER 0x00620C70
int __cdecl LuaWrap_particleSystem_Get_restSpeed(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::rest_speed>(L);
}

// FUNCTION: DRIVER 0x00620D60
int __cdecl LuaWrap_particleSystem_Get_thermalExchange(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::thermal_exchange>(L);
}

// FUNCTION: DRIVER 0x00620E50
int __cdecl LuaWrap_particleSystem_Get_viscosityConstant(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::viscosity_constant>(L);
}

// FUNCTION: DRIVER 0x00620F40
int __cdecl LuaWrap_particleSystem_Get_elasticConstant(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::elastic_constant>(L);
}

// FUNCTION: DRIVER 0x00621030
int __cdecl LuaWrap_particleSystem_Get_restLength(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::rest_length>(L);
}

// FUNCTION: DRIVER 0x00621120
int __cdecl LuaWrap_particleSystem_Get_breakoutForce(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::breakout_force>(L);
}

// FUNCTION: DRIVER 0x00622870
int __cdecl LuaWrap_particleSystem_Get_emitterLifeTime(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::emitter_lifetime>(L);
}

// FUNCTION: DRIVER 0x00622960
int __cdecl LuaWrap_particleSystem_Get_emitterInitialLifeTime(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::emitter_initial_lifetime>(L);
}

// FUNCTION: DRIVER 0x00622FA0
int __cdecl LuaWrap_particleSystem_Get_sphericalEmissionVelocity(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::spherical_emission_velocity>(L);
}

// FUNCTION: DRIVER 0x00623090
int __cdecl LuaWrap_particleSystem_Get_sphericalEmissionVelocityVariance(lua_State *L) {
    return PushParticleNumber<&ParticleSystemDesc::spherical_emission_velocity_variance>(L);
}

// FUNCTION: DRIVER 0x00624440
int __cdecl LuaWrap_particleSystem_get_ambientOcclusionPower(lua_State *L) {
    return PushParticleRenderNumber<&ParticleRenderDesc::ambient_occlusion_power>(L);
}

// FUNCTION: DRIVER 0x00624530
int __cdecl LuaWrap_particleSystem_get_shadowRange(lua_State *L) {
    return PushParticleRenderNumber<&ParticleRenderDesc::shadow_range>(L);
}

// FUNCTION: DRIVER 0x00624620
int __cdecl LuaWrap_particleSystem_get_shadowFactor(lua_State *L) {
    return PushParticleRenderNumber<&ParticleRenderDesc::shadow_factor>(L);
}
