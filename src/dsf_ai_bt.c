#include "dsf_reconstructions.h"

/* =========================================================================
 * Campaign C Band 6B: ActiveLife Behaviour Tree & Packed AIRoadHandle
 * Mirrors 0x00466E10..0x0046F530 (AIBT nodes) & 0x0047B120 (AIRoadHandle)
 * ========================================================================= */

dsf_AIRoadHandle dsf_ai_road_handle_pack(uint16_t road_index, uint8_t carriageway) {
    return (dsf_AIRoadHandle)((road_index & DSF_AI_ROAD_INDEX_MASK) |
                              (((uint16_t)(carriageway & 0x3u)) << DSF_AI_ROAD_CARR_SHIFT));
}

uint16_t dsf_ai_road_handle_index(dsf_AIRoadHandle h) {
    return (uint16_t)(h & DSF_AI_ROAD_INDEX_MASK);
}

uint8_t dsf_ai_road_handle_carriageway(dsf_AIRoadHandle h) {
    return (uint8_t)((h >> DSF_AI_ROAD_CARR_SHIFT) & 0x3u);
}

bool dsf_ai_road_handle_is_null(dsf_AIRoadHandle h) {
    return dsf_ai_road_handle_index(h) == DSF_AI_ROAD_NULL_INDEX;
}

/* Audit C6-16: Mirrors stateful 1-child-per-tick AIBTSelector_Tick (0x00467F40):
 * On child FAILURE, advances active_child and returns RUNNING if another child remains, else FAILURE. */
dsf_AIBTStatus dsf_aibt_selector_step(dsf_c11_AIBTSelectorState *st, dsf_AIBTStatus active_child_result) {
    if (!st || st->child_count == 0u || st->active_child >= st->child_count) {
        return DSF_AIBT_FAILURE;
    }
    if (active_child_result == DSF_AIBT_FAILURE) {
        st->active_child++;
        if (st->active_child < st->child_count) {
            return DSF_AIBT_RUNNING;
        }
        return DSF_AIBT_FAILURE;
    }
    return active_child_result;
}

/* Pure single-call combinator helpers (note: native AIBTSequence/Negate/IgnoreFailure Tick slots were not in aibt_part5.c) */
dsf_AIBTStatus dsf_aibt_eval_sequence(const dsf_AIBTStatus *child_results, size_t count) {
    if (!child_results || count == 0u) {
        return DSF_AIBT_SUCCESS;
    }
    for (size_t i = 0; i < count; ++i) {
        if (child_results[i] == DSF_AIBT_FAILURE) {
            return DSF_AIBT_FAILURE;
        }
        if (child_results[i] == DSF_AIBT_RUNNING) {
            return DSF_AIBT_RUNNING;
        }
    }
    return DSF_AIBT_SUCCESS;
}

dsf_AIBTStatus dsf_aibt_eval_selector(const dsf_AIBTStatus *child_results, size_t count) {
    if (!child_results || count == 0u) {
        return DSF_AIBT_FAILURE;
    }
    for (size_t i = 0; i < count; ++i) {
        if (child_results[i] == DSF_AIBT_SUCCESS) {
            return DSF_AIBT_SUCCESS;
        }
        if (child_results[i] == DSF_AIBT_RUNNING) {
            return DSF_AIBT_RUNNING;
        }
    }
    return DSF_AIBT_FAILURE;
}

dsf_AIBTStatus dsf_aibt_eval_negate(dsf_AIBTStatus child) {
    if (child == DSF_AIBT_SUCCESS) {
        return DSF_AIBT_FAILURE;
    }
    if (child == DSF_AIBT_FAILURE) {
        return DSF_AIBT_SUCCESS;
    }
    return DSF_AIBT_RUNNING;
}

dsf_AIBTStatus dsf_aibt_eval_ignore_failure(dsf_AIBTStatus child) {
    return (child == DSF_AIBT_FAILURE) ? DSF_AIBT_SUCCESS : child;
}
