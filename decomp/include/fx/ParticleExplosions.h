#ifndef DSF_SPIKE_PARTICLE_EXPLOSIONS_H
#define DSF_SPIKE_PARTICLE_EXPLOSIONS_H

#include "render/RenderStateStack.h"
#include "render/DynamicMeshFillCallbackRef.h"
#include "dsf_decomp.h"
#include "replay/ReplaySystemCalls.h"
#include "fx/ParticleRenderDesc.h"
#include "common/DeletionListenerPtr.h"
#include "zap/ZapCore.h"
#include "zap/PlayerZapController.h"
#include <stddef.h>
#include <math.h>
#include <new>
#include <intrin.h>

// ---------------------------------------------------------------------------
// Forward declarations & Engine directory
// ---------------------------------------------------------------------------
class GraphicsManager;
class DynamicLightPoolManager;
class MoviePlayer;
class GameVehicleManager;
class GameVehicle;
class CameraBase;
struct DrawSortKey;

struct ParticleEngineDirectory {
    uint8_t                             m_pad_000[0x00C];
    GraphicsManager * volatile          graphics_manager;           // +0x00C
    uint8_t                             m_pad_010[0x21C];
    ReplaySystem                       *replay_manager;             // +0x22C
    uint8_t                             m_pad_230[0x0E4];
    DynamicLightPoolManager * volatile  dynamic_light_pool_manager; // +0x314
    uint8_t                             m_pad_318[0x430];
    MoviePlayer                        *movie_player;               // +0x748
    uint8_t                             m_pad_74C[0x048];
    GameVehicleManager                 *game_vehicle_manager;       // +0x794
};

extern ParticleEngineDirectory *g_EngineSingleton;
extern ParticleEngineDirectory * __cdecl Engine_GetSingleton();

inline ParticleEngineDirectory *GetParticleEngine() {
    if (!g_EngineSingleton) {
        g_EngineSingleton = Engine_GetSingleton();
    }
    return g_EngineSingleton;
}

inline GraphicsManager *GetGraphicsManagerVolatile() {
    return GetParticleEngine()->graphics_manager;
}

inline MoviePlayer *GetMoviePlayerVolatile() {
    return *(MoviePlayer * volatile *)&GetParticleEngine()->movie_player;
}

inline DynamicLightPoolManager *GetDynamicLightPoolManagerVolatile() {
    return GetParticleEngine()->dynamic_light_pool_manager;
}

// ---------------------------------------------------------------------------
// Math helpers
// ---------------------------------------------------------------------------
struct Vec4Ctor {
    float x;
    float y;
    float z;
    float w;

    Vec4Ctor() {}
    Vec4Ctor(float vx, float vy, float vz, float vw) : x(vx), y(vy), z(vz), w(vw) {}
    Vec4Ctor(float s) : x(s), y(s), z(s), w(s) {}
};

struct Vec4fEx : public Vec4Ctor {
    void NormalizeFrom(const Vec4f *src);
    void QuatSlerpVec4(Vec4f *out, const Vec4f *other, const Vec4Ctor *tVec) const;
    Vec4f *QuatSlerpScalar(Vec4f *out, const Vec4f *other, float t) const;
};

struct Mat44fEx : public Mat44f {
    using Mat44f::operator=;
    void SetIdentity();
    Vec4Ctor *TransformVec4(Vec4Ctor *out, const Vec4Ctor *in) const;
    bool IsOrthonormalUpper3x3(float eps) const;
    int32_t IsAffineOrthonormal(float eps) const;
};

// ---------------------------------------------------------------------------
// AsyncTaskGroup & Intrusive Task-Node Base
// ---------------------------------------------------------------------------
class AsyncTaskGroup {
public:
    void Wait();
    void Release();
    void Destruct();
    void Destroy();
};

class AsyncTaskManager {
public:
    AsyncTaskGroup *Acquire(AsyncTaskGroup **ownerSlot);
};

extern AsyncTaskManager *g_AsyncTaskManager;

struct TaskNodeLink {
    TaskNodeLink *next;     // +0x00 (object +0x04)
    TaskNodeLink *prev;     // +0x04 (object +0x08)
    void         *callback; // +0x08 (object +0x0C)

    TaskNodeLink() {}
    TaskNodeLink(void *cb);
    ~TaskNodeLink() {
        prev->next = next;
        next->prev = prev;
    }
};

extern TaskNodeLink  g_TaskNodeListHead;
extern TaskNodeLink *g_TaskNodeListTail;
extern void __cdecl  LitterManager_TaskCallback();

inline TaskNodeLink::TaskNodeLink(void *cb) {
    callback = cb;
    prev = g_TaskNodeListTail;
    next = &g_TaskNodeListHead;
    g_TaskNodeListTail->next = this;
    g_TaskNodeListTail = this;
}

class IntrusiveTaskBase {
public:
    // Pure polymorphic base at +0x00 (vtable 0x00DE2390, ??_G 0x00591AF0);
    // TaskNodeLink is a separate non-polymorphic base at +0x04 on derived classes.
    virtual ~IntrusiveTaskBase() {}
};

class CollisionDebrisManager : public TaskNodeLink, public IntrusiveTaskBase {
public:
    uint8_t         m_pad_0010[0x5910];
    AsyncTaskGroup *m_asyncTaskGroup; // +0x5920 (dword 0x1648)

    virtual ~CollisionDebrisManager();
    CollisionDebrisManager *ScalarDeletingDtor(uint8_t flags);
};
DSF_DECOMP_STATIC_ASSERT(offsetof(CollisionDebrisManager, m_asyncTaskGroup) == 0x5920, off_debris_atg);

