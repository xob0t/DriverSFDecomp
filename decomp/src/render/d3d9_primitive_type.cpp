#include "render/GraphicsManagerCore.h"

// FUNCTION: DRIVER 0x00BBC9D0 SIZE 0x4C
extern "C" uint32_t __cdecl D3D9_MapPrimitiveType(uint32_t engine_prim_type) {
    switch (engine_prim_type) {
    case 0:
        return 4;
    case 1:
        return 5;
    case 3:
        return 1;
    case 4:
        return 2;
    case 5:
        return 3;
    default:
        return 0;
    }
}
