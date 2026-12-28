#ifndef DSF_SPIKE_RUNTIME_PROP_FRAGMENTS_H
#define DSF_SPIKE_RUNTIME_PROP_FRAGMENTS_H

#include "dsf_decomp.h"
#include "world/PhysicsFragmentPool.h"
#include "world/PropMatrix.h"
#include "world/PropSpawnParams.h"
#include "world/PropProvider.h"
#include <stddef.h>
#include <intrin.h>
#include <new>

extern void * __cdecl GameAllocator_Allocate(size_t size);
extern void __cdecl GameAllocator_Free(void *ptr);

struct VehiclePtr {
    void *m_ptr;
};

struct OwnerTag {
    uint32_t m_id;
};

// ============================================================================
// Math & Geometry Helpers
// ============================================================================

#include "world/PropVector.h"

struct Vec4fEx : public Vec4f {
    bool8_t ApproxEquals(const Vec4fEx &other) const;
};

extern void __cdecl Mat4_Lerp(Mat44fEx *out, const Mat44fEx *a, const Mat44fEx *b, float t);

struct RenderBoundsBox {
    Vec4f m_origin; // +0x00
    Vec4f m_axisX;  // +0x10
    Vec4f m_axisY;  // +0x20
    Vec4f m_axisZ;  // +0x30

    void TransformByMatrix(const Mat44fEx *mat);
};

extern const RenderBoundsBox *g_ModelBoundsTable[];

// ============================================================================
// Engine Singletons & Services
// ============================================================================

template <typename T>
struct ServiceSlotRef {
    T *ptr;
    __forceinline T *operator->() const { return ptr; }
};

struct SimClock120Hz {
    uint32_t m_frameTickAccumulatorReset; // +0x00
    float    m_interpAlpha;               // +0x04
    int32_t  m_tickCount120Hz;            // +0x08
};

struct __declspec(align(8)) SpoolCentrePos {
    float x;
    float z;
};

struct ShiftTerrainManager {
    uint8_t         m_pad00000[0x165CC];
    SpoolCentrePos *m_primarySpoolCentre; // +0x165CC
};

class WorldSectorPool {
public:
    void SetPropTypeEnabled(uint64_t propTypeHash, bool enabled);
};

class Engine {
public:
    uint8_t              m_pad000[0x07C];
    SimClock120Hz       *m_simClock120Hz;       // +0x07C
    uint8_t              m_pad080[0x0F4];
    PropProvider * volatile m_propProvider;     // +0x174
    uint8_t              m_pad178[0x088];
    ShiftTerrainManager *m_shiftTerrainManager; // +0x200
    uint8_t              m_pad204[0x03C];
    WorldSectorPool     *m_worldSectorPool;     // +0x240

    static Engine * __cdecl GetSingleton();
};

extern Engine *g_EngineSingleton;

__forceinline Engine *GetEngineSingleton() {
    if (g_EngineSingleton == 0) {
        g_EngineSingleton = Engine::GetSingleton();
    }
    return g_EngineSingleton;
}

inline ServiceSlotRef<PropProvider> GetPropProviderRef() {
    ServiceSlotRef<PropProvider> ref;
    ref.ptr = GetEngineSingleton()->m_propProvider;
    return ref;
}

// ============================================================================
// Physics Body External Functions
// ============================================================================

extern uint8_t  __cdecl PhysicsBody_GetMotionState(void *body);
extern void     __cdecl PhysicsBody_Destroy(void *body);
extern Vec4fArr __cdecl PhysicsBody_GetLinearVelocity(void *body);
extern Vec4fArr __cdecl PhysicsBody_GetAngularVelocity(void *body);
extern Mat44fEx * __cdecl PhysicsBody_GetTransformOut(Mat44fEx *out, void *body);
extern void     __cdecl PhysicsBody_SetTransform(void *body, const Mat44fEx *mat);

// ============================================================================
// PropTypeProxy, PropSpawnParams, PropHandle, RuntimeProp
// ============================================================================

struct PropTypeRecord {
    Mat44fEx m_localMat; // +0x00
    uint64_t m_uid64;    // +0x40
};