// ---------------------------------------------------------------------------
// VehicleExplosionManager & DynamicLightPoolManager
// ---------------------------------------------------------------------------
class __declspec(align(8)) DynamicLightPoolManager {
public:
    void **m_vftable; // +0x00
    void AddPointLight(const Vec4f *pos, const Vec4f *color, int32_t lightId);
};

class VehicleExplosionManager {
public:
    Vec4f m_explosionPositions[8]; // +0x00
    float m_flashTimers[8];        // +0x80
    void *m_replaySfxClient;       // +0xA0

    void UpdateLights();
};
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleExplosionManager, m_flashTimers) == 0x80, off_vem_timers);

// ---------------------------------------------------------------------------
// Explosion & MoviePlayer & RenderStateStack
// ---------------------------------------------------------------------------
class CameraBase {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual const Mat44f *GetViewMatrix(); // +0x50
};

struct CameraHandle {
    CameraBase *ptr;
};

struct DrawSortKey {
    uint32_t words[5];
};

extern DrawSortKey * __cdecl DrawSortKey_BuildFromCameraDepth(
    DrawSortKey *outKey,
    uint32_t layer,
    const Vec4Ctor *worldPos,
    const Mat44f *viewMatrix,
    uint16_t subKey,
    uint8_t flagA,
    uint8_t flagB);

class __declspec(align(8)) MoviePlayer {
public:
    void **m_vftable; // +0x00
    bool OpenFile(const char *path);
    void StopAndClose();
    void SetShaderUID(uint64_t shaderUid);
    void DrawCenteredUnitQuad(void *renderCtx, const Mat44f *worldMatrix, uint32_t sortKeyAddr, uint32_t flag);
};

class Explosion {
public:
    Mat44fEx m_billboardWorldMatrix; // +0x00
    Vec4Ctor m_worldPosition;        // +0x40
    uint64_t m_shaderUid;            // +0x50
    float    m_billboardWidth;       // +0x58
    float    m_billboardHeight;      // +0x5C
    int32_t  m_playbackState;        // +0x60

    bool Init(const char *moviePath);
    void Stop();
    void Render(CameraHandle cam);
};
DSF_DECOMP_STATIC_ASSERT(offsetof(Explosion, m_worldPosition) == 0x40, off_exp_pos);
DSF_DECOMP_STATIC_ASSERT(offsetof(Explosion, m_shaderUid) == 0x50, off_exp_uid);
DSF_DECOMP_STATIC_ASSERT(offsetof(Explosion, m_playbackState) == 0x60, off_exp_state);

// ---------------------------------------------------------------------------
// PlayerZapController array wrapper (0x00514E70)
// ---------------------------------------------------------------------------
class PlayerZapControllerArray {
public:
    PlayerZapController m_players[2];

    ZapLevel GetRequestedLevel(int32_t playerIndex);
};

// ---------------------------------------------------------------------------
// ParticleRibbonPool & GraphicsManager
// ---------------------------------------------------------------------------
class ParticleRibbonMeshGen {
public:
    virtual void v00() {}
    virtual void Generate(int32_t pass, void *vb, uint32_t vCount, void *ib, uint32_t iCount) {}

    uint32_t m_ribbonCount; // +0x04

    ParticleRibbonMeshGen(uint32_t count) : m_ribbonCount(count) {}
};

struct MeshGenRef {
    ParticleRibbonMeshGen *ptr;
    MeshGenRef(ParticleRibbonMeshGen *p) : ptr(p) {}
    MeshGenRef(const MeshGenRef &o) : ptr(o.ptr) {}
};

class __declspec(align(8)) GraphicsManager {
public:
    void **m_vftable; // +0x00
    void UpdateDynamicMeshBuffers(const uint64_t *meshHandle, uint32_t vertCount, uint32_t idxCount, DynamicMeshFillCallbackRef gen);
    void ReleaseDynamicTexture(uint64_t handle);
    void ReleaseDynamicMesh(uint64_t handle);
};

class ParticleRibbonPool {
public:
    Vec4f    m_ribbonSlots[256][9];  // +0x0000 .. +0x8FFF
    uint8_t  m_pad_9000[0x4C0];      // +0x9000 .. +0x94BF
    uint64_t m_templateMeshHandle;   // +0x94C0
    uint64_t m_dynamicBufferHandle;  // +0x94C8
    float    m_ribbonWidthScale;     // +0x94D0
    uint8_t  m_pad_94D4[8];          // +0x94D4
    uint8_t  m_slotOccupied[256];    // +0x94DC

    ParticleRibbonPool();
    void FreeSlot(int32_t index);
    void Init();
    void RecreateMesh();
    void ReleaseDynamicBuffer();
    void Shutdown();
};
DSF_DECOMP_STATIC_ASSERT(offsetof(ParticleRibbonPool, m_templateMeshHandle) == 0x94C0, off_prp_mesh);
DSF_DECOMP_STATIC_ASSERT(offsetof(ParticleRibbonPool, m_dynamicBufferHandle) == 0x94C8, off_prp_dyn);

// ---------------------------------------------------------------------------
// LitterManager
// ---------------------------------------------------------------------------
struct LitterSimState {
    Vec4f   vehicle_positions[8];       // +0x0000 (mgr +0x0010)
    int32_t vehicle_pos_count;          // +0x0080 (mgr +0x0090)
    Vec4f   vehicle_velocities[8];      // +0x0084 (mgr +0x0094)
    int32_t vehicle_vel_count;          // +0x0104 (mgr +0x0114)
    Vec4f   particle_velocities[416];   // +0x0108 (mgr +0x0118)
    Vec4f   particle_spin_axes[416];    // +0x1B08 (mgr +0x1B18)
    Vec4f   ground_normals[416];        // +0x3508 (mgr +0x3518)
    float   ground_heights[416];        // +0x4F08 (mgr +0x4F18)
    uint8_t ground_valid_flags[416];    // +0x5588 (mgr +0x5598)
    int32_t pending_raycast_counts[8];  // +0x5728 (mgr +0x5738)
    uint8_t resting_flags[416];         // +0x5748 (mgr +0x5758)
    uint8_t pad_58E8[8];                // +0x58E8 .. +0x58EF

