#ifndef DSF_SPIKE_VEHICLE_SIM_ARBITER_H
#define DSF_SPIKE_VEHICLE_SIM_ARBITER_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "dsf_decomp.h"
#include "vehicle/TrajectoryVector.h"
#include "world/PropMatrix.h"
#include <stddef.h>
#include <math.h>
#include <intrin.h>
#include <algorithm>
#include <new>

#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

// ============================================================================
// Math types
// ============================================================================
DSF_STATIC_ASSERT(sizeof(Vec4) == 0x10, vec4_size);

struct FloatInVec {
    float x;
    float y;
    float z;
    float w;

    FloatInVec() {}
    FloatInVec(float v) : x(v), y(v), z(v), w(v) {}
    FloatInVec(float ix, float iy, float iz, float iw) : x(ix), y(iy), z(iz), w(iw) {}

    static __forceinline FloatInVec Splat(float v) {
        return FloatInVec(v, v, v, v);
    }

    float ToFloat() const {
        return x;
    }
};

DSF_STATIC_ASSERT(sizeof(FloatInVec) == 0x10, floatinvec_size);

DSF_STATIC_ASSERT(sizeof(Mat44fEx) == 0x40, mat44fex_size);

extern FloatInVec * __cdecl Vec4_SafeSqrt(FloatInVec *out, const FloatInVec *v);

static __forceinline bool FloatEqual(float a, float b, float eps) {
    float diff = fabsf(a - b);
    float scale = fabsf(b) + fabsf(a);
    if (scale < 1.0f) {
        scale = 1.0f;
    }
    return diff < eps * scale;
}

// ============================================================================
// External Lua & Engine / ObjectPool / ClassFactory declarations
// ============================================================================
struct lua_State;
class GameVehicle;
class PhysicsVehicle;
class GameVehicleManager;
class ReplayMgr;
class SpoolCentreManager;
class RuntimeProp;
class PropSystem;
class Camera;

#define LUA_REGISTRYINDEX (-10000)

struct VehicleHandle {
    GameVehicle *m_ptr;
    VehicleHandle() {}
    VehicleHandle(GameVehicle *p) : m_ptr(p) {}
    VehicleHandle(const VehicleHandle &o) : m_ptr(o.m_ptr) {}
    GameVehicle *operator->() const { return m_ptr; }
    bool operator==(const VehicleHandle &o) const { return m_ptr == o.m_ptr; }
};

struct PodVehicleHandle {
    GameVehicle *m_ptr;
    GameVehicle *operator->() const { return m_ptr; }
    bool operator==(const PodVehicleHandle &o) const { return m_ptr == o.m_ptr; }
    bool operator==(const VehicleHandle &o) const { return m_ptr == o.m_ptr; }
};

static __forceinline PodVehicleHandle MakePodVehicleHandle(GameVehicle *p) {
    PodVehicleHandle h;
    h.m_ptr = p;
    return h;
}

static __forceinline bool operator==(const VehicleHandle &a, const PodVehicleHandle &b) {
    return a.m_ptr == b.m_ptr;
}

DSF_STATIC_ASSERT(sizeof(VehicleHandle) == 4, vh_size);
DSF_STATIC_ASSERT(sizeof(PodVehicleHandle) == 4, pvh_size);

extern lua_State *g_lua_State;

extern "C" {
    void __cdecl lua_rawgeti(lua_State *L, int32_t idx, int32_t n);
    int32_t __cdecl lua_rawequal(lua_State *L, int32_t idx1, int32_t idx2);
    void __cdecl lua_settop(lua_State *L, int32_t idx);
    int32_t __cdecl luaL_ref(lua_State *L, int32_t t);
    void __cdecl luaL_unref(lua_State *L, int32_t t, int32_t ref);
}

extern void __cdecl Lua_PushGameVehicle(lua_State *L, VehicleHandle veh);
extern int32_t __cdecl Lua_PCall(lua_State *L, int32_t nargs, int32_t nresults, int32_t errfunc);

extern void __cdecl ObjectPool_Create(int32_t poolId, int32_t capacity);
extern void __cdecl ObjectPool_Destroy(int32_t poolId);
extern uint32_t __cdecl ObjectPool_GetFreeCount(int32_t poolId);
extern int32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(int32_t poolId, void *obj);
extern const char * __cdecl ClassFactory_GetClassInfo(uint32_t classId);

