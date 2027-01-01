#include "lua/LuaParticleSystemPool.h"
#include "lua/LuaVec4f.h"

struct lua_State;
extern "C" void *__cdecl luaL_checkudata(lua_State *, int, const char *);
extern "C" void __cdecl lua_pushvector(lua_State *, const LuaVec4f *);
extern "C" void __cdecl lua_pushmatrix(lua_State *, const float *);
extern "C" void __cdecl lua_tovector(lua_State *, int, LuaVec4f *);

static __forceinline Vec4f ReadParticleVector(lua_State *L) {
    LuaVec4f value;
    lua_tovector(L, 2, &value);
    Vec4f result;
    result.x = value.x;
    result.y = value.y;
    result.z = value.z;
    result.w = value.w;
    return result;
}

template <Vec4f ParticleSystemDesc::*Field>
static __forceinline int SetParticleSystemVector(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    desc.*Field = ReadParticleVector(L);
    index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    g_LuaParticleSystemPool.ApplySlotDesc(*index, &desc);
    return 0;
}

template <Vec4f ParticleRenderDesc::*Field>
static __forceinline int SetParticleRenderVector(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    desc.render.*Field = ReadParticleVector(L);
    index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    g_LuaParticleSystemPool.ApplySlotDesc(*index, &desc);
    return 0;
}

static __forceinline int PushParticleVector(lua_State *L, const Vec4f &field) {
    LuaVec4f value;
    value.x = field.x;
    value.y = field.y;
    value.z = field.z;
    value.w = field.w;
    lua_pushvector(L, &value);
    return 1;
}

static __forceinline int PushParticleMatrix(lua_State *L, const Mat44f &field) {
    float value[16];
    value[0] = field.row0.x;
    value[1] = field.row0.y;
    value[2] = field.row0.z;
    value[3] = field.row0.w;
    value[4] = field.row1.x;
    value[5] = field.row1.y;
    value[6] = field.row1.z;
    value[7] = field.row1.w;
    value[8] = field.row2.x;
    value[9] = field.row2.y;
    value[10] = field.row2.z;
    value[11] = field.row2.w;
    value[12] = field.row3.x;
    value[13] = field.row3.y;
    value[14] = field.row3.z;
    value[15] = field.row3.w;
    lua_pushmatrix(L, value);
    return 1;
}

// FUNCTION: DRIVER 0x0061F4A0
int __cdecl LuaWrap_particleSystem_Get_vortexAxis(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.vortex_axis);
}

// FUNCTION: DRIVER 0x0061F540
int __cdecl LuaWrap_particleSystem_Get_vortexPosition(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.vortex_position);
}

// FUNCTION: DRIVER 0x00622090
int __cdecl LuaWrap_particleSystem_Get_emissionRate(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.emission_rate);
}

// FUNCTION: DRIVER 0x00622130
int __cdecl LuaWrap_particleSystem_Get_emissionRateVariance(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.emission_rate_variance);
}

// FUNCTION: DRIVER 0x006221D0
int __cdecl LuaWrap_particleSystem_Get_emissionRateTime(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.emission_rate_time);
}

// FUNCTION: DRIVER 0x006223A0
int __cdecl LuaWrap_particleSystem_Get_emissionVelocity(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleMatrix(L, desc.emission_velocity);
}

// FUNCTION: DRIVER 0x00622600
int __cdecl LuaWrap_particleSystem_Get_emissionVelocityVariance(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleMatrix(L, desc.emission_velocity_variance);
}

// FUNCTION: DRIVER 0x00622750
int __cdecl LuaWrap_particleSystem_Get_emissionVelocityTime(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.emission_velocity_time);
}

// FUNCTION: DRIVER 0x00622BB0
int __cdecl LuaWrap_particleSystem_Get_position(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.position);
}

// FUNCTION: DRIVER 0x00622C50
int __cdecl LuaWrap_particleSystem_Get_positionVariance(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.position_variance);
}

// FUNCTION: DRIVER 0x00622CF0
int __cdecl LuaWrap_particleSystem_Get_sphericalEmissionCoords(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.spherical_emission_coords);
}

// FUNCTION: DRIVER 0x00622D90
int __cdecl LuaWrap_particleSystem_Get_sphericalEmissionCoordsVariance(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.spherical_emission_coords_variance);
}

// FUNCTION: DRIVER 0x006232E0
int __cdecl LuaWrap_particleSystem_Get_gravityVector(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.gravity_vector);
}

// FUNCTION: DRIVER 0x00623380
int __cdecl LuaWrap_particleSystem_Get_additionalForce(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.additional_force);
}

