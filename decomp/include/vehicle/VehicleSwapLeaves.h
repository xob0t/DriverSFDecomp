#ifndef DSF_VEHICLESWAPLEAVES_H
#define DSF_VEHICLESWAPLEAVES_H

#define _HAS_EXCEPTIONS 0
#include "dsf_decomp.h"
#include "common/PoolListLink.h"
#include "vehicle/TrajectoryVector.h"
#include "vehicle/VehicleSpecVsct.h"
#include <new>
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class GameVehicle {
public:
    uint8_t                m_pad_000[0x5B4];
    CVehicleSpecification *m_vehicleSpec; // +0x5B4
    uint8_t                m_pad_5B8[0x3C];

    // Extern matched in decomp/src/vehicle/game_vehicle_kinematics.cpp (0x008D5100)
    const Mat44f *GetWorldMatrix();
};

// 48-byte payload inside 56-byte VehicleSwapNode (IntrusiveNode<VehicleSwapEntry>)
struct VehicleSwapEntry {
    void        *m_proxyOccupants[4];   // +0x00 (+0x08 in node)
    GameVehicle *m_sourceVehicle;       // +0x10 (+0x18 in node)
    uint32_t     m_proxyVehicleOrKey;   // +0x14 (+0x1C in node)
    GameVehicle *m_largerBoundsVehicle; // +0x18 (+0x20 in node)
    uint32_t     m_startTimeMs;         // +0x1C (+0x24 in node)
    uint32_t     m_nextFlickerTimeMs;   // +0x20 (+0x28 in node)
    uint32_t     m_endTimeMs;           // +0x24 (+0x2C in node)
    bool8_t      m_isZapSwap;           // +0x28 (+0x30 in node)
    bool8_t      m_enableFlicker;       // +0x29 (+0x31 in node)
    bool8_t      m_notifyLuaZapComplete;// +0x2A (+0x32 in node)
    uint8_t      m_pad_2B;              // +0x2B (+0x33 in node)
    uint32_t     m_zapSwapCompleteArg;  // +0x2C (+0x34 in node)
};

// 28-byte payload inside 36-byte VehicleFlickerNode (IntrusiveNode<VehicleFlickerEntry>)
struct VehicleFlickerEntry {
    GameVehicle *m_vehicle;           // +0x00 (+0x08 in node)
    uint32_t     m_startTimeMs;       // +0x04 (+0x0C in node)
    uint32_t     m_nextFlickerTimeMs; // +0x08 (+0x10 in node)
    uint32_t     m_endTimeMs;         // +0x0C (+0x14 in node)
    bool8_t      m_isLocalInitiated;  // +0x10 (+0x18 in node)
    uint8_t      m_pad_11[3];         // +0x11 (+0x19 in node)
    uint32_t     m_userParam;         // +0x14 (+0x1C in node)
    bool8_t     *m_activeFlagPtr;     // +0x18 (+0x20 in node)
};

template <typename T, int Capacity>
struct SwapPoolList {
    dsf::PoolListNode<T> *m_freeHead;
    uint32_t              m_freeCount;
    uint32_t              m_activeCount;
    dsf::PoolListNode<T>  m_nodes[Capacity];
    dsf::PoolListLink<T>  m_sentinel;

    void PushBack(const T &val);
};

class VehicleSwapMgr {
public:
    void                                     *m_vftable;     // +0x000
    SwapPoolList<VehicleSwapEntry, 10>        m_swapPool;    // +0x004..+0x247
    SwapPoolList<VehicleFlickerEntry, 8>      m_flickerPool; // +0x248..+0x37B

    bool GetSwapBoundsSpecAndChassisMatrix(
        GameVehicle *sourceVehicle,
        CVehicleSpecification **outSpec,
        Mat44f *outChassisMatrix);
    bool IsSwappingVehicle(uint32_t queryKey, GameVehicle **outSourceGv);
};

DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_vehicleSpec) == 0x5B4, swap_gv_spec);
DSF_LAYOUT_ASSERT(sizeof(GameVehicle) == 0x5F4, swap_gv_size);
DSF_LAYOUT_ASSERT(sizeof(VehicleSwapEntry) == 0x30, swap_entry_size);
DSF_LAYOUT_ASSERT(sizeof(dsf::PoolListNode<VehicleSwapEntry>) == 0x38, swap_node_size);
DSF_LAYOUT_ASSERT(sizeof(VehicleFlickerEntry) == 0x1C, flicker_entry_size);
DSF_LAYOUT_ASSERT(sizeof(dsf::PoolListNode<VehicleFlickerEntry>) == 0x24, flicker_node_size);
typedef SwapPoolList<VehicleSwapEntry, 10> VehicleSwapPoolList10;
typedef SwapPoolList<VehicleFlickerEntry, 8> VehicleFlickerPoolList8;
DSF_LAYOUT_ASSERT(offsetof(VehicleSwapMgr, m_swapPool) == 0x004, swap_mgr_pool);
DSF_LAYOUT_ASSERT(offsetof(VehicleSwapMgr, m_swapPool) + offsetof(VehicleSwapPoolList10, m_sentinel) == 0x240, swap_mgr_sentinel);
DSF_LAYOUT_ASSERT(offsetof(VehicleSwapMgr, m_flickerPool) == 0x248, swap_mgr_fpool);
DSF_LAYOUT_ASSERT(offsetof(VehicleSwapMgr, m_flickerPool) + offsetof(VehicleFlickerPoolList8, m_sentinel) == 0x374, swap_mgr_fsentinel);

#endif // DSF_VEHICLESWAPLEAVES_H