struct ClassFactoryHandle {
    void * volatile m_ptr;
    ClassFactoryHandle() {}
    ClassFactoryHandle(void *p) : m_ptr(p) {}
};

extern ClassFactoryHandle __cdecl ClassFactory_MakeObject(uint32_t classId);

// ============================================================================
// Engine directory
// ============================================================================
template <typename T>
struct ServiceSlotRef {
    T *m_ptr;
    ServiceSlotRef() : m_ptr(0) {}
    ServiceSlotRef(T *p) : m_ptr(p) {}
    T *operator->() const { return m_ptr; }
    operator T *() const { return m_ptr; }
};

struct SimArbiterEngineDirectory {
    uint8_t                          m_pad_000[0x210];
    SpoolCentreManager              *m_spoolCentreManager; // +0x210
    uint8_t                          m_pad_214[0x18];
    ReplayMgr                       *m_replayMgr;          // +0x22C
    uint8_t                          m_pad_230[0x564];
    GameVehicleManager * volatile    m_gameVehicleManager; // +0x794

    ServiceSlotRef<GameVehicleManager> GetGameVehicleManager() const {
        return ServiceSlotRef<GameVehicleManager>(m_gameVehicleManager);
    }

    ServiceSlotRef<SpoolCentreManager> GetSpoolCentreManager() const {
        return ServiceSlotRef<SpoolCentreManager>(m_spoolCentreManager);
    }
};

DSF_STATIC_ASSERT(offsetof(SimArbiterEngineDirectory, m_spoolCentreManager) == 0x210, eng_scm);
DSF_STATIC_ASSERT(offsetof(SimArbiterEngineDirectory, m_replayMgr) == 0x22C, eng_rm);
DSF_STATIC_ASSERT(offsetof(SimArbiterEngineDirectory, m_gameVehicleManager) == 0x794, eng_gvm);

extern SimArbiterEngineDirectory *g_Engine;
extern SimArbiterEngineDirectory * __cdecl Engine_GetSingleton();

static __forceinline SimArbiterEngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

// ============================================================================
// External subsystems & handles
// ============================================================================
struct RuntimePropHandle {
    RuntimeProp *m_prop;
    uint32_t     m_generation;

    RuntimePropHandle() {}
    RuntimePropHandle(RuntimeProp *p, uint32_t g) : m_prop(p), m_generation(g) {}
    RuntimePropHandle(const RuntimePropHandle &o) : m_prop(o.m_prop), m_generation(o.m_generation) {}
    bool operator==(const RuntimePropHandle &o) const {
        return m_prop == o.m_prop && m_generation == o.m_generation;
    }
};

DSF_STATIC_ASSERT(sizeof(RuntimePropHandle) == 8, rph_size);

class Camera {
public:
    const Mat44f &GetRenderWorldMatrix() const;
};

class ReplayMgr {
public:
    uint8_t  m_pad_00000[0x43B5C];
    Camera  *m_replayCamera;      // +0x43B5C
    uint8_t  m_pad_43B60[0xAA28];
    int32_t  m_playbackMode;      // +0x4E588
};

DSF_STATIC_ASSERT(offsetof(ReplayMgr, m_replayCamera) == 0x43B5C, rm_cam);
DSF_STATIC_ASSERT(offsetof(ReplayMgr, m_playbackMode) == 0x4E588, rm_mode);

class SpoolCentreManager {
public:
    bool IsSlotActive(int32_t slot) const;
    Vec4 GetPosition(int32_t slot) const;
};

class RuntimeProp {
public:
    Mat44fEx GetTransformReturnOut();
};

static __forceinline RuntimeProp *PropSystem_ResolveProp(RuntimePropHandle handle) {
    return handle.m_prop;
}

class GameVehicle {
public:
    uint8_t m_pad_000[0x544];
    int32_t m_simMode;           // +0x544
    uint8_t m_pad_548[0x8F];
    uint8_t m_simModeLockMask;   // +0x5D7

