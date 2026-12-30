#ifndef DSF_SPIKE_SKYDOME_ANIMATED_PROP_H
#define DSF_SPIKE_SKYDOME_ANIMATED_PROP_H

#include "world/PhysicsWorld.h"
#include "common/HashCrc32.h"
#include "common/dsf_base.h"
#include "world/BallisticPropFragment.h"
#include "world/PhysicsFragmentPool.h"
#include "common/DeletionListenerPtr.h"
#include "world/AnimatedPropManager.h"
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
struct MoodState;

struct VehiclePtr {
    GameVehicle *m_ptr;
    VehiclePtr() {}
    VehiclePtr(GameVehicle *p) : m_ptr(p) {}
    VehiclePtr(const VehiclePtr &o) : m_ptr(o.m_ptr) {}
    __forceinline GameVehicle *operator->() const { return m_ptr; }
};

#include "world/PropFragmentCommon.h"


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

    void TransformByMatrix(const Mat44Ex *mat);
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
    uint64_t m_entries[1];

    int32_t Insert(uint64_t uid);
};

extern UidTable g_UidTable;

// ============================================================================
// Engine Singletons & Services
// ============================================================================

#include "common/ServiceSlotRef.h"

#include "world/SpoolCentrePos.h"

#include "common/SimClock120Hz.h"

struct ShiftRenderOwner {
    int32_t GetActiveViewportIndexClamped();
};

#include "render/EnvironmentLightingState.h"

struct CityViewportSlot {
    uint32_t                            m_pad00;
    EnvironmentLightingState * volatile m_envLighting; // +0x0004
    uint8_t                             m_pad08[0x2EA8]; // total 0x2EB0
};

struct CityState {
    CityViewportSlot m_viewports[2];
};

// This unit supplies placement new above and has no CRT allocation dependency.
#define DSF_WORLD_HAS_PLACEMENT_NEW
#include "world/AnodProvider.h"
#undef DSF_WORLD_HAS_PLACEMENT_NEW

class UidlManager {
public:
    uint64_t LookupUidByHash(const uint32_t *hash);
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

struct GlutTable {
    uint32_t m_count;
    uint16_t *m_ids;
    uint64_t *m_uids;
    __declspec(noinline) uint64_t FindUidByIndex(uint32_t index) const;
};

struct GlutProvider {
    uint8_t m_pad_00[0x0C];
    uint8_t m_isLoaded;
    uint8_t m_pad_0D[3];
    GlutTable *m_table;
    __declspec(noinline) uint64_t LookupUidByIndex(uint32_t index);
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

#include "world/RenderListSentinel.h"

extern RenderListSentinel g_VehicleShadowManager_ListHead;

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
    void *m_vftable; // +0x00
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);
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
    VehiclePartFragmentPool() {}
    void ClearVehicleParts();
    Node *AllocVehiclePartNodeCopy(const VehiclePartFragment &val);
    void SpliceNodeBefore(Iter pos, VehiclePartFragmentPool *src, Iter node);
};

class __declspec(align(8)) PropFragmentManager : public IPropSystemListenerBase, public ShiftRenderableNodeBase {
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
    void EnsureBound(MoodState *activeMood);
};

