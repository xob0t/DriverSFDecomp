#ifndef DSF_MINIMAP_ROAD_TILE_GRID_H
#define DSF_MINIMAP_ROAD_TILE_GRID_H
#include "common/dsf_base.h"

class UidTable {
public:
    uint64_t m_entries[1];

    int32_t Insert(uint64_t uid);
};

extern UidTable g_UidTable;

class MinimapRoadTile {
public:
    uint8_t  m_pad_08[0x08]; // +0x08 .. +0x10 (4B pad after vptr due to 8B align)
    uint64_t m_meshUids[2];  // +0x10 .. +0x20 (total 0x20)

    virtual ~MinimapRoadTile() {
        ReleaseMeshes();
    }

    __declspec(noinline) void ReleaseMeshes();
    void *ScalarDeletingDtor(uint8_t flags);
};

struct MinimapRoadTileList {
    uint8_t  m_storage[1024 * 0x20]; // +0x0000 .. +0x8000
    uint32_t m_count;                // +0x8000

    MinimapRoadTile *Data() {
        return reinterpret_cast<MinimapRoadTile *>(m_storage);
    }

    MinimapRoadTileList() : m_count(0) {}
    __forceinline ~MinimapRoadTileList() {
        MinimapRoadTile *it = Data();
        MinimapRoadTile *end = it + m_count;
        while (it != end) {
            (it++)->~MinimapRoadTile();
        }
    }

    __declspec(noinline) void Clear();
};

struct TileUidHandle {
    int32_t m_index;

    void Set(uint64_t uid) {
        m_index = g_UidTable.Insert(uid);
    }

    uint64_t Get() const {
        return g_UidTable.m_entries[m_index];
    }
};

class MinimapRoadTileGrid {
public:
    enum { kGridSide = 29 };

    uint32_t            m_pad_04;                // +0x0004
    MinimapRoadTileList m_tiles;                 // +0x0008 .. +0x800C
    uint32_t            m_pad_800C;              // +0x800C
    TileUidHandle       m_tileUidIndices[kGridSide * kGridSide]; // +0x8010 .. +0x8D34
    uint32_t            m_pad_8D34;              // +0x8D34

    MinimapRoadTileGrid();
    virtual ~MinimapRoadTileGrid();

    void RenderVisibleTiles(void *renderCtx, uint32_t flags, float rangeX, float rangeZ,
                            Vec4f camPos, uint32_t roadParam, float param10);
    __declspec(noinline) void Reset();
    void LoadTileHashes(void *trafficTable, float width, bool flag1, uint32_t colour,
                        bool flag2, uint32_t outlineColour, float outlineWidth);
};

DSF_LAYOUT_ASSERT(sizeof(MinimapRoadTile) == 0x20, road_tile_size);
DSF_LAYOUT_ASSERT(offsetof(MinimapRoadTile, m_meshUids) == 0x10, road_tile_mesh_uids);
DSF_LAYOUT_ASSERT(sizeof(MinimapRoadTileList) == 0x8004, road_tile_list_size);
DSF_LAYOUT_ASSERT(offsetof(MinimapRoadTileList, m_count) == 0x8000, road_tile_list_count);
DSF_LAYOUT_ASSERT(sizeof(TileUidHandle) == 4, road_tile_uid_handle_size);
DSF_LAYOUT_ASSERT(offsetof(MinimapRoadTileGrid, m_tiles) == 0x08, road_tile_grid_tiles);
DSF_LAYOUT_ASSERT(offsetof(MinimapRoadTileGrid, m_tileUidIndices) == 0x8010, road_tile_grid_uid_indices);
DSF_LAYOUT_ASSERT(sizeof(MinimapRoadTileGrid) == 0x8D38, road_tile_grid_size);
#endif
