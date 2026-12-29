#ifndef DSF_WORLD_SHIFT_SCENE_TRACKING_H
#define DSF_WORLD_SHIFT_SCENE_TRACKING_H

#include "dsf_decomp.h"
#include <stddef.h>

struct GrtdTileList {
    void    *m_tiles[19]; // +0x00
    uint32_t m_count;     // +0x4C
};

class ShiftSceneTracking {
public:
    void         *m_vftable;                 // +0x00
    GrtdTileList  m_grtdTiles;               // +0x04
    void         *m_cachedTile;              // +0x54
    void         *m_cachedLeafCell;          // +0x58
    void         *m_cachedPackedPlanePtr;    // +0x5C
    float         m_cachedLeafOriginXZ[2];   // +0x60
    Vec4f         m_cachedUnpackedPlane;     // +0x68

    float ScanGroundHeight(const Vec4f *pos);
    void ValidateRegistryNoOp(const Vec4f *p0, const Vec4f *p1);
    __declspec(noinline) void Destruct();
    ShiftSceneTracking *ScalarDeletingDtor(uint8_t flags);
};

#define SHIFT_SCENE_STATIC_ASSERT(cond, name) typedef char assert_shift_scene_##name[(cond) ? 1 : -1]
SHIFT_SCENE_STATIC_ASSERT(sizeof(GrtdTileList) == 0x50, tile_list);
SHIFT_SCENE_STATIC_ASSERT(offsetof(GrtdTileList, m_tiles) == 0x00, grtd_tile_array);
SHIFT_SCENE_STATIC_ASSERT(offsetof(GrtdTileList, m_count) == 0x4C, grtd_tile_count);
SHIFT_SCENE_STATIC_ASSERT(offsetof(ShiftSceneTracking, m_grtdTiles) == 0x04, shift_scene_tiles);
SHIFT_SCENE_STATIC_ASSERT(offsetof(ShiftSceneTracking, m_cachedTile) == 0x54, shift_scene_cached_tile);
SHIFT_SCENE_STATIC_ASSERT(offsetof(ShiftSceneTracking, m_cachedLeafCell) == 0x58, shift_scene_leaf_cell);
SHIFT_SCENE_STATIC_ASSERT(offsetof(ShiftSceneTracking, m_cachedPackedPlanePtr) == 0x5C, shift_scene_packed_plane);
SHIFT_SCENE_STATIC_ASSERT(offsetof(ShiftSceneTracking, m_cachedLeafOriginXZ) == 0x60, shift_scene_origin);
SHIFT_SCENE_STATIC_ASSERT(offsetof(ShiftSceneTracking, m_cachedUnpackedPlane) == 0x68, shift_scene_plane);
SHIFT_SCENE_STATIC_ASSERT(sizeof(ShiftSceneTracking) == 0x78, shift_scene_size);
SHIFT_SCENE_STATIC_ASSERT(__alignof(ShiftSceneTracking) == 4, shift_scene_alignment);
#undef SHIFT_SCENE_STATIC_ASSERT

#endif // DSF_WORLD_SHIFT_SCENE_TRACKING_H
