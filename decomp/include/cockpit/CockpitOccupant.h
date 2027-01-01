#ifndef DSF_SPIKE_COCKPIT_OCCUPANT_H
#define DSF_SPIKE_COCKPIT_OCCUPANT_H

#include "render/RenderStateStack.h"
#include "dsf_decomp.h"
#include "common/OBB.h"
#include "cockpit/DroppedAccessory.h"
#include "common/VehicleDeletionListener.h"
#include "world/PhysicsFragmentPool.h"
#include "world/RenderListSentinel.h"
#include <math.h>

#include <stddef.h>

struct Vec4fInit : public Vec4f {
    Vec4fInit() {}
    Vec4fInit(float ix, float iy, float iz, float iw) {
        x = ix;
        y = iy;
        z = iz;
        w = iw;
    }

    Vec4fInit operator+(const Vec4f &rhs) const {
        return Vec4fInit(x + rhs.x, y + rhs.y, z + rhs.z, w + rhs.w);
    }
};

static __forceinline float Vec4_LengthSSE(const Vec4f *v) {
    float w = v->w;
    float z = v->z;
    float y = v->y;
    float x = v->x;
    float dot = w * w + z * z + y * y + x * x;
    Vec4fInit tmp(dot, dot, dot, dot);
    volatile float *slot = &tmp.x;
    return (float)sqrt((double)(*slot));
}

#include "common/Mat34f.h"

struct Mat44 : public Mat44f {
    Mat44() {}
    void SetIdentity();
};

struct RenderContextArg {
    void *m_ctx;
    explicit RenderContextArg(void *c) : m_ctx(c) {}
    RenderContextArg(const RenderContextArg &rhs) : m_ctx(rhs.m_ctx) {}
};

class GameVehicle {
public:
    void *m_vftable; // +0x00
    bool IsActive() const;
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);
};

// Forward decls for scheduler
struct Pedestrian;
class VehicleOccupant;
class OutdoorCharacter;
class CutsceneCharacter;
struct CharacterUpdateOutput;
template <typename T> struct SchedulerSlotPool;
struct CirclingBirdTask;
struct CutsceneCharUpdateSlot;
struct InCarArmsUpdateSlot;
struct PedestrianUpdateSlot;
struct OutdoorCharUpdateSlot;
struct VehicleOccupantUpdateSlot;

class CharacterUpdateScheduler {
public:
    void UnregisterInCarArms(void **taskHandle, void *owner);

    void BatchStepCirclingBirds(SchedulerSlotPool<CirclingBirdTask> *pool, CharacterUpdateOutput *out);
    void BatchStepCutsceneChars(SchedulerSlotPool<CutsceneCharUpdateSlot> *pool, CharacterUpdateOutput *out);
    void BatchStepInCarArms(SchedulerSlotPool<InCarArmsUpdateSlot> *pool, CharacterUpdateOutput *out);
    void BatchStepPedestrians(void *ctx, SchedulerSlotPool<PedestrianUpdateSlot> *pool, CharacterUpdateOutput *out);
    void BatchStepOutdoorGroundChars(SchedulerSlotPool<OutdoorCharUpdateSlot> *pool, CharacterUpdateOutput *out);
    void BatchStepVehicleOccupants(SchedulerSlotPool<VehicleOccupantUpdateSlot> *pool, CharacterUpdateOutput *out);
};

struct RenderBoundsBlock {
    OBB m_obb;
    uint32_t m_flags;
    DroppedAccessory *m_owner;
    uint8_t  m_pad48[0x08];
};

#include "render/ShiftRequestManager.h"

struct ShiftRenderOwner {
    uint8_t             m_pad00[0x40];
    ShiftRequestManager m_requestManager; // +0x40
};

class Engine {
public:
    uint8_t                    m_pad000[0x014];
    ShiftRenderOwner * volatile m_shiftRenderOwner;        // +0x014
    uint8_t                    m_pad018[0x28C];
    CharacterUpdateScheduler  *m_characterUpdateScheduler; // +0x2A4
};

extern Engine *g_Engine;
extern Engine * __cdecl Engine_GetSingleton();

static __forceinline Engine *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

extern void __cdecl GameAllocator_Free(void *ptr);

