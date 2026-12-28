#ifndef DSF_SPIKE_HINF_PROP_SYSTEM_H
#define DSF_SPIKE_HINF_PROP_SYSTEM_H

#include "dsf_decomp.h"
#include "common/InputActionMap.h"
#include "world/PropMatrix.h"
#include "world/PropSpawnParams.h"
#include "world/PropResource.h"
#include "world/PropSmashContext.h"
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <intrin.h>

// Global operator new/delete routing to GameAllocator
extern void * __cdecl GameAllocator_Allocate(size_t size);
extern void __cdecl GameAllocator_Free(void *ptr);

inline void * __cdecl operator new(size_t size) {
    return GameAllocator_Allocate(size);
}
inline void __cdecl operator delete(void *ptr) {
    GameAllocator_Free(ptr);
}
inline void * __cdecl operator new(size_t, void *p) {
    return p;
}
inline void __cdecl operator delete(void *, void *) {
}

extern int32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(int32_t classId, void *obj);

template <typename T>
class ClassFactoryPtr {
public:
    T *m_ptr;

    ClassFactoryPtr() : m_ptr(0) {}
    ClassFactoryPtr(T *p) : m_ptr(p) {}

    void Release();
    ~ClassFactoryPtr() {
        Release();
    }
};

template <typename T>
struct NonTrivialPtrArg {
    T *m_ptr;
    NonTrivialPtrArg(T *p) : m_ptr(p) {}
    NonTrivialPtrArg(const NonTrivialPtrArg &o) : m_ptr(o.m_ptr) {}
};

struct ResourceId {
    int32_t m_id;
    ResourceId() {}
    ResourceId(int32_t id) : m_id(id) {}
    ResourceId(const ResourceId &o) : m_id(o.m_id) {}
};

template <typename T>
__forceinline const T &DsfMin(const T &a, const T &b) {
    return (a < b) ? a : b;
}

template <typename T>
struct ServiceSlotRef {
    T *ptr;
    __forceinline T *operator->() const { return ptr; }
};

template <typename T>
struct ServiceHandle {
    T *m_ptr;
    ServiceHandle() : m_ptr(0) {}
    ServiceHandle(T *p) : m_ptr(p) {}
};

// ============================================================================
// External engine singletons & helpers
// ============================================================================

struct SimClock120Hz {
    uint32_t m_frameTickAccumulatorReset; // +0x00
    float    m_interpAlpha;               // +0x04
    int32_t  m_tickCount120Hz;            // +0x08
};

struct ProfileBlobData {
    uint8_t m_pad00[0x28];
    uint8_t m_vibrationEnabled; // +0x28
    uint8_t m_pad29[0x17];      // total 0x40
};

struct ProfileManager {
    uint8_t         m_pad00[0xA4];
    ProfileBlobData m_players[2]; // +0xA4
};

class WwiseMotionManager {
public:
    void SetPlayerVibrationEnabled(bool8_t enabled, uint8_t playerIndex);
};

struct ShiftRequestManager {
    uint8_t m_pad00[0x40];
    void SubmitDynamicObject(const void *renderSubmission, void *ownerCallback);
};

struct ShiftRenderOwner {
    uint8_t             m_pad00[0x40];
    ShiftRequestManager m_requestManager; // +0x40
};

class Engine {
public:
    uint8_t             m_pad000[0x014];
    ShiftRenderOwner   *m_shiftRenderOwner;   // +0x014
    uint8_t             m_pad018[0x04C];
    WwiseMotionManager *m_wwiseMotionManager; // +0x064
    uint8_t             m_pad068[0x014];
    SimClock120Hz      *m_simClock120Hz;      // +0x07C
    uint8_t             m_pad080[0x2EC];
    ProfileManager     *m_profileManager;     // +0x36C

    static Engine * __cdecl GetSingleton();

    inline ShiftRenderOwner *GetShiftRenderOwnerVol() {
        return *reinterpret_cast<ShiftRenderOwner * volatile *>(&m_shiftRenderOwner);
    }
};

extern Engine *g_EngineSingleton;

__forceinline Engine *GetEngineSingleton() {
    if (g_EngineSingleton == 0) {
        g_EngineSingleton = Engine::GetSingleton();
    }
    return g_EngineSingleton;
}

