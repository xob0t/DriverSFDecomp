#ifndef DSF_SPIKE_SKYDOME_ANIMATED_PROP_H
#define DSF_SPIKE_SKYDOME_ANIMATED_PROP_H

#include "dsf_decomp.h"
#include "world/PhysicsFragmentPool.h"
#include "common/DeletionListenerPtr.h"
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <intrin.h>

extern void * __cdecl GameAllocator_Allocate(size_t size);
extern void __cdecl GameAllocator_Free(void *ptr);

inline void * __cdecl operator new(size_t, void *p) {
    return p;
}
inline void __cdecl operator delete(void *, void *) {
}

// ============================================================================
// Common Small POD Wrappers & Math Helpers
// ============================================================================

struct GameVehicle;

struct VehiclePtr {
    GameVehicle *m_ptr;
    VehiclePtr() {}
    VehiclePtr(GameVehicle *p) : m_ptr(p) {}
    VehiclePtr(const VehiclePtr &o) : m_ptr(o.m_ptr) {}
    __forceinline GameVehicle *operator->() const { return m_ptr; }
};

struct OwnerTag {
    uint32_t m_id;
};

extern uint32_t __cdecl Hash_ComputeCrc32DefaultSeed(const void *data, uint32_t len);
extern const char g_EmptyString[];

struct NameHash {
    uint32_t m_hash;

    __forceinline NameHash() {}
    __forceinline explicit NameHash(const char *s) {
        m_hash = Hash_ComputeCrc32DefaultSeed(s, strlen(s));
    }
};

struct Vec4fInit {
    union {
        struct { float x, y, z, w; };
        float    m[4];
        uint32_t u[4];
    };

    Vec4fInit() {}
    Vec4fInit(float vx, float vy, float vz, float vw) {
        x = vx;
        y = vy;
        z = vz;
        w = vw;
    }
};

extern void __cdecl Mat4_Lerp(Mat44fEx *out, const Mat44fEx *a, const Mat44fEx *b, float t);
extern Vec4f * __cdecl WorldLight_ComputeHeightAttenuatedAmbient(
    Vec4f *outColor,
    const Vec4f *fogParamsA,
    const Vec4f *fogParamsB,
    const Vec4f *worldPos,
    const Mat44fEx *mat);

struct RenderBoundsBox {
    Vec4f m_origin; // +0x00
    Vec4f m_axisX;  // +0x10
    Vec4f m_axisY;  // +0x20
    Vec4f m_axisZ;  // +0x30

    void TransformByMatrix(const Mat44fEx *mat);
};

extern const RenderBoundsBox *g_ModelBoundsTable[];

struct FragmentRenderSubmission {
    RenderBoundsBox   m_bounds;  // +0x00 (0x40 bytes)
    uint32_t volatile m_flags;   // +0x40
    void             *m_userPtr; // +0x44
    uint32_t          m_pad48[2];
};

// ============================================================================
// Global UID Table
// ============================================================================

struct UidTable {
    int32_t Insert(uint64_t uid);
};

extern UidTable g_UidTable;

// ============================================================================
// Engine Singletons & Services
// ============================================================================

template <typename T>
struct ServiceSlotRef {
    T *ptr;
    __forceinline T *operator->() const { return ptr; }
};

struct __declspec(align(8)) SpoolCentrePos {
    float x;
    float z;
};

struct SimClock120Hz {
    uint32_t m_frameTickAccumulatorReset; // +0x00
    float    m_interpAlpha;               // +0x04
    int32_t  m_tickCount120Hz;            // +0x08
};

struct ShiftRenderOwner {
    int32_t GetActiveViewportIndexClamped();
};

struct EnvironmentLightingState {
    void GetFogShaderParams(Vec4f *outA, Vec4f *outB);
};

struct CityViewportSlot {
    uint32_t                            m_pad00;
    EnvironmentLightingState * volatile m_envLighting; // +0x0004
    uint8_t                             m_pad08[0x2EA8]; // total 0x2EB0
};

struct CityState {
    CityViewportSlot m_viewports[2];
};

struct AnodEntry;

class AnodProvider {
public:
    AnodEntry *FindOwnedWrapper(uint64_t uid);
};

struct UidlManager {
    uint64_t LookupUidByHash(const NameHash *hash);
};

