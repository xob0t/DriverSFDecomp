#include "vehicle/Vehicle1Hop.h"
#include "common/PerformanceCounter.h"
#include <new>

// FUNCTION: DRIVER 0x008019C0
FelonyVehicleSpawnManager::FelonyVehicleSpawnManager() {
    m_entries.m_count = 0;
    LargeInteger pc;
    QueryPerformanceCounter(&pc.Ticks);
    m_rng.Seed(pc.LowPart);
}

// FUNCTION: DRIVER 0x00802860
FelonyVehicleSpawnManager * __cdecl FelonyVehicleSpawnMgr_AllocAndConstruct() {
    return new FelonyVehicleSpawnManager();
}