inline ServiceSlotRef<WwiseMotionManager> GetWwiseMotionManagerRef() {
    ServiceSlotRef<WwiseMotionManager> ref;
    ref.ptr = GetEngineSingleton()->m_wwiseMotionManager;
    return ref;
}

inline ServiceSlotRef<ProfileManager> GetProfileManagerRef() {
    ServiceSlotRef<ProfileManager> ref;
    ref.ptr = GetEngineSingleton()->m_profileManager;
    return ref;
}

inline ServiceSlotRef<SimClock120Hz> GetSimClock120HzRef() {
    ServiceSlotRef<SimClock120Hz> ref;
    ref.ptr = GetEngineSingleton()->m_simClock120Hz;
    return ref;
}

inline ServiceSlotRef<ShiftRenderOwner> GetShiftRenderOwnerRef() {
    ServiceSlotRef<ShiftRenderOwner> ref;
    ref.ptr = GetEngineSingleton()->m_shiftRenderOwner;
    return ref;
}

extern void *g_PhysicsWorldHandle;

// ============================================================================
// Group 1: HinfProvider & HinfHeightGrid (0x00586140..0x00586A30)
// ============================================================================

extern void *g_HinfResourceTypeDesc;
extern void *g_vftable_ResourceWrapperBase;
extern void *g_vftable_SharedEmbeddedProvider;
extern void *g_vftable_HinfResourceWrapper;

struct IProviderBase {
    virtual void VSlot00() {}
};

struct ResourceWrapperData {
    void    *m_desc;     // +0x00 (provider +0x08)
    void    *m_data;     // +0x04 (provider +0x0C)
    uint32_t m_tag;      // +0x08 (provider +0x10)

    ResourceWrapperData(void *desc, uint32_t tag) : m_desc(desc), m_tag(tag) {}
};

struct ResourceWrapperBase : public ResourceWrapperData {
    virtual void VSlot00() {}

    ResourceWrapperBase(void *desc, uint32_t tag) : ResourceWrapperData(desc, tag) {}
};

struct HinfProvider : public IProviderBase, public ResourceWrapperBase {
    virtual void VSlot00() {}

    HinfProvider() : ResourceWrapperBase(&g_HinfResourceTypeDesc, 0x464E4948) {
        m_data = 0;
    }

    static ServiceHandle<HinfProvider> __cdecl Create();
};

struct HeightGridQuad {
    Vec4f m_v0; // +0x00
    Vec4f m_v1; // +0x10
    Vec4f m_v2; // +0x20
    Vec4f m_v3; // +0x30

    HeightGridQuad() {}
    HeightGridQuad(Vec4f v0, Vec4f v1, Vec4f v2, Vec4f v3);
};

class HinfHeightGrid {
public:
    float   m_heightSamples[841]; // +0x000
    int32_t m_sampleCount;        // +0xD24
    Vec4f   m_negOrigin;          // +0xD28
    int32_t m_gridWidth;          // +0xD38
    int32_t m_gridHeight;         // +0xD3C
    int32_t m_totalVertices;      // +0xD40
    float   m_cellSpacing;        // +0xD44

    void GetVertexWorldPos(Vec4f *out, int32_t vertexIndex);
    HeightGridQuad GetCellQuad(Vec4f pos);
    float SampleHeightWithQuad(Vec4f pos, HeightGridQuad *outQuad);
    float SampleHeight(Vec4f pos);
    float RaymarchWithQuad(Vec4f origin, Vec4f dir, float maxDist, Vec4f *outHitPos, HeightGridQuad *outQuad);
    float Raymarch(Vec4f origin, Vec4f dir, float maxDist, Vec4f *outHitPos);
};

// ============================================================================
// Group 2: TerrainHeightBsp (0x00587450..0x005876A0)
// ============================================================================

struct PackedTerrainPlane {
    uint16_t m_nxPacked; // +0x00
    uint16_t m_nzPacked; // +0x02
    int16_t  m_dPacked;  // +0x04
    uint16_t m_flags;    // +0x06

    void Unpack(Vec4f *outPlane) const;
};

struct TerrainBspNode {
    int16_t m_a;         // +0x00
    int16_t m_b;         // +0x02
    int16_t m_c;         // +0x04
    int8_t  m_posChild;  // +0x06
    int8_t  m_negChild;  // +0x07
};

