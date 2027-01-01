#ifndef DSF_DRIFT_SCORING_H
#define DSF_DRIFT_SCORING_H

#include "scoring/ScoringDistanceCallbacks.h"

typedef Vec4f dsf_vec4f;

// fields.jsonl records fields through +0xA5; the remaining two bytes are opaque.
// functions.jsonl and the containing two-element array record a 0xA8 stride.
struct DriftScoring {
    float current_drift_distance;                 // +0x00
    float begin_drift_angle_deg;                  // +0x04
    float end_drift_angle_deg;                    // +0x08
    float spin_out_angle_deg;                     // +0x0C
    float begin_min_speed_mps;                    // +0x10
    float end_speed_mps;                          // +0x14
    float dare_target_distance;                   // +0x18
    ScoringDistanceCallbacks drift_callbacks; // +0x1C
    int32_t primary_tag_handle;                   // +0x5C
    int32_t bonus_tag_handle;                     // +0x60
    int32_t willpower_bonus;                      // +0x64
    dsf_vec4f drift_start_heading_xz;             // +0x68
    dsf_vec4f prev_heading_xz;                    // +0x78
    dsf_vec4f prev_world_pos;                     // +0x88
    void *mmdk_mission_panel_2_bar;               // +0x98
    void *mmdk_score_feedback_stunt_global;       // +0x9C
    bool8_t is_drifting;                          // +0xA0
    bool8_t debug_graphics_enabled;               // +0xA1
    bool8_t dare_bar_enabled;                     // +0xA2
    bool8_t stunt_hud_feedback_enabled;           // +0xA3
    bool8_t bonus_tag_active;                     // +0xA4
    bool8_t is_drift_scoring_active;              // +0xA5
    unsigned char opaque_tail[2];                 // +0xA6

    void AddDriftScoringCallback(float thresholdDistance);
    void RemoveDriftScoringCallback(float thresholdDistance);
    void Shutdown();
    void SetDare(bool8_t enabled, float distance);
    void SetDebugGraphics(bool8_t enabled);
    bool8_t GetDebugGraphics() const;
    float GetBeginDriftAngle() const;
    float GetEndAngle() const;
    float GetSpinOutAngle() const;
    float GetBeginMinSpeed() const;
    float GetEndSpeed() const;
    void SetBeginDriftAngle(float angle_deg);
    void SetEndAngle(float angle_deg);
    void SetSpinOutAngle(float angle_deg);
    void SetBeginMinSpeed(float speed_mps);
    void SetEndSpeed(float speed_mps);
};

DSF_LAYOUT_ASSERT(sizeof(float) == 4, DriftScoring_float_size);
DSF_LAYOUT_ASSERT(offsetof(DriftScoring, dare_target_distance) == 0x18, drift_dare_distance);
DSF_LAYOUT_ASSERT(offsetof(DriftScoring, dare_bar_enabled) == 0xA2, drift_dare_enabled);
DSF_LAYOUT_ASSERT(sizeof(DriftScoring) == 0xA8, DriftScoring_size);
DSF_LAYOUT_ASSERT(offsetof(DriftScoring, begin_drift_angle_deg) == 0x04, DriftScoring_begin_angle);
DSF_LAYOUT_ASSERT(offsetof(DriftScoring, end_drift_angle_deg) == 0x08, DriftScoring_end_angle);
DSF_LAYOUT_ASSERT(offsetof(DriftScoring, spin_out_angle_deg) == 0x0C, DriftScoring_spin_angle);
DSF_LAYOUT_ASSERT(offsetof(DriftScoring, begin_min_speed_mps) == 0x10, DriftScoring_begin_speed);
DSF_LAYOUT_ASSERT(offsetof(DriftScoring, end_speed_mps) == 0x14, DriftScoring_end_speed);
DSF_LAYOUT_ASSERT(offsetof(DriftScoring, drift_callbacks) == 0x1C, DriftScoring_callbacks);
DSF_LAYOUT_ASSERT(offsetof(DriftScoring, drift_callbacks) + offsetof(ScoringDistanceCallbacks, count) == 0x58, DriftScoring_callback_count);
DSF_LAYOUT_ASSERT(offsetof(DriftScoring, drift_start_heading_xz) == 0x68, DriftScoring_start_heading);
DSF_LAYOUT_ASSERT(offsetof(DriftScoring, prev_heading_xz) == 0x78, DriftScoring_prev_heading);
DSF_LAYOUT_ASSERT(offsetof(DriftScoring, prev_world_pos) == 0x88, DriftScoring_prev_pos);
DSF_LAYOUT_ASSERT(offsetof(DriftScoring, mmdk_mission_panel_2_bar) == 0x98, DriftScoring_panel);
DSF_LAYOUT_ASSERT(offsetof(DriftScoring, is_drifting) == 0xA0, DriftScoring_drifting);
DSF_LAYOUT_ASSERT(offsetof(DriftScoring, is_drift_scoring_active) == 0xA5, DriftScoring_active);
DSF_LAYOUT_ASSERT(offsetof(DriftScoring, opaque_tail) == 0xA6, DriftScoring_tail);

#endif
