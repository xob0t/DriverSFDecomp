#ifndef DSF_VEHICLE_SPATIAL_GRID_H
#define DSF_VEHICLE_SPATIAL_GRID_H

#include "dsf_decomp.h"
#include "common/OBB.h"
#include <stddef.h>

class GameVehicle;

struct VehicleCellList {
    int32_t      m_cellId; // +0x00
    uint32_t     m_count;  // +0x04
    GameVehicle *m_head;   // +0x08

    VehicleCellList();
    ~VehicleCellList() {
        m_head = 0;
    }

    GameVehicle **GetHead(GameVehicle **out) const;
    uint32_t GetCount() const;
    void ClearHead();
};

void __stdcall VehicleCellList_PushFront(VehicleCellList *cellList, GameVehicle * const *vehiclePtr);

struct VehicleCellIterator {
    GameVehicle *m_current;

    void Reset();
    VehicleCellIterator(const VehicleCellList &cell);
    VehicleCellIterator(const VehicleCellList *cell);
};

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

    void UpdateVehiclePosition(GameVehicle *veh, Vec4f pos);
    int32_t PositionToCellId(Vec4f pos) const;
    void Point2DToCellCoords(const float *xzPoint, int32_t *outCol, int32_t *outRow) const;
    void BuildCellAABB(uint32_t cellId, OBB *outBox) const;
    VehicleCellList *FindCell(uint32_t cellId) const;
    CellNodeIter FindCellNode(const uint32_t &cellId) const;
    CellNodeIter EraseCellNode(CellNodeIter it);
    VehicleCellList *FindOrInsertCell(const uint32_t &cellId);
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_VSG_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(VehicleCellList) == 0x0C, vsg_c_list);
DSF_LAYOUT_ASSERT(sizeof(VehicleSpatialGrid::CellNode) == 0x18, vsg_c_node);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpatialGrid, m_cellHashBuckets) == 0x41AC, vsg_c_buckets);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpatialGrid, m_reindexCellQueue) == 0x4CA8, vsg_c_queue);
DSF_LAYOUT_ASSERT(sizeof(VehicleSpatialGrid) == 0x6DA8, vsg_c_size);
#ifdef DSF_LOCAL_VSG_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_VSG_ASSERT
#endif

#endif // DSF_VEHICLE_SPATIAL_GRID_H
