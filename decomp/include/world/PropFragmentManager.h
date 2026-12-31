#ifndef DSF_WORLD_PROP_FRAGMENT_MANAGER_H
#define DSF_WORLD_PROP_FRAGMENT_MANAGER_H

#include "world/BallisticPropFragment.h"
#include "world/PhysicsFragmentPool.h"
#include <stddef.h>

class IPhysicsFragmentVisitor;

struct VehiclePtr {
    void *m_ptr;
};

#include "world/RenderListSentinel.h"
#include "world/PropFragmentCommon.h"

extern RenderListSentinel g_VehicleShadowManager_ListHead;
extern void __cdecl PropFragmentManager_RenderNodeCallbackThunk();

class RenderListLinkBase {
public:
    RenderListSentinel *m_next;
    RenderListSentinel *m_prev;
    void              (*m_callback)();

    __forceinline RenderListLinkBase(void (*callback)())
        : m_callback(callback) {
        m_prev = g_VehicleShadowManager_ListHead.m_prev;
        m_next = &g_VehicleShadowManager_ListHead;
        g_VehicleShadowManager_ListHead.m_prev->m_next = reinterpret_cast<RenderListSentinel *>(this);
        g_VehicleShadowManager_ListHead.m_prev = reinterpret_cast<RenderListSentinel *>(this);
    }

    ~RenderListLinkBase() {
        m_prev->m_next = m_next;
        m_next->m_prev = m_prev;
    }
};

class ShiftRenderableNodeBase : public RenderListLinkBase {
public:
    __forceinline ShiftRenderableNodeBase(void (*callback)())
        : RenderListLinkBase(callback) {}
    virtual ~ShiftRenderableNodeBase() {}
};

struct StaticPropFragmentDesc;
struct FragmentRenderSubmission;

struct StaticPropFragment {
    Mat44fEx m_worldMat;      // +0x00 (0x40 bytes)
    uint64_t m_modelUid;      // +0x40
    int32_t  m_modelUidIndex; // +0x48
    uint8_t  m_flag4C;        // +0x4C
    uint8_t  m_pad4D[3];      // +0x4D
    uint32_t m_ownerTag;      // +0x50 (node + 0x58)
    int32_t  m_isExpired;     // +0x54 (total 0x58)

    bool8_t Init(const StaticPropFragmentDesc *desc);
    void MarkExpired();
    void BuildRenderSubmission(FragmentRenderSubmission *outSub);
};

struct VehiclePartFragment : public PhysicsPropFragment {
    VehiclePtr m_vehicle;     // +0xE0
    uint8_t    m_padE4[0x24]; // +0xE4
    float      m_ageSec;      // +0x108
    float      m_idleAgeSec;  // +0x10C
    uint8_t    m_pad110[0x08];// total 0x118

    __forceinline Mat44fEx GetLocalOffsetMat() const { return m_localOffsetMat; }
    __forceinline ~VehiclePartFragment() {}
    void Tick();
    bool IsAlive();
    void BuildRenderSubmission(FragmentRenderSubmission *outSub);
    bool MatchesVehicle(VehiclePtr vehicle) const;
    void Destroy();
};

#define VEHICLE_PART_FRAGMENT_STATIC_ASSERT(cond, name) typedef char assert_vehicle_part_fragment_##name[(cond) ? 1 : -1]
VEHICLE_PART_FRAGMENT_STATIC_ASSERT(sizeof(VehiclePartFragment) == 0x118, size);
#undef VEHICLE_PART_FRAGMENT_STATIC_ASSERT

struct BallisticFragmentPool : public FragmentPoolList<BallisticPropFragment, 60> {
    __forceinline BallisticFragmentPool() {}
};

struct StaticFragmentPool : public FragmentPoolList<StaticPropFragment, 20> {
    __forceinline StaticFragmentPool() {}
    __declspec(noinline) Node *AllocStaticNodeCopy(const StaticPropFragment &val);
    void PushFrontStatic(const StaticPropFragment &val);
    void SpliceStaticNodeBefore(Iter pos, StaticFragmentPool *src, Iter node);
};

struct VehiclePartFragmentPool : public FragmentPoolList<VehiclePartFragment, 5> {
    __forceinline VehiclePartFragmentPool() {}
    void PushFront(const VehiclePartFragment &val);
    void ClearVehicleParts();
    Node *AllocVehiclePartNodeCopy(const VehiclePartFragment &val);
    void SpliceNodeBefore(Iter pos, VehiclePartFragmentPool *src, Iter node);
};

class PropFragmentManager : public IPropSystemListenerBase, public ShiftRenderableNodeBase {
public:
    uint32_t                m_frameCounter;              // +0x0014
    PhysicsFragmentPool     m_dynamicFragmentPool;       // +0x0018 (size 0x1D18 -> ends at +0x1D30)
    BallisticFragmentPool   m_particleDebrisPool;        // +0x1D30 (size 0x2598 -> ends at +0x42C8)
    StaticFragmentPool      m_fadingDebrisPool;          // +0x42C8 (size 0x0798 -> ends at +0x4A60)
    VehiclePartFragmentPool m_vehiclePartFragmentPool;   // +0x4A60 (size 0x05B8 -> ends at +0x5018)
    void                   *m_activeImpactCarrierBody;   // +0x5018
    uint8_t                 m_suppressVehicleUnregister; // +0x501C
    uint8_t                 m_pad501D[3];

