#include "render/TerrainMarker.h"

// FUNCTION: DRIVER 0x0052B750
void TerrainMarkerManager::RebuildAllMeshes() {
    for (int32_t i = 0; i < 12; ++i) {
        m_slots[i].RebuildMeshFromGrid();
    }
}

// FUNCTION: DRIVER 0x0052B860
void TerrainMarkerManager::Tick120Hz() {
    for (int32_t i = 0; i < 12; ++i) {
        m_slots[i].TickRaycastAndRebuild();
    }
}
