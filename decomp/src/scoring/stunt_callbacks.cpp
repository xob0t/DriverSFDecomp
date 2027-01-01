#include "scoring/ScoringSystemStunts.h"
#include "vehicle/VehicleHandle.h"
#include "world/PhysicsWorld.h"

template <typename T>
static __forceinline T *FindValue(T *first, T *last, const T &value) {
    for (; first != last; ++first) {
        if (*first == value) {
            break;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x007879B0
void JumpScoring::AddJumpScoringCallback(float thresholdDistance) {
    float *end = distance_callbacks.End();
    float *it = FindValue(distance_callbacks.Begin(), end, thresholdDistance);
    if (it == distance_callbacks.End()) {
        distance_callbacks.PushBack(thresholdDistance);
    }
}

// FUNCTION: DRIVER 0x00788430
void DriftScoring::AddDriftScoringCallback(float thresholdDistance) {
    float *end = drift_callbacks.End();
    float *it = FindValue(drift_callbacks.Begin(), end, thresholdDistance);
    if (it == drift_callbacks.End()) {
        drift_callbacks.PushBack(thresholdDistance);
    }
}

// FUNCTION: DRIVER 0x00788480
void DriftScoring::RemoveDriftScoringCallback(float thresholdDistance) {
    float *end = drift_callbacks.End();
    float *it = FindValue(drift_callbacks.Begin(), end, thresholdDistance);
    if (it != drift_callbacks.End()) {
        drift_callbacks.Erase(it);
    }
}

// FUNCTION: DRIVER 0x00788E10
__declspec(noinline) void JumpOverScoring::Reset() {
    if (under_car_probe_body != 0) {
        PhysicsBody_Destroy(under_car_probe_body);
        under_car_probe_body = 0;
    }
    probe_hit_vehicle = 0;
    last_jumped_vehicle = 0;
    ridden_vehicle = 0;
    probe_hit_active = 0;
    probe_target_changed = 0;
    is_riding_car = 0;
    jumped_car_cooldown_ticks = 0;
    probe_initialized = 0;
}

// FUNCTION: DRIVER 0x00788E80
JumpOverScoring::~JumpOverScoring() {
    if (under_car_probe_body != 0) {
        PhysicsBody_Destroy(under_car_probe_body);
        under_car_probe_body = 0;
    }
    probe_hit_vehicle = 0;
    last_jumped_vehicle = 0;
    ridden_vehicle = 0;
    probe_hit_active = 0;
    probe_target_changed = 0;
    is_riding_car = 0;
    jumped_car_cooldown_ticks = 0;
    probe_initialized = 0;
}

// FUNCTION: DRIVER 0x0078B260
void StuntManeuverScoring::OnCollisionReset(GameVehicle *vehicle) {
    m_jturn.Reset();
    m_handbrakeTurn.Reset();
    m_spinTurn.Reset();
    m_barrelRoll.CheckCollisionAbort(vehicle);
    m_boost.Reset();
}

// FUNCTION: DRIVER 0x0078B2A0
__declspec(noinline) void ScoringSystemStunts::DetachPlayerVehicle(int32_t localPlayerId) {
    jump_over[localPlayerId].Reset();
    jump[localPlayerId].ResetActive();
    stunts[localPlayerId].Reset();
    update_tick_countdown[localPlayerId] = 0;
    player_registered[localPlayerId] = 0;
}

// FUNCTION: DRIVER 0x0078B300
void ScoringSystemStunts::AttachPlayerVehicle(GameVehicle *vehicle, int32_t localPlayerId) {
    DetachPlayerVehicle(localPlayerId);
    jump_over[localPlayerId].AttachVehicle(vehicle);
    player_registered[localPlayerId] = 1;
}

// FUNCTION: DRIVER 0x0078B5E0
void ScoringSystemStunts::OnUnderTrailerState(
    bool isUnder,
    uint32_t param2,
    VehicleHandle tractor,
    int32_t localPlayerId) {
    if (player_registered[localPlayerId]) {
        stunts[localPlayerId].OnUnderTrailerState(isUnder, param2, tractor);
    }
}
