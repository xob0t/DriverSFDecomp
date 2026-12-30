#ifndef DSF_DECOMP_SIM120HZ_AUDIO_BRIDGE_H
#define DSF_DECOMP_SIM120HZ_AUDIO_BRIDGE_H

#define _HAS_EXCEPTIONS 0
#include "common/dsf_base.h"
#include "audio/AudioEmitterPtr.h"
#include "audio/AudioManagerService.h"
#include "audio/SoundAmbienceOverrideService.h"
#include "audio/SoundAudioStateService.h"
#include "common/LocalPlayerCountService.h"
#include "camera/CameraSystemService.h"
#include "camera/CameraAccessors.h"
#include "world/AmbienceProviders.h"
#include "world/ShiftSceneTracking.h"
#include <windows.h>
#include <string.h>
#include <new>

// =========================================================================
// Forward Declarations
// =========================================================================

class Engine;
class FrameScheduler;
class ShiftRenderOwner;
class SpoolSystem;
class VehicleAudioManager;
class VehicleEngineSound;
class GameSoundManager;
class GameVehicle;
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


#include "common/ServiceSlotRef.h"

#include "common/ServiceProxy.h"

// =========================================================================
// Engine Service Slot Destroyers & ZapAIPresence
// =========================================================================

#include "common/InteractiveIconsManager.h"

class RadiusCallbackManager {
public:
    ~RadiusCallbackManager();
};

#include "common/IActiveLifeBehaviour.h"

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
    uint32_t m_data[0x1B0 / 4];
};

struct SecondaryProp {
    uint8_t m_data[0x5B8]; // +0x4A60..+0x5018
};

class SceneResource;

class __declspec(align(8)) PropSystem {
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

class FrameSchedulerTaskBase;

class FrameScheduler {
public:
    void RegisterTask(ScheduledTask *task, float rateHz);
    void UnregisterTask(ScheduledTask *task);
    void RegisterTask(FrameSchedulerTaskBase *task, float priority);
    void UnregisterTask(FrameSchedulerTaskBase *task);
};

struct QpcTimestamp {
    int64_t m_ticks;

    QpcTimestamp() {}
    QpcTimestamp(float seconds);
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
    RenderTargetHandle(const RenderTargetHandle &o) : ptr(o.ptr) {}
};

class ShiftRenderOwner {
public:
    RenderTargetHandle GetPrimaryColorTarget();
    void PushPrimaryCameraMatrix();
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
    uint32_t m_gameObjId; // +0x00
    uint32_t PostEventSimple(uint32_t eventId);
    void StopAll();
    void StopPlayingID(uint32_t playingId);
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
    int32_t  m_cameraTypeOverride;      // +0x000
    uint8_t  m_pad_004[0x08];
    bool8_t  m_pauseMapFlag0C;          // +0x00C
    uint8_t  m_pad_00D[0x123];
    uint32_t m_activeCameraWwiseState;  // +0x130

    void EnterSimulationPause(int32_t param1, uint32_t param2);
    void ClearCameraTypeOverride();
    void SetCameraOverrideMatrix(bool8_t active, const Mat44fOps *mat, int32_t arg3, int32_t arg4);
    void StopFrontendEvent();
    void OnMenuExitStub();
    void EnterFrontendAudio();
    void SetSimTimeScale(float scale);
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
    void OnAbilityFinished(GameVehicle *vehicle, const char *abilityName, int32_t option);
    void NoopStub1(GameVehicle *vehicle);
    void ActivatePendingState();
    void OnAbilityButtonPressed(int32_t arg0, int32_t active, const char *abilityName, int32_t playerIdx);
    void OnCameraModeChanged(uint32_t prevMode, uint32_t nextMode);
    void StopAll();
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

#define DSF_SIM120HZ_AUDIO_STATIC_ASSERT(cond, name) typedef char dsf_sim120hz_audio_sa_##name[(cond) ? 1 : -1]
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(sizeof(ScheduledTask) == 0x28, ScheduledTask_size);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(offsetof(ScheduledTask, m_remainingTicks) == 0x10, ScheduledTask_m_remainingTicks);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(offsetof(ScheduledTask, m_periodTicks) == 0x18, ScheduledTask_m_periodTicks);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(offsetof(ScheduledTask, m_isPaused) == 0x20, ScheduledTask_m_isPaused);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(sizeof(RoadSegment) == 0x34, RoadSegment_size);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(offsetof(RoadSegment, m_totalLength) == 0, RoadSegment_m_totalLength);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(offsetof(RoadSegment, m_firstOverlapLinkIdx) == 0x30, RoadSegment_m_firstOverlapLinkIdx);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(offsetof(RoadSegment, m_overlapLinkCount) == 0x32, RoadSegment_m_overlapLinkCount);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(sizeof(AmbienceZoneRecord) == 0x20, AmbienceZoneRecord_size);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(offsetof(AmbienceZoneRecord, m_minX) == 0, AmbienceZoneRecord_m_minX);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(offsetof(AmbienceZoneRecord, m_priority) == 0x1A, AmbienceZoneRecord_m_priority);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(offsetof(AmbienceZoneRecord, m_overrideHash) == 0x1C, AmbienceZoneRecord_m_overrideHash);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(sizeof(AmbienceZoneQueryHit) == 12, AmbienceZoneQueryHit_size);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(offsetof(AmbienceZoneQueryHit, m_zone) == 0, AmbienceZoneQueryHit_m_zone);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(sizeof(SimWorldSession) == 0x18, SimWorldSession_size);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(offsetof(PropSystem, m_runtimePropPool) == 0x198, PropSystem_m_runtimePropPool);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(offsetof(WorldPropSecondaryPool, m_secondaryProps) == 0x4A60, WorldPropSecondaryPool_m_secondaryProps);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(sizeof(SimTask120Hz) == 0x30, SimTask120Hz_size);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(offsetof(VehicleEngineSound, m_ambienceRtpc7C) == 0x7C, VehicleEngineSound_m_ambienceRtpc7C);
DSF_SIM120HZ_AUDIO_STATIC_ASSERT(offsetof(GameSoundManager, m_activeCameraWwiseState) == 0x130, GameSoundManager_m_activeCameraWwiseState);
#undef DSF_SIM120HZ_AUDIO_STATIC_ASSERT

#endif // DSF_DECOMP_SIM120HZ_AUDIO_BRIDGE_H