// ---------------------------------------------------------------------------
// Intrusive fixed-pool list (next at +0, prev at +4)
// ---------------------------------------------------------------------------
template <typename T>
struct CockpitPoolNode {
    CockpitPoolNode<T> *next;
    CockpitPoolNode<T> *prev;
    T                   value;
};

template <typename T>
struct CockpitPoolSentinel {
    CockpitPoolNode<T> *next;
    CockpitPoolNode<T> *prev;
};

template <int Align> struct PoolAlignType { typedef uint32_t Type; };
template <> struct PoolAlignType<8> { typedef uint64_t Type; };

template <typename T, int Capacity, int Align = 4>
struct CockpitPoolList {
    typedef CockpitPoolNode<T> Node;
    typedef typename PoolAlignType<Align>::Type AlignWord;

    void                  *m_freeHead;
    uint32_t               m_freeCount;
    uint32_t               m_count;
    AlignWord              m_storage[(Capacity * sizeof(Node)) / sizeof(AlignWord)];
    CockpitPoolSentinel<T> m_sentinel;

    CockpitPoolList() : m_freeHead(m_storage), m_freeCount(0), m_count(0) {
        Node *end = End();
        m_sentinel.prev = end;
        m_sentinel.next = end;
    }

    Node *End() {
        return reinterpret_cast<Node *>(&m_sentinel);
    }

    const Node *End() const {
        return reinterpret_cast<const Node *>(&m_sentinel);
    }

    bool IsFull() const {
        return m_freeHead == End();
    }

    T &Back() {
        return m_sentinel.prev->value;
    }

    T &Front() {
        return m_sentinel.next->value;
    }

    Node *AllocNode(const T &val);
    void PushBack(const T &val);
    void PushFront(const T &val);
};

// ---------------------------------------------------------------------------
// CharacterHeldAccessory
// ---------------------------------------------------------------------------
struct HeldPropUid {
    uint64_t m_val;
    HeldPropUid(uint64_t v) : m_val(v) {}
};

struct HeldPropHandle {
    int32_t m_val;
    HeldPropHandle() : m_val(-1) {}
};

struct CharacterHeldAccessory {
    Mat44          m_worldMatrix;             // +0x00
    Vec4f          m_prevPivotPos;            // +0x40
    Vec4f          m_prevPrevPivotPos;        // +0x50
    HeldPropUid    m_modelUid;                // +0x60 (8-byte aligned!)
    HeldPropHandle m_field68;                 // +0x68 (4-byte aligned, no tail pad!)
    float          m_pendulumAngle;           // +0x6C
    float          m_pendulumAngularVel;      // +0x70
    float          m_pendulumDtAccumLastT[3]; // +0x74
    int8_t         m_attachBoneIndex;         // +0x80
    uint8_t        m_pad81[7];                // +0x81 -> total 0x88

    __declspec(noinline) CharacterHeldAccessory(uint64_t modelUid);
    ~CharacterHeldAccessory();
    __declspec(noinline) void ResetPendulumState();
    __declspec(noinline) void ResetPendulumStateWorker();
};

// ---------------------------------------------------------------------------
// BallisticPropFragment & PropFragmentManager
// ---------------------------------------------------------------------------
struct BallisticPropFragment {
    uint64_t m_alignForce;    // +0x00
    uint8_t  m_pad08[0x78];   // +0x08..+0x7F
    int32_t  m_field80;       // +0x80
    uint8_t  m_pad84[0x14];   // +0x84..+0x97 -> total 0x98

    BallisticPropFragment() : m_field80(-1) {}
    void MarkExpired();
    bool Init(const void *params);
};

typedef CockpitPoolList<BallisticPropFragment, 60, 8> BallisticFragmentPool;

class PropFragmentManager {
public:
    uint8_t             m_pad0000[0x18];
    PhysicsFragmentPool m_dynamicFragmentPool;       // +0x0018
    uint8_t             m_pad1D30[0x32E8];
    void               *m_activeImpactCarrierBody;   // +0x5018
    uint8_t             m_suppressVehicleUnregister; // +0x501C
    uint8_t             m_pad501D[3];

