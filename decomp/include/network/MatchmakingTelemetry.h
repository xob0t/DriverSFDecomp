#ifndef DSF_MATCHMAKING_TELEMETRY_H
#define DSF_MATCHMAKING_TELEMETRY_H

#include "common/dsf_base.h"

struct MatchmakingStatsRecord {
    uint8_t pad00[0x10];
    const char *session_tag;
    uint8_t pad14[0x14];
    int32_t merge_count;
    uint8_t pad2C[4];
    int32_t time_no_wait;
    uint8_t pad34[0xC];
    int32_t join_failures;
    uint8_t pad44[4];
    int32_t creations;
    uint8_t pad4C[4];
    int32_t access;
    uint8_t pad54[4];
    int32_t failure_reason;
    uint8_t pad5C[4];
};

DSF_LAYOUT_ASSERT(offsetof(MatchmakingStatsRecord, session_tag) == 0x10, MatchmakingStatsRecord_session_tag);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingStatsRecord, merge_count) == 0x28, MatchmakingStatsRecord_merge_count);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingStatsRecord, time_no_wait) == 0x30, MatchmakingStatsRecord_time_no_wait);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingStatsRecord, join_failures) == 0x40, MatchmakingStatsRecord_join_failures);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingStatsRecord, creations) == 0x48, MatchmakingStatsRecord_creations);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingStatsRecord, access) == 0x50, MatchmakingStatsRecord_access);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingStatsRecord, failure_reason) == 0x58, MatchmakingStatsRecord_failure_reason);
DSF_LAYOUT_ASSERT(sizeof(MatchmakingStatsRecord) == 0x60, MatchmakingStatsRecord_size);

class MatchmakingTelemetry {
public:
    char playlist_name_buf[512];                // +0x00
    MatchmakingStatsRecord search_stats_record; // +0x200
    MatchmakingStatsRecord conn_stats_record;   // +0x260
    float conn_elapsed_sec;                     // +0x2C0
    uint8_t opaque_2C4[0x4];                    // +0x2C4
    int32_t nat_type;                           // +0x2C8
    uint8_t opaque_2CC[0x4];                    // +0x2CC
    const char *playlist_name_ptr;              // +0x2D0
    uint8_t opaque_2D4[0x4];                    // +0x2D4
    uint64_t search_start_qpc;                  // +0x2D8
    uint64_t conn_start_qpc;                    // +0x2E0

    void NoOpStub_004F7B20();
    void SetTimeNoWait(uint32_t unused, int32_t value);
    void AddMergeCount(int32_t value);
    void RecordJoinFailure(int32_t reason);
    void RecordPublicSessionCreation(const char *tag);
    void RecordPrivateSessionCreation(const char *tag);
};

DSF_LAYOUT_ASSERT(offsetof(MatchmakingTelemetry, playlist_name_buf) == 0x00, MatchmakingTelemetry_playlist_name_buf);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingTelemetry, search_stats_record) == 0x200, MatchmakingTelemetry_search_stats_record);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingTelemetry, conn_stats_record) == 0x260, MatchmakingTelemetry_conn_stats_record);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingTelemetry, conn_elapsed_sec) == 0x2C0, MatchmakingTelemetry_conn_elapsed_sec);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingTelemetry, nat_type) == 0x2C8, MatchmakingTelemetry_nat_type);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingTelemetry, playlist_name_ptr) == 0x2D0, MatchmakingTelemetry_playlist_name_ptr);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingTelemetry, search_start_qpc) == 0x2D8, MatchmakingTelemetry_search_start_qpc);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingTelemetry, conn_start_qpc) == 0x2E0, MatchmakingTelemetry_conn_start_qpc);
DSF_LAYOUT_ASSERT(sizeof(MatchmakingTelemetry) == 0x2E8, MatchmakingTelemetry_size);

#endif
