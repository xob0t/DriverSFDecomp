#include "dsf_reconstructions.h"

/* =========================================================================
 * Campaign C Band 5: Felony Timers & FelonyChase State Machine
 * Mirrors 0x007FD7B0, 0x007FD7F0, 0x007FFB10, 0x007FF070, 0x007FF590
 * ========================================================================= */

/* 0x007FD7F0: FelonyTimer_IsFull (Audit C5-01: IEEE-754 remaining/duration == 1.0f => false when duration == 0.0f) */
bool dsf_felony_timer_is_full(const dsf_FelonyTimer *t) {
    if (!t || t->duration == 0.0f) {
        return false;
    }
    return (t->remaining / t->duration) == 1.0f;
}

void dsf_felony_timer_reset_paused(dsf_FelonyTimer *t) {
    if (!t) {
        return;
    }
    t->remaining = t->duration;
    t->is_paused = 1u;
    t->has_expired = 0u;
}

/* 0x007FFB10: FelonyTimer_Tick */
void dsf_felony_timer_tick(dsf_FelonyTimer *t) {
    if (!t || t->is_paused != 0u) {
        return;
    }
    float rem = t->remaining - t->step_rate;
    if (rem < 0.0f) {
        rem = 0.0f;
    }
    t->remaining = rem;
    if (rem == 0.0f) {
        t->has_expired = 1u;
    }
}

void dsf_felony_scaled_timer_tick(dsf_FelonyScaledTimer *t, float multiplier) {
    if (!t) {
        return;
    }
    t->rate_multiplier = multiplier;
    if (t->is_paused == 0u) {
        float rem = t->remaining - (t->rate_multiplier * t->step_rate);
        if (rem < 0.0f) {
            rem = 0.0f;
        }
        t->remaining = rem;
        if (rem == 0.0f) {
            t->has_expired = 1u;
        }
    }
}

/* 0x007FD7B0: FelonyRandomScaledTimer_ResetRandom */
void dsf_felony_random_scaled_timer_reset(
    dsf_FelonyRandomScaledTimer *rt,
    float unit_rand_0_1,
    bool auto_resume
) {
    if (!rt) {
        return;
    }
    float d = unit_rand_0_1 * (rt->max_duration - rt->min_duration) + rt->min_duration;
    rt->timer.has_expired = 0u;
    rt->timer.is_paused = auto_resume ? 0u : 1u;
    rt->timer.duration = d;
    rt->timer.remaining = d;
}