    __declspec(noinline) bool EvictOldestPhysicsFragment(PhysicsFragmentPool *pool);
    bool SpawnPhysicsFragment(const void *params, PhysicsFragmentPool *pool, PhysicsPropFragment **outFrag);
    bool SpawnBallisticFragment(const void *params, BallisticFragmentPool *pool, BallisticPropFragment **outFrag);
};

// ---------------------------------------------------------------------------
// PedestrianPropManager & its base classes
// ---------------------------------------------------------------------------
extern RenderListSentinel g_VehicleShadowManager_ListHead;
extern void __cdecl PedestrianPropManager_RenderNodeCallbackThunk();

class ShiftRenderableLinkBase {
public:
    RenderListSentinel m_link;     // +0x04 in derived
    void                   *m_callback; // +0x0C in derived

    explicit ShiftRenderableLinkBase(void *cb) : m_callback(cb) {
        m_link.m_prev = g_VehicleShadowManager_ListHead.m_prev;
        m_link.m_next = &g_VehicleShadowManager_ListHead;
        g_VehicleShadowManager_ListHead.m_prev->m_next = &m_link;
        g_VehicleShadowManager_ListHead.m_prev = &m_link;
    }

    ~ShiftRenderableLinkBase() {
        m_link.m_prev->m_next = m_link.m_next;
        m_link.m_next->m_prev = m_link.m_prev;
    }
};

class ShiftRenderableVBase { public: virtual ~ShiftRenderableVBase() {} };
class ShiftRenderableBase : public ShiftRenderableLinkBase, public ShiftRenderableVBase {
public:
    explicit ShiftRenderableBase(void *cb) : ShiftRenderableLinkBase(cb) {}
};

template <typename T, int Capacity, int Align = 4>
struct PedestrianPropPool : public CockpitPoolList<T, Capacity, Align> {
    ~PedestrianPropPool() {
        CockpitPoolNode<T> *end = this->End();
        for (CockpitPoolNode<T> *it = this->m_sentinel.prev; it != end; it = it->prev) {
            it->value.~T();
        }
    }
};

class PedestrianPropManager : public ShiftRenderableBase {
public:
    PedestrianPropPool<CharacterHeldAccessory, 256, 8> m_heldAccessoryPool;    // +0x10
    PedestrianPropPool<DroppedAccessory, 64, 4>        m_droppedAccessoryPool; // +0x9028

    PedestrianPropManager();
    virtual ~PedestrianPropManager();

    PedestrianPropManager *ScalarDeletingDtor(uint8_t flags);
    void GetAttachBoneHash(uint32_t *outHash, uint32_t unused);
    void UpdateDroppedAccessories();
    void ReleaseHeldAccessory(CharacterHeldAccessory *accessory);
    CharacterHeldAccessory *AllocHeldAccessory(uint64_t modelUid);
    void QueueDroppedRender();
};

// ---------------------------------------------------------------------------
// CharacterScheduler batch step types
// ---------------------------------------------------------------------------
struct SchedulerHandle {
    uint32_t m_val;
    SchedulerHandle &operator=(const SchedulerHandle &rhs) {
        if (this != &rhs) {
            m_val = rhs.m_val;
        }
        return *this;
    }
};

struct CharacterParamCommand {
    uint32_t hash;
    uint8_t index;
    uint8_t count;

    CharacterParamCommand() {}
    CharacterParamCommand(uint32_t id, uint8_t slot, uint8_t n)
        : hash(id), index(slot), count(n) {}

    CharacterParamCommand &operator=(const CharacterParamCommand &other) {
        if (this != &other) hash = other.hash;
        index = other.index;
        count = other.count;
        return *this;
    }
};

struct CharacterFlagCommand {
    uint32_t hash;
    bool8_t enabled;

    CharacterFlagCommand() {}
    CharacterFlagCommand(uint32_t id, bool8_t value) : hash(id), enabled(value) {}

    CharacterFlagCommand &operator=(const CharacterFlagCommand &other) {
        if (this != &other) hash = other.hash;
        enabled = other.enabled;
        return *this;
    }
};

