#ifndef DSF_WORLD_SHIFT_TERRAIN_MANAGER_H
#define DSF_WORLD_SHIFT_TERRAIN_MANAGER_H
#include "world/SpoolCentrePos.h"
#include "world/StreamingJobs.h"
struct ShiftGridResourceMap;
struct ShiftTerrainGridConfig;
struct ShiftGridJobVector {
    ShiftGridJob *data;
    int32_t capacity;
    int32_t count;
};

DSF_LAYOUT_ASSERT(sizeof(ShiftGridJobVector) == 12, ShiftGridJobVector_size);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridJobVector, data) == 0, ShiftGridJobVector_data);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridJobVector, capacity) == 4, ShiftGridJobVector_capacity);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridJobVector, count) == 8, ShiftGridJobVector_count);

struct ShiftTerrainManager {
    uint8_t m_pad00000[0x165C0];
    SpoolCentrePos *m_spoolCentres[2];
    int32_t m_spoolCentreCount;
    SpoolCentrePos *m_primarySpoolCentre;
    ShiftGridResourceMap *m_resourceMap;
    uint8_t m_pad165D4[0x14];
    ShiftGridJob low_detail_job;
    ShiftGridJobVector detailed_jobs;
    ShiftTerrainGridConfig *m_gridConfig;
    uint8_t m_pad16608[0x16];
    bool8_t m_shutdownRequested;
    void AddSpoolCentre(SpoolCentrePos *centre, bool isPrimary);
    void ForEachGridJob(void (__cdecl *visit)(ShiftGridJob *));
    void BeginShutdown();
};
DSF_LAYOUT_ASSERT(offsetof(ShiftTerrainManager, m_spoolCentres) == 0x165C0, ShiftTerrainManager_centres);
DSF_LAYOUT_ASSERT(offsetof(ShiftTerrainManager, m_spoolCentreCount) == 0x165C8, ShiftTerrainManager_count);
DSF_LAYOUT_ASSERT(offsetof(ShiftTerrainManager, m_primarySpoolCentre) == 0x165CC, ShiftTerrainManager_primary);
DSF_LAYOUT_ASSERT(offsetof(ShiftTerrainManager, m_resourceMap) == 0x165D0, ShiftTerrainManager_resourceMap);
DSF_LAYOUT_ASSERT(offsetof(ShiftTerrainManager, low_detail_job) == 0x165E8, ShiftTerrainManager_lowDetail);
DSF_LAYOUT_ASSERT(offsetof(ShiftTerrainManager, detailed_jobs) == 0x165F8, ShiftTerrainManager_jobs);
DSF_LAYOUT_ASSERT(offsetof(ShiftTerrainManager, m_gridConfig) == 0x16604, ShiftTerrainManager_gridConfig);
DSF_LAYOUT_ASSERT(offsetof(ShiftTerrainManager, m_shutdownRequested) == 0x1661E, ShiftTerrainManager_shutdownRequested);
#endif