struct TerrainBspLayer {
    const TerrainBspNode *m_nodes;        // +0x00
    const uint16_t       *m_planeIndices; // +0x04
};

struct TerrainBspResource {
    uint8_t                   m_pad00[0x48];
    const PackedTerrainPlane *m_planes; // +0x48
};

class TerrainHeightBspQuery {
public:
    const TerrainBspResource *m_resource; // +0x00
    uint32_t                  m_field04;  // +0x04
    uint32_t                  m_field08;  // +0x08
    void                     *m_field0C;  // +0x0C
    float                     m_worldX;   // +0x10
    float                     m_worldZ;   // +0x14
    float                     m_localX;   // +0x18
    float                     m_localZ;   // +0x1C

    void EvalLayerPlane(const TerrainBspLayer *layer, const PackedTerrainPlane **outPlane, float *outHeight);
};

// ============================================================================
// Group 3: ActiveLifeInputBehaviour & InputActionMap (0x00587780..0x005878F0)
// ============================================================================

class IActiveLifeInputConsumer {
public:
    virtual ~IActiveLifeInputConsumer() {}
    virtual void Update() = 0;
};

class IActiveLifeBehaviour {
public:
    virtual ~IActiveLifeBehaviour() {}
    virtual void Update() = 0;
};

class ActiveLifeInputBehaviour : public IActiveLifeBehaviour {
public:
    ClassFactoryPtr<InputActionMap>           m_inputActionMap; // +0x04
    ClassFactoryPtr<IActiveLifeInputConsumer> m_consumer;       // +0x08

    virtual ~ActiveLifeInputBehaviour();
    virtual void Update();
    ActiveLifeInputBehaviour *ScalarDeletingDtor(uint8_t flags);
};

// ============================================================================
// Group 4: CollisionSeverityTracker & CollisionSeverityMap (0x00587F30..0x00588220)
// ============================================================================

struct CollisionPairKey {
    uint32_t m_idA;
    uint32_t m_idB;

    __forceinline bool operator<(const CollisionPairKey &rhs) const {
        return (m_idA < rhs.m_idA) || (!(rhs.m_idA < m_idA) && (m_idB < rhs.m_idB));
    }
};

struct CollisionSeverityEntry {
    float    m_field00;   // +0x00
    float    m_timestamp; // +0x04
    float    m_field08;   // +0x08
    float    m_field0C;   // +0x0C
    uint32_t m_tier;      // +0x10

    __forceinline CollisionSeverityEntry()
        : m_field00(0.0f), m_timestamp(0.0f), m_field08(0.0f), m_field0C(0.0f), m_tier(0) {}
};

struct CollisionSeverityKV {
    CollisionPairKey       first;  // +0x00
    CollisionSeverityEntry second; // +0x08 (0x14 bytes -> total 0x1C = 7 dwords)

    CollisionSeverityKV() {}
    __forceinline CollisionSeverityKV(const CollisionPairKey &k, const CollisionSeverityEntry &v)
        : first(k), second(v) {}
};

struct CollisionSeverityNode {
    CollisionSeverityNode *m_prev;  // +0x00
    CollisionSeverityNode *m_next;  // +0x04
    CollisionSeverityKV    m_value; // +0x08 (0x1C bytes -> total 0x24)
};

struct CollisionSeverityIter {
    CollisionSeverityNode *m_node;
    CollisionSeverityIter() {}
    CollisionSeverityIter(CollisionSeverityNode *n) : m_node(n) {}
    CollisionSeverityIter(const CollisionSeverityIter &o) : m_node(o.m_node) {}
    __forceinline CollisionSeverityKV &operator*() const { return m_node->m_value; }
};

struct CollisionSeverityRange {
    CollisionSeverityNode *m_first;
    CollisionSeverityNode *m_second;
};

struct CollisionSeveritySentinel {
    CollisionSeverityNode *m_prev;
    CollisionSeverityNode *m_next;

    __forceinline CollisionSeveritySentinel() {
        *reinterpret_cast<CollisionSeverityNode * volatile *>(&m_prev) =
            reinterpret_cast<CollisionSeverityNode *>(this);
    }
};