// FUNCTION: DRIVER 0x00623420
int __cdecl LuaWrap_particleSystem_Get_lastParticlePosition(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.last_particle_position);
}

// FUNCTION: DRIVER 0x006235F0
int __cdecl LuaWrap_particleSystem_Get_color(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleMatrix(L, desc.render.color);
}

// FUNCTION: DRIVER 0x00623870
int __cdecl LuaWrap_particleSystem_Get_colorVariance(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleMatrix(L, desc.render.color_variance);
}

// FUNCTION: DRIVER 0x006239C0
int __cdecl LuaWrap_particleSystem_Get_colorTime(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.render.color_time);
}

// FUNCTION: DRIVER 0x00623A60
int __cdecl LuaWrap_particleSystem_Get_rotation(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.render.rotation);
}

// FUNCTION: DRIVER 0x00623B00
int __cdecl LuaWrap_particleSystem_Get_rotationTime(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.render.rotation_time);
}

// FUNCTION: DRIVER 0x00623BA0
int __cdecl LuaWrap_particleSystem_get_rotationVariance(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.render.rotation_variance);
}

// FUNCTION: DRIVER 0x00623C40
int __cdecl LuaWrap_particleSystem_get_scaleX(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.render.scale_x);
}

// FUNCTION: DRIVER 0x00623CE0
int __cdecl LuaWrap_particleSystem_get_scaleXTime(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.render.scale_xtime);
}

// FUNCTION: DRIVER 0x00623D80
int __cdecl LuaWrap_particleSystem_get_scaleXVariance(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.render.scale_xvariance);
}

// FUNCTION: DRIVER 0x00623E20
int __cdecl LuaWrap_particleSystem_get_scaleY(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.render.scale_y);
}

// FUNCTION: DRIVER 0x00623EC0
int __cdecl LuaWrap_particleSystem_get_scaleYTime(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.render.scale_ytime);
}

// FUNCTION: DRIVER 0x00623F60
int __cdecl LuaWrap_particleSystem_get_scaleYVariance(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.render.scale_yvariance);
}

// FUNCTION: DRIVER 0x00624000
int __cdecl LuaWrap_particleSystem_get_animationFrame(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.render.animation_frame);
}

// FUNCTION: DRIVER 0x006240A0
int __cdecl LuaWrap_particleSystem_get_animationFrameVariance(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.render.animation_frame_variance);
}

// FUNCTION: DRIVER 0x00624140
int __cdecl LuaWrap_particleSystem_get_animationFrameTime(lua_State *L) {
    int32_t *index = static_cast<int32_t *>(luaL_checkudata(L, 1, "particleSystemMetatable"));
    ParticleSystemDesc desc(ParticleSystemDesc::OutputBuffer);
    desc = g_LuaParticleSystemPool.GetSlotDesc(*index);
    return PushParticleVector(L, desc.render.animation_frame_time);
}

// FUNCTION: DRIVER 0x00624D40
int __cdecl LuaWrap_particleSystem_set_vortexAxis(lua_State *L) {
    return SetParticleSystemVector<&ParticleSystemDesc::vortex_axis>(L);
}

// FUNCTION: DRIVER 0x00624E20
int __cdecl LuaWrap_particleSystem_set_vortexPosition(lua_State *L) {
    return SetParticleSystemVector<&ParticleSystemDesc::vortex_position>(L);
}

// FUNCTION: DRIVER 0x00624F00
int __cdecl LuaWrap_particleSystem_set_emissionRate(lua_State *L) {
    return SetParticleSystemVector<&ParticleSystemDesc::emission_rate>(L);
}

// FUNCTION: DRIVER 0x00624FE0
int __cdecl LuaWrap_particleSystem_set_emissionRateVariance(lua_State *L) {
    return SetParticleSystemVector<&ParticleSystemDesc::emission_rate_variance>(L);
}

// FUNCTION: DRIVER 0x006250C0
int __cdecl LuaWrap_particleSystem_set_emissionRateTime(lua_State *L) {
    return SetParticleSystemVector<&ParticleSystemDesc::emission_rate_time>(L);
}

// FUNCTION: DRIVER 0x006251A0
int __cdecl LuaWrap_particleSystem_set_emissionVelocityTime(lua_State *L) {
    return SetParticleSystemVector<&ParticleSystemDesc::emission_velocity_time>(L);
}

// FUNCTION: DRIVER 0x00625280
int __cdecl LuaWrap_particleSystem_set_position(lua_State *L) {
    return SetParticleSystemVector<&ParticleSystemDesc::position>(L);
}

