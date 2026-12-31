#ifndef DSF_CORE_PLATFORMCONFIGBASE_H
#define DSF_CORE_PLATFORMCONFIGBASE_H

#include "common/dsf_base.h"

// The PC constructor replaces the primary table and adds fields from +0x2F8.
class PlatformConfigBase {
public:
    uint8_t pad00[8];
    uint32_t territory_id;
    uint32_t field_0c;
    uint32_t display_aspect_mode;
    int32_t active_text_language;
    int32_t default_text_language;
    int32_t active_audio_language;
    int32_t default_audio_language;
    int32_t active_subtitle_language;
    int32_t default_subtitle_language;
    float font_scale;
    uint8_t pad30[0x2C1];
    uint8_t flag_2f1;
    uint8_t flag_2f2;
    uint8_t flag_2f3;
    uint8_t flag_2f4;

    uint32_t GetTerritoryId() const;
    int32_t GetDefaultTextLanguage() const;
    int32_t GetDefaultAudioLanguage() const;
    int32_t GetDefaultSubtitleLanguage() const;
    uint8_t GetFlag2F1() const;
    uint32_t GetField0C() const;
    uint32_t GetDisplayAspectMode() const;
    float GetFontScale() const;
    uint8_t GetFlag2F3() const;
    uint8_t GetFlag2F4() const;
    int32_t GetSubtitleLanguage() const;
    void SetFlag2F1(uint8_t value);
};

DSF_LAYOUT_ASSERT(offsetof(PlatformConfigBase, territory_id) == 0x8, PlatformConfigBase_territory_id);
DSF_LAYOUT_ASSERT(offsetof(PlatformConfigBase, field_0c) == 0xC, PlatformConfigBase_field_0c);
DSF_LAYOUT_ASSERT(offsetof(PlatformConfigBase, display_aspect_mode) == 0x10, PlatformConfigBase_display_aspect_mode);
DSF_LAYOUT_ASSERT(offsetof(PlatformConfigBase, active_text_language) == 0x14, PlatformConfigBase_active_text_language);
DSF_LAYOUT_ASSERT(offsetof(PlatformConfigBase, default_text_language) == 0x18, PlatformConfigBase_default_text_language);
DSF_LAYOUT_ASSERT(offsetof(PlatformConfigBase, active_audio_language) == 0x1C, PlatformConfigBase_active_audio_language);
DSF_LAYOUT_ASSERT(offsetof(PlatformConfigBase, default_audio_language) == 0x20, PlatformConfigBase_default_audio_language);
DSF_LAYOUT_ASSERT(offsetof(PlatformConfigBase, active_subtitle_language) == 0x24, PlatformConfigBase_active_subtitle_language);
DSF_LAYOUT_ASSERT(offsetof(PlatformConfigBase, default_subtitle_language) == 0x28, PlatformConfigBase_default_subtitle_language);
DSF_LAYOUT_ASSERT(offsetof(PlatformConfigBase, font_scale) == 0x2C, PlatformConfigBase_font_scale);
DSF_LAYOUT_ASSERT(offsetof(PlatformConfigBase, flag_2f1) == 0x2F1, PlatformConfigBase_flag_2f1);
DSF_LAYOUT_ASSERT(offsetof(PlatformConfigBase, flag_2f2) == 0x2F2, PlatformConfigBase_flag_2f2);
DSF_LAYOUT_ASSERT(offsetof(PlatformConfigBase, flag_2f3) == 0x2F3, PlatformConfigBase_flag_2f3);
DSF_LAYOUT_ASSERT(offsetof(PlatformConfigBase, flag_2f4) == 0x2F4, PlatformConfigBase_flag_2f4);

#endif
