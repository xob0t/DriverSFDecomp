#ifndef DSF_VEHICLESPATIALGRIDLEAVES_H
#define DSF_VEHICLESPATIALGRIDLEAVES_H

#define _HAS_EXCEPTIONS 0
#include "dsf_decomp.h"
#include "common/OBB.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Minimal layout-compatible view of GameVehicle matching decomp/include/vehicle/GameVehicleKinematics.h (sizeof == 0x5F4)
class GameVehicle {
public:
    uint8_t      m_pad_000[0x598];
    GameVehicle *m_spatialNextVehicle; // +0x598
    GameVehicle *m_spatialPrevVehicle; // +0x59C
    int32_t      m_spatialCellId;      // +0x5A0
    uint8_t      m_pad_5A4[0x50];      // +0x5A4..+0x5F3

    void RegisterDeletionListener(PointerArgHandle listener, int32_t priority);
};

// Compatible with decomp/include/vehicle/GameVehicleKinematics.h (sizeof == 0x0C)
struct VehicleCellList {
    int32_t      m_cellId; // +0x00
    uint32_t     m_count;  // +0x04
    GameVehicle *m_head;   // +0x08

    VehicleCellList();
    ~VehicleCellList() {
        m_head = 0;
    }
};

void __stdcall VehicleCellList_PushFront(VehicleCellList *cellList, GameVehicle * const *vehiclePtr);

struct VehicleCellIterator {
    GameVehicle *m_current;

    VehicleCellIterator(const VehicleCellList &cell);
    VehicleCellIterator(const VehicleCellList *cell);
};

// Layout-compatible with decomp/include/vehicle/GameVehicleKinematics.h (sizeof == 0x6DA8)
class VehicleSpatialGrid {
public:
    struct CellPair {
        uint32_t        m_key;      // +0x00
        VehicleCellList m_vehicles; // +0x04

        CellPair(uint32_t k, const VehicleCellList &v) : m_key(k), m_vehicles(v) {}
    };

    struct CellNode {
        CellNode       *m_bucketNext; // +0x00
        CellNode       *m_iterNext;   // +0x04
        uint32_t        m_key;        // +0x08
        VehicleCellList m_vehicles;   // +0x0C
    };

    struct CellNodeIter {
        CellNode *m_node;
        CellNodeIter() {}
        CellNodeIter(CellNode *n) : m_node(n) {}
    };

    struct CellPoolHeader {
        CellNode *m_nextFreeOrBump;
        uint32_t  m_freeCount;
        uint32_t  m_activeCount;
    };

    CellPoolHeader               m_cellPoolHdr;            // +0x0000
    CellNode                     m_cellNodes[700];         // +0x000C
    CellNode                    *m_cellHashBuckets[701];   // +0x41AC
    CellNode                    *m_activeCellsHead;        // +0x4CA0
    uint8_t                      m_unknown_4CA4[4];        // +0x4CA4
    FixedPoolList<uint32_t, 700> m_reindexCellQueue;       // +0x4CA8
    uint32_t                     m_reindexFramesRemaining; // +0x6D8C
    float                        m_originX;                // +0x6D90
    float                        m_originZ;                // +0x6D94
    uint32_t                     m_gridDimsCells[2];       // +0x6D98
    uint32_t                     m_halfGridDimsCells[2];   // +0x6DA0

    __declspec(noinline) CellNode *AllocCellNode(const CellPair &val) {
        CellNode *node = m_cellPoolHdr.m_nextFreeOrBump;
        uint32_t *dst = &node->m_key;
        if (m_cellPoolHdr.m_freeCount != 0) {
            CellNode *nextFree = node->m_bucketNext;
            if (dst != 0) {
                node->m_key = val.m_key;
                node->m_vehicles = val.m_vehicles;
            }
            --m_cellPoolHdr.m_freeCount;
            ++m_cellPoolHdr.m_activeCount;
            m_cellPoolHdr.m_nextFreeOrBump = nextFree;
            return node;
        }
        if (dst != 0) {
            node->m_key = val.m_key;
            node->m_vehicles = val.m_vehicles;
        }
        ++m_cellPoolHdr.m_nextFreeOrBump;
        ++m_cellPoolHdr.m_activeCount;
        return node;
    }

    __forceinline CellNodeIter FindNodeInline(uint32_t cellId) const {
        CellNode *cur = m_cellHashBuckets[cellId % 701u];
        while (cur != 0) {
            if (cur->m_key == cellId) {
                break;
            }
            cur = cur->m_bucketNext;
        }
        return CellNodeIter(cur);
    }

    int32_t PositionToCellId(Vec4f pos) const;
    void Point2DToCellCoords(const float *xzPoint, int32_t *outCol, int32_t *outRow) const;
    void BuildCellAABB(uint32_t cellId, OBB *outBox) const;
    VehicleCellList *FindCell(uint32_t cellId) const;
    CellNodeIter FindCellNode(const uint32_t &cellId) const;
    CellNodeIter EraseCellNode(CellNodeIter it);
    VehicleCellList *FindOrInsertCell(const uint32_t &cellId);
};

// TrackedNearbyVehicleSet (0x008CCD90) matching symbols/fields.jsonl
class TrackedNearbyVehicleSet {
public:
    void                          *m_vftable;       // +0x000
    Vec4f                          m_centerPos;     // +0x004
    float                          m_queryRadius;   // +0x014
    uint8_t                        m_pad_018[0x0C]; // +0x018..+0x023
    bool8_t                        m_needsRefresh;  // +0x024
    uint8_t                        m_pad_025[3];    // +0x025..+0x027
    FixedPoolList<GameVehicle *, 64> m_vehicles;    // +0x028..+0x33B (sentinel at +0x334)

    void RegisterDeletionListeners();
};

DSF_LAYOUT_ASSERT(sizeof(OBB) == 0x40, OBB_size);
DSF_LAYOUT_ASSERT(sizeof(GameVehicle) == 0x5F4, GameVehicle_size);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_spatialNextVehicle) == 0x598, GV_spatialNext);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_spatialPrevVehicle) == 0x59C, GV_spatialPrev);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_spatialCellId) == 0x5A0, GV_spatialCellId);
DSF_LAYOUT_ASSERT(sizeof(VehicleCellList) == 0x0C, VehicleCellList_size);
DSF_LAYOUT_ASSERT(sizeof(VehicleCellIterator) == 0x04, VehicleCellIterator_size);
DSF_LAYOUT_ASSERT(sizeof(VehicleSpatialGrid::CellNode) == 0x18, VSG_CellNode_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpatialGrid::CellNode, m_vehicles) == 0x0C, VSG_CellNode_vehicles);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpatialGrid, m_cellHashBuckets) == 0x41AC, VSG_buckets);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpatialGrid, m_activeCellsHead) == 0x4CA0, VSG_activeHead);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpatialGrid, m_originX) == 0x6D90, VSG_originX);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpatialGrid, m_originZ) == 0x6D94, VSG_originZ);
DSF_LAYOUT_ASSERT(sizeof(VehicleSpatialGrid) == 0x6DA8, VSG_size);
typedef FixedPoolList<GameVehicle *, 64> TrackedVehiclePool64;
DSF_LAYOUT_ASSERT(offsetof(TrackedNearbyVehicleSet, m_vehicles) == 0x28, TNVS_vehicles);
DSF_LAYOUT_ASSERT(offsetof(TrackedNearbyVehicleSet, m_vehicles) + offsetof(TrackedVehiclePool64, sentinel) == 0x334, TNVS_sentinel);

#endif // DSF_VEHICLESPATIALGRIDLEAVES_H
