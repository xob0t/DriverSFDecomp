#ifndef DSF_SPIKE_RUNTIME_PROP_FRAGMENTS_H
#define DSF_SPIKE_RUNTIME_PROP_FRAGMENTS_H

#include "world/PhysicsWorld.h"
#include "common/dsf_base.h"
#include "world/PropFragmentManager.h"
#include "world/PropMatrix.h"
#include "world/PropSpawnParams.h"
#include "world/PropProvider.h"
#include "world/WorldSectorPool.h"
#include "world/PropTypeProxyClass.h"
#include "world/RuntimePropLinks.h"
#include <stddef.h>
#include <intrin.h>
#include <new>

extern void * __cdecl GameAllocator_Allocate(size_t size);
extern void __cdecl GameAllocator_Free(void *ptr);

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

    void TransformByMatrix(const Mat44Ex *mat);
};

extern const RenderBoundsBox *g_ModelBoundsTable[];

// ============================================================================
// Engine Singletons & Services
// ============================================================================

#include "common/ServiceSlotRef.h"

#include "common/SimClock120Hz.h"

#include "world/SpoolCentrePos.h"

struct ShiftTerrainManager {
    uint8_t         m_pad00000[0x165C0];
    SpoolCentrePos *m_spoolCentres[2];    // +0x165C0
    int32_t         m_spoolCentreCount;   // +0x165C8
    SpoolCentrePos *m_primarySpoolCentre; // +0x165CC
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

__forceinline const Mat44fEx *PropTypeProxy::GetLocalMat() const {
    return &m_typeRecord->m_localMat;
}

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

#include "world/IPropSmashCallback.h"

struct RuntimeProp : public RuntimePropLink {
    Mat44fEx            m_currentWorldMat;        // +0x008
    Mat44fEx            m_prevWorldMat;           // +0x048
    Vec4fArr            m_linearVelPerTick;       // +0x088
    Vec4fArr            m_angularVelPerTick;      // +0x098
    Vec4fEx             m_attachedSwayOffset;     // +0x0A8
    Vec4fEx             m_attachLocalOffset;      // +0x0B8
    PropTypeProxy       m_propTypeProxy;          // +0x0C8 (0x70 bytes -> ends at +0x138)
    IPropSmashCallback *m_smashCallbackIface;     // +0x138
    AnimatedPropInstance *m_smashCallbackUserData; // +0x13C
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
#if defined(_MSC_VER) && !defined(__clang__)
RUNTIME_PROP_STATIC_ASSERT(offsetof(RuntimeProp, m_propTypeProxy) == 0xC8, proxy);
#endif
RUNTIME_PROP_STATIC_ASSERT(sizeof(RuntimeProp) == 0x1B0, stride);
#undef RUNTIME_PROP_STATIC_ASSERT

// ============================================================================
// PropSystem Listeners, Damage Ring Buffer, Attached Prop List & PropSystem
// ============================================================================

struct PropSmashContext;

struct PropEventPayload {
    uint32_t          m_eventType;
    PropSmashContext *m_context;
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
    uint8_t                   m_pad7B2C[0xC3C];          // +0x7B2C..+0x8767 (PC 1.04 0x0058EA30: new(0x8768))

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
// Physics fragment visitor
// ============================================================================

class IPhysicsFragmentVisitor {
public:
    virtual void VSlot00() = 0;
    virtual bool OnFragment(PhysicsPropFragment *frag) = 0; // +0x04
};

#define DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(cond, name) typedef char dsf_runtime_prop_frags_sa_##name[(cond) ? 1 : -1]
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(sizeof(RenderBoundsBox) == 0x40, RenderBoundsBox_size);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(RenderBoundsBox, m_origin) == 0, RenderBoundsBox_m_origin);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(RenderBoundsBox, m_axisX) == 0x10, RenderBoundsBox_m_axisX);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(RenderBoundsBox, m_axisZ) == 0x30, RenderBoundsBox_m_axisZ);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(sizeof(PropEventListenerList) == 0x10C, PropEventListenerList_size);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(PropEventListenerList, m_entries) == 0, PropEventListenerList_m_entries);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(PropEventListenerList, m_count) == 0x108, PropEventListenerList_m_count);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(ShiftTerrainManager, m_primarySpoolCentre) == 0x165CC, ShiftTerrainManager_m_primarySpoolCentre);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(Engine, m_simClock120Hz) == 0x7C, Engine_m_simClock120Hz);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(Engine, m_propProvider) == 0x174, Engine_m_propProvider);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(Engine, m_shiftTerrainManager) == 0x200, Engine_m_shiftTerrainManager);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(Engine, m_worldSectorPool) == 0x240, Engine_m_worldSectorPool);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(PropTypeRecord, m_localMat) == 0, PropTypeRecord_m_localMat);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(PropTypeRecord, m_uid64) == 0x40, PropTypeRecord_m_uid64);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(RuntimePropRenderSubmission, m_bounds) == 0, RuntimePropRenderSubmission_m_bounds);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(RuntimePropRenderSubmission, m_flags) == 0x40, RuntimePropRenderSubmission_m_flags);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(RuntimePropRenderSubmission, m_prop) == 0x44, RuntimePropRenderSubmission_m_prop);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(PropDamageRingBuffer, m_entries) == 0, PropDamageRingBuffer_m_entries);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(PropDamageRingBuffer, m_head) == 0x40, PropDamageRingBuffer_m_head);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(PropDamageRingBuffer, m_tail) == 0x44, PropDamageRingBuffer_m_tail);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(offsetof(PropDamageRingBuffer, m_end) == 0x48, PropDamageRingBuffer_m_end);
DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT(sizeof(PropSystem) == 0x8768, PropSystem_size);
#undef DSF_RUNTIME_PROP_FRAGS_STATIC_ASSERT

#endif // DSF_SPIKE_RUNTIME_PROP_FRAGMENTS_H