// FUNCTION: DRIVER 0x00625360
int __cdecl LuaWrap_particleSystem_set_positionVariance(lua_State *L) {
    return SetParticleSystemVector<&ParticleSystemDesc::position_variance>(L);
}

// FUNCTION: DRIVER 0x00625440
int __cdecl LuaWrap_particleSystem_set_sphericalEmissionCoords(lua_State *L) {
    return SetParticleSystemVector<&ParticleSystemDesc::spherical_emission_coords>(L);
}

// FUNCTION: DRIVER 0x00625520
int __cdecl LuaWrap_particleSystem_set_sphericalEmissionCoordsVariance(lua_State *L) {
    return SetParticleSystemVector<&ParticleSystemDesc::spherical_emission_coords_variance>(L);
}

// FUNCTION: DRIVER 0x00625600
int __cdecl LuaWrap_particleSystem_set_gravityVector(lua_State *L) {
    return SetParticleSystemVector<&ParticleSystemDesc::gravity_vector>(L);
}

// FUNCTION: DRIVER 0x006256E0
int __cdecl LuaWrap_particleSystem_set_additionalForce(lua_State *L) {
    return SetParticleSystemVector<&ParticleSystemDesc::additional_force>(L);
}

// FUNCTION: DRIVER 0x006257C0
int __cdecl LuaWrap_particleSystem_set_lastParticlePosition(lua_State *L) {
    return SetParticleSystemVector<&ParticleSystemDesc::last_particle_position>(L);
}

// FUNCTION: DRIVER 0x006258A0
int __cdecl LuaWrap_particleSystem_set_colorTime(lua_State *L) {
    return SetParticleRenderVector<&ParticleRenderDesc::color_time>(L);
}

// FUNCTION: DRIVER 0x00625980
int __cdecl LuaWrap_particleSystem_set_rotation(lua_State *L) {
    return SetParticleRenderVector<&ParticleRenderDesc::rotation>(L);
}

// FUNCTION: DRIVER 0x00625A60
int __cdecl LuaWrap_particleSystem_set_rotationTime(lua_State *L) {
    return SetParticleRenderVector<&ParticleRenderDesc::rotation_time>(L);
}

// FUNCTION: DRIVER 0x00625B40
int __cdecl LuaWrap_particleSystem_set_rotationVariance(lua_State *L) {
    return SetParticleRenderVector<&ParticleRenderDesc::rotation_variance>(L);
}

// FUNCTION: DRIVER 0x00625C20
int __cdecl LuaWrap_particleSystem_set_scaleX(lua_State *L) {
    return SetParticleRenderVector<&ParticleRenderDesc::scale_x>(L);
}

// FUNCTION: DRIVER 0x00625D00
int __cdecl LuaWrap_particleSystem_set_scaleXTime(lua_State *L) {
    return SetParticleRenderVector<&ParticleRenderDesc::scale_xtime>(L);
}

// FUNCTION: DRIVER 0x00625DE0
int __cdecl LuaWrap_particleSystem_set_scaleXVariance(lua_State *L) {
    return SetParticleRenderVector<&ParticleRenderDesc::scale_xvariance>(L);
}

// FUNCTION: DRIVER 0x00625EC0
int __cdecl LuaWrap_particleSystem_set_scaleY(lua_State *L) {
    return SetParticleRenderVector<&ParticleRenderDesc::scale_y>(L);
}

// FUNCTION: DRIVER 0x00625FA0
int __cdecl LuaWrap_particleSystem_set_scaleYTime(lua_State *L) {
    return SetParticleRenderVector<&ParticleRenderDesc::scale_ytime>(L);
}

// FUNCTION: DRIVER 0x00626080
int __cdecl LuaWrap_particleSystem_set_scaleYVariance(lua_State *L) {
    return SetParticleRenderVector<&ParticleRenderDesc::scale_yvariance>(L);
}

// FUNCTION: DRIVER 0x00626160
int __cdecl LuaWrap_particleSystem_set_animationFrame(lua_State *L) {
    return SetParticleRenderVector<&ParticleRenderDesc::animation_frame>(L);
}

// FUNCTION: DRIVER 0x00626240
int __cdecl LuaWrap_particleSystem_set_animationFrameVariance(lua_State *L) {
    return SetParticleRenderVector<&ParticleRenderDesc::animation_frame_variance>(L);
}

// FUNCTION: DRIVER 0x00626320
int __cdecl LuaWrap_particleSystem_set_animationFrameTime(lua_State *L) {
    return SetParticleRenderVector<&ParticleRenderDesc::animation_frame_time>(L);
}
