#include "world/ShiftTerrainManager.h"

// FUNCTION: DRIVER 0x005A2930
void __cdecl ShiftGridJob_ReleaseIfBusy(ShiftGridJob *job) {
    if (!job->IsAvailable()) job->Release(1);
}

// FUNCTION: DRIVER 0x005A3320
void ShiftTerrainManager::BeginShutdown() {
    m_shutdownRequested = true;
    if (m_resourceMap)
        ForEachGridJob(ShiftGridJob_ReleaseIfBusy);
}
