#include "render/D3D9StateAndDisplayModes.h"

// FUNCTION: DRIVER 0x00BC5A20
uint32_t D3D9AdapterInfo::GetDescription(const char **out_desc) {
    // D3DADAPTER_IDENTIFIER9 stores Description after Driver[512].
    *out_desc = reinterpret_cast<const char *>(&identifier[0x200]);
    return 0;
}
