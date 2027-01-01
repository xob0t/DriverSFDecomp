#ifndef DSF_LUA_PARTICLE_BLEND_H
#define DSF_LUA_PARTICLE_BLEND_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

int32_t __cdecl ParticleSystem_ParseBlendFunc(const char *name);
int32_t __cdecl ParticleSystem_ParseBlendFactor(const char *name);
void __cdecl ParticleSystem_FormatBlendFunc(int32_t func, char *out, size_t capacity);
void __cdecl ParticleSystem_FormatBlendFactor(int32_t factor, char *out, size_t capacity);

#endif
