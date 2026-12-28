#include "dsf_reconstructions.h"

#include <math.h>
#include <string.h>

/* 0x0065F470: LuaWrap_zapcontroller_zapFromIntoVehicle cameraMode string parser */
dsf_ZapCameraMode dsf_zap_camera_mode_from_str(const char *s) {
    if (!s) {
        return DSF_ZAP_CAM_DEFAULT;
    }
    if (strcmp(s, "DriverEye") == 0) {
        return DSF_ZAP_CAM_DRIVER_EYE;
    }
    if (strcmp(s, "Normal") == 0) {
        return DSF_ZAP_CAM_NORMAL;
    }
    if (strcmp(s, "Bumper") == 0) {
        return DSF_ZAP_CAM_BUMPER;
    }
    if (strcmp(s, "Bonnet") == 0) {
        return DSF_ZAP_CAM_BONNET;
    }
    return DSF_ZAP_CAM_DEFAULT;
}

/* 0x007C28E0: ZapTargetSelector_GetTarget */
ptr32_t dsf_zap_get_target(const dsf_ZapTargetSelector *sel) {
    if (!sel) {
        return 0u;
    }
    if (sel->override_vehicle != 0u) {
        return sel->override_vehicle;
    }
    return sel->ray_target_vehicle;
}

/* 0x007C2280: ZapTransitionMgr_ZapFromIntoVehicle long-distance (> 300m) check */
bool dsf_zap_is_long_distance(const dsf_vec3f *a, const dsf_vec3f *b) {
    if (!a || !b) {
        return false;
    }
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    float dist_sq = dx * dx + dy * dy + dz * dz;
    return dist_sq > DSF_ZAP_LONG_DISTANCE_SQ_THRESHOLD;
}

/* 0x007B1090: ZapShieldZoneMgr_IsPointZappable (3D Euclidean sphere exclusion) */
bool dsf_zap_shield_is_point_zappable(const dsf_ZapShieldZoneMgr *zone, float x, float y, float z) {
    if (!zone || zone->block_zap_enabled == 0u) {
        return true;
    }
    float dx = x - zone->center.x;
    float dy = y - zone->center.y;
    float dz = z - zone->center.z;
    float dist = sqrtf(dx * dx + dz * dz + dy * dy);
    return zone->radius <= dist;
}

/* 0x007B1570 / 0x007B16B0: world marker visual scale (cylindrical XZ, Y=1.0f) */
dsf_vec4f dsf_zap_shield_visual_scale(const dsf_ZapShieldZoneMgr *zone) {
    dsf_vec4f scale = { 0.0f, 1.0f, 0.0f, 1.0f };
    if (zone) {
        scale.x = zone->radius;
        scale.z = zone->radius;
    }
    return scale;
}

/* 0x007BDA60: ZapTimeController::Update (Audit A1-01/02/03 + Audit D0 C3-01/C3-02 exact logic) */
float dsf_zap_time_update_desired_speed(dsf_ZapTimeController *tc, int32_t current_level, int32_t requested_level) {
    if (!tc) {
        return 1.0f;
    }
    /* A1-01: When time control is disabled, return early WITHOUT mutating desired_sim_speed (+0x18)! */
    if (tc->time_control_disabled != 0u) {
        return tc->desired_sim_speed;
    }

    if (current_level != 0 && requested_level == 0) {
        /* Returning to Level 0 immediately resets desired simulation speed to 1.0f */
        tc->desired_sim_speed = 1.0f;
    } else if ((current_level != 0 && requested_level != 0) ||
               (current_level == 0 && (requested_level != 0 || tc->force_slow_mo_at_level0 != 0u))) {
        tc->desired_sim_speed = tc->slow_motion_multiplier;
    } else {
        tc->desired_sim_speed = 1.0f;
    }

    /* Audit C3-02 (LAB_007bdaeb): clear force_apply_speed unconditionally at (0, 0) BEFORE apply check */
    if (current_level == 0 && requested_level == 0) {
        tc->force_apply_speed = 0u;
    }

    /* A1-02 / A1-03: Apply when desired != applied OR force_apply_speed != 0, then unconditionally clear force_apply_speed */
    if (tc->desired_sim_speed != tc->applied_sim_speed || tc->force_apply_speed != 0u) {
        tc->applied_sim_speed = tc->desired_sim_speed;
    }
    tc->force_apply_speed = 0u;

    /* Audit C3-01 (0x007BD9C0(1)): auto-disable time control once settled at (0, 0) without forced slow-mo */
    if (current_level == 0 && requested_level == 0 && tc->force_slow_mo_at_level0 == 0u) {
        tc->time_control_disabled = 1u;
    }
    return tc->desired_sim_speed;
}