    bool IsActive() const;
    bool BeginClosePanelsForSimDemotion();
    bool IsPanelClosePendingForDemotion() const;
    void EndClosePanelsForSimDemotion();
    bool TransitionSimulationMode(int32_t targetMode);
    bool IsSplineFollowerDeviated() const;
    void SetControlMode(int32_t mode);
};

DSF_STATIC_ASSERT(offsetof(GameVehicle, m_simMode) == 0x544, gv_simmode);
DSF_STATIC_ASSERT(offsetof(GameVehicle, m_simModeLockMask) == 0x5D7, gv_lockmask);

class PhysicsVehicle {
public:
    uint8_t m_pad_0000[0x11AC];
    float   m_simPrioritySqrt;   // +0x11AC

    void SetSimPrioritySqrt(float priority);
};

DSF_STATIC_ASSERT(offsetof(PhysicsVehicle, m_simPrioritySqrt) == 0x11AC, pv_prio);

struct ActiveVehicleListNode {
    ActiveVehicleListNode *m_prev;    // +0x00
    ActiveVehicleListNode *m_next;    // +0x04
    uint32_t               m_pad_08;  // +0x08
    GameVehicle           *m_vehicle; // +0x0C
};

class GameVehicleManager {
public:
    uint8_t                m_pad_0000[0x71A0];
    ActiveVehicleListNode *m_activeDynamicHead; // +0x71A0
};

DSF_STATIC_ASSERT(offsetof(GameVehicleManager, m_activeDynamicHead) == 0x71A0, gvm_head);

// ============================================================================
// VehicleCarrierCallbackMgr (0x48 bytes)
// ============================================================================
struct FixedPoolIntList4 : public FixedPoolList<int32_t, 4> {
    void PushFront(const int32_t *val);
};

DSF_STATIC_ASSERT(offsetof(FixedPoolIntList4, sentinel) == 0x3C, fpil4_sent);

class VehicleCarrierCallbackMgr {
public:
    FixedPoolIntList4 m_mountCallbacks;       // +0x00..+0x43
    int32_t           m_luaUnlinkCallbackRef; // +0x44

    void ClearUnlinkLuaCallback(int32_t luaRef);
    void NotifyVehicleMounted(VehicleHandle vehA, VehicleHandle vehB);
    void NotifyVehicleUnlinked(VehicleHandle veh);
    void Reset();
    void AddMountLuaCallback(int32_t luaRef);
};

DSF_STATIC_ASSERT(offsetof(VehicleCarrierCallbackMgr, m_luaUnlinkCallbackRef) == 0x44, vccm_ref);
DSF_STATIC_ASSERT(sizeof(VehicleCarrierCallbackMgr) == 0x48, vccm_size);

// ============================================================================
// DemoPathFollowEntry & DemoVehiclePathFollowerMgr
// ============================================================================
class CutsceneVehicleTrack {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void StopPlayback();                                  // +0x0C
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void ApplyAtTime(void *timeBlock, int32_t flag);      // +0x18
    virtual void StepAtTime(void *timeBlock);                     // +0x1C

    void SetTargetVehicle(VehicleHandle veh);                     // 0x00830970
};

struct DemoPathFollowEntry {
    CutsceneVehicleTrack *m_cutsceneTrack; // +0x00
    float                 m_startSimTime;  // +0x04
    float                 m_elapsedTime;   // +0x08
    float                 m_syncTime;      // +0x0C

    __forceinline DemoPathFollowEntry() : m_cutsceneTrack(0) {}

    void Step120Hz();
};

DSF_STATIC_ASSERT(sizeof(DemoPathFollowEntry) == 0x10, dpfe_size);

struct DemoPathMapPair {
    GameVehicle         *m_key;   // +0x00
    DemoPathFollowEntry  m_value; // +0x04..+0x13

    __forceinline DemoPathMapPair() {}
    __forceinline DemoPathMapPair(GameVehicle *k, const DemoPathFollowEntry &v)
        : m_key(k), m_value(v) {}
};

DSF_STATIC_ASSERT(sizeof(DemoPathMapPair) == 0x14, dpmp_size);

struct DemoPathMapNode {
    DemoPathMapNode *m_prev;  // +0x00
    DemoPathMapNode *m_next;  // +0x04
    DemoPathMapPair  m_entry; // +0x08..+0x1B
};