struct SpolProvider {
    uint16_t FindPackageIndexByUid(uint64_t uid);
};

struct ShiftTerrainManager {
    uint8_t         m_pad00000[0x165C0];
    SpoolCentrePos *m_spoolCentres[2];    // +0x165C0
    int32_t         m_spoolCentreCount;   // +0x165C8
    SpoolCentrePos *m_primarySpoolCentre; // +0x165CC
};

struct SpoolSystem {
    void UnrequestEntityWrapper(int32_t category, uint16_t entityId, uint32_t arg3, uint32_t arg4);
    void RequestEntityChecked(int32_t category, uint16_t entityId, uint32_t arg3, uint32_t arg4);
    bool IsLoaded(int32_t category, uint16_t entityId);
};

struct CityInitData {
    uint8_t m_pad000[0x450];
    char    m_defaultSkyDomeName[64]; // +0x450

    static CityInitData * __cdecl GetSingleton();
};

struct GlutProvider {
    uint64_t LookupUidByIndex(uint32_t index);
};

class PropFragmentManager;
class Engine;

extern Engine *g_EngineSingleton;

class Engine {
public:
    uint8_t                 m_pad000[0x014];
    ShiftRenderOwner       *m_shiftRenderOwner;    // +0x014
    uint8_t                 m_pad018[0x064];
    SimClock120Hz          *m_simClock120Hz;       // +0x07C
    uint8_t                 m_pad080[0x0F0];
    AnodProvider * volatile m_anodProvider;        // +0x170
    uint8_t                 m_pad174[0x024];
    UidlManager * volatile  m_uidlManager;         // +0x198
    uint8_t                 m_pad19C[0x03C];
    SpolProvider * volatile m_spolProvider;        // +0x1D8
    uint8_t                 m_pad1DC[0x024];
    ShiftTerrainManager    *m_shiftTerrainManager; // +0x200
    SpoolSystem            *m_spoolSystem;         // +0x204
    uint8_t                 m_pad208[0x040];
    PropFragmentManager    *m_propFragmentManager; // +0x248
    uint8_t                 m_pad24C[0x0E8];
    CityState              *m_cityState;           // +0x334
    uint8_t                 m_pad338[0x084];
    GlutProvider           *m_cityGlutProvider;    // +0x3BC

    static Engine * __cdecl GetSingleton();

    template <typename T>
    static inline ServiceSlotRef<T> GetServiceRef(T * Engine::*member) {
        if (g_EngineSingleton == 0) {
            g_EngineSingleton = Engine::GetSingleton();
        }
        ServiceSlotRef<T> ref;
        ref.ptr = g_EngineSingleton->*member;
        return ref;
    }
};

__forceinline Engine *GetEngineSingleton() {
    if (g_EngineSingleton == 0) {
        g_EngineSingleton = Engine::GetSingleton();
    }
    return g_EngineSingleton;
}

// ============================================================================
// Physics Body & Constraint Externs
// ============================================================================

extern void     __cdecl PhysicsBody_Destroy(void *body);
extern Mat44fEx __cdecl PhysicsBody_GetTransform(void *body);
extern Mat44fEx * __cdecl PhysicsBody_GetTransformOut(Mat44fEx *out, void *body);
extern void     __cdecl PhysicsConstraint_Destroy(void *constraint, uint32_t flag);
extern void     __cdecl PhysicsConstraint_SetLimitA(void *constraint, float a, float b, int32_t type);
extern void     __cdecl PhysicsConstraint_SetLimitB(void *constraint, float a, float b, int32_t type);
extern void     __cdecl PhysicsConstraint_SetAngular(void *constraint, float val, int32_t flag);

// ============================================================================
// Listener Pair Array
// ============================================================================

struct ListenerPair {
    void *m_key;
    void *m_userData;
};

struct ListenerPairArray {
    ListenerPair m_entries[2]; // +0x00
    int32_t      m_count;      // +0x10

    void RemoveByKey(void *key);
};

// ============================================================================
// Prop Fragments & Pools
// ============================================================================

struct RenderListSentinel {
    RenderListSentinel *m_next;
    RenderListSentinel *m_prev;
};

extern RenderListSentinel g_VehicleShadowManager_ListHead;

class IPropSystemListenerBase {
public:
    virtual ~IPropSystemListenerBase() {}
};