    LitterSimState() {}
    LitterSimState(int) : vehicle_pos_count(0), vehicle_vel_count(0) {}
};
DSF_DECOMP_STATIC_ASSERT(offsetof(LitterSimState, pending_raycast_counts) == 0x5728, off_lsim_pending);

struct LitterFrameBuffer {
    int32_t active_counts[8];           // +0x0000
    uint8_t data[0x6820 - 32];          // +0x0020 .. +0x681F
};
DSF_DECOMP_STATIC_ASSERT(sizeof(LitterFrameBuffer) == 0x6820, sz_lfb);

struct LitterSimContext {
    LitterSimState *state;
};

struct LitterFrameContext {
    LitterFrameBuffer *frame;
};

class LitterManager : public TaskNodeLink, public IntrusiveTaskBase {
public:
    LitterSimState    m_simState;                  // +0x0010 .. +0x58FF
    uint32_t          m_litterModelUids[2];        // +0x5900
    uint32_t          m_activeRoadSegments[16];    // +0x5908
    int32_t           m_activeRoadSegmentCount;    // +0x5948
    AsyncTaskGroup   *m_asyncTaskGroup;            // +0x594C
    void             *m_lastPlayerRoadSegment;     // +0x5950
    uint32_t          m_tickCounter;               // +0x5954
    uint8_t           m_forceSyncStep;             // +0x5958
    uint8_t           m_pad_5959[3];               // +0x5959
    int32_t           m_tripleBufferIndices[3];    // +0x595C
    uint8_t           m_pad_5968[8];               // +0x5968
    LitterFrameBuffer m_frameBuffers[3];           // +0x5970

    LitterManager();
    virtual ~LitterManager();
    LitterManager *ScalarDeletingDtor(uint8_t flags);

    void Init();
    void Tick();
    void UpdateActiveRoadSegments(LitterSimContext *simCtx, LitterFrameContext *frameCtx);
    void UpdatePendingGroundRaycasts(LitterSimContext *simCtx, LitterFrameContext *frameCtx);
    void RaycastSlotGroundHeights(uint32_t slotIdx, LitterSimContext *simCtx, LitterFrameContext *frameCtx);
    void DispatchSimStep();
};
DSF_DECOMP_STATIC_ASSERT(offsetof(LitterManager, m_simState) == 0x0010, off_lm_sim);
DSF_DECOMP_STATIC_ASSERT(offsetof(LitterManager, m_litterModelUids) == 0x5900, off_lm_uids);
DSF_DECOMP_STATIC_ASSERT(offsetof(LitterManager, m_asyncTaskGroup) == 0x594C, off_lm_atg);
DSF_DECOMP_STATIC_ASSERT(offsetof(LitterManager, m_tickCounter) == 0x5954, off_lm_tick);
DSF_DECOMP_STATIC_ASSERT(offsetof(LitterManager, m_tripleBufferIndices) == 0x595C, off_lm_tbi);
DSF_DECOMP_STATIC_ASSERT(offsetof(LitterManager, m_frameBuffers) == 0x5970, off_lm_fb);

// ---------------------------------------------------------------------------
// ParticleSystemDesc & ParticleSystem variants
// ---------------------------------------------------------------------------
#include "fx/ParticleSystemDesc.h"

class IParticleSimBackend {
public:
    virtual void StepFast(float dt, uint32_t b, uint32_t c) = 0; // +0x00
    virtual void StepSlow(float dt, uint32_t b, uint32_t c) = 0; // +0x04
    virtual void v08() = 0;
    virtual void v0C() = 0;
    virtual void Release(int32_t flag) = 0; // +0x10
};

class ParticleSimBackend : public IParticleSimBackend {
public:
    virtual void StepFast(float dt, uint32_t b, uint32_t c);
    virtual void StepSlow(float dt, uint32_t b, uint32_t c);
    virtual void v08();
    virtual void v0C();
    virtual void Release(int32_t flag);
};

// Common prefix of the solver kernels at +0x08 or +0x10.
struct ParticleSolverState {
    ParticleSimBackend backend;
    uint32_t reserved04;
    ParticleEmitterDesc emitter;
    uint8_t pad198[0x60];
    float accumulator;
};

DSF_DECOMP_STATIC_ASSERT(offsetof(ParticleSolverState, backend) == 0, solver_backend);
DSF_DECOMP_STATIC_ASSERT(offsetof(ParticleSolverState, emitter) == 8, solver_emitter);
DSF_DECOMP_STATIC_ASSERT(offsetof(ParticleSolverState, accumulator) == 0x1F8, solver_accumulator);
DSF_DECOMP_STATIC_ASSERT(sizeof(ParticleSolverState) == 0x1FC, solver_state_size);