DSF_STATIC_ASSERT(sizeof(DemoPathMapNode) == 0x1C, dpmn_size);

struct DemoPathMapSentinel {
    DemoPathMapNode *m_prev;  // +0x00
    DemoPathMapNode *m_next;  // +0x04
};

DSF_STATIC_ASSERT(sizeof(DemoPathMapSentinel) == 0x08, dpms_size);
DSF_STATIC_ASSERT(offsetof(DemoPathMapSentinel, m_prev) == 0x00, dpms_prev);
DSF_STATIC_ASSERT(offsetof(DemoPathMapSentinel, m_next) == 0x04, dpms_next);

struct DemoPathMapRange {
    DemoPathMapNode *first;
    DemoPathMapNode *second;
};

class DemoVehiclePathFollowerMgr {
public:
    DemoPathMapNode    *m_poolFreeHead;       // +0x00
    uint32_t            m_poolFreeCount;      // +0x04
    uint32_t            m_activeCount;        // +0x08
    DemoPathMapNode     m_nodes[10];          // +0x0C..+0x123
    DemoPathMapSentinel m_activeMapSentinel;  // +0x124..+0x12B

    void Update();
    void StopGameVehiclePathFollowing(GameVehicle *veh);
    __declspec(noinline) DemoPathMapRange *EqualRange(DemoPathMapRange *out, GameVehicle * const &key);
    DemoPathFollowEntry &FindOrInsert(GameVehicle * const &key);

    DemoPathMapNode *Pool28_AllocAndCopy20(const DemoPathMapPair &entry);
};

DSF_STATIC_ASSERT(offsetof(DemoVehiclePathFollowerMgr, m_activeCount) == 0x08, dvpfm_count);
DSF_STATIC_ASSERT(offsetof(DemoVehiclePathFollowerMgr, m_nodes) == 0x0C, dvpfm_nodes);
DSF_STATIC_ASSERT(offsetof(DemoVehiclePathFollowerMgr, m_activeMapSentinel) == 0x124, dvpfm_sent);
DSF_STATIC_ASSERT(sizeof(DemoVehiclePathFollowerMgr) == 0x12C, dvpfm_size);

// ============================================================================
// VehicleSimAnchor hierarchy
// ============================================================================
class VehicleSimAnchor {
public:
    virtual ~VehicleSimAnchor();
    virtual Mat44fEx GetWorldMatrix() const = 0;

    __forceinline bool IsEnabled() const { return m_isEnabled != 0; }

    float   m_innerRadius;       // +0x04
    float   m_outerRadius;       // +0x08
    float   m_priorityWeight;    // +0x0C
    float   m_secondaryPriority; // +0x10
    int32_t m_anchorKind;        // +0x14 (1=PlayerSpool, 2=VehicleTarget, 3=Prop)
    int32_t m_roleMode;          // +0x18 (1=primary, 2=secondary)
    int32_t m_priorityTier;      // +0x1C (1=tier1, 2=tier2)
    bool8_t m_isEnabled;         // +0x20
    uint8_t m_pad_21[3];         // +0x21..+0x23
};

DSF_STATIC_ASSERT(sizeof(VehicleSimAnchor) == 0x24, vsa_size);

struct VehicleSimAnchorHandle {
    VehicleSimAnchor *m_ptr;
    VehicleSimAnchorHandle() {}
    VehicleSimAnchorHandle(VehicleSimAnchor *p) : m_ptr(p) {}
    VehicleSimAnchorHandle(const VehicleSimAnchorHandle &o) : m_ptr(o.m_ptr) {}
};

class VehicleTargetSimAnchor : public VehicleSimAnchor {
public:
    GameVehicle *m_vehicle; // +0x24

    __declspec(noinline) void Init(
        GameVehicle *veh,
        float innerRadius,
        float outerRadius,
        float priorityWeight,
        float secondaryPriority,
        int32_t priorityTier,
        int32_t roleMode,
        bool8_t isEnabled
    );

    __declspec(noinline) VehicleHandle GetVehicle() const;
};

DSF_STATIC_ASSERT(offsetof(VehicleTargetSimAnchor, m_vehicle) == 0x24, vtsa_veh);
DSF_STATIC_ASSERT(sizeof(VehicleTargetSimAnchor) == 0x28, vtsa_size);