class __declspec(novtable) ShiftRenderableNodeBase {
public:
    RenderListSentinel * volatile m_next; // +0x04
    RenderListSentinel * volatile m_prev; // +0x08
    void              (*m_callback)();    // +0x0C

    __forceinline ShiftRenderableNodeBase(void (*callback)())
        : m_callback(callback) {
        RenderListSentinel *self = reinterpret_cast<RenderListSentinel *>(const_cast<RenderListSentinel **>(&m_next));
        m_prev = g_VehicleShadowManager_ListHead.m_prev;
        m_next = &g_VehicleShadowManager_ListHead;
        g_VehicleShadowManager_ListHead.m_prev->m_next = self;
        g_VehicleShadowManager_ListHead.m_prev = self;
    }
    virtual ~ShiftRenderableNodeBase() {}
};

struct GameVehicle {
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);
};

struct BallisticPropFragment {
    Mat44fEx m_worldMat;       // +0x00 (0x40 bytes)
    uint8_t  m_pad40[0x40];    // +0x40
    int32_t  m_modelUidIndex;  // +0x80
    int32_t  m_remainingTicks; // +0x84
    uint32_t m_ownerTag;       // +0x88
    uint8_t  m_pad8C[0x0C];    // total 0x98

    void MarkExpired();
    void BuildRenderSubmission(FragmentRenderSubmission *outSub);
};

struct StaticPropFragmentDesc {
    Mat44fEx m_worldMat; // +0x00
    uint64_t m_modelUid; // +0x40
    uint32_t m_ownerTag; // +0x48
};

struct StaticPropFragment {
    Mat44fEx m_worldMat;      // +0x00 (0x40 bytes)
    uint64_t m_modelUid;      // +0x40
    int32_t  m_modelUidIndex; // +0x48
    uint8_t  m_flag4C;        // +0x4C
    uint8_t  m_pad4D[3];      // +0x4D
    uint32_t m_ownerTag;      // +0x50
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

struct VehiclePartFragmentPool : public FragmentPoolList<VehiclePartFragment, 5> {
    Node *AllocVehiclePartNodeCopy(const VehiclePartFragment &val);
    void SpliceNodeBefore(Iter pos, VehiclePartFragmentPool *src, Iter node);
};

class PropFragmentManager : public IPropSystemListenerBase, public ShiftRenderableNodeBase {
public:
    virtual ~PropFragmentManager();
    PropFragmentManager *ScalarDeletingDtor(uint8_t flags);
    bool CanUnregisterVehicleListener(VehiclePtr vehicle, const VehiclePartFragment *exclude);
    bool IsPropFragmentWithinSpoolRadius(const IntrusiveNode<BallisticPropFragment> *node, float maxDistSq);
    bool IsVehiclePartFragmentWithinSpoolRadius(const IntrusiveNode<VehiclePartFragment> *node, float maxDistSq);
};

inline DeletionListenerPtr::DeletionListenerPtr(PropFragmentManager *p)
    : ptr(static_cast<ShiftRenderableNodeBase *>(p)) {}

// ============================================================================
// Vehicle Damage Part List
// ============================================================================

struct VehicleDamagePartEntry {
    uint8_t m_data[0x18];
};

struct VehicleDamagePartList {
    VehicleDamagePartEntry m_entries[13]; // +0x000 (13 * 0x18 = 0x138)
    int32_t                m_count;       // +0x138

    VehicleDamagePartList &operator=(const VehicleDamagePartList &src);
};

// ============================================================================
// SkyDomeManager
// ============================================================================

extern bool8_t __cdecl SkyLua_IsEnabled();
extern void __cdecl SkyDomeManager_CleanupCallback();

struct ReplayMoodEventClient {
    void RecordSetSkyDome(const NameHash *hash);
};

class SkyDomeManager : public ShiftRenderableNodeBase {
public:
    Vec4fInit              m_centerPos;       // +0x10
    int32_t                m_modelUidIndex;   // +0x20
    bool8_t                m_isBound;         // +0x24
    uint8_t                m_pad25[3];        // +0x25
    float                  m_yawAngle;        // +0x28
    float                  m_field2C;         // +0x2C
    float                  m_field30;         // +0x30
    NameHash               m_nameHash;        // +0x34
    uint64_t               m_requestedUid;    // +0x38
    uint16_t               m_spoolEntityId;   // +0x40
    bool8_t                m_isSpooledLoaded; // +0x42
    uint8_t                m_pad43;           // +0x43
    ReplayMoodEventClient *m_replayMoodClient;// +0x44