class IParticleSystem {
public:
    virtual void v00() = 0;
    virtual void v04() = 0;
    virtual void StepSimulation(float dt, uint32_t b, uint32_t c, bool useFast) = 0; // +0x08
    virtual void SetVisibility(bool visible) = 0; // +0x0C
    virtual void EnableVisibility() = 0; // +0x10
    virtual void DisableVisibility() = 0; // +0x14
    virtual void SetAuxFlag(uint8_t flag) = 0; // +0x18
    virtual uint8_t GetAuxFlag() const = 0; // +0x1C
    virtual void SetPosition(const Vec4f *pos) = 0; // +0x20
    virtual void SetUniformEmissionVelocity(const Vec4f *vel) = 0; // +0x24
    virtual void SetParticleSize(float size) = 0; // +0x28
    virtual void v2C() = 0;
    virtual void SetEmissionRate(const Vec4f *rate) = 0; // +0x30
    virtual uint8_t GetCollisionFlag() const = 0; // +0x34
    virtual void SetAuxVector(const Vec4f *value) = 0; // +0x38
    virtual Vec4f GetAuxVector() const = 0; // +0x3C
    virtual void v40() = 0;
    virtual void ResetAccumulator() = 0; // +0x44
    virtual ParticleSystemDesc GetDesc() = 0;
    virtual void v4C() = 0;
    virtual void v50() = 0;
    virtual const ParticleEmitterDesc *GetEmitterDesc() const = 0; // +0x54
    virtual ParticleEmitterDesc *GetMutableEmitterDesc() = 0; // +0x58
    virtual const ParticleRenderDesc *GetRenderDesc() const = 0; // +0x5C
};

class DustRestingParticleSystem : public IParticleSystem {
public:
    uint8_t             m_pad_004[0xC];
    ParticleSolverState m_sim;
    uint8_t             m_pad_20C[0x454];
    float              m_viscosityConstant; // +0x660 (dword 0x198)
    Vec4f              m_gravityVector;     // +0x664 (dwords 0x199..0x19C)
    uint8_t            m_pad_674[0x0C];
    ParticleRenderDesc m_renderDesc;        // +0x680 (dword 0x1A0)
    uint32_t           m_extra850;          // +0x850 (dword 0x214)
    uint32_t           m_extra854;          // +0x854 (dword 0x215)
    Vec4f              m_auxVector;
    uint8_t            m_enableCollisions;
    uint8_t            m_auxFlag;

    void StepSimulation(float dt, uint32_t b, uint32_t c, bool useFast);
    void SetVisibility(bool visible);
    void EnableVisibility();
    void DisableVisibility();
    void SetAuxFlag(uint8_t flag);
    uint8_t GetAuxFlag() const;
    void SetPosition(const Vec4f *pos);
    void SetUniformEmissionVelocity(const Vec4f *vel);
    void SetParticleSize(float size);
    void SetEmissionRate(const Vec4f *rate);
    uint8_t GetCollisionFlag() const;
    void SetAuxVector(const Vec4f *value);
    Vec4f GetAuxVector() const;
    void ResetAccumulator();
    ParticleSystemDesc GetDesc();
    const ParticleEmitterDesc *GetEmitterDesc() const;
    ParticleEmitterDesc *GetMutableEmitterDesc();
    const ParticleRenderDesc *GetRenderDesc() const;
};

class DustVortexParticleSystem : public IParticleSystem {
public:
    uint8_t             m_pad_004[0x4];
    ParticleSolverState m_sim;
    uint8_t             m_pad_204[0xC];
    float                m_viscosityConstant; // +0x210 (dword 0x84)
    Vec4f                m_gravityVector;     // +0x214 (dwords 0x85..0x88)
    ParticleVortexParams m_vortexParams;      // +0x224 (dword 0x89, 16 dwords)
    uint8_t              m_pad_264[0x04];
    ParticleRenderDesc   m_renderDesc;        // +0x268 (dword 0x9A)
    uint32_t             m_extra438;          // +0x438 (dword 0x10E)
    uint32_t             m_extra43C;          // +0x43C (dword 0x10F)
    Vec4f              m_auxVector;
    uint8_t            m_enableCollisions;
    uint8_t            m_auxFlag;

    void StepSimulation(float dt, uint32_t b, uint32_t c, bool useFast);
    void SetVisibility(bool visible);
    void EnableVisibility();
    void DisableVisibility();
    void SetAuxFlag(uint8_t flag);
    uint8_t GetAuxFlag() const;
    void SetPosition(const Vec4f *pos);
    void SetUniformEmissionVelocity(const Vec4f *vel);
    void SetParticleSize(float size);
    void SetEmissionRate(const Vec4f *rate);
    uint8_t GetCollisionFlag() const;
    void SetAuxVector(const Vec4f *value);
    Vec4f GetAuxVector() const;
    void ResetAccumulator();
    ParticleSystemDesc GetDesc();
    const ParticleEmitterDesc *GetEmitterDesc() const;
    ParticleEmitterDesc *GetMutableEmitterDesc();
    const ParticleRenderDesc *GetRenderDesc() const;
};

class FluidParticleSystem : public IParticleSystem {
public:
    uint8_t             m_pad_004[0x4];
    ParticleSolverState m_sim;
    uint8_t             m_pad_204[0x10];
    float                       m_viscosityConstant; // +0x214 (dword 0x85)
    Vec4f                       m_gravityVector;     // +0x218 (dwords 0x86..0x89)
    ParticleDoubleDensityParams m_doubleDensity;     // +0x228 (dword 0x8A, 8 dwords)
    float                       m_impulseScaleFactor;// +0x248 (dword 0x92)
    uint8_t                     m_pad_24C[0x04];
    ParticleRenderDesc          m_renderDesc;        // +0x250 (dword 0x94)
    uint32_t                    m_extra420;          // +0x420 (dword 0x108)
    uint32_t                    m_extra424;          // +0x424 (dword 0x109)
    Vec4f              m_auxVector;
    uint8_t            m_enableCollisions;
    uint8_t            m_auxFlag;