#define DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(cond, name) typedef char dsf_skydome_anim_prop_sa_##name[(cond) ? 1 : -1]
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(sizeof(GlutTable) == 0x0C, GlutTable_size);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(GlutTable, m_count) == 0, GlutTable_m_count);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(GlutTable, m_ids) == 4, GlutTable_m_ids);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(GlutTable, m_uids) == 8, GlutTable_m_uids);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(sizeof(GlutProvider) == 0x14, GlutProvider_size);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(GlutProvider, m_isLoaded) == 0x0C, GlutProvider_m_isLoaded);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(GlutProvider, m_table) == 0x10, GlutProvider_m_table);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(sizeof(RenderBoundsBox) == 0x40, RenderBoundsBox_size);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(RenderBoundsBox, m_origin) == 0, RenderBoundsBox_m_origin);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(RenderBoundsBox, m_axisX) == 0x10, RenderBoundsBox_m_axisX);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(RenderBoundsBox, m_axisZ) == 0x30, RenderBoundsBox_m_axisZ);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(sizeof(CityViewportSlot) == 0x2EB0, CityViewportSlot_size);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(CityViewportSlot, m_envLighting) == 4, CityViewportSlot_m_envLighting);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(sizeof(ListenerPairArray) == 0x14, ListenerPairArray_size);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(ListenerPairArray, m_entries) == 0, ListenerPairArray_m_entries);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(ListenerPairArray, m_count) == 0x10, ListenerPairArray_m_count);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(sizeof(VehicleDamagePartList) == 0x13C, VehicleDamagePartList_size);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(VehicleDamagePartList, m_entries) == 0, VehicleDamagePartList_m_entries);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(VehicleDamagePartList, m_count) == 0x138, VehicleDamagePartList_m_count);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(FragmentRenderSubmission, m_bounds) == 0, FragmentRenderSubmission_m_bounds);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(FragmentRenderSubmission, m_flags) == 0x40, FragmentRenderSubmission_m_flags);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(FragmentRenderSubmission, m_userPtr) == 0x44, FragmentRenderSubmission_m_userPtr);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(ShiftTerrainManager, m_spoolCentres) == 0x165C0, ShiftTerrainManager_m_spoolCentres);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(ShiftTerrainManager, m_spoolCentreCount) == 0x165C8, ShiftTerrainManager_m_spoolCentreCount);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(ShiftTerrainManager, m_primarySpoolCentre) == 0x165CC, ShiftTerrainManager_m_primarySpoolCentre);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(CityInitData, m_defaultSkyDomeName) == 0x450, CityInitData_m_defaultSkyDomeName);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(Engine, m_shiftRenderOwner) == 0x14, Engine_m_shiftRenderOwner);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(Engine, m_simClock120Hz) == 0x7C, Engine_m_simClock120Hz);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(Engine, m_anodProvider) == 0x170, Engine_m_anodProvider);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(Engine, m_uidlManager) == 0x198, Engine_m_uidlManager);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(Engine, m_spolProvider) == 0x1D8, Engine_m_spolProvider);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(Engine, m_shiftTerrainManager) == 0x200, Engine_m_shiftTerrainManager);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(Engine, m_spoolSystem) == 0x204, Engine_m_spoolSystem);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(Engine, m_propFragmentManager) == 0x248, Engine_m_propFragmentManager);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(Engine, m_cityState) == 0x334, Engine_m_cityState);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(Engine, m_cityGlutProvider) == 0x3BC, Engine_m_cityGlutProvider);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(StaticPropFragmentDesc, m_worldMat) == 0, StaticPropFragmentDesc_m_worldMat);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(StaticPropFragmentDesc, m_modelUid) == 0x40, StaticPropFragmentDesc_m_modelUid);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(StaticPropFragmentDesc, m_ownerTag) == 0x48, StaticPropFragmentDesc_m_ownerTag);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(sizeof(StaticPropFragment) == 0x58, StaticPropFragment_size);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(StaticPropFragment, m_worldMat) == 0, StaticPropFragment_m_worldMat);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(StaticPropFragment, m_modelUid) == 0x40, StaticPropFragment_m_modelUid);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(StaticPropFragment, m_modelUidIndex) == 0x48, StaticPropFragment_m_modelUidIndex);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(StaticPropFragment, m_flag4C) == 0x4C, StaticPropFragment_m_flag4C);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(StaticPropFragment, m_ownerTag) == 0x50, StaticPropFragment_m_ownerTag);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(offsetof(StaticPropFragment, m_isExpired) == 0x54, StaticPropFragment_m_isExpired);
DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT(sizeof(SkyDomeManager) == 0x48, SkyDomeManager_size);
#undef DSF_SKYDOME_ANIM_PROP_STATIC_ASSERT

#endif // DSF_SPIKE_SKYDOME_ANIMATED_PROP_H