// Commands refer to the float array by starting slot and component count.
// Producers must reserve room for both the command and its payload.
struct CharacterUpdateOutput {
    Mat44           m_matrix;    // +0x00
    SchedulerHandle events[8];
    uint32_t eventCount;
    CharacterParamCommand params[8];
    uint32_t paramCount;
    float values[10];
    uint32_t valueCount;
    CharacterFlagCommand flags[8];
    uint32_t flagCount;
    float           m_field118;  // +0x118 (-1.0f)
    SchedulerHandle m_field11C;  // +0x11C

    void PushFlag(const uint32_t *hash, bool8_t enabled);
    void PushFloat(const uint32_t *hash, float value);
    void PushVec2(const uint32_t *hash, float x, float y);

    void Reset() {
        m_matrix.SetIdentity();
        eventCount = 0;
        paramCount = 0;
        valueCount = 0;
        flagCount = 0;
        m_field118 = -1.0f;
        SchedulerHandle zero;
        zero.m_val = 0;
        m_field11C = zero;
    }
}; // size 0x120

template <typename T>
struct SchedulerSlotEntry {
    T        m_data;
    uint16_t m_prevIndex;
    uint16_t m_nextIndex;
};

template <typename T>
struct SchedulerSlotPool {
    uint32_t              m_field00;
    uint16_t              m_headIndex;
    uint16_t              m_pad06;
    SchedulerSlotEntry<T> m_entries[1];

    SchedulerSlotEntry<T> *GetFirst() {
        if (m_headIndex == 0xFFFF) {
            return 0;
        }
        return &m_entries[m_headIndex];
    }

    SchedulerSlotEntry<T> *GetNext(SchedulerSlotEntry<T> *entry) {
        if (entry->m_nextIndex != 0xFFFF) {
            return &m_entries[entry->m_nextIndex];
        }
        return 0;
    }
};

struct CirclingBirdTask {
    explicit CirclingBirdTask(OutdoorCharacter *owner) { Init(owner); }
    void Init(OutdoorCharacter *owner); // 0x0056FBF0
    void CaptureInput();                       // 0x0056FB80

    uint8_t m_data[0x64];
    void Step(CharacterUpdateOutput *out);
};

struct CutsceneCharUpdateSlot {
    explicit CutsceneCharUpdateSlot(CutsceneCharacter *ch) { Init(ch); }
    void Init(CutsceneCharacter *ch); // 0x00573BB0
    void Prepare();                                // 0x00573C40

    uint8_t m_data[0x58];
    void ComputeTransform(CharacterUpdateOutput *out);
};

struct InCarArmsUpdateSlot {
    void Prepare(); // 0x00574130
    float EvalHandOverHandState();

    uint8_t m_pad00[0x44];
    uint32_t m_activeAnimStateIds[2];
    uint8_t m_pad4C[0x4C];
    float m_filteredSteer[2];
    uint8_t m_padA0[0x34];
    void ComputeUpdate(CharacterUpdateOutput *out);
};

DSF_LAYOUT_ASSERT(offsetof(InCarArmsUpdateSlot, m_activeAnimStateIds) == 0x44, ArmsStateOffset);
DSF_LAYOUT_ASSERT(offsetof(InCarArmsUpdateSlot, m_filteredSteer) == 0x98, ArmsSteerOffset);
DSF_LAYOUT_ASSERT(sizeof(InCarArmsUpdateSlot) == 0xD4, ArmsSlotSize);

struct PedestrianUpdateSlot {
    explicit PedestrianUpdateSlot(Pedestrian *ped) { Init(ped); }
    void Init(Pedestrian *ped); // 0x00575B50

    uint8_t m_pad00[0x40];
    Vec4f m_lookAtTarget;
    uint8_t m_pad50[0x30];
    float randomSample;
    float idleTimer;
    uint32_t anim_state_ids[2];
    uint8_t m_pad90[0xC];
    bool8_t m_hasLookAt;
    uint8_t m_pad9D[7];

    void StepWalkIdleTimer(CharacterUpdateOutput *out);
    void ClearLookAt();
    void ComputeUpdate(void *ctx, CharacterUpdateOutput *out);
};

struct OutdoorCharUpdateSlot {
    explicit OutdoorCharUpdateSlot(OutdoorCharacter *ch) { Init(ch); }
    void Init(OutdoorCharacter *ch); // 0x0057D830
    void Prepare();                              // 0x0057D910

    uint8_t m_data[0x58];
    void ComputeTransform(CharacterUpdateOutput *out);
};

