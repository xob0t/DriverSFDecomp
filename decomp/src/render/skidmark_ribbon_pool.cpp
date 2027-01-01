#include "render/SkidmarkRibbon.h"

// FUNCTION: DRIVER 0x0052FD70
void SkidmarkManager::RebuildAllGpuMeshes() {
    for (int32_t i = 0; i < 64; ++i) {
        ribbons[i].RebuildGpuMesh();
    }
}

// FUNCTION: DRIVER 0x0052FDA0
void SkidmarkManager::ResetAllRibbons() {
    for (int32_t i = 0; i < 64; ++i) {
        ribbons[i].Reset();
    }
}

// FUNCTION: DRIVER 0x00532480
bool SkidmarkRibbon::ReleaseGpuMeshIfPending() {
    if (pending_mesh_release) {
        return ReleaseGpuMesh();
    }
    return false;
}

// FUNCTION: DRIVER 0x00530770
void SkidmarkManager::FlushWheelRange(int32_t minEmitterId, int32_t maxEmitterId) {
    SkidmarkRibbon *cur = active_list_head;
    while (cur != 0) {
        if (minEmitterId <= cur->wheel_emitter_id && cur->wheel_emitter_id <= maxEmitterId) {
            SkidmarkRibbon *next = cur->list_next;
            cur->AppendFadeOutEndcap();
            MoveRibbonActiveToFading(&cur);
            cur = next;
        } else {
            cur = cur->list_next;
        }
    }
}