/* 0x007FF070: FelonyChase_Update core state transitions */
dsf_FelonyChaseResult dsf_felony_chase_step(
    dsf_FelonyChaseState *s,
    float target_damage,
    bool all_chasers_wrecked,
    int32_t chasers_in_sight,
    float player_analysis_ch2,
    float spawn_rand_0_1,
    uint32_t *out_events
) {
    uint32_t ev = 0u;
    if (!s) {
        if (out_events) *out_events = 0u;
        return DSF_CHASE_CONTINUE;
    }
    if (target_damage >= 1.0f) {
        if (out_events) *out_events = ev;
        return DSF_CHASE_END_TARGET_WRECKED;
    }

    if (s->getaway_helper_ticks != 0) {
        s->getaway_helper_ticks -= 1;
        if (s->getaway_helper_ticks == 0) {
            ev |= DSF_CHASE_EVT_HELPER_ENDED;
        }
    }

    if (s->catchup_window_ticks == 0) {
        if (player_analysis_ch2 == 1.0f && s->getaway_helper_ticks != 0) {
            s->catchup_window_ticks = s->pa_catchup_duration_ticks;
            ev |= DSF_CHASE_EVT_PA_WINDOW_STARTED;
        }
    } else {
        s->catchup_window_ticks -= 1;
        if (s->catchup_window_ticks == 0) {
            ev |= DSF_CHASE_EVT_PA_WINDOW_ENDED;
        }
    }

    float deficit_f = (float)(uint32_t)s->pending_chaser_deficit;
    dsf_felony_scaled_timer_tick(&s->spawn_timer.timer, deficit_f * s->spawn_multiplier);
    if (s->spawn_timer.timer.has_expired != 0u) {
        ev |= DSF_CHASE_EVT_SPAWN_CHASER;
        s->pending_chaser_deficit -= 1;
        dsf_felony_random_scaled_timer_reset(&s->spawn_timer, spawn_rand_0_1, true);
    }

    if (all_chasers_wrecked) {
        if (out_events) *out_events = ev;
        return DSF_CHASE_END_CHASERS_WRECKED;
    }

    s->active_chasers_in_sight = chasers_in_sight;

    dsf_felony_timer_tick(&s->cant_escape_timer);
    if (s->cant_escape_timer.has_expired != 0u) {
        s->can_escape = 1u;
    }

    if (s->can_escape != 0u) {
        if (s->active_chasers_in_sight == 0) {
            if (dsf_felony_timer_is_full(&s->leaving_area_timer)) {
                if (dsf_felony_timer_is_full(&s->escape_timer)) {
                    s->escape_timer.is_paused = 0u;
                    ev |= DSF_CHASE_EVT_ESCAPING_STARTED;
                }
                dsf_felony_timer_tick(&s->escape_timer);
                if (s->escape_timer.has_expired != 0u) {
                    if (out_events) *out_events = ev;
                    return DSF_CHASE_END_TARGET_ESCAPED;
                }
            }
        } else {
            if (!dsf_felony_timer_is_full(&s->escape_timer)) {
                ev |= DSF_CHASE_EVT_ESCAPING_STOPPED;
            }
            dsf_felony_timer_reset_paused(&s->escape_timer);
        }
    }

    if (out_events) *out_events = ev;
    return DSF_CHASE_CONTINUE;
}

/* 0x007FF590: FelonyChase_UpdateArea boundary & timer-pause transitions */
dsf_FelonyChaseResult dsf_felony_chase_area_step(
    dsf_FelonyChaseState *s,
    float player_dist_sq,
    int32_t requested_zap_level,
    int32_t zap_level_four,
    bool player_in_any_chaser,
    uint32_t *out_events
) {
    uint32_t ev = 0u;
    if (!s || s->is_mission_or_custom != 0) {
        if (out_events) *out_events = ev;
        return DSF_CHASE_CONTINUE;
    }

    if (requested_zap_level < zap_level_four &&
        player_dist_sq > s->leaving_area_warning_dist_sq &&
        s->prev_player_dist_sq <= s->leaving_area_warning_dist_sq)
    {
        ev |= DSF_CHASE_EVT_LEAVING_AREA_WARNING;
    }

    bool outside = (!player_in_any_chaser) &&
                   (requested_zap_level >= zap_level_four ||
                    player_dist_sq > s->chase_area_radius_sq);

    if (outside) {
        if (dsf_felony_timer_is_full(&s->leaving_area_timer)) {
            s->leaving_area_timer.is_paused = 0u;
            ev |= DSF_CHASE_EVT_LEAVING_AREA_STARTED;
            if (!dsf_felony_timer_is_full(&s->escape_timer)) {
                s->escape_timer.is_paused = 1u;
                ev |= DSF_CHASE_EVT_ESCAPING_STOPPED;
            }
        }
        dsf_felony_timer_tick(&s->leaving_area_timer);
        if (s->leaving_area_timer.has_expired != 0u) {
            if (out_events) *out_events = ev;
            return DSF_CHASE_END_LEFT_CHASE_AREA;
        }
    } else {
        if (!dsf_felony_timer_is_full(&s->leaving_area_timer)) {
            ev |= DSF_CHASE_EVT_LEAVING_AREA_STOPPED;
            if (!dsf_felony_timer_is_full(&s->escape_timer)) {
                s->escape_timer.is_paused = 0u;
                ev |= DSF_CHASE_EVT_ESCAPING_STARTED;
            }
        }
        dsf_felony_timer_reset_paused(&s->leaving_area_timer);
    }

    s->prev_player_dist_sq = player_dist_sq;
    if (out_events) *out_events = ev;
    return DSF_CHASE_CONTINUE;
}