class CollisionSeverityMap {
public:
    CollisionSeverityNode    *m_poolFreeHead;                          // +0x00
    uint32_t                  m_poolFreeCount;                         // +0x04
    uint32_t                  m_activeCount;                           // +0x08
    uint8_t                   m_nodesStorage[6 * sizeof(CollisionSeverityNode)]; // +0x0C (6 * 0x24 = 0xD8 -> ends at +0xE4)
    CollisionSeveritySentinel m_sentinel;                              // +0xE4

    CollisionSeverityNode *End() {
        return reinterpret_cast<CollisionSeverityNode *>(&m_sentinel);
    }

    __forceinline void Reset() {
        _ReadWriteBarrier();
        m_poolFreeHead = reinterpret_cast<CollisionSeverityNode *>(m_nodesStorage);
        _ReadWriteBarrier();
        CollisionSeverityNode *end = End();
        m_poolFreeCount = 0;
        m_activeCount = 0;
        m_sentinel.m_next = end;
        m_sentinel.m_prev = end;
    }

    __forceinline CollisionSeverityNode *Erase(CollisionSeverityNode *node) {
        CollisionSeverityNode *prev = node->m_prev;
        CollisionSeverityNode *next = node->m_next;
        prev->m_next = next;
        next->m_prev = prev;
        _ReadWriteBarrier();
        node->m_prev = m_poolFreeHead;
        m_poolFreeHead = node;
        ++m_poolFreeCount;
        --m_activeCount;
        return next;
    }

    CollisionSeverityRange EqualRange(const CollisionPairKey &key);
    CollisionSeverityIter InsertBefore(CollisionSeverityNode *pos, const CollisionSeverityKV &kv);
    CollisionSeverityEntry &FindOrInsert(const CollisionPairKey &key);
};

class CollisionSeverityTracker {
public:
    uint32_t             m_field00;           // +0x00
    CollisionSeverityMap m_map;               // +0x04 (size 0xEC -> ends at +0xF0)
    uint32_t             m_padF0;             // +0xF0
    float                m_tierThresholds[2]; // +0xF4, +0xF8 (tiers 2 and 3)
    float                m_w0;                // +0xFC
    float                m_w1;                // +0x100
    float                m_w2;                // +0x104
    float                m_w3;                // +0x108
    float                m_w4;                // +0x10C
    float                m_w5;                // +0x110

    CollisionSeverityTracker();
    bool QueryTier(uint32_t idA, uint32_t idB, uint32_t *outTier);
};

#define COLLISION_TRACKER_STATIC_ASSERT(cond, name) typedef char collision_tracker_##name[(cond) ? 1 : -1]
COLLISION_TRACKER_STATIC_ASSERT(offsetof(CollisionSeverityTracker, m_tierThresholds) == 0xF4, tier2);
COLLISION_TRACKER_STATIC_ASSERT(offsetof(CollisionSeverityTracker, m_tierThresholds) + sizeof(float) == 0xF8, tier3);
COLLISION_TRACKER_STATIC_ASSERT(sizeof(((CollisionSeverityTracker *)0)->m_tierThresholds) == 8, thresholds_size);
COLLISION_TRACKER_STATIC_ASSERT(offsetof(CollisionSeverityTracker, m_w0) == 0xFC, first_weight);
COLLISION_TRACKER_STATIC_ASSERT(sizeof(CollisionSeverityTracker) == 0x114, size);
#undef COLLISION_TRACKER_STATIC_ASSERT

// ============================================================================
// Group 5: MotionRumbleService (0x00588310..0x00588400)
// ============================================================================

class MotionRumbleService {
public:
    bool m_playerEnabled[2]; // +0x00

    void SetPlayerEnabled(int32_t playerIndex, bool enabled);
    void SetAllPlayersEnabled(bool enabled);
    void EnableAllPlayers();
};

// ============================================================================
// Group 6: PropTypeProxy, PropFragmentProxy, PropSystem & RuntimeProp
// ============================================================================

struct PropMassPreset {
    float m_mass;
    float m_inertia[3];
};

extern PropMassPreset g_PropMassPresetLight;
extern PropMassPreset g_PropMassPresetMedium;
extern PropMassPreset g_PropMassPresetHeavy;
extern float          g_PropBreakThresholdPreset0;
extern float          g_PropBreakThresholdPreset1;

