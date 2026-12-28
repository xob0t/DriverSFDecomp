#include "world/ChunkProvidersAsync.h"

// Compile this caller separately so VC9 cannot infer which registers the lookups preserve.
// FUNCTION: DRIVER 0x004891E0
uint32_t AtrdRecord::GetSubtypeId() const {
    uint32_t packed = m_typeAndSubtype;
    uint32_t typeId = packed >> 10;
    uint32_t baseId = AtrdType_GetSubtypeBaseId(typeId);
    uint32_t endId = AtrdType_GetSubtypeEndId(typeId);
    if (baseId == endId) {
        return 0;
    }
    return ((packed >> 4) & 0x3F) + baseId;
}