    void StepSimulation(float dt, uint32_t b, uint32_t c, bool useFast);
    void SetVisibility(bool visible);
    void EnableVisibility();
    void DisableVisibility();
    void SetAuxFlag(uint8_t flag);
    uint8_t GetAuxFlag() const;
    void SetPosition(const Vec4f *pos);
    void SetUniformEmissionVelocity(const Vec4f *vel);
    void SetParticleSize(float size);
    void SetEmissionRate(const Vec4f *rate);
    uint8_t GetCollisionFlag() const;
    void SetAuxVector(const Vec4f *value);
    Vec4f GetAuxVector() const;
    void ResetAccumulator();
    ParticleSystemDesc GetDesc();
    const ParticleEmitterDesc *GetEmitterDesc() const;
    ParticleEmitterDesc *GetMutableEmitterDesc();
    const ParticleRenderDesc *GetRenderDesc() const;
};

class GenericParticleSystem : public IParticleSystem {
public:
    uint8_t             m_pad_004[0x4];
    ParticleSolverState m_sim;
    uint8_t             m_pad_204[0x10];
    ParticleGenericSolverParams m_solverParams;      // +0x214 (dword 0x85, 0x44 dwords)
    uint8_t                     m_pad_324[0x04];
    ParticleRenderDesc          m_renderDesc;        // +0x328 (dword 0xCA)
    uint32_t                    m_extra4F8;          // +0x4F8 (dword 0x13E)
    uint32_t                    m_extra4FC;          // +0x4FC (dword 0x13F)
    Vec4f              m_auxVector;
    uint8_t            m_enableCollisions;
    uint8_t            m_auxFlag;

    void StepSimulation(float dt, uint32_t b, uint32_t c, bool useFast);
    void SetVisibility(bool visible);
    void EnableVisibility();
    void DisableVisibility();
    void SetAuxFlag(uint8_t flag);
    uint8_t GetAuxFlag() const;
    void SetPosition(const Vec4f *pos);
    void SetUniformEmissionVelocity(const Vec4f *vel);
    void SetParticleSize(float size);
    void SetEmissionRate(const Vec4f *rate);
    uint8_t GetCollisionFlag() const;
    void SetAuxVector(const Vec4f *value);
    Vec4f GetAuxVector() const;
    void ResetAccumulator();
    ParticleSystemDesc GetDesc();
    const ParticleEmitterDesc *GetEmitterDesc() const;
    ParticleEmitterDesc *GetMutableEmitterDesc();
    const ParticleRenderDesc *GetRenderDesc() const;
};

class RainParticleSystem : public IParticleSystem {
public:
    uint8_t             m_pad_004[0xC];
    ParticleSolverState m_sim;
    uint8_t             m_pad_20C[0x244];
    float              m_minSplitMass;      // +0x450 (dword 0x114)
    float              m_minSplitSize;      // +0x454 (dword 0x115)
    float              m_viscosityConstant; // +0x458 (dword 0x116)
    Vec4f              m_gravityVector;     // +0x45C (dwords 0x117..0x11A)
    uint8_t            m_pad_46C[0x04];
    ParticleRenderDesc m_renderDesc;        // +0x470 (dword 0x11C)
    uint32_t           m_extra640;          // +0x640 (dword 0x190 = 400)
    uint32_t           m_extra644;          // +0x644 (dword 0x191)
    Vec4f              m_auxVector;
    uint8_t            m_enableCollisions;
    uint8_t            m_auxFlag;

    void StepSimulation(float dt, uint32_t b, uint32_t c, bool useFast);
    void SetVisibility(bool visible);
    void EnableVisibility();
    void DisableVisibility();
    void SetAuxFlag(uint8_t flag);
    uint8_t GetAuxFlag() const;
    void SetPosition(const Vec4f *pos);
    void SetUniformEmissionVelocity(const Vec4f *vel);
    void SetParticleSize(float size);
    void SetEmissionRate(const Vec4f *rate);
    uint8_t GetCollisionFlag() const;
    void SetAuxVector(const Vec4f *value);
    Vec4f GetAuxVector() const;
    void ResetAccumulator();
    ParticleSystemDesc GetDesc();
    const ParticleEmitterDesc *GetEmitterDesc() const;
    ParticleEmitterDesc *GetMutableEmitterDesc();
    const ParticleRenderDesc *GetRenderDesc() const;
};

class SandParticleSystem : public IParticleSystem {
public:
    uint8_t             m_pad_004[0x4];
    ParticleSolverState m_sim;
    uint8_t             m_pad_204[0xC];
    float              m_viscosityConstant; // +0x210 (dword 0x84)
    Vec4f              m_gravityVector;     // +0x214 (dwords 0x85..0x88)
    float              m_restArea;          // +0x224 (dword 0x89)
    float              m_restSpeed;         // +0x228 (dword 0x8A)
    uint8_t            m_pad_22C[0x04];
    ParticleRenderDesc m_renderDesc;        // +0x230 (dword 0x8C)
    uint32_t           m_extra400;          // +0x400 (dword 0x100)
    uint32_t           m_extra404;          // +0x404 (dword 0x101)
    Vec4f              m_auxVector;
    uint8_t            m_enableCollisions;
    uint8_t            m_auxFlag;

    void StepSimulation(float dt, uint32_t b, uint32_t c, bool useFast);
    void SetVisibility(bool visible);
    void EnableVisibility();
    void DisableVisibility();
    void SetAuxFlag(uint8_t flag);
    uint8_t GetAuxFlag() const;
    void SetPosition(const Vec4f *pos);
    void SetUniformEmissionVelocity(const Vec4f *vel);
    void SetParticleSize(float size);
    void SetEmissionRate(const Vec4f *rate);
    uint8_t GetCollisionFlag() const;
    void SetAuxVector(const Vec4f *value);
    Vec4f GetAuxVector() const;
    void ResetAccumulator();
    ParticleSystemDesc GetDesc();
    const ParticleEmitterDesc *GetEmitterDesc() const;
    ParticleEmitterDesc *GetMutableEmitterDesc();
    const ParticleRenderDesc *GetRenderDesc() const;
};