struct PropPhysicsShapeDesc {
    uint32_t m_shapeId; // +0x00
    float    m_mass;    // +0x04
    Vec3f    m_inertia; // +0x08
};

extern bool8_t __cdecl PhysicsWorld_LookupPropShape(void *world, int32_t resourceId, const PropPhysicsShapeDesc *desc, uint32_t *outShapeId);

struct PropFragmentRecord {
    uint8_t  m_pad00[0x48];
    uint32_t m_shapeId;      // +0x48
    uint16_t m_massIndex;    // +0x4C
    uint8_t  m_pad4E;        // +0x4E
    uint8_t  m_massPreset;   // +0x4F
    uint8_t  m_physicsMode;  // +0x50
};

struct PropFragmentMassEntry {
    Vec3f m_inertia;
    float m_mass;
};

struct PropFragmentProxy {
    PropResourceHeader *m_resource; // +0x00
    PropFragmentRecord *m_fragment; // +0x04
    float              *m_massPtr;  // +0x08

    void Init(PropResourceHeader *resource, PropFragmentRecord *fragment);
    static PropPhysicsShapeDesc __stdcall BuildPhysicsShapeDesc(const PropFragmentProxy *proxy);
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

struct Vec4fOps : public Vec4f {
    static __forceinline Vec4fOps Subtract(const Vec4f &lhs, const Vec4f &rhs) {
        Vec4fOps r;
        r.y = lhs.y - rhs.y;
        r.x = lhs.x - rhs.x;
        r.z = lhs.z - rhs.z;
        r.w = 0.0f;
        return r;
    }
};

struct Mat44fOps : public Mat44f {
    void InvertRigidAffine(const Mat44f *src);
};

struct PropTypeProxy {
    Mat44fOps           m_invLocalMat;         // +0x00
    PropResourceHeader *m_resource;            // +0x40
    PropTypeRecord     *m_typeRecord;          // +0x44
    PropTypeOverrides   m_overrides;           // +0x48
    uint8_t            *m_flagsPtr;            // +0x58
    uint8_t            *m_field5CPtr;          // +0x5C
    float              *m_massPtr;             // +0x60
    float              *m_breakThresholdPtr;   // +0x64
    float              *m_shatterThresholdPtr; // +0x68
    uint8_t             m_smashByPlayerOnly;   // +0x6C
    uint8_t             m_pad6D[3];            // +0x6D (total 0x70)

