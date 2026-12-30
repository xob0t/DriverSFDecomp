#ifndef DSF_LUA_MAT44F_H
#define DSF_LUA_MAT44F_H

#include "common/dsf_base.h"

class LuaMat44f {
public:
    Vec4f row0;
    Vec4f row1;
    Vec4f row2;
    Vec4f row3;
    void SetTransposedScalars(
        float m00, float m01, float m02, float m03,
        float m10, float m11, float m12, float m13,
        float m20, float m21, float m22, float m23,
        float m30, float m31, float m32, float m33);
};

DSF_LAYOUT_ASSERT(sizeof(LuaMat44f) == 0x40, lua_mat44_size);
DSF_LAYOUT_ASSERT(offsetof(LuaMat44f, row0) == 0x00, lua_mat44_row0);
DSF_LAYOUT_ASSERT(offsetof(LuaMat44f, row1) == 0x10, lua_mat44_row1);
DSF_LAYOUT_ASSERT(offsetof(LuaMat44f, row2) == 0x20, lua_mat44_row2);
DSF_LAYOUT_ASSERT(offsetof(LuaMat44f, row3) == 0x30, lua_mat44_row3);

#endif
