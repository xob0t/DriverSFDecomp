#ifndef DSF_VEHICLE_TRAFFIC_SPOOLER_SUPPORT_H
#define DSF_VEHICLE_TRAFFIC_SPOOLER_SUPPORT_H

#define _HAS_EXCEPTIONS 0
#include "dsf_decomp.h"
#include "common/PoolListBase.h"
#include "common/IActiveLifeBehaviour.h"
#include "common/VehicleDeletionListener.h"
#include <algorithm>
#include <iterator>
#include <new>
#include <stddef.h>


// ---------------------------------------------------------------------------
// Pool container & FixedVector (matching PlayerAnalysisFelony.h)
// ---------------------------------------------------------------------------
#include "vehicle/TrafficSpooler.h"

// ---------------------------------------------------------------------------
// GameVehicle & DamageFakerVehicleList (matching PlayerAnalysisFelony.h)
// ---------------------------------------------------------------------------
class GameVehicle {
public:
    void *m_vftable; // +0x00
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);
};

class DamageFakerVehicleList : public IActiveLifeBehaviour {
public:
    FixedPoolContainer<GameVehicle *, 25> m_victimVehicles;   // +0x004
    FixedPoolContainer<float, 25>         m_victimTimers;     // +0x144
    FixedPoolContainer<GameVehicle *, 25> m_attackerVehicles; // +0x284
    FixedPoolContainer<float, 25>         m_attackerTimers;   // +0x3C4
    float                                 m_tickAccum;        // +0x504
    float                                 m_damageFactor;     // +0x508

    void UnregisterAndClear();
};

DSF_LAYOUT_ASSERT(offsetof(DamageFakerVehicleList, m_victimVehicles) == 0x004, df_vv);
DSF_LAYOUT_ASSERT(offsetof(DamageFakerVehicleList, m_victimTimers) == 0x144, df_vt);
DSF_LAYOUT_ASSERT(offsetof(DamageFakerVehicleList, m_attackerVehicles) == 0x284, df_av);
DSF_LAYOUT_ASSERT(offsetof(DamageFakerVehicleList, m_attackerTimers) == 0x3C4, df_at);
DSF_LAYOUT_ASSERT(offsetof(DamageFakerVehicleList, m_tickAccum) == 0x504, df_acc);
DSF_LAYOUT_ASSERT(offsetof(DamageFakerVehicleList, m_damageFactor) == 0x508, df_fac);
DSF_LAYOUT_ASSERT(sizeof(DamageFakerVehicleList) == 0x50C, df_size);

// ---------------------------------------------------------------------------
// Replay notification interface
// ---------------------------------------------------------------------------
class ReplayTrafficSpoolerProxy {
public:
    virtual ~ReplayTrafficSpoolerProxy();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void OnPlayerVehicleChanged(int32_t modelId); // +0x10
};

// ---------------------------------------------------------------------------
// VehicleLodSpooler (TU-09: 0x005A8490..0x005A8640) - 2-slot LOD state (0x40 B)
// ---------------------------------------------------------------------------
#include "vehicle/VehicleLodSlot.h"

class VehicleLodSpooler {
public:
    VehicleLodSlot m_slots[2]; // +0x00..+0x3F

    void    Shutdown();
    void    ExpireAllAges();
    void    LockVehicle(int32_t modelId, bool locked);
    void    SetVehicleAge(int32_t modelId, int32_t ageFrames);
    bool    IsVehicleLoaded(int32_t modelId) const;
    bool IsInteriorLoaded(int32_t modelId) const;
    bool IsExteriorLoaded(int32_t modelId) const;
    int32_t GetSlotRequestedModel(uint32_t slotIdx) const;
    int32_t GetSlotAge(uint32_t slotIdx) const;
    bool8_t IsSlotLocked(uint32_t slotIdx) const;
    bool    IsVehicleRequested(int32_t modelId) const;
    void    UnlockAll();
};

DSF_LAYOUT_ASSERT(offsetof(VehicleLodSpooler, m_slots) == 0x00, vls_slots);
DSF_LAYOUT_ASSERT(sizeof(VehicleLodSpooler) == 0x40, vls_size);

// ---------------------------------------------------------------------------
// QuadBatcher Fill Helper (TU-09: 0x005A99D0) - 0x60-byte quad template fill
// ---------------------------------------------------------------------------
struct QuadBatcherEntry {
    uint32_t m_words[24]; // +0x00..+0x5F
};

DSF_LAYOUT_ASSERT(sizeof(QuadBatcherEntry) == 0x60, quad_entry_size);

void __cdecl QuadBatcher_FillQuads(
    const QuadBatcherEntry *srcQuad,
    QuadBatcherEntry *dstFirst,
    QuadBatcherEntry *dstLast);

struct VehicleLauncherItem : IVehicleDeletionListener {
    uint8_t pad04[0x1C];
    GameVehicle *target_vehicle;

    void UnregisterTargetListener();
};

DSF_LAYOUT_ASSERT(offsetof(VehicleLauncherItem, target_vehicle) == 0x20, launcher_target);

class ITrafficSpoolerListener {
public:
    virtual void VSlot00() = 0;
    virtual void OnEvent() = 0;
};

struct TrafficListenerCallback {
    typedef void (ITrafficSpoolerListener::*Fn)();
    Fn m_fn;
    explicit TrafficListenerCallback(Fn f) : m_fn(f) {}
    TrafficListenerCallback(const TrafficListenerCallback &o) : m_fn(o.m_fn) {}
    void operator()(ITrafficSpoolerListener *p) const {
        (p->*m_fn)();
    }
};

TrafficListenerCallback __cdecl TrafficListenerList_ForEach(
    PoolListIter<ITrafficSpoolerListener *> first,
    PoolListIter<ITrafficSpoolerListener *> last,
    TrafficListenerCallback fn);

#endif // DSF_VEHICLE_TRAFFIC_SPOOLER_SUPPORT_H
