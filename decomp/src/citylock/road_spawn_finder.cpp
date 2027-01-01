#include "common/PerformanceCounter.h"
#include "citylock/CityLockBarriers.h"

// FUNCTION: DRIVER 0x007F97C0 SIZE 0x41
void __cdecl LaneIntervalSort_MakeHeap(
    LaneIntervalEventHeapIter first,
    LaneIntervalEventHeapIter last) {
    ptrdiff_t bottom = last - first;
    for (ptrdiff_t hole = bottom / 2; hole > 0; ) {
        --hole;
        LaneIntervalSort_AdjustHeap(first, hole, bottom, *(first + hole));
    }
}

// FUNCTION: DRIVER 0x00800170
void FelonyChase::ActivateChaserAI(FelonyChaseChaser *chaser) {
    chaser->m_aiActive = 1;
    CreateChaserAI(chaser);
}

// FUNCTION: DRIVER 0x007F7810
RoadSpawnFinder::RoadSpawnFinder()
    : m_laneCount(0) {
    LargeInteger pc;
    QueryPerformanceCounter(&pc.Ticks);
    m_rng.Seed(pc.LowPart);
}

// FUNCTION: DRIVER 0x007F9030
bool RoadSpawnFinder::FindSpawnTransform(float vehicleLen, float vehicleSpeed, int32_t searchDir, Mat44f *outMatrix) {
    switch (searchDir) {
    case 1:
        return ClaimForwardSlot(vehicleLen, vehicleSpeed, outMatrix);
    case 2:
        return ClaimBackwardSlot(vehicleLen, vehicleSpeed, outMatrix);
    default:
        return false;
    }
}