struct VehicleOccupantUpdateSlot {
    explicit VehicleOccupantUpdateSlot(VehicleOccupant *occ) { Init(occ); }
    void Init(VehicleOccupant *occ); // 0x0057DAC0

    uint8_t m_data[0x98];
    void ComputeUpdate(CharacterUpdateOutput *out);
};

// ---------------------------------------------------------------------------
// AnimOffsetTable
// ---------------------------------------------------------------------------
struct AnimOffsetTable {
    int32_t m_offsets[1][4];
    void *GetEntryPtr(int32_t row, int32_t col);
};

// ---------------------------------------------------------------------------
// CharacterBase, InCarArms & VehicleOccupant
// ---------------------------------------------------------------------------
struct AnimEventKey;

#include "common/AnimControlInstance.h"

class CharacterBase {
public:
    Mat44               m_worldMatrix;       // +0x00
    Mat44               m_prevWorldMatrix;   // +0x40
    Mat44               m_renderWorldMatrix; // +0x80
    Vec4f               m_linearVelocity;    // +0xC0
    AnimControlInstance m_animControl;       // +0xD0
    float               m_masterScale;       // +0x31C
    float               m_field320;          // +0x320
    uint16_t            m_field324;          // +0x324
    uint8_t             m_updateSliceIndex;  // +0x326
    bool8_t             m_isActive;          // +0x327
    bool8_t             m_isUpgradedLod;     // +0x328
    uint8_t             m_field329;          // +0x329
    bool8_t             m_useSecondarySlice; // +0x32A
    bool8_t             m_useAsyncSkinning;  // +0x32B

    __declspec(noinline) CharacterBase();
    __declspec(noinline) ~CharacterBase();
    __declspec(noinline) void DeactivateAnim();
};

#include "common/IActiveLifeBehaviour.h"

class InCarArms : public IActiveLifeBehaviour {
public:
    void OnVehicleDeleted(GameVehicle *vehicle);

    CharacterBase m_base;                     // +0x04
    Vec4f         m_shaderTintColor;          // +0x330
    void         *m_modelDescs[2];            // +0x340
    GameVehicle  *m_attachedVehicle;          // +0x348
    float         m_armBlendWeights[2];       // +0x34C
    float         m_accumulatedImpactImpulse; // +0x354
    int32_t       m_playerIndex;              // +0x358
    bool8_t       m_useAltModel;              // +0x35C
    uint8_t       m_field35D;                 // +0x35D
    uint8_t       m_pad35E[2];                // +0x35E
    Mat44         m_cachedLocalMatrix;        // +0x360
    void         *m_schedulerTaskHandle;      // +0x3A0

    InCarArms();
    virtual ~InCarArms();
    InCarArms *ScalarDeletingDtor(uint8_t flags);
    void AddImpactImpulse(const Vec4f *impulse);
    void SetShaderTintColor(const Vec4f *color);
    void DetachAndClear();
    void UpdatePose();
    void Render(RenderContextArg p2, void *p4, void *p5);
};

struct InCarArmsRenderItem {
    uint8_t    m_pad00[0x44];
    InCarArms *m_arms;
    uint8_t    m_pad48[0x08];
}; // size 0x50

struct InCarArmsRenderBatch {
    InCarArmsRenderItem *m_items;
    uint32_t             m_field04;
    uint32_t             m_field08;
    uint32_t             m_count;
};

class VehicleOccupant : public CharacterBase {
public:
    Vec4f        m_lookAtTarget;             // +0x32C
    Vec4f        m_shaderTintColor;          // +0x33C
    Vec4fInit    m_accumulatedImpactForce;   // +0x34C
    void        *m_modelDesc;                // +0x35C
    GameVehicle *m_vehicle;                  // +0x360
    int32_t      m_seatIndex;                // +0x364
    uint32_t     m_seatAnimBankOverride;     // +0x368
    void        *m_cutsceneCurClip;          // +0x36C
    void        *m_cutscenePrevClip;         // +0x370
    float        m_cutsceneCurT;             // +0x374
    float        m_cutscenePrevT;            // +0x378
    float        m_cutscenePrevCurT;         // +0x37C
    float        m_cutsceneBlendDur;         // +0x380
    float        m_accumulatedImpactImpulse; // +0x384
    uint16_t     m_spoolUidIndex;            // +0x388
    uint8_t      m_field38A;                 // +0x38A
    uint8_t      m_lookAtAndHideFlags[5];    // +0x38B
    uint8_t      m_field390;                 // +0x390
    uint8_t      m_pad391[3];                // +0x391
    void        *m_schedulerTaskHandle;      // +0x394
    uint32_t     m_field398;                 // +0x398