/* 0x007D2180: CityLockManager_InsideLockedArea (returns true iff point is permitted) */
bool dsf_city_lock_is_point_permitted(const dsf_CityLockManager *clm) {
    if (!clm) {
        return true;
    }
    if (clm->city_lock_enabled != 0u && clm->boundary_active != 0u) {
        return clm->boundary_distance > 0.0f;
    }
    return true;
}

/* 0x007C2140: PlayerZapTransition_Dispatch task class selector (Audit A1-04 exact single-operand branch order!) */
dsf_ZapTransitionTaskClassId dsf_zap_select_transition_task_class(int32_t from_level, int32_t to_level) {
    if (to_level == 0) {
        return DSF_ZAP_TASK_ENTER_LEVEL0;  /* 0xC2 checked first */
    }
    if (from_level == 0) {
        return DSF_ZAP_TASK_LEAVE_LEVEL0;  /* 0xBF */
    }
    if (to_level == 5) {
        return DSF_ZAP_TASK_ENTER_LEVEL5;  /* 0xC0 */
    }
    if (from_level == 5) {
        return DSF_ZAP_TASK_LEAVE_LEVEL5;  /* 0xC1 */
    }
    return DSF_ZAP_TASK_STANDARD;          /* 0xBE */
}

/* Band 3C (0x007C67D0 Tick, C3-08): EnterLevel5 2.0s quadratic ease-out: 1 - (1 - t/2)^2 */
float dsf_zap_curve_enter_level5(float elapsed_sec) {
    if (elapsed_sec <= 0.0f) {
        return 0.0f;
    }
    if (elapsed_sec >= DSF_ZAP_ENTER_L5_DURATION_SEC) {
        return 1.0f;
    }
    float u = 1.0f - (elapsed_sec / DSF_ZAP_ENTER_L5_DURATION_SEC);
    return 1.0f - u * u;
}

/* Band 3C (0x007C5A80 Tick, C3-08): LeaveLevel5 2.5s quadratic ease-in: (t/2.5)^2 */
float dsf_zap_curve_leave_level5(float elapsed_sec) {
    if (elapsed_sec <= 0.0f) {
        return 0.0f;
    }
    if (elapsed_sec >= DSF_ZAP_LEAVE_L5_DURATION_SEC) {
        return 1.0f;
    }
    float u = elapsed_sec / DSF_ZAP_LEAVE_L5_DURATION_SEC;
    return u * u;
}

/* Band 3C (0x007C5410 called by 0x007C5580, C3-08): LeaveLevel0 t^8 ease-in */
float dsf_zap_curve_leave_level0(float norm_t) {
    if (norm_t <= 0.0f) {
        return 0.0f;
    }
    if (norm_t >= 1.0f) {
        return 1.0f;
    }
    float t2 = norm_t * norm_t;
    float t4 = t2 * t2;
    return t4 * t4;
}

/* Band 3C (0x007C84E0): Spool streaming cell distance classifier (<= S^2 local, >= 5*S^2 non-resident) */
dsf_ZapSpoolRangeClass dsf_zap_classify_spool_distance(float dist_sq, float cell_size) {
    float s2 = cell_size * cell_size;
    if (dist_sq <= s2) {
        return DSF_ZAP_SPOOL_LOCAL;
    }
    if (dist_sq >= 5.0f * s2) {
        return DSF_ZAP_SPOOL_NON_RESIDENT;
    }
    return DSF_ZAP_SPOOL_RAYMARCH;
}