    __declspec(noinline) void Init(PropResourceHeader *resource, PropTypeRecord *typeRecord);
    void ApplyOverrides(const PropTypeOverrides *overrides);
    const float *GetMatrixRow(int32_t index) const;
    uint64_t GetUid64() const;
    ResourceId GetResourceId() const;
    const PropTypeOverrides *GetOverridesPtr() const;
    static int32_t __cdecl CountAttachableChildren(const PropTypeProxy *proxy);
    static PropPhysicsShapeDesc __stdcall BuildPhysicsShapeDesc(const PropTypeProxy *proxy);
};

class MmDk_IDisplay {
public:
    void NoOpVslot55(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
};

struct RuntimeProp;

struct RuntimePropPoolList : public FixedPoolList<RuntimeProp *, 70> {
    __forceinline void PushBack(RuntimeProp * const &val) {
        IntrusiveNode<RuntimeProp *> *slot = static_cast<IntrusiveNode<RuntimeProp *> *>(pool_free_head);
        if (free_count != 0) {
            IntrusiveNode<RuntimeProp *> *nextFree = slot->prev;
            new (&slot->value) RuntimeProp *(val);
            --free_count;
            pool_free_head = nextFree;
        } else {
            new (&slot->value) RuntimeProp *(val);
            pool_free_head = static_cast<IntrusiveNode<RuntimeProp *> *>(pool_free_head) + 1;
        }
        IntrusiveNode<RuntimeProp *> *sent = reinterpret_cast<IntrusiveNode<RuntimeProp *> *>(&sentinel);
        IntrusiveNode<RuntimeProp *> *prev = sent->prev;
        ++active_count;
        slot->prev = prev;
        slot->next = sent;
        sent->prev->next = slot;
        sent->prev = slot;
    }
};
struct PropHandle {
    RuntimeProp *m_prop;       // +0x00
    int32_t      m_generation; // +0x04
};

struct RuntimePropRenderSubmission {
    uint8_t  m_data[0x40]; // +0x00
    uint32_t m_flags;      // +0x40
    uint32_t m_pad44[3];   // +0x44 (total 0x50)
};

// Both list sentinels contain just the links shared by the pool slots.
struct RuntimePropLink {
    RuntimePropLink *m_next; // +0x00
    RuntimePropLink *m_prev; // +0x04
};

struct RuntimeProp : public RuntimePropLink {
    Mat44f         m_currentWorldMat;        // +0x008
    Mat44f         m_prevWorldMat;           // +0x048
    Vec4f          m_linearVelPerTick;       // +0x088
    Vec4f          m_angularVelPerTick;      // +0x098
    Vec4f          m_attachedSwayOffset;     // +0x0A8
    Vec4f          m_attachLocalOffset;      // +0x0B8
    PropTypeProxy  m_propTypeProxy;          // +0x0C8 (0x70 bytes -> ends at +0x138)
    void          *m_smashCallbackIface;     // +0x138
    uint32_t       m_pad13C;                 // +0x13C
    void          *m_physicsBody;            // +0x140
    int32_t        m_sectorId;               // +0x144
    uint8_t        m_flags;                  // +0x148
    uint8_t        m_savedPhysicsMotionState;// +0x149
    uint8_t        m_interpSteps;            // +0x14A
    uint8_t        m_isPhysicsAttached;      // +0x14B
    Mat44f         m_attachLocalMat;         // +0x14C
    void          *m_parentVehicle;          // +0x18C
    uint32_t       m_interpTickCounter;      // +0x190
    int32_t        m_generation;             // +0x194
    int32_t        m_modelUidIndex;          // +0x198
    PropHandle     m_supportingPropHandle;   // +0x19C
    float          m_userData;               // +0x1A4
    float          m_lodScreenMetric;        // +0x1A8
    uint8_t        m_isAnimatedFixedStep;    // +0x1AC
    uint8_t        m_pad1AD[3];              // +0x1AD (total 0x1B0)

    void SnapshotTransform();
    void Destroy(uint32_t arg);
    Mat44fEx GetTransformReturnOut();
    void BuildRenderSubmission(RuntimePropRenderSubmission *outSub);
};

struct PropEventPayload {
    uint32_t          m_eventType;   // +0x00
    PropSmashContext *m_context;     // +0x04
};

struct PropDestroyEventContext {
    PropSmashContext m_context;    // +0x00
    PropHandle       m_propHandle; // +0x40

    __forceinline PropDestroyEventContext(RuntimeProp *prop) {
        m_propHandle.m_generation = prop->m_generation;
        m_propHandle.m_prop = prop;
    }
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

class IReplayPropEventRecorder {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot08() = 0;
    virtual void OnDestroyProp(RuntimeProp *prop, int32_t generation) = 0; // +0x0C
    virtual void VSlot10() = 0;
    virtual void VSlot14() = 0;
    virtual void VSlot18() = 0;
    virtual void OnDetachProp(RuntimeProp *prop, int32_t generation, uint32_t impulseArg) = 0; // +0x1C
    virtual void OnSetIndestructible(RuntimeProp *prop, int32_t generation, uint32_t value) = 0; // +0x20
    virtual void OnSetSmashByPlayerOnly(RuntimeProp *prop, int32_t generation, uint32_t value) = 0; // +0x24
    virtual void OnSetBreakThreshold(RuntimeProp *prop, int32_t generation, int32_t tier) = 0; // +0x28
};

class IPropVisitor {
public:
    virtual void VSlot00() = 0;
    virtual bool8_t OnProp(PropHandle handle, float distSq) = 0; // +0x04
};

class SceneResource {
public:
    void SetPropTypeDisabledMask(uint64_t propTypeHash, bool8_t enabled);
};

struct AttachedPropNode {
    AttachedPropNode *m_prev; // +0x00
    AttachedPropNode *m_next; // +0x04
    RuntimeProp      *m_prop; // +0x08
};

struct AttachedPropListSentinel {
    AttachedPropNode *m_prev; // +0x00
    AttachedPropNode *m_next; // +0x04
};

class PropSystem {
public:
    void                     *m_vftable;                 // +0x0000
    void                     *m_secondaryVftable;        // +0x0004
    PropEventListenerEntry    m_eventListeners[33];      // +0x0008 (33 * 8 = 0x108 -> ends at +0x110)
    int32_t                   m_eventListenerCount;      // +0x0110
    uint8_t                   m_pad114[0x0C];            // +0x0114
    uint64_t                  m_disabledPropTypes[5];    // +0x0120 (5 * 8 = 0x28 -> ends at +0x148)
    uint8_t                   m_disabledPropTypeCount;   // +0x0148
    uint8_t                   m_pad149[0x4F];            // +0x0149..+0x0197
    RuntimeProp               m_runtimePropPool[70];     // +0x0198 (70 * 0x1B0 = 0x7620 -> ends at +0x77B8)
    RuntimePropLink           m_freePropListSentinel;    // +0x77B8
    RuntimePropLink           m_activePropListSentinel;  // +0x77C0
    uint8_t                   m_pad77C8[0x354];          // +0x77C8..+0x7B1B
    AttachedPropListSentinel  m_attachedPropListSentinel;// +0x7B1C
    void                     *m_attachedPropCallbackVt;  // +0x7B24
    IReplayPropEventRecorder *m_replayPropEventRecorder; // +0x7B28