    VehicleOccupant();
    ~VehicleOccupant();
    void SetLookAtEnabled(uint8_t enabled);
    void SetShaderTintColor(const Vec4f *color);
    void AddImpactForce(const Vec4f *impulse, const Vec4f *force);
    void TriggerLookAtEvent(uint32_t eventId, Vec4f target);
    void ClearLookAtFlags();
    void ClearLookAtActive();
};

class InCarArmsBatchRenderer {
public:
    int32_t RenderBatchCallback(const InCarArmsRenderBatch *batch, void *p2, void *p3, void *p4, void *p5);
};

// External functions
extern Mat44 __cdecl VehicleOccupant_BuildSeatAttachmentMatrix(GameVehicle *veh, int32_t seatIndex);

#include <stddef.h>
#define DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(cond, name) typedef char dsf_cockpit_occupant_sa_##name[(cond) ? 1 : -1]
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(VehicleOccupant, m_lookAtAndHideFlags) == 0x38B, occupant_flags);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(PedestrianUpdateSlot, m_lookAtTarget) == 0x40, ped_look_at_target);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(PedestrianUpdateSlot, m_hasLookAt) == 0x9C, ped_has_look_at);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(sizeof(PedestrianUpdateSlot) == 0xA4, ped_update_size);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(sizeof(Mat34f) == 0x30, Mat34f_size);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(Mat34f, row0) == 0, Mat34f_row0);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(Mat34f, row1) == 0x10, Mat34f_row1);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(Mat34f, row2) == 0x20, Mat34f_row2);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(sizeof(CharacterHeldAccessory) == 0x88, CharacterHeldAccessory_size);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterHeldAccessory, m_worldMatrix) == 0, CharacterHeldAccessory_m_worldMatrix);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterHeldAccessory, m_attachBoneIndex) == 0x80, CharacterHeldAccessory_m_attachBoneIndex);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(sizeof(BallisticPropFragment) == 0x98, BallisticPropFragment_size);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(BallisticPropFragment, m_alignForce) == 0, BallisticPropFragment_m_alignForce);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(BallisticPropFragment, m_field80) == 0x80, BallisticPropFragment_m_field80);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterUpdateOutput, events) == 0x40, CharacterUpdateOutput_events);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterUpdateOutput, eventCount) == 0x60, CharacterUpdateOutput_eventCount);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterUpdateOutput, params) == 0x64, CharacterUpdateOutput_params);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterUpdateOutput, paramCount) == 0xA4, CharacterUpdateOutput_paramCount);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterUpdateOutput, values) == 0xA8, CharacterUpdateOutput_values);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterUpdateOutput, valueCount) == 0xD0, CharacterUpdateOutput_valueCount);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterUpdateOutput, flags) == 0xD4, CharacterUpdateOutput_flags);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterUpdateOutput, flagCount) == 0x114, CharacterUpdateOutput_flagCount);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(PedestrianUpdateSlot, randomSample) == 0x80, PedestrianUpdateSlot_randomSample);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(PedestrianUpdateSlot, idleTimer) == 0x84, PedestrianUpdateSlot_idleTimer);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(PedestrianUpdateSlot, anim_state_ids) == 0x88, PedestrianUpdateSlot_anim_state_ids);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterParamCommand, index) == 0x4, CharacterParamCommand_index);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterParamCommand, count) == 0x5, CharacterParamCommand_count);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterFlagCommand, enabled) == 0x4, CharacterFlagCommand_enabled);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(sizeof(CharacterUpdateOutput) == 0x120, CharacterUpdateOutput_size);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterUpdateOutput, m_matrix) == 0, CharacterUpdateOutput_m_matrix);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterUpdateOutput, m_field11C) == 0x11C, CharacterUpdateOutput_m_field11C);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterBase, m_animControl) == 0xD0, CharacterBase_animControl);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterBase, m_isActive) == 0x327, CharacterBase_isActive);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(sizeof(CharacterBase) == 0x32C, CharacterBase_size);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterBase, m_worldMatrix) == 0, CharacterBase_m_worldMatrix);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(CharacterBase, m_useAsyncSkinning) == 0x32B, CharacterBase_m_useAsyncSkinning);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(sizeof(InCarArmsRenderItem) == 0x50, InCarArmsRenderItem_size);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(InCarArmsRenderItem, m_arms) == 0x44, InCarArmsRenderItem_m_arms);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(sizeof(RenderBoundsBlock) == 0x50, RenderBoundsBlock_size);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(RenderBoundsBlock, m_obb) == 0, RenderBoundsBlock_m_obb);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(RenderBoundsBlock, m_flags) == 0x40, RenderBoundsBlock_m_flags);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(RenderBoundsBlock, m_owner) == 0x44, RenderBoundsBlock_m_owner);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(ShiftRenderOwner, m_requestManager) == 0x40, ShiftRenderOwner_m_requestManager);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(Engine, m_shiftRenderOwner) == 0x14, Engine_m_shiftRenderOwner);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(offsetof(Engine, m_characterUpdateScheduler) == 0x2A4, Engine_m_characterUpdateScheduler);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(sizeof(PropFragmentManager) == 0x5020, PropFragmentManager_size);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(sizeof(PedestrianPropManager) == 0xC840, PedestrianPropManager_size);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(sizeof(InCarArms) == 0x3A4, InCarArms_size);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(sizeof(VehicleOccupant) == 0x39C, VehicleOccupant_size);
DSF_COCKPIT_OCCUPANT_STATIC_ASSERT(sizeof(AnimControlInstance) == 0x24C, AnimControlInstance_size);
#undef DSF_COCKPIT_OCCUPANT_STATIC_ASSERT

