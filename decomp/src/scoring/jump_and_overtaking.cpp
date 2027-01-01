#include "scoring/ScoringSystemStunts.h"

// FUNCTION: DRIVER 0x00787BB0
void JumpScoring::OnZapOut(int32_t localPlayerId) {
    NotifyAirTimeEnd(localPlayerId);
    FinalizeAndAward(localPlayerId);
}

// FUNCTION: DRIVER 0x00788020
void JumpScoring::CancelIfNotified(int32_t localPlayerId) {
    if (is_airborne && lua_airtime_notified) {
        NotifyAirTimeEnd(localPlayerId);
        FinalizeAndAward(localPlayerId);
    }
}

// FUNCTION: DRIVER 0x00788050
void JumpScoring::CancelActive(int32_t localPlayerId) {
    if (is_airborne) {
        FinalizeAndAward(localPlayerId);
        NotifyAirTimeEnd(localPlayerId);
    }
}

// FUNCTION: DRIVER 0x00788E50
__declspec(noinline) void JumpOverScoring::OnProbeHitVehicle(GameVehicle *vehicle) {
    if (probe_hit_vehicle != NULL) {
        if (vehicle != probe_hit_vehicle) {
            probe_hit_active = 1;
            probe_target_changed = 1;
        } else {
            probe_target_changed = 0;
        }
    } else {
        probe_hit_active = 1;
        probe_target_changed = 0;
    }
    probe_hit_vehicle = vehicle;
}

// FUNCTION: DRIVER 0x0078A650
void TrafficOvertakingScoring::SetEnabled(bool8_t value) {
    if (enabled != value) {
        enabled = value;
        for (int32_t i = 0; i < 2; ++i) {
            ClearPlayer(i);
        }
    }
}

// FUNCTION: DRIVER 0x0078B370
void ScoringSystemStunts::OnUnderCarProbeHit(GameVehicle *vehicle, int32_t player) {
    jump_over[player].OnProbeHitVehicle(vehicle);
}

// FUNCTION: DRIVER 0x0078B670
void ScoringSystemStunts::SetBurnOutCheckEnabled(int32_t player, bool8_t enabled) {
    stunts[player].SetBurnoutCheckEnabled(enabled);
}
