#ifndef DSF_UI_STRING_MANAGER_H
#define DSF_UI_STRING_MANAGER_H

#include "common/dsf_integer_types.h"

#include "network/SlrrTable.h"

class StringManager {
public:
    uint8_t m_pad_00[0x14];
    SlrrTable m_primary;
    SlrrTable m_secondary;

    bool OnChunkLoaded(ChunkReader *source, uint32_t index);
    void OnChunkUnloaded();

    const uint16_t *LookupById(uint32_t stringId);
    const wchar_t *LookupByStr(const char *str);
    bool8_t ParseIdStr(const char *str, int32_t *outId) const;
};

#define DSF_STRING_STATIC_ASSERT(cond, name) typedef char dsf_string_check_##name[(cond) ? 1 : -1]
DSF_STRING_STATIC_ASSERT(offsetof(StringManager, m_primary) == 0x14, string_primary_offset);
DSF_STRING_STATIC_ASSERT(offsetof(StringManager, m_secondary) == 0x20, string_secondary_offset);
DSF_STRING_STATIC_ASSERT(sizeof(StringManager) == 0x2C, string_manager_size);
#undef DSF_STRING_STATIC_ASSERT

#endif // DSF_UI_STRING_MANAGER_H