    PropFragmentManager();
    virtual ~PropFragmentManager() {}

    __declspec(noinline) bool EvictOldestPhysicsFragment(PhysicsFragmentPool *pool);
    bool SpawnDynamic(const void *desc, PhysicsFragmentPool *pool, PhysicsPropFragment **outFrag);
    bool SpawnHinged(const void *desc, PhysicsFragmentPool *pool, PhysicsPropFragment **outFrag);
    void RemovePhysicsFragment(PhysicsPropFragment *frag, PhysicsFragmentPool *pool);
    void RemoveVehiclePartFragment(VehiclePartFragment *frag, VehiclePartFragmentPool *pool);

    bool ForEachPhysicsFragment(IPhysicsFragmentVisitor *visitor);
    bool HasNoOtherFragmentForVehicle(VehiclePtr vehicle, const VehiclePartFragment *exclude);
    bool CanUnregisterVehicleListener(VehiclePtr vehicle, const VehiclePartFragment *exclude);
    void RemoveAllFragments();
    void RemoveFragmentsByOwnerTag(OwnerTag ownerTag);

    __declspec(noinline) void ClearPhysicsFragments(PhysicsFragmentPool *pool);
    __declspec(noinline) void ClearBallisticFragments(BallisticFragmentPool *pool);
    __declspec(noinline) void ClearStaticFragments(StaticFragmentPool *pool);
    __declspec(noinline) void ClearVehiclePartFragments(VehiclePartFragmentPool *pool);

    __declspec(noinline) void RemovePhysicsByOwnerTag(OwnerTag ownerTag, PhysicsFragmentPool *pool);
    __declspec(noinline) void RemoveBallisticByOwnerTag(OwnerTag ownerTag, BallisticFragmentPool *pool);
    __declspec(noinline) void RemoveStaticByOwnerTag(OwnerTag ownerTag, StaticFragmentPool *pool);

    bool EvictOldestVehiclePart(VehiclePartFragmentPool *pool);
};

#define PROP_FRAGMENT_MANAGER_STATIC_ASSERT(cond, name) typedef char assert_prop_fragment_manager_##name[(cond) ? 1 : -1]
PROP_FRAGMENT_MANAGER_STATIC_ASSERT(sizeof(PropFragmentManager) == 0x5020, size);
PROP_FRAGMENT_MANAGER_STATIC_ASSERT(__alignof(PropFragmentManager) == 8, alignment);
#if defined(_MSC_VER) && !defined(__clang__)
PROP_FRAGMENT_MANAGER_STATIC_ASSERT(offsetof(PropFragmentManager, m_frameCounter) == 0x0014, frame_counter);
PROP_FRAGMENT_MANAGER_STATIC_ASSERT(offsetof(PropFragmentManager, m_dynamicFragmentPool) == 0x0018, dynamic_fragment_pool);
PROP_FRAGMENT_MANAGER_STATIC_ASSERT(offsetof(PropFragmentManager, m_particleDebrisPool) == 0x1D30, particle_debris_pool);
PROP_FRAGMENT_MANAGER_STATIC_ASSERT(offsetof(PropFragmentManager, m_fadingDebrisPool) == 0x42C8, fading_debris_pool);
PROP_FRAGMENT_MANAGER_STATIC_ASSERT(offsetof(PropFragmentManager, m_vehiclePartFragmentPool) == 0x4A60, vehicle_part_fragment_pool);
PROP_FRAGMENT_MANAGER_STATIC_ASSERT(offsetof(PropFragmentManager, m_activeImpactCarrierBody) == 0x5018, active_impact_carrier_body);
PROP_FRAGMENT_MANAGER_STATIC_ASSERT(offsetof(PropFragmentManager, m_suppressVehicleUnregister) == 0x501C, suppress_vehicle_unregister);
#endif
#undef PROP_FRAGMENT_MANAGER_STATIC_ASSERT

#define DSF_PROP_FRAG_MGR_STATIC_ASSERT(cond, name) typedef char dsf_prop_frag_mgr_sa_##name[(cond) ? 1 : -1]
DSF_PROP_FRAG_MGR_STATIC_ASSERT(sizeof(StaticPropFragment) == 0x58, StaticPropFragment_size);
DSF_PROP_FRAG_MGR_STATIC_ASSERT(offsetof(StaticPropFragment, m_worldMat) == 0, StaticPropFragment_m_worldMat);
DSF_PROP_FRAG_MGR_STATIC_ASSERT(offsetof(StaticPropFragment, m_ownerTag) == 0x50, StaticPropFragment_m_ownerTag);
#undef DSF_PROP_FRAG_MGR_STATIC_ASSERT

#endif // DSF_WORLD_PROP_FRAGMENT_MANAGER_H