// ---------------------------------------------------------------------------
class SmokeParticleSystem : public IParticleSystem {
public:
    uint8_t             m_pad_004[0xC];
    ParticleSolverState m_sim;
    uint8_t             m_pad_20C[0x484];
    ParticleRenderDesc m_renderDesc;
    uint32_t           m_extra860;
    uint32_t           m_extra864;
    Vec4f              m_auxVector;
    uint8_t            m_enableCollisions;
    uint8_t            m_auxFlag;

    void StepSimulation(float dt, uint32_t b, uint32_t c, bool useFast);
    void SetVisibility(bool visible);
    void EnableVisibility();
    void DisableVisibility();
    void SetAuxFlag(uint8_t flag);
    uint8_t GetAuxFlag() const;
    void SetPosition(const Vec4f *pos);
    void SetUniformEmissionVelocity(const Vec4f *vel);
    void SetParticleSize(float size);
    void SetEmissionRate(const Vec4f *rate);
    uint8_t GetCollisionFlag() const;
    void SetAuxVector(const Vec4f *value);
    Vec4f GetAuxVector() const;
    void ResetAccumulator();
    ParticleSystemDesc GetDesc();
    const ParticleEmitterDesc *GetEmitterDesc() const;
    ParticleEmitterDesc *GetMutableEmitterDesc();
    const ParticleRenderDesc *GetRenderDesc() const;
};

// ParticleSystemBase8 / 16 & WireParticleSystem
// ---------------------------------------------------------------------------
#include "common/IActiveLifeBehaviour.h"

class IActiveLifeBehaviourB {
public:
    virtual ~IActiveLifeBehaviourB() {}
};

class ParticleSystemBase8 : public IActiveLifeBehaviour {
public:
    uint32_t           m_pad04;
    ParticleSimBackend m_backend; // +0x08

    virtual ~ParticleSystemBase8();
    ParticleSystemBase8 *ScalarDeletingDtor(uint8_t flags);
};

class ParticleSystemBase16 : public IActiveLifeBehaviour {
public:
    uint32_t           m_pad04;
    uint32_t           m_pad08;
    uint32_t           m_pad0C;
    ParticleSimBackend m_backend; // +0x10

    virtual ~ParticleSystemBase16();
    ParticleSystemBase16 *ScalarDeletingDtor(uint8_t flags);
};

class WireParticleSystem : public IActiveLifeBehaviour, public IActiveLifeBehaviourB {
public:
    ParticleSolverState m_sim;
    uint8_t m_pad204[0x3C];
    ParticleRenderDesc m_renderDesc;
    uint32_t m_extra410;
    uint32_t m_extra414;
    Vec4f m_auxVector;
    uint8_t m_enableCollisions;
    uint8_t m_auxFlag;
    uint8_t m_pad42A[6];

    virtual ~WireParticleSystem();
    WireParticleSystem *ScalarDeletingDtor(uint8_t flags);

    void StepSimulation(float dt, uint32_t b, uint32_t c, bool useFast);
    void EnableVisibility();
    void DisableVisibility();
    void SetPosition(const Vec4f *pos);
    void SetVisibility(bool visible);
    void SetUniformEmissionVelocity(const Vec4f *vel);
    void SetParticleSize(float size);
    void SetEmissionRate(const Vec4f *rate);
    void SetAuxFlag(uint8_t flag);
    uint8_t GetAuxFlag() const;
    uint8_t GetCollisionFlag() const;
    void SetAuxVector(const Vec4f *value);
    Vec4f GetAuxVector() const;
    void ResetAccumulator();
    const ParticleEmitterDesc *GetEmitterDesc() const;
    ParticleEmitterDesc *GetMutableEmitterDesc();
    const ParticleRenderDesc *GetRenderDesc() const;
};

// ---------------------------------------------------------------------------
// BlastCloudSlot & BlastCloudManager
// ---------------------------------------------------------------------------
class GameVehicle {
public:
    void *m_vftable; // +0x00
    void RegisterDeletionListener(PointerArgHandle listener, int32_t priority);
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);
    const Mat44f *GetWorldMatrix();
};

class ReplaySFXClient {
public:
    void RecordDestroyBlastCloud(int32_t cloudId);
    void RecordAttachBlastCloudToVehicle(int32_t cloudId, GameVehicleHandle vehicle);
    void RecordStopBlastCloud(int32_t cloudId);
    void RecordUpdateBlastCloud(const struct BlastCloudSlot *slot);
    void RecordClearAllBlastClouds();
};

struct BlastCloudDesc {
    Vec4Ctor     position;                // +0x00
    Vec4f        direction;               // +0x10
    Vec4f        camera_jitter_extents;   // +0x20
    GameVehicle *attached_vehicle;        // +0x30
    int32_t      extra_param;             // +0x34
    float        intensity;               // +0x38
    float        emit_period;             // +0x3C
    float        emit_period_variance;    // +0x40
    uint32_t     use_vehicle_attachments; // +0x44
    int32_t      particle_event_id;       // +0x48
    uint8_t      one_shot;                // +0x4C
    uint8_t      camera_relative;         // +0x4D
    uint8_t      keep_upright;            // +0x4E
    uint8_t      dirty_position;          // +0x4F
    uint8_t      dirty_direction;         // +0x50
    uint8_t      dirty_camera_jitter;     // +0x51
    uint8_t      dirty_vehicle;           // +0x52
    uint8_t      dirty_extra_param;       // +0x53
    uint8_t      dirty_intensity;         // +0x54
    uint8_t      dirty_emit_period;       // +0x55
    uint8_t      dirty_emit_variance;     // +0x56
    uint8_t      dirty_use_attachments;   // +0x57
    uint8_t      dirty_particle_event;    // +0x58
    uint8_t      dirty_one_shot;          // +0x59
    uint8_t      dirty_camera_relative;   // +0x5A
    uint8_t      dirty_keep_upright;      // +0x5B
};

