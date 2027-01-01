#ifndef DSF_SCORING_SYSTEM_STUNTS_H
#define DSF_SCORING_SYSTEM_STUNTS_H

#include "scoring/DriftScoring.h"
#include "scoring/FlowStatesScoring.h"

struct VehicleHandle;

// Per-player strides and member offsets follow the PC 1.04 field ledger.
struct JumpOverScoring {
    GameVehicle *probe_hit_vehicle;             // +0x00
    GameVehicle *last_jumped_vehicle;           // +0x04
    GameVehicle *ridden_vehicle;                // +0x08
    uint8_t opaque_0C[0x5];                     // +0x0C
    bool8_t probe_hit_active;                   // +0x11
    bool8_t probe_target_changed;               // +0x12
    bool8_t is_riding_car;                      // +0x13
    bool8_t jumped_off_fired;                   // +0x14
    uint8_t opaque_15[0x3];                     // +0x15
    float narrow_gap_width;                     // +0x18
    float narrow_gap_2wheel_width;              // +0x1C
    uint8_t opaque_20[0x90];                    // +0x20
    void *under_car_probe_body;                 // +0xB0
    uint8_t opaque_B4[0xC];                     // +0xB4
    uint8_t under_car_probe_shape[0x70];        // +0xC0
    uint8_t opaque_130[0x38];                   // +0x130
    bool8_t probe_initialized;                  // +0x168
    uint8_t opaque_169[0x3];                    // +0x169
    int32_t jumped_car_cooldown_ticks;          // +0x16C

    __declspec(noinline) void OnProbeHitVehicle(GameVehicle *vehicle);
    ~JumpOverScoring();
    __declspec(noinline) void Reset();
    void AttachVehicle(GameVehicle *vehicle);
    __declspec(noinline) float GetWidth() const;
    __declspec(noinline) void SetWidth(float value);
    __declspec(noinline) float GetTwoWheelWidth() const;
    __declspec(noinline) void SetTwoWheelWidth(float value);
};

DSF_LAYOUT_ASSERT(offsetof(JumpOverScoring, probe_hit_vehicle) == 0x00, JumpOverScoring_probe_hit_vehicle);
DSF_LAYOUT_ASSERT(offsetof(JumpOverScoring, last_jumped_vehicle) == 0x04, JumpOverScoring_last_jumped_vehicle);
DSF_LAYOUT_ASSERT(offsetof(JumpOverScoring, ridden_vehicle) == 0x08, JumpOverScoring_ridden_vehicle);
DSF_LAYOUT_ASSERT(offsetof(JumpOverScoring, probe_hit_active) == 0x11, JumpOverScoring_probe_hit_active);
DSF_LAYOUT_ASSERT(offsetof(JumpOverScoring, probe_target_changed) == 0x12, JumpOverScoring_probe_target_changed);
DSF_LAYOUT_ASSERT(offsetof(JumpOverScoring, is_riding_car) == 0x13, JumpOverScoring_is_riding_car);
DSF_LAYOUT_ASSERT(offsetof(JumpOverScoring, jumped_off_fired) == 0x14, JumpOverScoring_jumped_off_fired);
DSF_LAYOUT_ASSERT(offsetof(JumpOverScoring, narrow_gap_width) == 0x18, JumpOverScoring_narrow_gap_width);
DSF_LAYOUT_ASSERT(offsetof(JumpOverScoring, narrow_gap_2wheel_width) == 0x1C, JumpOverScoring_narrow_gap_2wheel_width);
DSF_LAYOUT_ASSERT(offsetof(JumpOverScoring, under_car_probe_body) == 0xB0, JumpOverScoring_under_car_probe_body);
DSF_LAYOUT_ASSERT(offsetof(JumpOverScoring, under_car_probe_shape) == 0xC0, JumpOverScoring_under_car_probe_shape);
DSF_LAYOUT_ASSERT(offsetof(JumpOverScoring, probe_initialized) == 0x168, JumpOverScoring_probe_initialized);
DSF_LAYOUT_ASSERT(offsetof(JumpOverScoring, jumped_car_cooldown_ticks) == 0x16C, JumpOverScoring_jumped_car_cooldown_ticks);
DSF_LAYOUT_ASSERT(sizeof(JumpOverScoring) == 0x170, JumpOverScoring_size);