template <class T>
struct CharacterJobPacket {
    uint32_t header[3];
    CharacterUpdateScheduler scheduler;
    uint8_t schedulerPadding[3];
    SchedulerSlotPool<T> *pool;
    CharacterUpdateOutput *output;
};
struct PedestrianJobPacket {
    uint32_t header[3];
    CharacterUpdateScheduler scheduler;
    uint8_t schedulerPadding[3];
    void *context;
    SchedulerSlotPool<PedestrianUpdateSlot> *pool;
    CharacterUpdateOutput *output;
};
typedef CharacterJobPacket<CutsceneCharUpdateSlot> CutsceneJobPacket;
DSF_LAYOUT_ASSERT(offsetof(CutsceneJobPacket, scheduler) == 0x0C, cutscene_job_scheduler);
DSF_LAYOUT_ASSERT(offsetof(CutsceneJobPacket, pool) == 0x10, cutscene_job_pool);
DSF_LAYOUT_ASSERT(offsetof(CutsceneJobPacket, output) == 0x14, cutscene_job_output);
DSF_LAYOUT_ASSERT(offsetof(PedestrianJobPacket, scheduler) == 0x0C, pedestrian_job_scheduler);
DSF_LAYOUT_ASSERT(offsetof(PedestrianJobPacket, context) == 0x10, pedestrian_job_context);
DSF_LAYOUT_ASSERT(offsetof(PedestrianJobPacket, pool) == 0x14, pedestrian_job_pool);
DSF_LAYOUT_ASSERT(offsetof(PedestrianJobPacket, output) == 0x18, pedestrian_job_output);
void __cdecl CharacterUpdate_CutsceneJob(CharacterJobPacket<CutsceneCharUpdateSlot> *p);
void __cdecl CharacterUpdate_ArmsJob(CharacterJobPacket<InCarArmsUpdateSlot> *p);
void __cdecl CharacterUpdate_PedestrianJob(PedestrianJobPacket *p);
void __cdecl CharacterUpdate_OutdoorJob(CharacterJobPacket<OutdoorCharUpdateSlot> *p);
void __cdecl CharacterUpdate_OccupantJob(CharacterJobPacket<VehicleOccupantUpdateSlot> *p);

#endif // DSF_SPIKE_COCKPIT_OCCUPANT_H