struct BlastCloudSlot {
    Vec4Ctor     position;                // +0x00
    Vec4f        direction;               // +0x10
    Vec4f        camera_jitter_extents;   // +0x20
    GameVehicle *attached_vehicle;        // +0x30
    int32_t      extra_param;             // +0x34
    float        intensity;               // +0x38
    float        emit_period;             // +0x3C
    float        emit_period_variance;    // +0x40
    float        emit_timer;              // +0x44
    int32_t      cloud_id;                // +0x48
    uint32_t     use_vehicle_attachments; // +0x4C
    int32_t      particle_event_id;       // +0x50
    uint8_t      one_shot;                // +0x54
    uint8_t      camera_relative;         // +0x55
    uint8_t      keep_upright;            // +0x56
    uint8_t      pad_57;                  // +0x57

    void ApplyDirtyDesc(const BlastCloudDesc *desc);
};
DSF_DECOMP_STATIC_ASSERT(sizeof(BlastCloudSlot) == 0x58, sz_bcs);

class BlastCloudManager {
public:
    virtual ~BlastCloudManager();

    BlastCloudSlot m_slots[10]; // +0x04 .. +0x373

    BlastCloudSlot *GetActiveSlotByOrdinal(int32_t ordinal);
    int32_t         FindSlotById(int32_t cloudId) const;
    int32_t         FindSlotByVehicle(GameVehicle *vehicle) const {
        for (int32_t i = 0; i < 10; ++i) {
            if (m_slots[i].attached_vehicle == vehicle) {
                return i;
            }
        }
        return -1;
    }
    void            Init();
    void            BindSlotVehicle(int32_t slotIndex, GameVehicleHandle vehicle);
    void            UnbindSlotVehicle(int32_t slotIndex);
    bool            Destroy(int32_t cloudId);
    bool            AttachToVehicle(int32_t cloudId, GameVehicleHandle vehicle);
    bool            StopAndDetachVehicle(int32_t cloudId);
    bool            Update(int32_t cloudId, const BlastCloudDesc *desc);
    void            ClearAll();
};
DSF_DECOMP_STATIC_ASSERT(offsetof(BlastCloudManager, m_slots) == 0x04, off_bcm_slots);

#define DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(cond, name) typedef char dsf_particle_explosions_sa_##name[(cond) ? 1 : -1]
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(sizeof(DustRestingParticleSystem) == 0x870, DustRestingParticleSystem_size);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(sizeof(DustVortexParticleSystem) == 0x458, DustVortexParticleSystem_size);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(sizeof(FluidParticleSystem) == 0x440, FluidParticleSystem_size);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(sizeof(GenericParticleSystem) == 0x518, GenericParticleSystem_size);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(sizeof(RainParticleSystem) == 0x660, RainParticleSystem_size);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(sizeof(SandParticleSystem) == 0x420, SandParticleSystem_size);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(sizeof(BlastCloudDesc) == 0x5C, BlastCloudDesc_size);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(offsetof(ParticleEngineDirectory, graphics_manager) == 0xC, ParticleEngineDirectory_graphics_manager);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(offsetof(ParticleEngineDirectory, replay_manager) == 0x22C, ParticleEngineDirectory_replay_manager);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(offsetof(ParticleEngineDirectory, dynamic_light_pool_manager) == 0x314, ParticleEngineDirectory_dynamic_light_pool_manager);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(offsetof(ParticleEngineDirectory, movie_player) == 0x748, ParticleEngineDirectory_movie_player);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(offsetof(ParticleEngineDirectory, game_vehicle_manager) == 0x794, ParticleEngineDirectory_game_vehicle_manager);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(sizeof(ParticleSystemDesc) == 0x490, ParticleSystemDesc_size);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(offsetof(ParticleSystemDesc, emission_velocity) == 0, ParticleSystemDesc_emitter);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(offsetof(ParticleSystemDesc, render) == 0x2A0, ParticleSystemDesc_render);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(offsetof(ParticleSystemDesc, solver_type) == 0x470, ParticleSystemDesc_solver_type);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(offsetof(ParticleSystemDesc, enable_collisions) == 0x474, ParticleSystemDesc_enable_collisions);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(offsetof(ParticleSystemDesc, start_sound_event_id) == 0x47C, ParticleSystemDesc_start_sound_event_id);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(offsetof(ParticleSystemDesc, stop_sound_event_id) == 0x480, ParticleSystemDesc_stop_sound_event_id);
DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT(sizeof(WireParticleSystem) == 0x430, WireParticleSystem_size);
#undef DSF_PARTICLE_EXPLOSIONS_STATIC_ASSERT