struct JumpScoring {
    bool8_t is_airborne;                        // +0x00
    bool8_t jump_suppressed;                    // +0x01
    bool8_t dare_bar_enabled;                   // +0x02
    bool8_t dare_bar_reset_per_jump;            // +0x03
    bool8_t stunt_hud_feedback_enabled;         // +0x04
    bool8_t bonus_tag_active;                   // +0x05
    bool8_t lua_airtime_notified;               // +0x06
    uint8_t opaque_07[0x1];                     // +0x07
    float dare_target_distance;                 // +0x08
    float current_distance;                     // +0x0C
    float dare_accumulated_distance;            // +0x10
    dsf_vec4f jump_start_pos;                   // +0x14
    ScoringDistanceCallbacks distance_callbacks; // +0x24
    int32_t primary_tag_handle;                 // +0x64
    int32_t bonus_tag_handle;                   // +0x68
    int32_t willpower_bonus;                    // +0x6C
    void *mmdk_mission_panel_2_bar;             // +0x70
    void *mmdk_score_feedback_stunt_global;     // +0x74

    void NotifyAirTimeStart(int32_t localPlayerId);
    void NotifyAirTimeEnd(int32_t localPlayerId);
    void NotifyAirTimeDistanceCallback(int32_t localPlayerId);
    void FinalizeAndAward(int32_t localPlayerId);
    void OnZapOut(int32_t localPlayerId);
    void CancelIfNotified(int32_t localPlayerId);
    void CancelActive(int32_t localPlayerId);
    void AddJumpScoringCallback(float thresholdDistance);
    void ResetActive();
    void Shutdown();
    void SetDare(bool8_t enabled, float distance, bool8_t reset);
};

DSF_LAYOUT_ASSERT(offsetof(JumpScoring, is_airborne) == 0x00, JumpScoring_is_airborne);
DSF_LAYOUT_ASSERT(offsetof(JumpScoring, jump_suppressed) == 0x01, JumpScoring_jump_suppressed);
DSF_LAYOUT_ASSERT(offsetof(JumpScoring, dare_bar_enabled) == 0x02, JumpScoring_dare_bar_enabled);
DSF_LAYOUT_ASSERT(offsetof(JumpScoring, dare_bar_reset_per_jump) == 0x03, JumpScoring_dare_bar_reset_per_jump);
DSF_LAYOUT_ASSERT(offsetof(JumpScoring, stunt_hud_feedback_enabled) == 0x04, JumpScoring_stunt_hud_feedback_enabled);
DSF_LAYOUT_ASSERT(offsetof(JumpScoring, bonus_tag_active) == 0x05, JumpScoring_bonus_tag_active);
DSF_LAYOUT_ASSERT(offsetof(JumpScoring, lua_airtime_notified) == 0x06, JumpScoring_lua_airtime_notified);
DSF_LAYOUT_ASSERT(offsetof(JumpScoring, dare_target_distance) == 0x08, JumpScoring_dare_target_distance);
DSF_LAYOUT_ASSERT(offsetof(JumpScoring, current_distance) == 0x0C, JumpScoring_current_distance);
DSF_LAYOUT_ASSERT(offsetof(JumpScoring, dare_accumulated_distance) == 0x10, JumpScoring_dare_accumulated_distance);
DSF_LAYOUT_ASSERT(offsetof(JumpScoring, jump_start_pos) == 0x14, JumpScoring_jump_start_pos);
DSF_LAYOUT_ASSERT(offsetof(JumpScoring, distance_callbacks) == 0x24, JumpScoring_distance_callbacks);
DSF_LAYOUT_ASSERT(offsetof(JumpScoring, distance_callbacks) + offsetof(ScoringDistanceCallbacks, count) == 0x60, JumpScoring_distance_callback_count);
DSF_LAYOUT_ASSERT(offsetof(JumpScoring, primary_tag_handle) == 0x64, JumpScoring_primary_tag_handle);
DSF_LAYOUT_ASSERT(offsetof(JumpScoring, bonus_tag_handle) == 0x68, JumpScoring_bonus_tag_handle);
DSF_LAYOUT_ASSERT(offsetof(JumpScoring, willpower_bonus) == 0x6C, JumpScoring_willpower_bonus);
DSF_LAYOUT_ASSERT(offsetof(JumpScoring, mmdk_mission_panel_2_bar) == 0x70, JumpScoring_mmdk_mission_panel_2_bar);
DSF_LAYOUT_ASSERT(offsetof(JumpScoring, mmdk_score_feedback_stunt_global) == 0x74, JumpScoring_mmdk_score_feedback_stunt_global);
DSF_LAYOUT_ASSERT(sizeof(JumpScoring) == 0x78, JumpScoring_size);

