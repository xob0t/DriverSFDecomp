#ifndef DSF_DECOMP_SIM120HZ_AUDIO_BRIDGE_H
#define DSF_DECOMP_SIM120HZ_AUDIO_BRIDGE_H

#define _HAS_EXCEPTIONS 0
#include "dsf_decomp.h"
#include "audio/SoundAmbienceOverrideService.h"
#include "common/LocalPlayerCountService.h"
#include "camera/CameraPtr.h"
#include "world/AmbienceProviders.h"
#include <windows.h>
#include <string.h>
#include <new>

// =========================================================================
// Forward Declarations
// =========================================================================

class Engine;
class FrameScheduler;
class ShiftRenderOwner;
class CameraSystem;
class Camera;
class AudioManager;
struct AudioEmitter;
class ShiftSceneTracking;
class SpoolSystem;
class VehicleAudioManager;
class VehicleEngineSound;
class GameSoundManager;
class SoundAudioStateService;
class SoundAbilityAudioService;
class InteractiveIconsManager;
class RadiusCallbackManager;
class ScheduledTask;
class SimTask120Hz;
struct RoadSegment;
struct RoadEndpointLink;
struct RoadJunctionLink;

// =========================================================================
// External Globals & Engine / Allocator Functions
// =========================================================================

extern Engine *g_Engine;
extern Engine * __cdecl Engine_GetSingleton();

extern uint32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(uint32_t classId, void *obj);

extern RoadSegment *g_RoadNetworkSegmentTable;

extern const char g_AbilityName_Type0[];
extern const char g_AbilityName_Type1[];

template <typename T>
struct ServiceSlotRef {
    T *ptr;
};

template <typename T>
struct ServiceProxy {
    T *m_ptr;

    ServiceProxy(T *p) : m_ptr(p) {}
    T *operator->() { return m_ptr; }
};

// =========================================================================
// Engine Service Slot Destroyers & ZapAIPresence
// =========================================================================

class InteractiveIconsManager {
public:
    ~InteractiveIconsManager();
};

class RadiusCallbackManager {
public:
    ~RadiusCallbackManager();
};

class IActiveLifeBehaviour {
public:
    virtual ~IActiveLifeBehaviour() {}
};

class ZapAIPresence : public IActiveLifeBehaviour {
public:
    uint8_t m_data[0x2C]; // +0x04..+0x2F (total 0x30 bytes)
};

class ZapAIPresenceMgr {
public:
    ZapAIPresence m_slots[8]; // +0x00..+0x17F (8 * 0x30 = 0x180)
};

class SimWorldSession {
public:
    int64_t  m_sessionStartQpc;      // +0x08
    void    *m_trafficSettingsTable; // +0x10

    virtual ~SimWorldSession();
    SimWorldSession *ScalarDeletingDtor(uint8_t flags);
};

// =========================================================================
// WorldPropReplayMgr / PropSystem
// =========================================================================

struct RuntimeProp {
    uint8_t m_data[0x1B0];
};

struct SecondaryProp {
    uint8_t m_data[0x5B8]; // +0x4A60..+0x5018
};

class SceneResource;

class PropSystem {
public:
    uint8_t                               m_pad_00000[0x198];
    RuntimeProp                           m_runtimePropPool[70];   // +0x198..+0x77B7 (0x7620 bytes)
    uint8_t                               m_pad_077B8[0x2D034];
    IntrusiveListSentinel<SceneResource>   m_sectorList;           // +0x347EC (prev=+0x347EC, next=+0x347F0)
    uint8_t                               m_pad_347F4[0x1C];
    SceneResource                        *m_mruStaticInstanceSector;      // +0x34810

    bool IsDynamicPropPtr(const void *ptr) const;
};

class WorldPropSecondaryPool {
public:
    uint8_t       m_pad_0000[0x4A60];
    SecondaryProp m_secondaryProps; // +0x4A60..+0x5017

    bool IsSecondaryPropPtr(const void *ptr) const;
};

// =========================================================================
// ScheduledTask & SimTask120Hz
// =========================================================================

class FrameScheduler {
public:
    void RegisterTask(ScheduledTask *task, float rateHz);
    void UnregisterTask(ScheduledTask *task);
};

struct QpcTimestamp {
    int64_t m_ticks;
};

