#include "common/Mat4IdentityLeaf.h"

// FUNCTION: DRIVER 0x006BE930
Vec4f __cdecl Mat4_ExtractQuaternion(const Mat44f &mat) {
    Mat34f rot34;
    rot34.row0 = mat.row0;
    rot34.row1 = mat.row1;
    rot34.row2 = mat.row2;
    return Mat3x3_ToQuaternion(rot34);
}
