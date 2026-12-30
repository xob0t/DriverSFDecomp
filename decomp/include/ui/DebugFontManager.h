#ifndef DSF_DEBUG_FONT_MANAGER_H
#define DSF_DEBUG_FONT_MANAGER_H

#include "common/dsf_base.h"

struct DebugFontManager {
    uint8_t color_rgba[4];                      // +0x00
    int32_t alignment;                          // +0x04
    float cursor_pos[2];                        // +0x08
    float scale[2];                             // +0x10
    uint8_t opaque_18[0x3618];                  // +0x18
    char string_arena[3000];                    // +0x3630
    char *string_arena_cursor;                  // +0x41E8
    float box_width;                            // +0x41EC
    float global_scale;                         // +0x41F0

    void SetGlobalScale(float value);
    void SetScale(float sx, float sy);
    void SetPositionAndWidth(float x, float y, float width);
    void SetAlignment(int32_t value);
    void SetColorRGBAf(float r, float g, float b, float a);
};

DSF_LAYOUT_ASSERT(offsetof(DebugFontManager, color_rgba) == 0x00, DebugFontManager_color_rgba);
DSF_LAYOUT_ASSERT(offsetof(DebugFontManager, alignment) == 0x04, DebugFontManager_alignment);
DSF_LAYOUT_ASSERT(offsetof(DebugFontManager, cursor_pos) == 0x08, DebugFontManager_cursor_pos);
DSF_LAYOUT_ASSERT(offsetof(DebugFontManager, scale) == 0x10, DebugFontManager_scale);
DSF_LAYOUT_ASSERT(offsetof(DebugFontManager, string_arena) == 0x3630, DebugFontManager_string_arena);
DSF_LAYOUT_ASSERT(offsetof(DebugFontManager, string_arena_cursor) == 0x41E8, DebugFontManager_string_arena_cursor);
DSF_LAYOUT_ASSERT(offsetof(DebugFontManager, box_width) == 0x41EC, DebugFontManager_box_width);
DSF_LAYOUT_ASSERT(offsetof(DebugFontManager, global_scale) == 0x41F0, DebugFontManager_global_scale);
DSF_LAYOUT_ASSERT(sizeof(DebugFontManager) == 0x41F4, DebugFontManager_size);

#endif