DSF_LAYOUT_ASSERT(offsetof(DustRestingParticleSystem, m_sim) == 0x10, DustRestingParticleSystem_m_sim);
DSF_LAYOUT_ASSERT(offsetof(DustRestingParticleSystem, m_renderDesc) == 0x680, DustRestingParticleSystem_m_renderDesc);
DSF_LAYOUT_ASSERT(offsetof(DustRestingParticleSystem, m_auxVector) == 0x858, DustRestingParticleSystem_m_auxVector);
DSF_LAYOUT_ASSERT(offsetof(DustRestingParticleSystem, m_enableCollisions) == 0x868, DustRestingParticleSystem_m_enableCollisions);
DSF_LAYOUT_ASSERT(offsetof(DustRestingParticleSystem, m_auxFlag) == 0x869, DustRestingParticleSystem_m_auxFlag);
DSF_LAYOUT_ASSERT(offsetof(DustVortexParticleSystem, m_sim) == 0x8, DustVortexParticleSystem_m_sim);
DSF_LAYOUT_ASSERT(offsetof(DustVortexParticleSystem, m_renderDesc) == 0x268, DustVortexParticleSystem_m_renderDesc);
DSF_LAYOUT_ASSERT(offsetof(DustVortexParticleSystem, m_auxVector) == 0x440, DustVortexParticleSystem_m_auxVector);
DSF_LAYOUT_ASSERT(offsetof(DustVortexParticleSystem, m_enableCollisions) == 0x450, DustVortexParticleSystem_m_enableCollisions);
DSF_LAYOUT_ASSERT(offsetof(DustVortexParticleSystem, m_auxFlag) == 0x451, DustVortexParticleSystem_m_auxFlag);
DSF_LAYOUT_ASSERT(offsetof(FluidParticleSystem, m_sim) == 0x8, FluidParticleSystem_m_sim);
DSF_LAYOUT_ASSERT(offsetof(FluidParticleSystem, m_renderDesc) == 0x250, FluidParticleSystem_m_renderDesc);
DSF_LAYOUT_ASSERT(offsetof(FluidParticleSystem, m_auxVector) == 0x428, FluidParticleSystem_m_auxVector);
DSF_LAYOUT_ASSERT(offsetof(FluidParticleSystem, m_enableCollisions) == 0x438, FluidParticleSystem_m_enableCollisions);
DSF_LAYOUT_ASSERT(offsetof(FluidParticleSystem, m_auxFlag) == 0x439, FluidParticleSystem_m_auxFlag);
DSF_LAYOUT_ASSERT(offsetof(GenericParticleSystem, m_sim) == 0x8, GenericParticleSystem_m_sim);
DSF_LAYOUT_ASSERT(offsetof(GenericParticleSystem, m_renderDesc) == 0x328, GenericParticleSystem_m_renderDesc);
DSF_LAYOUT_ASSERT(offsetof(GenericParticleSystem, m_auxVector) == 0x500, GenericParticleSystem_m_auxVector);
DSF_LAYOUT_ASSERT(offsetof(GenericParticleSystem, m_enableCollisions) == 0x510, GenericParticleSystem_m_enableCollisions);
DSF_LAYOUT_ASSERT(offsetof(GenericParticleSystem, m_auxFlag) == 0x511, GenericParticleSystem_m_auxFlag);
DSF_LAYOUT_ASSERT(offsetof(RainParticleSystem, m_sim) == 0x10, RainParticleSystem_m_sim);
DSF_LAYOUT_ASSERT(offsetof(RainParticleSystem, m_renderDesc) == 0x470, RainParticleSystem_m_renderDesc);
DSF_LAYOUT_ASSERT(offsetof(RainParticleSystem, m_auxVector) == 0x648, RainParticleSystem_m_auxVector);
DSF_LAYOUT_ASSERT(offsetof(RainParticleSystem, m_enableCollisions) == 0x658, RainParticleSystem_m_enableCollisions);
DSF_LAYOUT_ASSERT(offsetof(RainParticleSystem, m_auxFlag) == 0x659, RainParticleSystem_m_auxFlag);
DSF_LAYOUT_ASSERT(offsetof(SandParticleSystem, m_sim) == 0x8, SandParticleSystem_m_sim);
DSF_LAYOUT_ASSERT(offsetof(SandParticleSystem, m_renderDesc) == 0x230, SandParticleSystem_m_renderDesc);
DSF_LAYOUT_ASSERT(offsetof(SandParticleSystem, m_auxVector) == 0x408, SandParticleSystem_m_auxVector);
DSF_LAYOUT_ASSERT(offsetof(SandParticleSystem, m_enableCollisions) == 0x418, SandParticleSystem_m_enableCollisions);
DSF_LAYOUT_ASSERT(offsetof(SandParticleSystem, m_auxFlag) == 0x419, SandParticleSystem_m_auxFlag);
DSF_LAYOUT_ASSERT(offsetof(SmokeParticleSystem, m_sim) == 0x10, SmokeParticleSystem_m_sim);
DSF_LAYOUT_ASSERT(offsetof(SmokeParticleSystem, m_renderDesc) == 0x690, SmokeParticleSystem_m_renderDesc);
DSF_LAYOUT_ASSERT(offsetof(SmokeParticleSystem, m_auxVector) == 0x868, SmokeParticleSystem_m_auxVector);
DSF_LAYOUT_ASSERT(offsetof(SmokeParticleSystem, m_enableCollisions) == 0x878, SmokeParticleSystem_m_enableCollisions);
DSF_LAYOUT_ASSERT(offsetof(SmokeParticleSystem, m_auxFlag) == 0x879, SmokeParticleSystem_m_auxFlag);
DSF_LAYOUT_ASSERT(offsetof(WireParticleSystem, m_sim) == 0x8, WireParticleSystem_m_sim);
DSF_LAYOUT_ASSERT(offsetof(WireParticleSystem, m_renderDesc) == 0x240, WireParticleSystem_m_renderDesc);
DSF_LAYOUT_ASSERT(offsetof(WireParticleSystem, m_auxVector) == 0x418, WireParticleSystem_m_auxVector);
DSF_LAYOUT_ASSERT(offsetof(WireParticleSystem, m_enableCollisions) == 0x428, WireParticleSystem_m_enableCollisions);
DSF_LAYOUT_ASSERT(offsetof(WireParticleSystem, m_auxFlag) == 0x429, WireParticleSystem_m_auxFlag);

#endif // DSF_SPIKE_PARTICLE_EXPLOSIONS_H