class ScheduledTask {
public:
    void        *m_vftable;        // +0x00
    void        *m_listNext;       // +0x04
    void        *m_listPrev;       // +0x08
    uint32_t     m_pad0C;          // +0x0C
    QpcTimestamp m_remainingTicks; // +0x10
    QpcTimestamp m_periodTicks;    // +0x18
    bool8_t      m_isPaused;       // +0x20
    uint8_t      m_pad21[7];       // +0x21..+0x27

    float ComputeInterpAlpha() const;
    void SetEffectiveRateHz(float rateHz);
};

class SimTask120Hz : public ScheduledTask {
public:
    float m_speedScale; // +0x28
    float m_baseRateHz; // +0x2C

    void SetSpeedScale(float scale);
    void Register();
    void Unregister();
};

// =========================================================================
// ShiftViewport & SimRender
// =========================================================================

class IRenderTarget {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual uint64_t GetTextureHandle(int32_t a, int32_t b) = 0; // +0x0C
};

struct RenderTargetHandle {
    IRenderTarget *ptr;
    RenderTargetHandle() {}
    RenderTargetHandle(IRenderTarget *p) : ptr(p) {}
    RenderTargetHandle(const RenderTargetHandle &o) : ptr(o.ptr) {}
};

class ShiftRenderOwner {
public:
    RenderTargetHandle GetPrimaryColorTarget();
};

class ShiftViewport {
public:
    float    m_width;        // +0x00
    float    m_height;       // +0x04
    uint64_t m_targetHandle; // +0x08

    uint64_t GetHandle() const;
    void DestructStub();
    void InitDimensions(int32_t width, int32_t height);
};

class Mat44fOps : public Mat44f {
public:
    void SetIdentity();
    void InvertRigidAffine(const Mat44fOps *src);
};

class Camera {
public:
    const Mat44f &GetMatrix() const;
};

class CameraSystem {
public:
    CameraPtr GetCameraByViewport(int32_t viewportIdx);
};

// =========================================================================
// RoadSegment
// =========================================================================

struct RoadEndpointLink {
    uint16_t m_packedRoadId; // +0x00
    uint16_t m_extra;        // +0x02

    RoadSegment *GetTargetRoad() const;
};

struct RoadJunctionLink {
    uint16_t m_packedRoadId; // +0x00
    uint16_t m_extra;        // +0x02
};

struct RoadSegment {
    float    m_totalLength;         // +0x00
    uint16_t m_adjLinkStart[2];     // +0x04
    uint16_t m_juncLinkStart[2];    // +0x08
    uint16_t m_laneStart[2];        // +0x0C
    uint16_t m_junctionIdx[2];      // +0x10
    uint16_t m_junctionGeomIdx[2];  // +0x14
    uint16_t m_firstSplineSection;  // +0x18
    uint16_t m_firstSidewalkLane;   // +0x1A
    uint16_t m_nameOffset;          // +0x1C
    uint8_t  m_adjLinkCount[2];     // +0x1E
    uint8_t  m_juncLinkCount[2];    // +0x20
    uint8_t  m_fwdLaneCount;        // +0x22
    uint8_t  m_revLaneCount;        // +0x23
    uint8_t  m_pad24[2];            // +0x24
    uint8_t  m_splineSectionCount;  // +0x26
    uint8_t  m_laneStripCount;      // +0x27
    uint8_t  m_pad28;               // +0x28
    uint8_t  m_drivabilityDirMask;  // +0x29
    struct {
        uint16_t m_flagBit0 : 1;
        uint16_t m_isTunnel : 1;
        uint16_t m_otherFlags : 14;
    };                              // +0x2A

    __forceinline bool8_t IsTunnel() const {
        return static_cast<bool8_t>(m_isTunnel);
    }
    uint16_t m_firstRampIdx;        // +0x2C
    uint16_t m_pad2E;               // +0x2E
    uint16_t m_firstOverlapLinkIdx; // +0x30
    uint16_t m_overlapLinkCount;    // +0x32

    uint8_t GetAdjacentLinkCount(int32_t endIdx) const;
    RoadEndpointLink *GetAdjacentLink(int32_t endIdx, uint8_t idx) const;
    uint8_t GetJunctionLinkCount(int32_t endIdx) const;
    RoadJunctionLink *GetJunctionLink(int32_t endIdx, uint8_t idx) const;
};

// =========================================================================
// Audio & Spool Subsystems
// =========================================================================

struct AudioEmitter {
public:
    void PostEventSimple(uint32_t eventId);
    void StopAll();
    void StopPlayingID(uint32_t playingId);
};

