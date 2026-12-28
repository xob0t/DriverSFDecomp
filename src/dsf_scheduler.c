#include "dsf_reconstructions.h"

#include <stddef.h>

/* =========================================================================
 * Band 1: 64-bit QPC FrameScheduler (0x0085D7A0 / 0x0085D820 / 0x0085D9B0)
 *         SimTimeController (0x0079DAA0..0x0079DAE0 / 0x0053A740 / 0x0053A7E0)
 *         Camera Near-Plane & Behaviour Helpers (0x005AA4C0..0x005AB930)
 * ========================================================================= */

void dsf_sched_init(dsf_c11_FrameScheduler *sched, double qpc_freq_hz) {
    if (!sched) {
        return;
    }
    sched->sentinel.next = &sched->sentinel;
    sched->sentinel.prev = &sched->sentinel;
    sched->sentinel.remaining_ticks = 0;
    sched->sentinel.period_ticks = 0;
    sched->sentinel.is_paused = true;
    sched->sentinel.base_rate_hz = 0.0f;
    sched->sentinel.speed_scale = 1.0f;
    sched->sentinel.on_tick = NULL;
    sched->sentinel.on_advance = NULL;
    sched->sentinel.user = NULL;
    sched->qpc_freq_float = (float)qpc_freq_hz;
}

void dsf_sched_unregister_task(dsf_c11_ScheduledTask *task) {
    if (!task) {
        return;
    }
    if (task->next && task->prev) {
        task->prev->next = task->next;
        task->next->prev = task->prev;
    }
    task->next = task;
    task->prev = task;
}

/* Mirrors FrameScheduler_RegisterTask (0x0085D7A0; Audit C1-04: preserve speed_scale, guard sentinel & qpf) */
void dsf_sched_register_task(
    dsf_c11_FrameScheduler *sched,
    dsf_c11_ScheduledTask *task,
    float rate_hz
) {
    if (!sched || !task || task == &sched->sentinel || rate_hz <= 0.0f || sched->qpc_freq_float <= 0.0f) {
        return;
    }
    if (task->next && task->prev && task->next != task) {
        dsf_sched_unregister_task(task);
    }
    task->is_paused = false;
    int64_t period = (int64_t)(sched->qpc_freq_float / rate_hz);
    if (period <= 0) {
        period = 1;
    }
    task->remaining_ticks = period;
    task->period_ticks = period;
    task->base_rate_hz = rate_hz;

    /* Insert before sentinel (tail append) */
    dsf_c11_ScheduledTask *tail = sched->sentinel.prev;
    task->next = &sched->sentinel;
    task->prev = tail;
    tail->next = task;
    sched->sentinel.prev = task;
}

void dsf_sched_pause_task(dsf_c11_ScheduledTask *task, bool paused) {
    if (!task) {
        return;
    }
    task->is_paused = paused;
}

/* Mirrors ScheduledTask_SetFrequency (0x0053A7E0; Audit C1-05: guard qpf <= 0 and new_period <= 0) */
void dsf_sched_set_task_frequency(
    const dsf_c11_FrameScheduler *sched,
    dsf_c11_ScheduledTask *task,
    float hz
) {
    if (!sched || !task || sched->qpc_freq_float <= 0.0f) {
        return;
    }
    if (hz == 0.0f || hz < 0.0f) {
        task->is_paused = true;
        return;
    }
    task->is_paused = false;
    float qpf = sched->qpc_freq_float;
    int64_t new_period = (int64_t)((1.0f / hz) * qpf);
    if (new_period <= 0) {
        new_period = 1;
    }
    if (task->period_ticks > 0) {
        float rem_ratio = ((float)task->remaining_ticks / qpf) / ((float)task->period_ticks / qpf);
        task->remaining_ticks = (int64_t)(rem_ratio * ((float)new_period / qpf) * qpf);
    } else {
        task->remaining_ticks = new_period;
    }
    task->period_ticks = new_period;
}

/* Mirrors ScheduledTask_GetInterpAlpha (0x0053A740 -> Engine+0x7C + 0x04) */
float dsf_sched_task_interp_alpha(
    const dsf_c11_FrameScheduler *sched,
    const dsf_c11_ScheduledTask *task
) {
    if (!sched || !task || task->period_ticks <= 0 || sched->qpc_freq_float <= 0.0f) {
        return 0.0f;
    }
    float qpf = sched->qpc_freq_float;
    return 1.0f - (((float)task->remaining_ticks / qpf) / ((float)task->period_ticks / qpf));
}

static void sched_advance_all(dsf_c11_FrameScheduler *sched, int64_t step_ticks) {
    for (dsf_c11_ScheduledTask *t = sched->sentinel.next; t != &sched->sentinel; t = t->next) {
        if (!t->is_paused) {
            t->remaining_ticks -= step_ticks;
            if (t->on_advance) {
                t->on_advance(t, step_ticks, t->user);
            }
        }
    }
}

