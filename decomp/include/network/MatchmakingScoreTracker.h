#ifndef DSF_MATCHMAKING_SCORE_TRACKER_H
#define DSF_MATCHMAKING_SCORE_TRACKER_H

#include "common/dsf_base.h"

struct MatchmakingScoreTracker {
    bool delay_timer_active;                    // +0x00
    uint8_t opaque_01[0x3];                     // +0x01
    uint32_t delay_start_time_ms;               // +0x04
    int32_t current_avg_xp;                     // +0x08
    int32_t current_time_to_join_score;         // +0x0C
    int32_t current_max_player_metric;          // +0x10
    int32_t current_session_metric;             // +0x14
    int32_t published_metrics[4];               // +0x18
    int32_t baseline_metrics[4];                // +0x28

    int32_t GetAvgXP(int kind);
    int32_t GetTimeToJoinScore(int kind);
    int32_t GetMaxPlayerMetric(int kind);
};

DSF_LAYOUT_ASSERT(offsetof(MatchmakingScoreTracker, delay_timer_active) == 0x00, MatchmakingScoreTracker_delay_timer_active);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingScoreTracker, delay_start_time_ms) == 0x04, MatchmakingScoreTracker_delay_start_time_ms);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingScoreTracker, current_avg_xp) == 0x08, MatchmakingScoreTracker_current_avg_xp);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingScoreTracker, current_time_to_join_score) == 0x0C, MatchmakingScoreTracker_current_time_to_join_score);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingScoreTracker, current_max_player_metric) == 0x10, MatchmakingScoreTracker_current_max_player_metric);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingScoreTracker, current_session_metric) == 0x14, MatchmakingScoreTracker_current_session_metric);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingScoreTracker, published_metrics) == 0x18, MatchmakingScoreTracker_published_metrics);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingScoreTracker, baseline_metrics) == 0x28, MatchmakingScoreTracker_baseline_metrics);
DSF_LAYOUT_ASSERT(sizeof(MatchmakingScoreTracker) == 0x38, MatchmakingScoreTracker_size);

#endif
