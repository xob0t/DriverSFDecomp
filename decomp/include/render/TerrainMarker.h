#ifndef DSF_TERRAIN_MARKER_H
#define DSF_TERRAIN_MARKER_H
#include "common/dsf_base.h"
struct TerrainMarkerSlot {
    Vec4f    m_gridPoints[256];   // +0x0000 .. +0x0FFF
    Vec4f    m_aabbMin;           // +0x1000
    Vec4f    m_aabbMax;           // +0x1010
    Vec4f    m_centerPos;         // +0x1020
    Vec4f    m_colorRgba;         // +0x1030
    uint64_t m_renderMeshHandle;  // +0x1040
    int32_t  m_worldMarkerId;     // +0x1048
    int32_t  m_raycastCursor;     // +0x104C
    float    m_minY;              // +0x1050
    float    m_maxY;              // +0x1054
    float    m_sizeX;             // +0x1058
    float    m_sizeZ;             // +0x105C
    bool8_t  m_spawnWorldMarker;  // +0x1060
    uint8_t  m_pad_1061[7];       // +0x1061 .. +0x1067

    void Configure(const Vec4f *, const Vec4f *, float, float, bool8_t);
    void RebuildMeshFromGrid();
    void TickRaycastAndRebuild();
};

DSF_LAYOUT_ASSERT(offsetof(TerrainMarkerSlot, m_renderMeshHandle) == 0x1040, TMS_meshHandle);
DSF_LAYOUT_ASSERT(offsetof(TerrainMarkerSlot, m_spawnWorldMarker) == 0x1060, TMS_spawnWorldMarker);
DSF_LAYOUT_ASSERT(sizeof(TerrainMarkerSlot) == 0x1068, TerrainMarkerSlot_size);

class TerrainMarkerManager {
public:
    void **vftable;
    uint8_t m_pad_04[0xC];
    TerrainMarkerSlot m_slots[12];     // +0x0010 .. +0xC4EF
    int32_t           m_markerIds[12]; // +0xC4F0 .. +0xC51F

    void RebuildAllMeshes();
    void Tick120Hz();
};

DSF_LAYOUT_ASSERT(offsetof(TerrainMarkerManager, m_slots) == 0x10, TMM_slots);
DSF_LAYOUT_ASSERT(offsetof(TerrainMarkerManager, m_markerIds) == 0xC4F0, TMM_markerIds);


#endif