class ScoringSystemStunts {
public:
    void *vftable;                              // +0x00
    uint8_t opaque_04[0xC];                     // +0x04
    JumpOverScoring jump_over[2];               // +0x10
    JumpScoring jump[2];                        // +0x2F0
    DriftScoring drift[2];                      // +0x3E0
    StuntManeuverScoring stunts[2];             // +0x530
    int32_t update_tick_countdown[2];           // +0x630
    bool8_t player_registered[2];               // +0x638
    bool8_t enable_feedback;                    // +0x63A
    bool8_t enabled;                            // +0x63B
    GameVehicle *player_vehicles[2];            // +0x63C

    void OnUnderCarProbeHit(GameVehicle *vehicle, int32_t player);
    void SetBurnOutCheckEnabled(int32_t player, bool8_t enabled);
    __declspec(noinline) void DetachPlayerVehicle(int32_t localPlayerId);
    void AttachPlayerVehicle(GameVehicle *vehicle, int32_t localPlayerId);
    void OnUnderTrailerState(bool isUnder, uint32_t param2, VehicleHandle tractor, int32_t param4);
    float GetWidth(int player);
    void SetWidth(float value, int player);
    float GetTwoWheelWidth(int player);
    void SetTwoWheelWidth(float value, int player);
    float GetBeginAngle(int player);
    void SetBeginAngle(float value, int player);
    float GetEndAngle(int player);
    void SetEndAngle(float value, int player);
    float GetSpinOutAngle(int player);
    void SetSpinOutAngle(float value, int player);
    float GetBeginMinSpeed(int player);
    void SetBeginMinSpeed(float value, int player);
    float GetEndSpeed(int player);
    void SetEndSpeed(float value, int player);
    void SetDebugGraphics(bool8_t value, int player);
    bool8_t GetDebugGraphics(int player);
    float GetJumpOffMinPlayerSpeed() const;
    void SetJumpOffMinPlayerSpeed(float speed);
    float GetJumpOffMinRelativeSpeed() const;
    void SetJumpOffMinRelativeSpeed(float speed);
    void SetEnableFeedback(bool8_t value);
    void SetPlayerVehicle(int index, GameVehicle *vehicle);
};

DSF_LAYOUT_ASSERT(offsetof(ScoringSystemStunts, vftable) == 0x00, ScoringSystemStunts_vftable);
DSF_LAYOUT_ASSERT(offsetof(ScoringSystemStunts, jump_over) == 0x10, ScoringSystemStunts_jump_over);
DSF_LAYOUT_ASSERT(offsetof(ScoringSystemStunts, jump) == 0x2F0, ScoringSystemStunts_jump);
DSF_LAYOUT_ASSERT(offsetof(ScoringSystemStunts, drift) == 0x3E0, ScoringSystemStunts_drift);
DSF_LAYOUT_ASSERT(offsetof(ScoringSystemStunts, stunts) == 0x530, ScoringSystemStunts_stunts);
DSF_LAYOUT_ASSERT(offsetof(ScoringSystemStunts, update_tick_countdown) == 0x630, ScoringSystemStunts_update_tick_countdown);
DSF_LAYOUT_ASSERT(offsetof(ScoringSystemStunts, player_registered) == 0x638, ScoringSystemStunts_player_registered);
DSF_LAYOUT_ASSERT(offsetof(ScoringSystemStunts, enable_feedback) == 0x63A, ScoringSystemStunts_enable_feedback);
DSF_LAYOUT_ASSERT(offsetof(ScoringSystemStunts, enabled) == 0x63B, ScoringSystemStunts_enabled);
DSF_LAYOUT_ASSERT(offsetof(ScoringSystemStunts, player_vehicles) == 0x63C, ScoringSystemStunts_player_vehicles);
DSF_LAYOUT_ASSERT(sizeof(ScoringSystemStunts) == 0x644, ScoringSystemStunts_size);