/* Mirrors FrameScheduler_DispatchTasks (0x0085D820) */
int64_t dsf_sched_dispatch_tasks(dsf_c11_FrameScheduler *sched, int64_t budget_ticks) {
    if (!sched) {
        return 0;
    }
    int64_t next_wait = (int64_t)sched->qpc_freq_float; /* 1.0s cap */
    if (sched->sentinel.next == &sched->sentinel) {
        return next_wait;
    }

    for (uint32_t guard = 0; guard < 100000u; ++guard) {
        dsf_c11_ScheduledTask *min_task = sched->sentinel.next;
        for (dsf_c11_ScheduledTask *t = min_task->next; t != &sched->sentinel; t = t->next) {
            if (!t->is_paused && (min_task->is_paused || t->remaining_ticks < min_task->remaining_ticks)) {
                min_task = t;
            }
        }
        bool will_fire = (!min_task->is_paused) && (budget_ticks >= min_task->remaining_ticks);
        int64_t step = will_fire ? min_task->remaining_ticks : budget_ticks;
        sched_advance_all(sched, step);

        if (!will_fire) {
            /* Audit C1-03: mirror native 0x0085D820 clamp against min_task->remaining_ticks */
            if (min_task != &sched->sentinel && min_task->remaining_ticks < next_wait) {
                return min_task->remaining_ticks;
            }
            return next_wait;
        }
        budget_ticks -= step;
        min_task->remaining_ticks = min_task->period_ticks;
        if (min_task->on_tick) {
            min_task->on_tick(min_task, min_task->user);
        }
    }
    return next_wait;
}

/* Mirrors SimTimeController (0x0079DAA0 / 0x0079DAB0 / 0x0079DAE0 / 0x00797520) */
void dsf_sim_time_init(
    dsf_c11_SimTimeController *ctrl,
    dsf_c11_FrameScheduler *sched,
    dsf_c11_ScheduledTask *sim_task,
    float base_hz
) {
    if (!ctrl) {
        return;
    }
    ctrl->sim_speed = 1.0f;
    ctrl->base_rate_scale = 1.0f;
    ctrl->pause_refcount = 0u;
    ctrl->scheduler = sched;
    ctrl->sim_task = sim_task;
    ctrl->on_pause_event = NULL;
    ctrl->user = NULL;
    if (sim_task) {
        sim_task->base_rate_hz = base_hz;
        sim_task->speed_scale = 1.0f;
    }
}

float dsf_sim_time_get_speed(const dsf_c11_SimTimeController *ctrl) {
    return ctrl ? ctrl->sim_speed : 1.0f;
}

float dsf_sim_time_effective_rate(const dsf_c11_SimTimeController *ctrl) {
    if (!ctrl || ctrl->pause_refcount > 0u) {
        return 0.0f;
    }
    return ctrl->base_rate_scale * ctrl->sim_speed;
}

static void sim_time_apply_rate(dsf_c11_SimTimeController *ctrl) {
    if (!ctrl || !ctrl->scheduler || !ctrl->sim_task) {
        return;
    }
    float rate = dsf_sim_time_effective_rate(ctrl);
    float effective_hz = ctrl->sim_task->base_rate_hz * rate;
    bool was_paused = ctrl->sim_task->is_paused;
    /* Audit C1-05: check effective_hz so base_rate_hz==0 does not falsely emit resume event 16 */
    if (!was_paused && effective_hz <= 0.0f && ctrl->on_pause_event) {
        ctrl->on_pause_event(15u, ctrl->user); /* Engine+0x30 event 15 = sim pause */
    } else if (was_paused && effective_hz > 0.0f && ctrl->on_pause_event) {
        ctrl->on_pause_event(16u, ctrl->user); /* Engine+0x30 event 16 = sim resume */
    }
    ctrl->sim_task->speed_scale = rate;
    dsf_sched_set_task_frequency(ctrl->scheduler, ctrl->sim_task, effective_hz);
}

void dsf_sim_time_set_speed(dsf_c11_SimTimeController *ctrl, float speed) {
    if (!ctrl) {
        return;
    }
    ctrl->sim_speed = speed;
    sim_time_apply_rate(ctrl);
}

void dsf_sim_time_set_base_scale(dsf_c11_SimTimeController *ctrl, float scale) {
    if (!ctrl) {
        return;
    }
    ctrl->base_rate_scale = scale;
    sim_time_apply_rate(ctrl);
}

void dsf_sim_time_push_pause(dsf_c11_SimTimeController *ctrl) {
    if (!ctrl) {
        return;
    }
    ctrl->pause_refcount++;
    sim_time_apply_rate(ctrl);
}

void dsf_sim_time_pop_pause(dsf_c11_SimTimeController *ctrl) {
    if (!ctrl || ctrl->pause_refcount == 0u) {
        return;
    }
    ctrl->pause_refcount--;
    sim_time_apply_rate(ctrl);
}

/* Band 1B/1C + Audit C1-02: Camera FOV-scaled near plane (0x005AB730 / 0x005AB930):
 * Native divides 56.0f by *(float*)(cam + 0x1E0) which is fov_radians (e.g. 1.308f rad). */
float dsf_camera_effective_near_z(const dsf_Camera *cam, float fov_radians) {
    if (!cam) {
        return 0.02f;
    }
    if (cam->fov_scale_near_z != 0u && fov_radians > 0.0f) {
        return (56.0f / fov_radians) * cam->near_z;
    }
    return cam->near_z;
}

float dsf_camera_behaviour_default_near_z(dsf_CameraBehaviourType behaviour) {
    switch (behaviour) {
        case DSF_CAM_BEHAV_VEHICLE_CHASE:
        case DSF_CAM_BEHAV_VEHICLE_CHASE_TGT:
            return 0.02f;
        case DSF_CAM_BEHAV_VEHICLE_BUMPER:
            return 0.014f;
        case DSF_CAM_BEHAV_DRIVER_EYE:
        case DSF_CAM_BEHAV_DRIVER_EYE_TGT:
            return 0.0035f;
        case DSF_CAM_BEHAV_BONNET:
            return 0.0026f;
        default:
            return 0.02f;
    }
}
