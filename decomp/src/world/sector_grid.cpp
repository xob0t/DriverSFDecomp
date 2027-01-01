#include "world/WorldSmallLeaves.h"

int32_t g_ShiftGridActiveJobCount; // 0x012249A8

// FUNCTION: DRIVER 0x005998A0 SIZE 0x5C
bool ShiftGridTask::PollReleaseNoRemove() {
    switch (state) {
    case 0:
    case 1:
        return true;
    case 2:
    case 3:
        if (static_cast<IShiftGridModel *>(model)->IsReady()) {
            if (pending_release != 0) {
                static_cast<IShiftGridModel *>(model)->Release();
                pending_release = 0;
                state = 3;
                return false;
            }
            state = 1;
            return true;
        }
        return false;
    default:
        return false;
    }
}

// FUNCTION: DRIVER 0x00599AB0
bool ShiftGridJob::IsAvailable() {
    if (is_releasing != 0) {
        if (task->PollRelease()) {
            is_releasing = 0;
        }
        return is_releasing == 0;
    }
    return assigned_cell == 0;
}

// FUNCTION: DRIVER 0x00599F70
ShiftGridResourceMap::ShiftGridResourceMap()
    : m_grilPairs(0),
      m_gilhCountPtr(0),
      m_geglBuffer(0),
      m_maxGegrNonrSize(0),
      m_maxGegrMdxnSize(0),
      m_maxGeirNonrSize(0),
      m_maxGeirMdxnSize(0),
      m_taskRegistryCount(0),
      m_activePollQueueCount(0) {
}

// FUNCTION: DRIVER 0x00599B30
void ShiftGridJob::AssignCell(ShiftGridCell *cell) {
    assigned_cell = cell;
    cell->vftable->SetState(cell, 2);
    uint32_t resourceId = cell->vftable->GetResourceId(cell);
    load_failed = !task->Start(resourceId);
    ++g_ShiftGridActiveJobCount;
}

// FUNCTION: DRIVER 0x00599B70
void ShiftGridJob::Release(uint8_t force) {
    if (assigned_cell != 0) {
        ShiftGridCell *cell = static_cast<ShiftGridCell *>(assigned_cell);
        cell->vftable->SetState(cell, 0);
        assigned_cell = 0;
        UpdateCallbackState();
        if (load_failed == 0) {
            task->RequestRelease(force);
        }
        is_releasing = 1;
        --g_ShiftGridActiveJobCount;
    }
}