struct PropTypeOverrides {
    float   m_mass;              // +0x00
    float   m_breakThreshold;    // +0x04
    float   m_shatterThreshold;  // +0x08
    uint8_t m_mask;              // +0x0C
    uint8_t m_flags;             // +0x0D
    uint8_t m_field0E;           // +0x0E
    uint8_t m_smashByPlayerOnly; // +0x0F
};

class PropTypeProxy {
public:
    Mat44fEx          m_invLocalMat;         // +0x00
    void             *m_resource;            // +0x40
    PropTypeRecord   *m_typeRecord;          // +0x44
    PropTypeOverrides m_overrides;           // +0x48
    uint8_t          *m_flagsPtr;            // +0x58
    uint8_t          *m_field5CPtr;          // +0x5C
    float            *m_massPtr;             // +0x60
    float            *m_breakThresholdPtr;   // +0x64
    float            *m_shatterThresholdPtr; // +0x68
    uint8_t           m_smashByPlayerOnly;   // +0x6C
    uint8_t           m_pad6D[3];            // +0x6D (total 0x70)

    __forceinline PropTypeProxy() {
        m_overrides.m_mask = 0;
    }

    __forceinline const Mat44fEx *GetLocalMat() const {
        return &m_typeRecord->m_localMat;
    }
};

struct RuntimeProp;

struct PropHandle {
    RuntimeProp *m_prop;       // +0x00
    int32_t      m_generation; // +0x04
};

struct PropHandleRet {
    RuntimeProp *m_prop;       // +0x00
    int32_t      m_generation; // +0x04

    __forceinline PropHandleRet() {}
};

extern PropHandleRet g_InvalidPropHandle;

struct RuntimePropRenderSubmission {
    RenderBoundsBox         m_bounds; // +0x00 (0x40 bytes)
    uint32_t                m_flags;  // +0x40
    RuntimeProp * volatile  m_prop;   // +0x44
    uint32_t                m_pad48[2];
};

class IPropSmashCallback {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot08() = 0;
    virtual void OnDestroy(PropHandle handle, uint32_t userData) = 0; // +0x0C
};

// Both list sentinels contain just the links shared by the pool slots.
struct RuntimePropLink {
    RuntimePropLink *m_next; // +0x00
    RuntimePropLink *m_prev; // +0x04
};

struct RuntimeProp : public RuntimePropLink {
    Mat44fEx            m_currentWorldMat;        // +0x008
    Mat44fEx            m_prevWorldMat;           // +0x048
    Vec4fArr            m_linearVelPerTick;       // +0x088
    Vec4fArr            m_angularVelPerTick;      // +0x098
    Vec4fEx             m_attachedSwayOffset;     // +0x0A8
    Vec4fEx             m_attachLocalOffset;      // +0x0B8
    PropTypeProxy       m_propTypeProxy;          // +0x0C8 (0x70 bytes -> ends at +0x138)
    IPropSmashCallback *m_smashCallbackIface;     // +0x138
    uint32_t            m_smashCallbackUserData;  // +0x13C
    void               *m_physicsBody;            // +0x140
    int32_t             m_sectorId;               // +0x144
    uint8_t             m_flags;                  // +0x148
    uint8_t             m_savedPhysicsMotionState;// +0x149
    uint8_t             m_interpSteps;            // +0x14A
    uint8_t             m_isPhysicsAttached;      // +0x14B
    Mat44fEx            m_attachLocalMat;         // +0x14C
    void               *m_parentVehicle;          // +0x18C
    uint32_t            m_interpTickCounter;      // +0x190
    int32_t             m_generation;             // +0x194
    int32_t             m_modelUidIndex;          // +0x198
    PropHandle          m_supportingPropHandle;   // +0x19C
    float               m_userData;               // +0x1A4
    float               m_lodScreenMetric;        // +0x1A8
    uint8_t             m_isAnimatedFixedStep;    // +0x1AC
    uint8_t             m_pad1AD[3];              // +0x1AD (total 0x1B0)