class PlayerSpoolSimAnchor : public VehicleSimAnchor {
public:
    int32_t m_spoolSlot; // +0x24

    __declspec(noinline) void Init(
        int32_t spoolSlot,
        float innerRadius,
        float outerRadius,
        float priorityWeight,
        int32_t roleMode,
        bool8_t isEnabled
    );

    __declspec(noinline) int32_t GetSpoolSlot() const;
    Mat44fEx GetWorldMatrix() const;
};

DSF_STATIC_ASSERT(offsetof(PlayerSpoolSimAnchor, m_spoolSlot) == 0x24, pssa_slot);
DSF_STATIC_ASSERT(sizeof(PlayerSpoolSimAnchor) == 0x28, pssa_size);

class PropSimAnchor : public VehicleSimAnchor {
public:
    RuntimePropHandle m_propHandle; // +0x24..+0x2B

    __declspec(noinline) void Init(
        const RuntimePropHandle &propHandle,
        float innerRadius,
        float outerRadius,
        float priorityWeight,
        int32_t roleMode,
        bool8_t isEnabled
    );

    __declspec(noinline) RuntimePropHandle GetPropHandle() const;
    Mat44fEx GetWorldMatrix() const;
};

DSF_STATIC_ASSERT(offsetof(PropSimAnchor, m_propHandle) == 0x24, psa_prop);
DSF_STATIC_ASSERT(sizeof(PropSimAnchor) == 0x2C, psa_size);

// ============================================================================
// VehicleSimulationArbiter containers & class (0xC34 bytes)
// ============================================================================
struct SimScorePair {
    PodVehicleHandle m_vehicle; // +0x00
    float            m_score;   // +0x04

    __forceinline SimScorePair() {}
    __forceinline SimScorePair(GameVehicle *v, float s) : m_score(s) {
        m_vehicle.m_ptr = v;
    }
};

DSF_STATIC_ASSERT(sizeof(SimScorePair) == 8, ssp_size);

struct SimScoreMapEntry {
    GameVehicle  *m_key;   // +0x00
    SimScorePair  m_value; // +0x04..+0x0B
};

DSF_STATIC_ASSERT(sizeof(SimScoreMapEntry) == 0x0C, ssme_size);

struct SimScoreMapNode {
    SimScoreMapNode  *m_prev;  // +0x00
    SimScoreMapNode  *m_next;  // +0x04
    SimScoreMapEntry  m_entry; // +0x08..+0x13
};

DSF_STATIC_ASSERT(sizeof(SimScoreMapNode) == 0x14, ssmn_size);

template <int Capacity>
struct SimScorePoolMap {
    SimScoreMapNode *m_poolFreeHead;   // +0x00
    uint32_t         m_poolFreeCount;  // +0x04
    uint32_t         m_activeCount;    // +0x08
    SimScoreMapNode  m_nodes[Capacity];// +0x0C
    SimScoreMapNode *m_sentinelPrev;   // +0x0C + Capacity * 0x14
    SimScoreMapNode *m_sentinelNext;
    uint32_t         m_padEnd;

    __forceinline void Clear() {
        m_poolFreeHead = m_nodes;
        m_poolFreeCount = 0;
        m_activeCount = 0;
        SimScoreMapNode *sent = reinterpret_cast<SimScoreMapNode *>(&m_sentinelPrev);
        m_sentinelNext = sent;
        m_sentinelPrev = sent;
    }

    SimScorePair &FindOrInsert(const VehicleHandle &key);
};

DSF_STATIC_ASSERT(sizeof(SimScorePoolMap<48>) == 0x3D8, map48_size);
DSF_STATIC_ASSERT(sizeof(SimScorePoolMap<100>) == 0x7E8, map100_size);

template <typename T, int Capacity>
struct FixedArray {
    T       m_data[Capacity];
    int32_t m_count;
};

typedef FixedArray<SimScorePair, 100> CandidateScoreArray100;

DSF_STATIC_ASSERT(offsetof(CandidateScoreArray100, m_count) == 0x320, arr100_cnt);

typedef bool (__cdecl *SimScorePairPred)(const SimScorePair &a, const SimScorePair &b);
typedef bool (__cdecl *AnchorPtrPred)(const VehicleSimAnchor *a, const VehicleSimAnchor *b);