extern float g_JumpOffMinPlayerSpeed;
extern float g_JumpOffMinRelativeSpeed;

struct TrafficOvertakingScoring {
    void *vftable;
    int32_t update_tick_countdown[2];
    float max_distance_to_trigger;
    float min_distance_to_reset;
    float min_speed_for_oncoming_trigger;
    float trigger_offset_multiplier;
    bool8_t flash_graphics_on;
    bool8_t enabled;
    uint8_t m_pad01E[0x646];
    GameVehicle *player_vehicles[2];

    void ClearPlayer(int32_t localPlayerId);
    void SetEnabled(bool8_t value);

    void SetPlayerVehicle(int32_t index, GameVehicle *vehicle);
};

struct ScorePromptManager {
    struct ListNode { ListNode *prev, *next; };
    struct Slot { ListNode link; void *entry; };
    struct FixedPoolHeader {
        Slot *free_cursor;
        int32_t free_count;
        int32_t active_count;
    };

    void *vftable;
    FixedPoolHeader prompt_pool_header;
    Slot slots[20];
    ListNode active_list_sentinel;

    void RemoveScorePrompts();
};

DSF_LAYOUT_ASSERT(sizeof(ScorePromptManager::ListNode) == 8, score_prompt_links);
DSF_LAYOUT_ASSERT(sizeof(ScorePromptManager::Slot) == 12, score_prompt_stride);
DSF_LAYOUT_ASSERT(sizeof(ScorePromptManager::FixedPoolHeader) == 12, score_prompt_header);
DSF_LAYOUT_ASSERT(offsetof(TrafficOvertakingScoring, max_distance_to_trigger) == 0x0C, overtaking_max_distance_to_trigger);
DSF_LAYOUT_ASSERT(offsetof(TrafficOvertakingScoring, min_distance_to_reset) == 0x10, overtaking_min_distance_to_reset);
DSF_LAYOUT_ASSERT(offsetof(TrafficOvertakingScoring, min_speed_for_oncoming_trigger) == 0x14, overtaking_min_speed_for_oncoming_trigger);
DSF_LAYOUT_ASSERT(offsetof(TrafficOvertakingScoring, trigger_offset_multiplier) == 0x18, overtaking_trigger_offset_multiplier);
DSF_LAYOUT_ASSERT(offsetof(TrafficOvertakingScoring, flash_graphics_on) == 0x1C, overtaking_flash_graphics_on);
DSF_LAYOUT_ASSERT(offsetof(TrafficOvertakingScoring, enabled) == 0x1D, TrafficOvertakingScoring_enabled);
DSF_LAYOUT_ASSERT(offsetof(TrafficOvertakingScoring, vftable) == 0x0, TrafficOvertakingScoring_vftable);
DSF_LAYOUT_ASSERT(offsetof(TrafficOvertakingScoring, player_vehicles) == 0x664, TrafficOvertakingScoring_player_vehicles);
DSF_LAYOUT_ASSERT(offsetof(ScorePromptManager, prompt_pool_header) == 0x4, ScorePromptManager_prompt_pool_header);
DSF_LAYOUT_ASSERT(offsetof(ScorePromptManager, slots) == 0x10, ScorePromptManager_slots);
DSF_LAYOUT_ASSERT(offsetof(ScorePromptManager, active_list_sentinel) == 0x100, ScorePromptManager_active_list_sentinel);

#endif