    void Tick(const SpoolCentrePos *centre, float maxDistSq);
    void ReleasePhysicsBody();
    void DeactivatePhysicsBody();
    void SnapshotTransform();
    Vec4fArr GetLinearVelocity();
    Vec4fArr GetAngularVelocity();
    void Destroy(bool8_t notifyCallback);
    __declspec(noinline) Mat44fEx GetTransform();
    void SetTransform(const Mat44fEx *mat);
    void SyncTransformFromPhysics();
    Mat44fEx GetTransformReturnOut();
    void BuildRenderSubmission(RuntimePropRenderSubmission *outSub);
};

#define RUNTIME_PROP_STATIC_ASSERT(cond, name) typedef char assert_runtime_prop_##name[(cond) ? 1 : -1]
RUNTIME_PROP_STATIC_ASSERT(sizeof(RuntimePropLink) == 0x08, link_size);
RUNTIME_PROP_STATIC_ASSERT(offsetof(RuntimePropLink, m_next) == 0x00, next);
RUNTIME_PROP_STATIC_ASSERT(offsetof(RuntimePropLink, m_prev) == 0x04, prev);
RUNTIME_PROP_STATIC_ASSERT(sizeof(RuntimeProp) == 0x1B0, stride);
#undef RUNTIME_PROP_STATIC_ASSERT

// ============================================================================
// PropSystem Listeners, Damage Ring Buffer, Attached Prop List & PropSystem
// ============================================================================

struct PropEventPayload {
    uint32_t m_eventType;
    void    *m_context;
};

class IPropEventListener {
public:
    virtual void VSlot00() = 0;
    virtual void OnPropEvent(const PropEventPayload *payload, void *userData) = 0; // +0x04
};

struct PropEventListenerEntry {
    IPropEventListener *m_listener;
    void               *m_userData;
};

struct PropEventListenerList {
    PropEventListenerEntry m_entries[33]; // +0x000
    int32_t                m_count;       // +0x108

    void Notify(const PropEventPayload *payload);
};

struct PropDamageEntry {
    uint32_t m_key;
    float    m_damage;
};

struct PropDamageRingBuffer {
    PropDamageEntry  m_entries[8]; // +0x00..+0x3F
    PropDamageEntry *m_head;       // +0x40
    PropDamageEntry *m_tail;       // +0x44
    PropDamageEntry *m_end;        // +0x48

    float Accumulate(uint32_t key, float damage);
};

class IReplayPropEventRecorder {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot08() = 0;
    virtual void VSlot0C() = 0;
    virtual void VSlot10() = 0;
    virtual void VSlot14() = 0;
    virtual void VSlot18() = 0;
    virtual void VSlot1C() = 0;
    virtual void VSlot20() = 0;
    virtual void VSlot24() = 0;
    virtual void VSlot28() = 0;
    virtual void OnDisablePropType(uint64_t propTypeHash) = 0; // +0x2C
    virtual void OnClearDisabledPropTypes() = 0;               // +0x30
};

struct AttachedPropList {
    // The sentinel has only links. A free node uses the previous link for the pool cursor.
    template <typename T> struct IntrusiveNode;
    typedef IntrusiveNode<RuntimeProp *> Node;

    struct Link {
        union {
            Link *prev;
            Node *nextFree;
        };
        Link *next;
    };

    template <typename T>
    struct IntrusiveNode : Link {
        T value;
    };

    void     *pool_free_head;
    uint32_t  free_count;
    uint32_t  active_count;
    Node      nodes[70];
    Link      sentinel;

    void Remove(RuntimeProp * const &prop);
    void PushBack(RuntimeProp * const &prop);
};

#define ATTACHED_PROP_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
ATTACHED_PROP_STATIC_ASSERT(sizeof(AttachedPropList::Link) == 8, assert_attached_prop_link_size);
ATTACHED_PROP_STATIC_ASSERT(sizeof(AttachedPropList::Node) == 12, assert_attached_prop_node_size);
ATTACHED_PROP_STATIC_ASSERT(sizeof(AttachedPropList) == 0x35C, assert_attached_prop_list_size);
#undef ATTACHED_PROP_STATIC_ASSERT