extern bool __cdecl SimScorePair_CompareAsc(const SimScorePair &a, const SimScorePair &b);
extern bool __cdecl SimScorePair_CompareDesc(const SimScorePair &a, const SimScorePair &b);
extern bool __cdecl AnchorPtr_CompareForEviction(const VehicleSimAnchor *a, const VehicleSimAnchor *b);

extern void __cdecl Pair8_IntroSortPred(SimScorePair *first, SimScorePair *last, int32_t depth, SimScorePairPred pred);
extern void __cdecl StdSort_IntroSort_Ptr32(VehicleSimAnchor **first, VehicleSimAnchor **last, int32_t depth, AnchorPtrPred pred);

// Helper iterator wrappers for EraseAt sret
struct AnchorPtrIter {
    VehicleSimAnchor **m_ptr;
    __forceinline AnchorPtrIter() {}
    __forceinline AnchorPtrIter(VehicleSimAnchor **p) : m_ptr(p) {}
    __forceinline AnchorPtrIter(const AnchorPtrIter &o) : m_ptr(o.m_ptr) {}
    __forceinline VehicleSimAnchor *&operator*() const { return *m_ptr; }
    __forceinline AnchorPtrIter &operator++() { ++m_ptr; return *this; }
    __forceinline bool operator!=(const AnchorPtrIter &rhs) const { return m_ptr != rhs.m_ptr; }
};

struct AnchorPtrPod {
    VehicleSimAnchor **m_ptr;
};

struct ActiveScoreIter {
    SimScorePair *m_ptr;
    ActiveScoreIter() {}
    ActiveScoreIter(SimScorePair *p) : m_ptr(p) {}
    ActiveScoreIter(const ActiveScoreIter &o) : m_ptr(o.m_ptr) {}
};

struct FixedArray4Cap25 {
    VehicleSimAnchor *m_data[25];
    int32_t           m_count;

    __forceinline VehicleSimAnchor **Begin() { return m_data; }
    __forceinline VehicleSimAnchor **End() { return m_data + m_count; }
    __forceinline AnchorPtrPod BeginPod() { AnchorPtrPod p; p.m_ptr = m_data; return p; }

    __forceinline VehicleSimAnchor **EraseInline(VehicleSimAnchor **pos) {
        VehicleSimAnchor **src = pos + 1;
        VehicleSimAnchor **end = m_data + m_count;
        if (src != end) {
            VehicleSimAnchor **dst = pos;
            do {
                *dst = *src;
                ++dst;
                ++src;
            } while (src != end);
        }
        --m_count;
        return pos;
    }

    __declspec(noinline) AnchorPtrIter EraseAt(AnchorPtrPod pos);
};

DSF_STATIC_ASSERT(sizeof(FixedArray4Cap25) == 0x68, arr25_size);
DSF_STATIC_ASSERT(offsetof(FixedArray4Cap25, m_count) == 0x64, arr25_cnt);

struct FixedArray8Cap48 {
    SimScorePair m_data[48];
    int32_t      m_count;

    ActiveScoreIter EraseAt(SimScorePair *pos);
};

DSF_STATIC_ASSERT(offsetof(FixedArray8Cap48, m_count) == 0x180, arr48_cnt);

struct AnchorHandlePod {
    VehicleSimAnchor *m_ptr;
    VehicleSimAnchor *operator->() const { return m_ptr; }
};

static __forceinline AnchorHandlePod MakeAnchorHandlePod(VehicleSimAnchor *p) {
    AnchorHandlePod h;
    h.m_ptr = p;
    return h;
}

class VehicleSimulationArbiter {
public:
    SimScorePoolMap<48>  m_activeDynamicScores;      // +0x000..+0x3D7
    SimScorePoolMap<100> m_candidatePromotionScores; // +0x3D8..+0xBBF
    FixedArray4Cap25     m_anchors;                  // +0xBC0..+0xC27
    uint8_t              m_updateCountdown;          // +0xC28
    uint8_t              m_pad_C29[3];               // +0xC29..+0xC2B
    uint32_t             m_tier1AnchorCount;         // +0xC2C
    uint32_t             m_tier2AnchorCount;         // +0xC30