    SkyDomeManager();
    virtual ~SkyDomeManager() {}

    void InitSelfRef(SkyDomeManager **outSelf);
    void UnloadSkyDome();
    __declspec(noinline) void RequestSkyDomeByUid(uint64_t uid);
    bool8_t IsSkyDomeLoaded();
    void PreRenderUpdate();
    void SubmitToRenderOwner();
    void Render(void *renderCtx, void *arg2, void *arg3);
    void RenderCallback(void *renderCtx, void *unusedArg, void *arg2, void *arg3);
    __declspec(noinline) bool RequestSkyDomeByName(const NameHash *nameHash);
    __declspec(noinline) void ResolveAndBindModel();
    void EnsureBound(float dt);
};

// ============================================================================
// AnimatedPropManager
// ============================================================================

struct PropHandle {
    void    *m_prop;       // +0x00
    int32_t  m_generation; // +0x04
};

struct AnimatedPropInstance;

struct AnimatedPropHandle {
    AnimatedPropInstance *m_instance;   // +0x00
    int32_t               m_generation; // +0x04
};

extern AnimatedPropHandle g_InvalidAnimatedPropHandle;

struct AnimatedPropListNode {
    AnimatedPropListNode *m_next; // +0x00
    AnimatedPropListNode *m_prev; // +0x04

    __forceinline AnimatedPropListNode() {
        m_prev = this;
        m_next = this;
    }

    __forceinline ~AnimatedPropListNode() {
        m_prev->m_next = m_next;
        m_next->m_prev = m_prev;
        m_next = this;
        m_prev = this;
    }

    __forceinline bool IsEmpty() const {
        return m_next == this && m_prev == this;
    }

    __forceinline void InsertBefore(AnimatedPropListNode *node) {
        if (this != node) {
            node->m_prev->m_next = node->m_next;
            node->m_next->m_prev = node->m_prev;
            node->m_next = this;
            node->m_prev = m_prev;
            node->m_prev->m_next = node;
            node->m_next->m_prev = node;
        }
    }
};

struct AnimatedPropInstance : public AnimatedPropListNode {
    uint8_t m_pad08[0xB8];    // +0x08..+0xBF
    int32_t m_playbackState;  // +0xC0
    uint8_t m_padC4[0x0C];    // +0xC4..+0xCF
    int32_t m_generation;     // +0xD0
    uint8_t m_padD4[0x08];    // +0xD4..+0xDB (total 0xDC)

    AnimatedPropInstance();
    ~AnimatedPropInstance();
    void Release();
    void Update(const SpoolCentrePos *centre, float maxDistSq);
};

class IPropSmashCallback {
public:
    virtual ~IPropSmashCallback() {}
    virtual void VSlot04() = 0;
    virtual void VSlot08() = 0;
    virtual void OnDestroy(PropHandle handle, AnimatedPropInstance *userData) = 0; // +0x0C
};

class AnimatedPropManager : public IPropSmashCallback {
public:
    AnimatedPropInstance m_instances[30];       // +0x0004 (30 * 0xDC = 0x19C8)
    AnimatedPropListNode m_freeListSentinel;    // +0x19CC
    AnimatedPropListNode m_activeListSentinel;  // +0x19D4
    float                m_halfRateAccumulator; // +0x19DC

    AnimatedPropManager();
    virtual ~AnimatedPropManager();
    AnimatedPropManager *ScalarDeletingDtor(uint8_t flags);

    virtual void VSlot04() {}
    virtual void VSlot08() {}
    virtual void OnDestroy(PropHandle handle, AnimatedPropInstance *userData);

    void StartPlayback(AnimatedPropHandle handle);
    AnimatedPropHandle EvictOldestIfFull(uint32_t unused1, uint32_t unused2);
    void ReleaseInstance(AnimatedPropInstance *inst);
    __declspec(noinline) void ClearAll();
    void Init();
    void DestroyByHandle(AnimatedPropHandle handle);
    void Tick();
    bool HasAnimationData(uint64_t uid, void **outWrapper);
};

#endif // DSF_SPIKE_SKYDOME_ANIMATED_PROP_H
