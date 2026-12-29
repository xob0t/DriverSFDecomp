#ifndef DSF_UI_TEXTURE_SLOT_H
#define DSF_UI_TEXTURE_SLOT_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

// Known prefix of the sprite texture slot. SetUid (0x006CC6F0) and
// ResolveAndQueueUid (0x006CC640) access the UID at +0x30 and +0x34.
class TextureSlot {
public:
    uint8_t  _pad_00[0x30];
    uint64_t m_textureUid; // +0x30

    void SetDimensions(uint32_t width, uint32_t height);

    __declspec(noinline) void ResolveAndQueueUid();
    void SetUid(uint64_t newUid);
};

#define TEXTURE_SLOT_STATIC_ASSERT(cond, name) typedef char assert_texture_slot_##name[(cond) ? 1 : -1]
TEXTURE_SLOT_STATIC_ASSERT(offsetof(TextureSlot, m_textureUid) == 0x30, uid_offset);
#undef TEXTURE_SLOT_STATIC_ASSERT

#endif