    VehicleSimulationArbiter();
    void Init();
    void Shutdown();

    __declspec(noinline) VehicleSimAnchorHandle FindVehicleAnchor(PodVehicleHandle veh);
    __declspec(noinline) bool TryDemoteVehicleToCarrier(PodVehicleHandle veh);

    __declspec(noinline) VehicleSimAnchorHandle AllocVehicleTargetAnchor(
        PodVehicleHandle veh,
        float innerRadius,
        float outerRadius,
        float priorityWeight,
        float secondaryPriority,
        int32_t priorityTier,
        int32_t roleMode,
        bool8_t isEnabled
    );
    __declspec(noinline) VehicleSimAnchorHandle AllocPlayerSpoolAnchor(
        int32_t spoolSlot,
        float innerRadius,
        float outerRadius,
        float priorityWeight,
        int32_t roleMode,
        bool8_t isEnabled
    );
    __declspec(noinline) VehicleSimAnchorHandle AllocPropAnchor(
        const RuntimePropHandle &propHandle,
        float innerRadius,
        float outerRadius,
        float priorityWeight,
        int32_t roleMode,
        bool8_t isEnabled
    );

    __declspec(noinline) void SeedActiveDynamicVehicles();
    void ScoreActiveDynamicVehiclesForAnchor(AnchorHandlePod anchor);
    void CancelPendingDemotionsForKept(FixedArray8Cap48 *activeScores);
    bool PromoteCandidateWithEviction(PodVehicleHandle veh, float score, FixedArray8Cap48 *activeScores);

    __declspec(noinline) void DestroyAnchorPtr(VehicleSimAnchor **anchorSlot);
    __declspec(noinline) void DestroyAnchorAndDecrementTier(VehicleSimAnchor *anchor);

    void RemovePlayerSpoolAnchor(int32_t spoolSlot);
    __declspec(noinline) void ClearPlayerSpoolAnchors();
    __declspec(noinline) void RemoveVehicleTargetAnchor(PodVehicleHandle veh, int32_t priorityTier);
    __declspec(noinline) void ClearVehicleTargetAnchors();
    void RemovePropAnchor(const RuntimePropHandle &propHandle);
    __declspec(noinline) void ClearPropAnchors();

    __declspec(noinline) void ExtractSortedActiveScores(FixedArray8Cap48 *outScores);
    void ExtractSortedCandidateScores(CandidateScoreArray100 *outScores);

    __declspec(noinline) bool EvictLowerTier2Anchor(float secondaryPriority);
    __declspec(noinline) bool EvictLowestTier2Anchor();
    bool ReserveTier1AnchorSlot();
    __declspec(noinline) bool ReserveTier2AnchorSlot(float secondaryPriority);

    void AddVehicleTargetAnchor(
        PodVehicleHandle veh,
        int32_t priorityTier,
        float innerRadius,
        float outerRadius,
        float priorityWeight,
        float secondaryPriority,
        int32_t roleMode,
        bool8_t isEnabled
    );
    void AddPropAnchor(const RuntimePropHandle &propHandle);
    void ForceDemoteLowestActiveVehicles(int32_t count);
};

DSF_STATIC_ASSERT(offsetof(VehicleSimulationArbiter, m_activeDynamicScores) == 0x000, vsa_act);
DSF_STATIC_ASSERT(offsetof(VehicleSimulationArbiter, m_candidatePromotionScores) == 0x3D8, vsa_cand);
DSF_STATIC_ASSERT(offsetof(VehicleSimulationArbiter, m_anchors) == 0xBC0, vsa_anch);
DSF_STATIC_ASSERT(offsetof(VehicleSimulationArbiter, m_updateCountdown) == 0xC28, vsa_cntdn);
DSF_STATIC_ASSERT(offsetof(VehicleSimulationArbiter, m_tier1AnchorCount) == 0xC2C, vsa_t1);
DSF_STATIC_ASSERT(offsetof(VehicleSimulationArbiter, m_tier2AnchorCount) == 0xC30, vsa_t2);
DSF_STATIC_ASSERT(sizeof(VehicleSimulationArbiter) == 0xC34, vsa_total);

#endif // DSF_SPIKE_VEHICLE_SIM_ARBITER_H