class PropSystem {
public:
    void                     *m_vftable;                 // +0x0000
    void                     *m_secondaryVftable;        // +0x0004
    PropEventListenerList     m_listeners;               // +0x0008 (0x10C bytes -> ends at +0x0114)
    uint8_t                   m_pad114[0x0C];            // +0x0114
    uint64_t                  m_disabledPropTypes[5];    // +0x0120
    uint8_t                   m_disabledPropTypeCount;   // +0x0148
    uint8_t                   m_pad149[0x4F];            // +0x0149..+0x0197
    RuntimeProp               m_runtimePropPool[70];     // +0x0198 (70 * 0x1B0 = 0x7620 -> ends at +0x77B8)
    RuntimePropLink           m_freePropListSentinel;    // +0x77B8
    RuntimePropLink           m_activePropListSentinel;  // +0x77C0
    AttachedPropList          m_attachedPropList;        // +0x77C8 (0x35C bytes -> ends at +0x7B24)
    void                     *m_attachedPropCallbackVt;  // +0x7B24
    IReplayPropEventRecorder *m_replayPropEventRecorder; // +0x7B28

    ~PropSystem();
    PropSystem *ScalarDeletingDtor(uint8_t flags);

    bool8_t QueryPropProvider(uint64_t uid, PropTypeProxy *outProxy);
    PropHandleRet SpawnRuntimePropFromProxy(const PropTypeProxy *proxy, const PropSpawnParams *params, uint32_t arg3);
    PropHandleRet SpawnRuntimePropByUid(const PropSpawnParams *params, uint32_t arg3);
    void DisablePropTypes(uint64_t propTypeHash);
    void ClearDisablePropTypes();
    void UpdateAttachedProps();
    void Tick();
    void DestroyRuntimePropInternal(RuntimeProp *prop, uint32_t arg);
    void DeleteRuntimePropImmediate(PropHandle handle);
};

// ============================================================================
// PropFragmentManager & Fragment Pools
// ============================================================================

struct RenderListSentinel {
    RenderListSentinel *m_next;
    RenderListSentinel *m_prev;
};

extern RenderListSentinel g_VehicleShadowManager_ListHead;
extern void __cdecl PropFragmentManager_RenderCallback();

class IPropSystemListenerBase {
public:
    virtual ~IPropSystemListenerBase() {}
};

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
};

class ShiftRenderableNodeBase : public RenderListLinkBase {
public:
    __forceinline ShiftRenderableNodeBase(void (*callback)())
        : RenderListLinkBase(callback) {}
    virtual ~ShiftRenderableNodeBase() {}
};

struct BallisticPropFragment {
    uint64_t m_alignForce; // +0x00
    uint8_t  m_pad08[0x80];
    uint32_t m_ownerTag;   // +0x88 (node + 0x90)
    uint8_t  m_pad8C[0x0C];// total 0x98

    void MarkExpired();
};

struct StaticPropFragment {
    uint64_t m_alignForce; // +0x00
    uint8_t  m_pad08[0x48];
    uint32_t m_ownerTag;   // +0x50 (node + 0x58)
    uint32_t m_pad54;      // total 0x58

    void MarkExpired();
};

struct VehiclePartFragment : public PhysicsPropFragment {
    VehiclePtr m_vehicle;     // +0xE0
    uint8_t    m_padE4[0x24]; // +0xE4
    float      m_ageSec;      // +0x108
    float      m_idleAgeSec;  // +0x10C
    uint8_t    m_pad110[0x08];// total 0x118

    __forceinline Mat44fEx GetLocalOffsetMat() const { return m_localOffsetMat; }
    ~VehiclePartFragment();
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
    void ClearVehicleParts();
    Node *AllocVehiclePartNodeCopy(const VehiclePartFragment &val);
};

class IPhysicsFragmentVisitor {
public:
    virtual void VSlot00() = 0;
    virtual bool OnFragment(PhysicsPropFragment *frag) = 0; // +0x04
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

#endif // DSF_SPIKE_RUNTIME_PROP_FRAGMENTS_H
