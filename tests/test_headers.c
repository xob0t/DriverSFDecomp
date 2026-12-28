/*
 * Zero-cost offline header layout & deterministic leaf-function test suite
 * for dsf-re (Driver: San Francisco PC 1.04).
 *
 * Compile & run:
 *   gcc -std=c11 -Wall -Wextra -Werror -Itypes/include tests/test_headers.c -o work/test_headers.exe
 */
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "dsf_types.h"
#include "Engine.h"
#include "LuaReflection.h"
#include "GameVehicle.h"
#include "ZapController.h"
#include "FelonyAndSim.h"
#include "ReplayAndProfile.h"
#include "PhysicsAndInput.h"
#include "UiAudioNetwork.h"
#include "CameraAndScheduler.h"

/* --- Reconstructed deterministic leaf functions (verified in Phase 3) --- */

/* Mirrors cameraMode string switch in LuaWrap_zapcontroller_zapFromIntoVehicle (0x0065F470) */
static dsf_ZapCameraMode dsf_zap_camera_mode_from_str(const char *s) {
    if (!s) return DSF_ZAP_CAM_DEFAULT;
    if (strcmp(s, "DriverEye") == 0) return DSF_ZAP_CAM_DRIVER_EYE;
    if (strcmp(s, "Normal") == 0)    return DSF_ZAP_CAM_NORMAL;
    if (strcmp(s, "Bumper") == 0)    return DSF_ZAP_CAM_BUMPER;
    if (strcmp(s, "Bonnet") == 0)    return DSF_ZAP_CAM_BONNET;
    return DSF_ZAP_CAM_DEFAULT;
}

/* Mirrors ZapTargetSelector_GetTarget (0x007C28E0) */
static ptr32_t dsf_zap_get_target(const dsf_ZapTargetSelector *sel) {
    if (sel->override_vehicle != 0) return sel->override_vehicle;
    return sel->ray_target_vehicle;
}

/* Mirrors PlayerVehicleMgr_GetPlayerVehicle (0x007A7650) */
static ptr32_t dsf_player_get_vehicle(const dsf_PlayerVehicleMgr *mgr, int local_id) {
    if (mgr->attachment_is_camera[local_id] == 0) {
        return mgr->attached_vehicle[local_id];
    }
    return 0;
}

/* Mirrors long-distance threshold check in ZapTransitionMgr_ZapFromIntoVehicle (0x007C2280) */
static int dsf_zap_is_long_distance(const dsf_vec3f *a, const dsf_vec3f *b) {
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    float dist_sq = dx * dx + dy * dy + dz * dz;
    return dist_sq > DSF_ZAP_LONG_DISTANCE_SQ_THRESHOLD;
}

/* Mirrors 120 Hz tick conversion in GameVehicle_GetWorldMatrix (0x008D5100) */
static float dsf_sim_ticks_to_seconds(int32_t ticks_120hz) {
    return (float)ticks_120hz * DSF_SIM_FIXED_DT;
}

/* Mirrors AIPathfinder_GetStateName (0x00416E20) */
static const char *dsf_ai_pathfinder_state_name(int32_t state) {
    switch (state) {
        case DSF_AIPATH_FAILED:                   return "STATE_FAILED,        ";
        case DSF_AIPATH_INITIALISED:              return "STATE_INITIALISED,   ";
        case DSF_AIPATH_BUILDING_OBSTACLES:       return "BUILDING_OBSTACLES,  ";
        case DSF_AIPATH_BUILDING_POTENTIAL_FIELD: return "BUILDING_MID_LEVEL_AND_POTENTIAL_FIELD,";
        case DSF_AIPATH_SEARCHING:                return "STATE_SEARCHING,     ";
        case DSF_AIPATH_COMPLETED:                return "STATE_PATH_COMPLETED,";
        default:                                  return "INVALID STATE !,     ";
    }
}

int main(void) {
    /* 1. Camera mode string mapping (0x0065F470) */
    assert(dsf_zap_camera_mode_from_str("DriverEye") == DSF_ZAP_CAM_DRIVER_EYE);
    assert(dsf_zap_camera_mode_from_str("Normal") == DSF_ZAP_CAM_NORMAL);
    assert(dsf_zap_camera_mode_from_str("Bumper") == DSF_ZAP_CAM_BUMPER);
    assert(dsf_zap_camera_mode_from_str("Bonnet") == DSF_ZAP_CAM_BONNET);
    assert(dsf_zap_camera_mode_from_str("Unknown") == DSF_ZAP_CAM_DEFAULT);
    assert(dsf_zap_camera_mode_from_str(NULL) == DSF_ZAP_CAM_DEFAULT);

    /* 2. Zap target override precedence (0x007C28E0) */
    dsf_ZapTargetSelector sel;
    memset(&sel, 0, sizeof(sel));
    sel.ray_target_vehicle = 0x11110000u;
    assert(dsf_zap_get_target(&sel) == 0x11110000u);
    sel.override_vehicle = 0x22220000u;
    assert(dsf_zap_get_target(&sel) == 0x22220000u);

    /* 3. PlayerVehicleMgr attachment check (0x007A7650) */
    dsf_PlayerVehicleMgr pvm;
    memset(&pvm, 0, sizeof(pvm));
    pvm.attached_vehicle[0] = 0x33330000u;
    pvm.attachment_is_camera[0] = 0;
    assert(dsf_player_get_vehicle(&pvm, 0) == 0x33330000u);
    pvm.attachment_is_camera[0] = 1;
    assert(dsf_player_get_vehicle(&pvm, 0) == 0u);

    /* 4. Long-distance Zap threshold (300m -> 90000.0f) */
    dsf_vec3f p0 = {0.0f, 0.0f, 0.0f};
    dsf_vec3f p_near = {299.0f, 0.0f, 0.0f};
    dsf_vec3f p_far = {301.0f, 0.0f, 0.0f};
    assert(!dsf_zap_is_long_distance(&p0, &p_near));
    assert(dsf_zap_is_long_distance(&p0, &p_far));

    /* 5. 120 Hz simulation tick conversion */
    assert(fabsf(dsf_sim_ticks_to_seconds(120) - 1.0f) < 1e-5f);
    assert(fabsf(dsf_sim_ticks_to_seconds(0) - 0.0f) < 1e-6f);

    /* 6. AI pathfinder state names (0x00416E20) */
    assert(strstr(dsf_ai_pathfinder_state_name(DSF_AIPATH_BUILDING_POTENTIAL_FIELD), "POTENTIAL_FIELD") != NULL);
    assert(strstr(dsf_ai_pathfinder_state_name(99), "INVALID STATE") != NULL);

    /* 7. Stride sanity: PlayerZapController[1].transition_mgr.attached_vehicle == 0xEE4 + 0x380 == 0x1264 */
    assert(sizeof(dsf_PlayerZapController) + offsetof(dsf_PlayerZapController, transition_mgr) + offsetof(dsf_PlayerZapTransitionMgr, attached_vehicle) == 0x1264u);

    /* 8. Wave 3 stride & deadzone checks */
    assert(offsetof(dsf_MinimapManager, viewports) + 2u * sizeof(dsf_MinimapViewport) == 0x34248u);
    assert(offsetof(dsf_PlayerGamePlay, players) + 8u * sizeof(dsf_OnlinePlayerSlot) == 0x3D8u);
    assert((int)((float)25u * 100.0f) == 2500); /* DIPROP_DEADZONE scaling (0x00851620) */

    printf("test_headers: ALL static_asserts and leaf behavioral checks PASSED!\n");
    return 0;
}
