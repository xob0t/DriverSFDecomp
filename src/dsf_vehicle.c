#include "dsf_reconstructions.h"

/* =========================================================================
 * Band 2: GameVehicle Core Deterministic Helpers (0x008D0D00..0x008D88E0)
 * ========================================================================= */

/* Mirrors GameVehicle_SetDamage clamping in 0x008D11C0 (Audit C2-01: default cap is 1.0f when bit 2 clear,
 * and comparison is (requested_damage < cap) ? requested_damage : cap so NaN clamps to cap). */
float dsf_gv_clamp_damage(const dsf_GameVehicle *gv, float requested_damage) {
    if (!gv) {
        return (requested_damage < 1.0f) ? requested_damage : 1.0f;
    }
    float cap = ((gv->dirty_flags & 4u) != 0u) ? gv->max_allowed_damage : 1.0f;
    return (requested_damage < cap) ? requested_damage : cap;
}

/* Mirrors GameVehicle_ApplyPerformanceMultiplier clamp in 0x008CFB40 ([0.5f, 2.0f], gated on controller_link != NULL; C2-12) */
float dsf_gv_clamp_performance(float perf_sum) {
    if (perf_sum < 0.5f) {
        return 0.5f;
    }
    if (perf_sum > 2.0f) {
        return 2.0f;
    }
    return perf_sum;
}

/* Mirrors 4-seat occupant bitfield at GameVehicle+0x5D4 (Band 2A/2B/2C):
 *   bits  0..3:  seat active/override
 *   bits  4..7:  saved backup present
 *   bits  8..11: seat visible/enabled (init 0x0F00) */
bool dsf_gv_occupant_is_visible(const dsf_GameVehicle *gv, uint32_t seat_idx) {
    if (!gv || seat_idx >= 4u) {
        return false;
    }
    return (gv->occupant_seat_flags & (uint16_t)(1u << (8u + seat_idx))) != 0u;
}

bool dsf_gv_occupant_has_saved_backup(const dsf_GameVehicle *gv, uint32_t seat_idx) {
    if (!gv || seat_idx >= 4u) {
        return false;
    }
    return (gv->occupant_seat_flags & (uint16_t)(1u << (4u + seat_idx))) != 0u;
}

/* Mirrors 5-bit hide_reason_mask at GameVehicle+0x5D8 (0x008D66D0..0x008D6850).
 * Audit C2-02 fix: native mutators ONLY update +0x5D8 (and notify VehicleManager+0x89B0); never touch +0x5ED! */
void dsf_gv_set_hide_reason(dsf_GameVehicle *gv, uint8_t reason_bit, bool hidden) {
    if (!gv || reason_bit >= 5u) {
        return;
    }
    uint8_t mask = (uint8_t)(1u << reason_bit);
    if (hidden) {
        gv->hide_reason_mask |= mask;
    } else {
        gv->hide_reason_mask &= (uint8_t)(~mask);
    }
}

/* Mirrors GameVehicle_DetachTrailer guard (0x008D4290): refuses detach while is_coupled != 0 */
bool dsf_gv_can_detach_trailer(const dsf_TowingLink *link) {
    if (!link) {
        return false;
    }
    return link->is_coupled == 0u;
}
