#ifndef DSF_WORLD_SHIFT_TERRAIN_MANAGER_H
#define DSF_WORLD_SHIFT_TERRAIN_MANAGER_H
#include "world/SpoolCentrePos.h"
struct ShiftTerrainManager {
    uint8_t m_pad00000[0x165C0];
    SpoolCentrePos *m_spoolCentres[2];
    int32_t m_spoolCentreCount;
    SpoolCentrePos *m_primarySpoolCentre;

    void AddSpoolCentre(SpoolCentrePos *centre, bool isPrimary);
};
DSF_LAYOUT_ASSERT(offsetof(ShiftTerrainManager, m_spoolCentres) == 0x165C0, ShiftTerrainManager_centres);
DSF_LAYOUT_ASSERT(offsetof(ShiftTerrainManager, m_spoolCentreCount) == 0x165C8, ShiftTerrainManager_count);
DSF_LAYOUT_ASSERT(offsetof(ShiftTerrainManager, m_primarySpoolCentre) == 0x165CC, ShiftTerrainManager_primary);
DSF_LAYOUT_ASSERT(sizeof(ShiftTerrainManager) == 0x165D0, ShiftTerrainManager_view_size);
#endif
