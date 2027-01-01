#include "lua/ParticleBlend.h"
#include "lua/LuaParticleSystemPool.h"

struct lua_State;
extern "C" void *__cdecl luaL_checkudata(lua_State *, int, const char *);
extern "C" void __cdecl lua_pushinteger(lua_State *, int);
extern "C" void __cdecl lua_pushstring(lua_State *, const char *);

template <int32_t ParticleSystemDesc::*Field>
static __forceinline int PushParticleFlag(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    lua_pushinteger(L, desc.*Field);
    return 1;
}

template <int32_t ParticleRenderDesc::*Field>
static __forceinline int PushParticleRenderFlag(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    lua_pushinteger(L, desc.render.*Field);
    return 1;
}

// FUNCTION: DRIVER 0x0061EC90
int __cdecl LuaWrap_particleSystem_Get_enableCollisions(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    lua_pushinteger(L, desc.enable_collisions);
    return 1;
}

// FUNCTION: DRIVER 0x00621210
int __cdecl LuaWrap_particleSystem_Get_enableBuoyancy(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::enable_buoyancy>(L);
}

// FUNCTION: DRIVER 0x00621300
int __cdecl LuaWrap_particleSystem_Get_enableCyclicBuffer(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::enable_cyclic_buffer>(L);
}

// FUNCTION: DRIVER 0x006213F0
int __cdecl LuaWrap_particleSystem_Get_enableDoubleDensity(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::enable_double_density>(L);
}

// FUNCTION: DRIVER 0x006214E0
int __cdecl LuaWrap_particleSystem_Get_enableDynamicTurbulence(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::enable_dynamic_turbulence>(L);
}

// FUNCTION: DRIVER 0x006215D0
int __cdecl LuaWrap_particleSystem_Get_enableEmissionInBatches(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::enable_emission_in_batches>(L);
}

// FUNCTION: DRIVER 0x006216C0
int __cdecl LuaWrap_particleSystem_Get_enableGravity(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::enable_gravity>(L);
}

// FUNCTION: DRIVER 0x006217B0
int __cdecl LuaWrap_particleSystem_Get_enableImpulseExchange(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::enable_impulse_exchange>(L);
}

// FUNCTION: DRIVER 0x006218A0
int __cdecl LuaWrap_particleSystem_Get_enablePileUp(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::enable_pile_up>(L);
}

// FUNCTION: DRIVER 0x00621990
int __cdecl LuaWrap_particleSystem_Get_enablePressureAdvection(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::enable_pressure_advection>(L);
}

// FUNCTION: DRIVER 0x00621A80
int __cdecl LuaWrap_particleSystem_Get_enableRestPositionUpdate(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::enable_rest_position_update>(L);
}

// FUNCTION: DRIVER 0x00621B70
int __cdecl LuaWrap_particleSystem_Get_enableSplitting(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::enable_splitting>(L);
}

// FUNCTION: DRIVER 0x00621C60
int __cdecl LuaWrap_particleSystem_Get_enableThermalExchange(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::enable_thermal_exchange>(L);
}

// FUNCTION: DRIVER 0x00621D50
int __cdecl LuaWrap_particleSystem_Get_enableViscosity(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::enable_viscosity>(L);
}

// FUNCTION: DRIVER 0x00621E40
int __cdecl LuaWrap_particleSystem_Get_enableVortexForce(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::enable_vortex_force>(L);
}

// FUNCTION: DRIVER 0x00621F30
int __cdecl LuaWrap_particleSystem_Get_enableElasticForce(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::enable_elastic_force>(L);
}

// FUNCTION: DRIVER 0x00622020
int __cdecl LuaWrap_particleSystem_Get_enableFixedParticles(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::enable_fixed_particles>(L);
}

// FUNCTION: DRIVER 0x0061ED00
int __cdecl LuaWrap_particleSystem_Get_maxParticles(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    lua_pushinteger(L, desc.max_particles);
    return 1;
}

// FUNCTION: DRIVER 0x0061F690
int __cdecl LuaWrap_particleSystem_Get_blendFunc(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    char name[64];
    ParticleSystem_FormatBlendFunc(desc.render.blend_func, name, sizeof(name));
    lua_pushstring(L, name);
    return 1;
}

// FUNCTION: DRIVER 0x0061F7A0
int __cdecl LuaWrap_particleSystem_Get_srcBlend(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    char name[64];
    ParticleSystem_FormatBlendFactor(desc.render.src_blend, name, sizeof(name));
    lua_pushstring(L, name);
    return 1;
}

// FUNCTION: DRIVER 0x0061F8B0
int __cdecl LuaWrap_particleSystem_Get_destBlend(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    char name[64];
    ParticleSystem_FormatBlendFactor(desc.render.dest_blend, name, sizeof(name));
    lua_pushstring(L, name);
    return 1;
}

// FUNCTION: DRIVER 0x00622A50
int __cdecl LuaWrap_particleSystem_Get_emitterLoopCounter(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::emitter_loop_counter>(L);
}

// FUNCTION: DRIVER 0x00622B40
int __cdecl LuaWrap_particleSystem_Get_attachedEvent(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::attached_event>(L);
}

// FUNCTION: DRIVER 0x00622EB0
int __cdecl LuaWrap_particleSystem_Get_sphericalEmission(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::spherical_emission>(L);
}

// FUNCTION: DRIVER 0x00623180
int __cdecl LuaWrap_particleSystem_Get_useSphericalEmissionVelocity(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::use_spherical_emission_velocity>(L);
}

// FUNCTION: DRIVER 0x00623270
int __cdecl LuaWrap_particleSystem_Get_emitEvenlySpaced(lua_State *L) {
    return PushParticleFlag<&ParticleSystemDesc::emit_evenly_spaced>(L);
}

// FUNCTION: DRIVER 0x00624260
int __cdecl LuaWrap_particleSystem_get_animationRandomStart(lua_State *L) {
    return PushParticleRenderFlag<&ParticleRenderDesc::animation_random_start>(L);
}

// FUNCTION: DRIVER 0x00624350
int __cdecl LuaWrap_particleSystem_get_animateWhenResting(lua_State *L) {
    return PushParticleRenderFlag<&ParticleRenderDesc::animate_when_resting>(L);
}

// FUNCTION: DRIVER 0x00624710
int __cdecl LuaWrap_particleSystem_get_litParticle(lua_State *L) {
    return PushParticleRenderFlag<&ParticleRenderDesc::lit_particle>(L);
}

// FUNCTION: DRIVER 0x00624800
int __cdecl LuaWrap_particleSystem_get_axialBillboards(lua_State *L) {
    return PushParticleRenderFlag<&ParticleRenderDesc::axial_billboards>(L);
}

// FUNCTION: DRIVER 0x006248F0
int __cdecl LuaWrap_particleSystem_get_enableTrails(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    lua_pushinteger(L, desc.render.enable_trails);
    return 1;
}

// FUNCTION: DRIVER 0x006249E0
int __cdecl LuaWrap_particleSystem_get_softParticle(lua_State *L) {
    return PushParticleRenderFlag<&ParticleRenderDesc::soft_particle>(L);
}

// FUNCTION: DRIVER 0x00624AD0
int __cdecl LuaWrap_particleSystem_get_lowResParticle(lua_State *L) {
    return PushParticleRenderFlag<&ParticleRenderDesc::low_res_particle>(L);
}

// FUNCTION: DRIVER 0x00624BC0
int __cdecl LuaWrap_particleSystem_get_envMapParticle(lua_State *L) {
    return PushParticleRenderFlag<&ParticleRenderDesc::env_map_particle>(L);
}
