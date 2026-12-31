#include <string.h>
#include "common/CoreMath1Hop.h"

// Multi-signature COFF aliases for ABI-identical caller headers:
#pragma comment(linker, "/alternatename:?Mat4_ConstructFrom16Floats@@YAPAVLuaMat44f@@PAV1@MMMMMMMMMMMMMMMM@Z=??0Mat44Ex@@QAA@MMMMMMMMMMMMMMMMZZ")
#pragma comment(linker, "/alternatename:?SetWZeroFromSelect@AIVec4@@QAEXXZ=?SetWFromSelect@Vec4fExt@@QAEXXZ")

// FUNCTION: DRIVER 0x005C27A0
Mat44Ex::Mat44Ex(float m00, float m01, float m02, float m03,
                 float m10, float m11, float m12, float m13,
                 float m20, float m21, float m22, float m23,
                 float m30, float m31, float m32, float m33, ...) {
    SetTransposedScalars(
        m00, m01, m02, m03,
        m10, m11, m12, m13,
        m20, m21, m22, m23,
        m30, m31, m32, m33);
}

// FUNCTION: DRIVER 0x0040A480
void Vec4fExt::SetWFromSelect() {
    AIVec4 zero(0.0f, 0.0f, 0.0f, 0.0f);
    AIVec4 mask;
    mask.u[0] = 0;
    mask.u[1] = 0;
    mask.u[2] = 0;
    mask.u[3] = 0xFFFFFFFFu;
    *static_cast<AIVec4 *>(this) = Vec4_Select(mask, lanes, zero.lanes);
}

// FUNCTION: DRIVER 0x00903C00
int32_t __cdecl Str_CatSafe(char *dst, uint32_t cap, const char *src) {
    if (dst == 0 || cap == 0) {
        return -1;
    }
    uint32_t len = static_cast<uint32_t>(strlen(dst));
    if (len >= cap - 1) {
        return -1;
    }
    return Str_CopySafe(dst + len, cap - len, src);
}

#pragma optimize("y", off)
// FUNCTION: DRIVER 0x00403900 SIZE 0x73
void GearArray::Clear() {
    if (data != 0) {
        for (uint32_t i = 0; i < count; ++i) {
            if (data[i].buffer != 0) {
                GearStringEntry *entry = &data[i];
                if (entry->buffer != 0) {
                    long r = _InterlockedDecrement(&entry->buffer->refCount);
                    if (!r) {
                        Gear_MemFree(4, entry->buffer, 0, 0);
                    }
                    entry->buffer = 0;
                }
            }
        }
    }
    count = 0;
}
#pragma optimize("", on)