    int32_t ValidateHandle(PropHandle handle);
    void SetPropIndestructible(PropHandle *handle, uint32_t value);
    void SetPropSmashByPlayerOnly(PropHandle *handle, uint32_t value);
    void SetPropBreakThreshold(PropHandle *handle, int32_t tier);
    void SetRuntimePropUserData(PropHandle handle, float userData);
    bool8_t FindAttachedProps(NonTrivialPtrArg<void> vehicle, IPropVisitor *visitor);
    void ApplyDisabledTypesToSector(NonTrivialPtrArg<SceneResource> sector);
    void DestroyRuntimePropInternal(RuntimeProp *prop, uint32_t arg);
    void UpdateActivePropVisuals();
    void DetachRuntimePropInternal(RuntimeProp *prop, uint32_t arg);
    void DetachRuntimeProp(PropHandle *handle, uint32_t arg);
    void InterpolateRuntimePropTransform(RuntimeProp *prop, const void *arg4, uint32_t arg5);
    void SetRuntimePropTransformStep(PropHandle handle, const void *arg4, uint32_t arg5);
    void DeleteRuntimeProp(PropHandle handle, uint32_t arg);
    bool8_t EnumerateActiveRuntimeProps(IPropVisitor *visitor);
    bool8_t FindRuntimeProps(const Vec4f *center, float radius, IPropVisitor *visitor);
    void CollectAttachedPropsForVehicle(NonTrivialPtrArg<void> vehicle, RuntimePropPoolList *outList);
    void SubmitRenderPrimitives();
};

typedef char assert_runtime_prop_link_size[sizeof(RuntimePropLink) == 0x08 ? 1 : -1];
typedef char assert_runtime_prop_next[offsetof(RuntimeProp, m_next) == 0x00 ? 1 : -1];
typedef char assert_runtime_prop_prev[offsetof(RuntimeProp, m_prev) == 0x04 ? 1 : -1];
typedef char assert_runtime_prop_matrix[offsetof(RuntimeProp, m_currentWorldMat) == 0x08 ? 1 : -1];
typedef char assert_runtime_prop_generation[offsetof(RuntimeProp, m_generation) == 0x194 ? 1 : -1];
typedef char assert_runtime_prop_stride[sizeof(RuntimeProp) == 0x1B0 ? 1 : -1];
typedef char assert_runtime_prop_pool[offsetof(PropSystem, m_runtimePropPool) == 0x198 ? 1 : -1];
typedef char assert_free_prop_list[offsetof(PropSystem, m_freePropListSentinel) == 0x77B8 ? 1 : -1];
typedef char assert_active_prop_list[offsetof(PropSystem, m_activePropListSentinel) == 0x77C0 ? 1 : -1];

#endif // DSF_SPIKE_HINF_PROP_SYSTEM_H
