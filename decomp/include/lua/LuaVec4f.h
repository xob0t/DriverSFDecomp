#ifndef DSF_LUA_VEC4F_H
#define DSF_LUA_VEC4F_H

struct LuaVec4f {
    float x;
    float y;
    float z;
    float w;

    LuaVec4f() {}
    LuaVec4f(float px, float py, float pz, float pw) : x(px), y(py), z(pz), w(pw) {}
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(LuaVec4f) == 0x10, lua_vec4f_size);
DSF_LAYOUT_ASSERT(offsetof(LuaVec4f, x) == 0, lua_vec4f_x);
DSF_LAYOUT_ASSERT(offsetof(LuaVec4f, y) == 4, lua_vec4f_y);
DSF_LAYOUT_ASSERT(offsetof(LuaVec4f, z) == 8, lua_vec4f_z);
DSF_LAYOUT_ASSERT(offsetof(LuaVec4f, w) == 0x0C, lua_vec4f_w);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