struct AudioEmitterPtr {
    AudioEmitter *m_ptr;
    AudioEmitterPtr() {}
    AudioEmitterPtr(AudioEmitter *p) : m_ptr(p) {}
    AudioEmitterPtr(const AudioEmitterPtr &other) : m_ptr(other.m_ptr) {}
};

class AudioManager {
public:
    AudioEmitterPtr CreateEmitter(const char *debugName);
    void ReleaseEmitter(AudioEmitter **emitter);
    void SetGlobalRTPC(uint32_t rtpcId, float value);
};

class ShiftSceneTracking {
public:
    float ScanGroundHeight(const Vec4f *pos);
};

class SpoolSystem {
public:
    void UnrequestEntityWrapper(int32_t packageType, uint16_t entityId, int32_t arg2, int32_t priority);
    bool IsEntityPresent(int32_t packageType, uint32_t entityId);
    void RequestEntityChecked(int32_t packageType, uint32_t entityId, int32_t arg2, int32_t priority);
    bool IsLoaded(int32_t packageType, uint32_t entityId);
};

struct AmbienceZoneRecord {
    float    m_minX;         // +0x00
    float    m_minZ;         // +0x04
    float    m_maxX;         // +0x08
    float    m_maxZ;         // +0x0C
    uint32_t m_enterEventId; // +0x10
    uint32_t m_exitEventId;  // +0x14
    uint16_t m_bankId;       // +0x18
    uint8_t  m_priority;     // +0x1A
    uint8_t  m_pad1B;        // +0x1B
    uint32_t m_overrideHash; // +0x1C
};

struct AmbienceZoneQueryHit {
    AmbienceZoneRecord *m_zone;  // +0x00
    uint32_t            m_pad04; // +0x04
    uint32_t            m_pad08; // +0x08

    __forceinline bool HasLowerPriorityThan(const AmbienceZoneQueryHit &other) const {
        return m_zone != NULL && other.m_zone != NULL && m_zone->m_priority < other.m_zone->m_priority;
    }
};

class VehicleEngineSound {
public:
    uint8_t m_pad00[0x7C];
    float   m_ambienceRtpc7C; // +0x7C
};

class VehicleAudioManager {
public:
    VehicleEngineSound *FindPlayerEngineSound(int32_t playerIdx);
};

class GameSoundManager {
public:
    uint8_t  m_pad000[0x130];
    uint32_t m_activeCameraWwiseState; // +0x130
};

// =========================================================================
// SoundAbilityAudioService (Engine+0x288)
// =========================================================================

class SoundAbilityAudioService {
public:
    bool8_t m_isInitialized;        // +0x00
    bool8_t m_playerAudioActive[2]; // +0x01..+0x02
    uint8_t m_pad03;                // +0x03
    int32_t m_playerAbilityType[2]; // +0x04..+0x0B

    void NoopStub0();
    void Init();
    void Shutdown();
    void UpdateStub();
    void OnAbilityFinished(int32_t arg0, int32_t arg1, int32_t arg2);
    void NoopStub1(int32_t arg);
    void ActivatePendingState();
    void OnAbilityButtonPressed(int32_t arg0, int32_t active, const char *abilityName, int32_t playerIdx);
    void OnCameraModeChanged(uint32_t prevMode, uint32_t nextMode);
    void StopAll();
};

// =========================================================================
// SoundAudioStateService (Engine+0x29C)
// =========================================================================

typedef bool (__cdecl *AudioStateEnterFn)(void *userData);
typedef void (__cdecl *AudioStateExitFn)(void *userData);

struct AudioStateSlot {
    AudioStateEnterFn m_enterCallback;     // +0x00
    AudioStateExitFn  m_exitCallback;      // +0x04
    void             *m_userData;          // +0x08
    uint32_t          m_enterEventId;      // +0x0C
    uint32_t          m_exitEventId;       // +0x10
    bool8_t           m_persistInCutscene; // +0x14
    bool8_t           m_ignoreCutscene;    // +0x15
    uint8_t           m_pad16[2];          // +0x16

    __forceinline AudioStateSlot() {
        Clear();
    }

    __forceinline void Clear() {
        m_enterEventId = 0;
        m_exitEventId = 0;
        m_enterCallback = NULL;
        m_exitCallback = NULL;
        m_userData = NULL;
        m_persistInCutscene = 0;
        m_ignoreCutscene = 0;
    }
};

