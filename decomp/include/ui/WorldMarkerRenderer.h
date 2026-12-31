#ifndef DSF_WORLD_MARKER_RENDERER_H
#define DSF_WORLD_MARKER_RENDERER_H

#include "common/dsf_base.h"

// Known prefix through the cached HUD page pointers.
class WorldMarkerRenderer {
public:
    void *vftable;                              // +0x00
    uint8_t opaque_04[0x4];                     // +0x04
    uint64_t arrow_model_uid;                   // +0x08
    uint64_t secondary_model_uid;               // +0x10
    float target_show_distance;                 // +0x18
    float target_hide_distance;                 // +0x1C
    float target_hide_behind_distance;          // +0x20
    float target_opponent_show_behind_distance; // +0x24
    float target_flash_distance;                // +0x28
    float pulse_period_frames;                  // +0x2C
    float tag_min_height_offset;                // +0x30
    float tag_max_height_offset;                // +0x34
    float tag_offset_scale_begin_dist;          // +0x38
    float tag_offset_scale_end_dist;            // +0x3C
    float zap_icon_sizes[6];                    // +0x40
    uint8_t opaque_58[0xC];                     // +0x58
    uint32_t priority_fade_alpha_u8;            // +0x64
    int32_t target_buffer_steps;                // +0x68
    bool8_t ui_visible;                         // +0x6C
    uint8_t opaque_6D[0x1];                     // +0x6D
    bool8_t willpower_tags_enabled;             // +0x6E
    bool8_t target_priority_enabled;            // +0x6F
    void *gamer_tag_text_renderer;              // +0x70
    void *gamer_tag_font_handle;                // +0x74
    void *gamer_tag_font_alt;                   // +0x78
    int32_t *mmdk_var_iFlyFromPrompt;           // +0x7C
    int32_t *mmdk_var_iShowFlyingMarker;        // +0x80
    int32_t *mmdk_var_L_iMinimap_Expanded;      // +0x84
    void *cached_hud_menu;                      // +0x88
    void *cached_page_primary;                  // +0x8C
    void *cached_page_secondary;                // +0x90

    void RenderWorldPass();
    void RenderHudOverlayPass();
    float GetTargetShowDistance() const;
    void SetTargetShowDistance(float value);
    float GetTargetHideDistance() const;
    void SetTargetHideDistance(float value);
    float GetTargetHideBehindDistance() const;
    void SetTargetHideBehindDistance(float value);
    float GetTargetOpponentShowBehindDistance() const;
    void SetTargetOpponentShowBehindDistance(float value);
    float GetTargetFlashDistance() const;
    void SetTargetFlashDistance(float value);
    uint32_t GetPriorityFadeAlpha() const;
    void SetPriorityFadeAlpha(uint32_t value);
    bool8_t GetWillpowerTagsEnabled() const;
    void SetWillpowerTagsEnabled(bool8_t value);
    bool8_t GetTargetPriorityEnabled() const;
    void SetTargetPriorityEnabled(bool8_t value);
    int32_t GetTargetBufferSteps() const;
    void SetUiVisible(bool8_t value);
    void SetTargetBufferSteps(int32_t value);
    void SetTagMinHeightOffset(float value);
    void SetTagMaxHeightOffset(float value);
    void SetTagOffsetScaleBeginDist(float value);
    void SetTagOffsetScaleEndDist(float value);
};

DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, vftable) == 0x00, WorldMarkerRenderer_vftable);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, arrow_model_uid) == 0x08, WorldMarkerRenderer_arrow_model_uid);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, secondary_model_uid) == 0x10, WorldMarkerRenderer_secondary_model_uid);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, target_show_distance) == 0x18, WorldMarkerRenderer_target_show_distance);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, target_hide_distance) == 0x1C, WorldMarkerRenderer_target_hide_distance);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, target_hide_behind_distance) == 0x20, WorldMarkerRenderer_target_hide_behind_distance);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, target_opponent_show_behind_distance) == 0x24, WorldMarkerRenderer_target_opponent_show_behind_distance);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, target_flash_distance) == 0x28, WorldMarkerRenderer_target_flash_distance);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, pulse_period_frames) == 0x2C, WorldMarkerRenderer_pulse_period_frames);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, tag_min_height_offset) == 0x30, WorldMarkerRenderer_tag_min_height_offset);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, tag_max_height_offset) == 0x34, WorldMarkerRenderer_tag_max_height_offset);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, tag_offset_scale_begin_dist) == 0x38, WorldMarkerRenderer_tag_offset_scale_begin_dist);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, tag_offset_scale_end_dist) == 0x3C, WorldMarkerRenderer_tag_offset_scale_end_dist);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, zap_icon_sizes) == 0x40, WorldMarkerRenderer_zap_icon_sizes);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, priority_fade_alpha_u8) == 0x64, WorldMarkerRenderer_priority_fade_alpha_u8);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, target_buffer_steps) == 0x68, WorldMarkerRenderer_target_buffer_steps);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, ui_visible) == 0x6C, WorldMarkerRenderer_ui_visible);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, willpower_tags_enabled) == 0x6E, WorldMarkerRenderer_willpower_tags_enabled);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, target_priority_enabled) == 0x6F, WorldMarkerRenderer_target_priority_enabled);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, gamer_tag_text_renderer) == 0x70, WorldMarkerRenderer_gamer_tag_text_renderer);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, gamer_tag_font_handle) == 0x74, WorldMarkerRenderer_gamer_tag_font_handle);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, gamer_tag_font_alt) == 0x78, WorldMarkerRenderer_gamer_tag_font_alt);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, mmdk_var_iFlyFromPrompt) == 0x7C, WorldMarkerRenderer_mmdk_var_iFlyFromPrompt);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, mmdk_var_iShowFlyingMarker) == 0x80, WorldMarkerRenderer_mmdk_var_iShowFlyingMarker);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, mmdk_var_L_iMinimap_Expanded) == 0x84, WorldMarkerRenderer_mmdk_var_L_iMinimap_Expanded);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, cached_hud_menu) == 0x88, WorldMarkerRenderer_cached_hud_menu);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, cached_page_primary) == 0x8C, WorldMarkerRenderer_cached_page_primary);
DSF_LAYOUT_ASSERT(offsetof(WorldMarkerRenderer, cached_page_secondary) == 0x90, WorldMarkerRenderer_cached_page_secondary);
DSF_LAYOUT_ASSERT(sizeof(WorldMarkerRenderer) == 0x98, WorldMarkerRenderer_size);

#endif