class SoundAudioStateService {
public:
    bool8_t        m_isInitialized;         // +0x000
    bool8_t        m_suppressExitCallbacks; // +0x001
    uint8_t        m_pad_002[2];            // +0x002
    AudioStateSlot m_stateSlots[12];        // +0x004..+0x123 (12 * 0x18)
    uint32_t       m_activeStateMask;       // +0x124

    SoundAudioStateService();
    void NoopStub();
    void Init();
    __declspec(noinline) void ResetAllStates();
    void SuspendForCutscene();
    void ResumeFromCutscene();
    bool IsStateActive(int32_t stateIdx) const;
    void Shutdown();
    bool EnterState(
        int32_t stateIdx,
        AudioStateEnterFn enterCb,
        AudioStateExitFn exitCb,
        void *userData,
        bool8_t persistInCutscene,
        bool8_t ignoreCutscene);
    bool EnterAudioState(
        int32_t stateIdx,
        uint32_t enterEventId,
        uint32_t exitEventId,
        bool8_t persistInCutscene,
        bool8_t ignoreCutscene);
    bool ExitState(int32_t stateIdx);
};

// =========================================================================
// Engine Singleton Layout
// =========================================================================

class Engine {
public:
    union {
        void *m_serviceSlots[0x200];
        struct {
            void                         *m_filesystemIoService;    // +0x000
            uint8_t                       m_pad_004[0x10];
            ShiftRenderOwner   * volatile m_shiftRenderOwner;       // +0x014
            uint8_t                       m_pad_018[0x14];
            FrameScheduler     * volatile m_frameScheduler;         // +0x02C
            uint8_t                       m_pad_030[0x20];
            AudioManager       * volatile m_audioManager;           // +0x050
            uint8_t                       m_pad_054[0x158];
            AmbienceBankProvider         *m_ambienceBankProvider;   // +0x1AC
            AmbvProvider                 *m_ambvProvider;           // +0x1B0
            uint8_t                       m_pad_1B4[0x50];
            SpoolSystem                  *m_spoolSystem;            // +0x204
            uint8_t                       m_pad_208[0x48];
            ShiftSceneTracking           *m_shiftSceneTracking;     // +0x250
            uint8_t                       m_pad_254[0x08];
            GameSoundManager             *m_gameSoundManager;       // +0x25C
            uint8_t                       m_pad_260[0x04];
            VehicleAudioManager          *m_vehicleAudioManager;    // +0x264
            uint8_t                       m_pad_268[0x34];
            SoundAudioStateService       *m_soundAudioStateService; // +0x29C
            uint8_t                       m_pad_2A0[0xA8];
            CameraSystem       * volatile m_cameraSystem;           // +0x348
            uint8_t                       m_pad_34C[0x3F8];
            uint32_t                      m_localPlayerCount;  // +0x744, service address
        };
    };

    static __forceinline Engine *GetSingleton() {
        if (g_Engine == NULL) {
            g_Engine = Engine_GetSingleton();
        }
        return g_Engine;
    }

    __forceinline ServiceSlotRef<AudioManager> GetAudioManagerRef() {
        ServiceSlotRef<AudioManager> ref;
        ref.ptr = m_audioManager;
        return ref;
    }

    __forceinline ServiceSlotRef<SpoolSystem> GetSpoolSystemRef() {
        ServiceSlotRef<SpoolSystem> ref;
        ref.ptr = m_spoolSystem;
        return ref;
    }

    __forceinline SpoolSystem *GetSpoolSystemVolatile() {
        SpoolSystem * const volatile *slot = &m_spoolSystem;
        return *slot;
    }

    static inline ServiceSlotRef<LocalPlayerCountService> GetLocalPlayerCountRef() {
        if (g_Engine == 0) {
            g_Engine = Engine_GetSingleton();
        }
        ServiceSlotRef<LocalPlayerCountService> ref;
        ref.ptr = LocalPlayerCountService::FromSlot(g_Engine->m_localPlayerCount);
        return ref;
    }

    template <typename T>
    static inline ServiceSlotRef<T> GetServiceRef(T * Engine::*member) {
        if (g_Engine == NULL) {
            g_Engine = Engine_GetSingleton();
        }
        ServiceSlotRef<T> ref;
        ref.ptr = g_Engine->*member;
        return ref;
    }
};

#endif // DSF_DECOMP_SIM120HZ_AUDIO_BRIDGE_H
