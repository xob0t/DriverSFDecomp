#include "audio/SoundTransitionAmbienceService.h"
#include "audio/Sim120HzAudioBridge.h"
#include "common/QpcFrequency.h"
#include <stddef.h>

// Static offset checks
typedef char assert_road_seg_size[sizeof(RoadSegment) == 0x34 ? 1 : -1];
typedef char assert_amb_zone_size[sizeof(AmbienceZoneRecord) == 0x20 ? 1 : -1];
typedef char assert_amb_hit_size[sizeof(AmbienceZoneQueryHit) == 0x0C ? 1 : -1];
typedef char assert_audio_slot_size[sizeof(AudioStateSlot) == 0x18 ? 1 : -1];
typedef char assert_zap_pres_size[sizeof(ZapAIPresence) == 0x30 ? 1 : -1];
typedef char assert_sim_task_scale[offsetof(SimTask120Hz, m_speedScale) == 0x28 ? 1 : -1];
typedef char assert_sim_task_rate[offsetof(SimTask120Hz, m_baseRateHz) == 0x2C ? 1 : -1];
typedef AmbienceFixedArray<AmbienceZoneRecord *, 128> AmbienceZoneArray;
typedef char assert_amb_svc_count[offsetof(SoundAmbienceOverrideService, m_spatialZones) + offsetof(AmbienceZoneArray, m_size) == 0x230 ? 1 : -1];
typedef char assert_amb_svc_bank[offsetof(SoundAmbienceOverrideService, m_spooledBankId) == 0x234 ? 1 : -1];
typedef char assert_amb_svc_hash[offsetof(SoundAmbienceOverrideService, m_currentOverrideHash) == 0x238 ? 1 : -1];
typedef char assert_amb_svc_entry[offsetof(SoundAmbienceOverrideService, m_activeOverrideEntry) == 0x23C ? 1 : -1];
typedef char assert_audio_state_mask[offsetof(SoundAudioStateService, m_activeStateMask) == 0x124 ? 1 : -1];
typedef char assert_eng_frame_sched[offsetof(Engine, m_frameScheduler) == 0x2C ? 1 : -1];
typedef char assert_eng_audio_mgr[offsetof(Engine, m_audioManager) == 0x50 ? 1 : -1];
typedef char assert_eng_amb_bank[offsetof(Engine, m_ambienceBankProvider) == 0x1AC ? 1 : -1];
typedef char assert_eng_ambv[offsetof(Engine, m_ambvProvider) == 0x1B0 ? 1 : -1];
typedef char assert_eng_spool[offsetof(Engine, m_spoolSystem) == 0x204 ? 1 : -1];
typedef char assert_eng_scene[offsetof(Engine, m_shiftSceneTracking) == 0x250 ? 1 : -1];
typedef char assert_eng_gsm[offsetof(Engine, m_gameSoundManager) == 0x25C ? 1 : -1];
typedef char assert_eng_vam[offsetof(Engine, m_vehicleAudioManager) == 0x264 ? 1 : -1];
typedef char assert_eng_sas[offsetof(Engine, m_soundAudioStateService) == 0x29C ? 1 : -1];
typedef char assert_eng_cam[offsetof(Engine, m_cameraSystem) == 0x348 ? 1 : -1];
typedef char assert_eng_lpc[offsetof(Engine, m_localPlayerCount) == 0x744 ? 1 : -1];

// =========================================================================
// Engine Service Slot Destroyers & Session / Prop Helpers
// =========================================================================

template <typename T>
static __forceinline void ReleaseEngineServiceSlotImpl(int32_t slotIndex) {
    T *obj = static_cast<T *>(Engine::GetSingleton()->m_serviceSlots[slotIndex]);
    uint32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->~T();
        ClassFactory_FreeObject(classId, obj);
    } else {
        if (obj != NULL) {
            obj->~T();
            operator delete(obj);
        }
    }
    Engine::GetSingleton()->m_serviceSlots[slotIndex] = NULL;
}

// FUNCTION: DRIVER 0x0053A1B0
void __cdecl Engine_DestroySlot_LocalPlayerCountService(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<LocalPlayerCountService>(slotIndex);
}

// FUNCTION: DRIVER 0x0053A230
void __cdecl Engine_DestroySlot_InteractiveIconsManager(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<InteractiveIconsManager>(slotIndex);
}

// FUNCTION: DRIVER 0x0053A2B0
void __cdecl Engine_DestroySlot_RadiusCallbackManager(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<RadiusCallbackManager>(slotIndex);
}

// FUNCTION: DRIVER 0x0053A330 SIZE 0x6B
void __stdcall ZapAIPresence_Destroy(ZapAIPresenceMgr *obj) {
    uint32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->~ZapAIPresenceMgr();
        ClassFactory_FreeObject(classId, obj);
    } else {
        delete obj;
    }
}

extern void __fastcall Engine_ShutdownSubsystems(SimWorldSession *self);

// FUNCTION: DRIVER 0x0053A3D0
SimWorldSession *SimWorldSession::ScalarDeletingDtor(uint8_t flags) {
    Engine_ShutdownSubsystems(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x0053A3F0
bool PropSystem::IsDynamicPropPtr(const void *ptr) const {
    uintptr_t off = reinterpret_cast<uintptr_t>(ptr) - reinterpret_cast<uintptr_t>(m_runtimePropPool);
    if (off < sizeof(m_runtimePropPool) && (off % sizeof(RuntimeProp)) == 0) {
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0053A430
bool WorldPropSecondaryPool::IsSecondaryPropPtr(const void *ptr) const {
    if (ptr >= &m_secondaryProps && ptr < (&m_secondaryProps + 1)) {
        return true;
    }
    return false;
}

// =========================================================================
// ScheduledTask & SimTask120Hz
// =========================================================================

static __forceinline float QueryQpcFreqFloat() {
    LARGE_INTEGER freq;
    QueryPerformanceFrequency(&freq);
    return static_cast<float>(freq.QuadPart);
}

static __forceinline float QpcTicksToSeconds(QpcTimestamp ts) {
    if (!(g_QpcFreqInitGuard & 1)) {
        g_QpcFreqInitGuard |= 1;
        g_QpcFreqFloat = QueryQpcFreqFloat();
    }
    return static_cast<float>(ts.m_ticks) / g_QpcFreqFloat;
}

// FUNCTION: DRIVER 0x0053A740
float ScheduledTask::ComputeInterpAlpha() const {
    return 1.0f - (QpcTicksToSeconds(m_remainingTicks) / QpcTicksToSeconds(m_periodTicks));
}

// FUNCTION: DRIVER 0x0053A910
void SimTask120Hz::SetSpeedScale(float scale) {
    m_speedScale = scale;
    SetEffectiveRateHz(m_baseRateHz * scale);
}

// FUNCTION: DRIVER 0x0053A970
void SimTask120Hz::Register() {
    ServiceProxy<FrameScheduler>(Engine::GetSingleton()->m_frameScheduler)->RegisterTask(this, m_baseRateHz);
    SetEffectiveRateHz(m_speedScale * m_baseRateHz);
}

// FUNCTION: DRIVER 0x0053A9B0
void SimTask120Hz::Unregister() {
    Engine::GetSingleton()->m_frameScheduler->UnregisterTask(this);
}

// =========================================================================
// ShiftViewport & SimRender
// =========================================================================

// FUNCTION: DRIVER 0x0053AC20
uint64_t ShiftViewport::GetHandle() const {
    return m_targetHandle;
}

// FUNCTION: DRIVER 0x0053AC30
void ShiftViewport::DestructStub() {
}

// FUNCTION: DRIVER 0x0053AC40
void ShiftViewport::InitDimensions(int32_t width, int32_t height) {
    m_width = static_cast<float>(width);
    m_height = static_cast<float>(height);
    m_targetHandle = ServiceProxy<ShiftRenderOwner>(Engine::GetSingleton()->m_shiftRenderOwner)->GetPrimaryColorTarget().ptr->GetTextureHandle(0, 0);
}

// FUNCTION: DRIVER 0x0053AC90
void ShiftRenderOwner::PushPrimaryCameraMatrix() {
    Mat44fOps camMat;
    camMat.SetIdentity();
    CameraPtr cam = ServiceProxy<CameraSystem>(Engine::GetSingleton()->m_cameraSystem)->GetCameraByViewport(0);
    if (cam.m_ptr != NULL) {
        static_cast<Mat44f &>(camMat) = cam->GetMatrix();
    }
    Mat44fOps invMat;
    invMat.InvertRigidAffine(&camMat);
}

// =========================================================================
// SoundAmbienceOverrideService & RoadSegment
// =========================================================================

// FUNCTION: DRIVER 0x0053AD20
SoundAmbienceOverrideService::~SoundAmbienceOverrideService() {
}

// FUNCTION: DRIVER 0x0053AD40
bool __stdcall RoadSegment_HasAdjacentOpenSegment(RoadSegment *seg, int32_t endIdx) {
    uint8_t count = seg->GetAdjacentLinkCount(endIdx);
    for (uint8_t i = 0; i < count; ++i) {
        RoadSegment *target = seg->GetAdjacentLink(endIdx, i)->GetTargetRoad();
        if (target != NULL && target != seg && !target->IsTunnel()) {
            return true;
        }
    }
    count = seg->GetJunctionLinkCount(endIdx);
    for (uint8_t i = 0; i < count; ++i) {
        RoadJunctionLink *link = seg->GetJunctionLink(endIdx, i);
        RoadSegment *target = &g_RoadNetworkSegmentTable[link->m_packedRoadId & 0x7FFF];
        if (target != NULL && target != seg && !target->IsTunnel()) {
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x0053B6F0
uint32_t SoundAmbienceOverrideService::QueryZonesAtXZ(const Vec4f *pos, AmbienceZoneQueryHit *outHits) const {
    uint32_t count = 0;
    float x = pos->x;
    float z = pos->z;
    for (AmbienceZoneRecord *const *it = m_spatialZones.Begin(), *const *end = m_spatialZones.End();
         it != end; ++it) {
        AmbienceZoneRecord *zone = *it;
        if (zone != NULL && x > zone->m_minX && x < zone->m_maxX && z > zone->m_minZ && z < zone->m_maxZ) {
            outHits[count].m_zone = zone;
            ++count;
        }
    }
    return count;
}

// FUNCTION: DRIVER 0x0053B750
void SoundAmbienceOverrideService::BeginZoneTransition(const AmbienceZoneQueryHit *hit) {
    if (hit->m_zone == m_currentZone) {
        return;
    }
    bool startLoading = false;
    if (m_currentZone == NULL && hit->m_zone != NULL) {
        startLoading = true;
    } else if (m_currentZone != NULL && hit->m_zone != NULL &&
               hit->m_zone->m_enterEventId == m_currentZone->m_enterEventId &&
               hit->m_zone->m_exitEventId == m_currentZone->m_exitEventId) {
        m_currentZone = hit->m_zone;
        return;
    } else if (m_currentZone != NULL) {
        if (m_activePlayingId != 0) {
            if (m_currentZone->m_exitEventId != 0) {
                m_ambientEmitter->PostEventSimple(m_currentZone->m_exitEventId);
            } else {
                m_ambientEmitter->StopPlayingID(m_activePlayingId);
            }
            m_fsmState = 1;
            return;
        }
        startLoading = true;
    }
    if (startLoading) {
        m_fsmState = 2;
    }
}

// FUNCTION: DRIVER 0x0053B7D0
void SoundAmbienceOverrideService::SelectBestZone(const Vec4f *pos, AmbienceZoneQueryHit *outBest) {
    outBest->m_zone = NULL;
    if (m_currentOverrideHash != 0) {
        outBest->m_zone = m_activeOverrideEntry;
        return;
    }
    AmbienceZoneQueryHit hits[128];
    memset(hits, 0, sizeof(hits));
    uint32_t count = QueryZonesAtXZ(pos, hits);
    if (count > 0) {
        outBest->m_zone = hits[0].m_zone;
        for (uint32_t i = 1; i < count; ++i) {
            if (outBest->HasLowerPriorityThan(hits[i])) {
                outBest->m_zone = hits[i].m_zone;
            }
        }
    }
}

// FUNCTION: DRIVER 0x0053B870
void SoundAmbienceOverrideService::Shutdown() {
    if (m_ambientEmitter != NULL) {
        m_ambientEmitter->StopAll();
        Engine::GetSingleton()->m_audioManager->ReleaseEmitter(&m_ambientEmitter);
    }
    m_isInitialized = 0;
}

// FUNCTION: DRIVER 0x0053B8B0
void SoundAmbienceOverrideService::LoadZoneTable() {
    AmbienceZoneRecord *table = static_cast<AmbienceZoneRecord *>(
        Engine::GetSingleton()->m_ambvProvider->GetAmbienceZoneTable());
    if (table != NULL) {
        for (int32_t i = 0; i < 128; ++i) {
            if (table[i].m_overrideHash == 0 && table[i].m_enterEventId != 0) {
                m_spatialZones.PushBack(&table[i]);
            }
        }
    }
}

// FUNCTION: DRIVER 0x0053B990
void SoundAmbienceOverrideService::UpdateCameraHeightRTPC(const Vec4f *camPos) {
    float groundY = Engine::GetSingleton()->m_shiftSceneTracking->ScanGroundHeight(camPos);
    float height = camPos->y - groundY;
    m_cameraHeightAboveGround = height;
    float clamped = (height > 0.0f) ? height : 0.0f;
    Engine::GetSingleton()->GetAudioManagerRef().ptr->SetGlobalRTPC(0x0BEE1009u, clamped);
}

// FUNCTION: DRIVER 0x0053BC10
void SoundAmbienceOverrideService::UnloadCurrentBank() {
    SpoolSystem *spool = Engine::GetSingleton()->GetSpoolSystemVolatile();
    if (m_spooledBankId != 0xFFFFu) {
        spool->UnrequestEntityWrapper(7, m_spooledBankId, 0, 2);
        m_spooledBankId = 0xFFFFu;
        m_currentZone = NULL;
    }
}

// FUNCTION: DRIVER 0x0053BC60
bool SoundAmbienceOverrideService::RequestPendingBank() {
    SpoolSystem *spool = Engine::GetSingleton()->m_spoolSystem;
    UnloadCurrentBank();
    if (spool->IsEntityPresent(7, m_pendingZone->m_bankId)) {
        spool->RequestEntityChecked(7, m_pendingZone->m_bankId, 0, 2);
        m_spooledBankId = m_pendingZone->m_bankId;
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0053BCD0
bool SoundAmbienceOverrideService::IsPendingBankReady() {
    if (Engine::GetSingleton()->GetSpoolSystemRef().ptr->IsLoaded(7, m_pendingZone->m_bankId)) {
        if (Engine::GetSingleton()->m_ambienceBankProvider->IsBankLoaded()) {
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x0053BD30
void SoundAmbienceOverrideService::OverrideOrRestore(uint32_t overrideHash) {
    if (m_currentOverrideHash != overrideHash) {
        m_activeOverrideEntry = NULL;
        if (overrideHash != 0) {
            AmbienceZoneRecord *table = static_cast<AmbienceZoneRecord *>(
                Engine::GetSingleton()->m_ambvProvider->GetAmbienceZoneTable());
            if (table != NULL) {
                for (uint32_t i = 0; i < 128; ++i) {
                    if (table[i].m_overrideHash == overrideHash) {
                        m_activeOverrideEntry = &table[i];
                        break;
                    }
                }
            }
        }
        m_currentOverrideHash = overrideHash;
    }
}

// FUNCTION: DRIVER 0x0053BDB0
void SoundAmbienceOverrideService::UpdateCameraAmbienceRTPC() {
    VehicleEngineSound *eng = Engine::GetSingleton()->m_vehicleAudioManager->FindPlayerEngineSound(0);
    float val = 0.0f;
    Engine *engine = Engine::GetSingleton();
    if (engine->m_gameSoundManager->m_activeCameraWwiseState == 0xB9A42179u) {
        val = 0.0f;
    } else if (eng != NULL) {
        val = eng->m_ambienceRtpc7C;
    }
    engine->GetAudioManagerRef().ptr->SetGlobalRTPC(0xC3752EDFu, val);
}

// FUNCTION: DRIVER 0x0053BE30
void SoundAmbienceOverrideService::Init() {
    m_currentZone = NULL;
    m_pendingZone = NULL;
    m_fsmState = 0;
    m_spatialZones.m_size = 0;
    m_ambientEmitter = ServiceProxy<AudioManager>(Engine::GetSingleton()->m_audioManager)->CreateEmitter("Ambient").m_ptr;
    m_cameraHeightAboveGround = 0.0f;
    LoadZoneTable();
    if (m_ambientEmitter != NULL) {
        m_ambientEmitter->PostEventSimple(0x0E520DB1u);
    }
    m_currentOverrideHash = 0;
    m_pendingBankUnload = 0;
    m_playerTunnelFactor[1] = 0.0f;
    m_playerTunnelFactor[0] = 0.0f;
    m_isInitialized = 1;
}

// =========================================================================
// SoundAbilityAudioService
// =========================================================================

// FUNCTION: DRIVER 0x0053C050
void SoundAbilityAudioService::NoopStub0() {
}

// FUNCTION: DRIVER 0x0053C060 SIZE 0x28
void SoundAbilityAudioService::Init() {
    for (int32_t i = 0; i < 2; ++i) {
        m_playerAudioActive[i] = 0;
        m_playerAbilityType[i] = -1;
    }
    m_isInitialized = 1;
}

// FUNCTION: DRIVER 0x0053C090
void SoundAbilityAudioService::Shutdown() {
    m_isInitialized = 0;
}

// FUNCTION: DRIVER 0x0053C0A0
void SoundAbilityAudioService::UpdateStub() {
}

// FUNCTION: DRIVER 0x0053C0B0
void SoundAbilityAudioService::OnAbilityFinished(GameVehicle *vehicle, const char *abilityName, int32_t option) {
    (void)vehicle;
    (void)abilityName;
    (void)option;
}

// FUNCTION: DRIVER 0x0053C0C0
void SoundAbilityAudioService::NoopStub1(GameVehicle *vehicle) {
    (void)vehicle;
}

// FUNCTION: DRIVER 0x0053CA50
void SoundAbilityAudioService::OnAbilityButtonPressed(
    int32_t arg0, int32_t active, const char *abilityName, int32_t playerIdx) {
    (void)arg0;
    if (abilityName != NULL && active != 0) {
        if (strcmp(abilityName, "Ram") == 0) {
            m_playerAbilityType[playerIdx] = 0;
        } else if (strcmp(abilityName, "Nitro") == 0) {
            m_playerAbilityType[playerIdx] = 1;
        }
        ActivatePendingState();
    }
}

// FUNCTION: DRIVER 0x0053CBF0
void SoundAbilityAudioService::OnCameraModeChanged(uint32_t prevMode, uint32_t nextMode) {
    if (LocalPlayerCountService::FromSlot(Engine::GetSingleton()->m_localPlayerCount)->m_count != 1) {
        return;
    }
    if (!m_playerAudioActive[0]) {
        return;
    }
    int32_t stateIdx;
    uint32_t enterEvent;
    uint32_t exitEvent;
    if (prevMode != 0x7E4A168Eu) {
        if (nextMode != 0x7E4A168Eu) {
            return;
        }
        if (m_playerAbilityType[0] == 0) {
            enterEvent = 0x5B08E72Cu;
            exitEvent = 0xD0716E36u;
            stateIdx = 0;
        } else if (m_playerAbilityType[0] == 1) {
            stateIdx = 1;
            enterEvent = 0xCFB50DC9u;
            exitEvent = 0x2A74DDEFu;
        } else {
            return;
        }
    } else {
        if (nextMode == 0x7E4A168Eu) {
            return;
        }
        if (m_playerAbilityType[0] == 0) {
            enterEvent = 0xDA67D635u;
            exitEvent = 0x6D27FE13u;
            stateIdx = 0;
        } else if (m_playerAbilityType[0] == 1) {
            stateIdx = 1;
            enterEvent = 0x7BDCFA06u;
            exitEvent = 0xE7B69BF8u;
        } else {
            return;
        }
    }
    SoundAudioStateService *sas = Engine::GetSingleton()->m_soundAudioStateService;
    sas->ExitState(stateIdx);
    sas->EnterAudioState(stateIdx, enterEvent, exitEvent, 0, 0);
}

// FUNCTION: DRIVER 0x0053CCB0
void SoundAbilityAudioService::StopAll() {
    for (int32_t i = 0; i < Engine::GetLocalPlayerCountRef().ptr->m_count; ++i) {
        if (m_playerAudioActive[i]) {
            switch (m_playerAbilityType[i]) {
            case 0:
                Engine::GetServiceRef(&Engine::m_soundAudioStateService).ptr->ExitState(0);
                break;
            case 1:
                Engine::GetServiceRef(&Engine::m_soundAudioStateService).ptr->ExitState(1);
                break;
            }
            m_playerAudioActive[i] = 0;
        }
    }
}

// =========================================================================
// SoundAudioStateService
// =========================================================================

// FUNCTION: DRIVER 0x0053CF30
void SoundAudioStateService::NoopStub() {
}

// FUNCTION: DRIVER 0x0053CF40
void SoundAudioStateService::Init() {
    m_activeStateMask = 0;
    m_suppressExitCallbacks = 0;
    m_isInitialized = 1;
}

// FUNCTION: DRIVER 0x0053CF60
void SoundAudioStateService::ResetAllStates() {
    if (!m_suppressExitCallbacks) {
        for (int32_t i = 0; i < 12; ++i) {
            if ((m_activeStateMask & (1u << i)) != 0) {
                if (m_stateSlots[i].m_exitCallback != NULL) {
                    m_stateSlots[i].m_exitCallback(m_stateSlots[i].m_userData);
                    m_stateSlots[i].Clear();
                }
            }
        }
    } else {
        m_suppressExitCallbacks = 0;
    }
    m_activeStateMask = 0;
}

// FUNCTION: DRIVER 0x0053CFE0
void SoundAudioStateService::SuspendForCutscene() {
    if (!m_suppressExitCallbacks) {
        for (int32_t i = 0; i < 12; ++i) {
            uint32_t bit = 1u << i;
            if ((m_activeStateMask & bit) != 0 && !m_stateSlots[i].m_ignoreCutscene) {
                if (m_stateSlots[i].m_exitCallback != NULL) {
                    m_stateSlots[i].m_exitCallback(m_stateSlots[i].m_userData);
                }
                if (!m_stateSlots[i].m_persistInCutscene) {
                    m_activeStateMask &= ~bit;
                    m_stateSlots[i].Clear();
                }
            }
        }
        m_suppressExitCallbacks = 1;
    }
}

// FUNCTION: DRIVER 0x0053D060
void SoundAudioStateService::ResumeFromCutscene() {
    if (m_suppressExitCallbacks) {
        for (int32_t i = 0; i < 12; ++i) {
            if ((m_activeStateMask & (1u << i)) != 0 &&
                !m_stateSlots[i].m_ignoreCutscene &&
                m_stateSlots[i].m_enterCallback != NULL) {
                m_stateSlots[i].m_enterCallback(m_stateSlots[i].m_userData);
            }
        }
        m_suppressExitCallbacks = 0;
    }
}

// FUNCTION: DRIVER 0x0053D0B0
bool SoundAudioStateService::IsStateActive(int32_t stateIdx) const {
    return (m_activeStateMask & (1u << stateIdx)) != 0;
}

// FUNCTION: DRIVER 0x0053D0D0
SoundAudioStateService::SoundAudioStateService() {
    m_suppressExitCallbacks = 0;
    m_isInitialized = 0;
}

// FUNCTION: DRIVER 0x0053D110
void SoundAudioStateService::Shutdown() {
    ResetAllStates();
    m_isInitialized = 0;
}

// FUNCTION: DRIVER 0x0053D120
bool SoundAudioStateService::EnterState(
    int32_t stateIdx,
    AudioStateEnterFn enterCb,
    AudioStateExitFn exitCb,
    void *userData,
    bool8_t persistInCutscene,
    bool8_t ignoreCutscene) {
    if (enterCb != NULL) {
        uint32_t bit = 1u << stateIdx;
        if ((m_activeStateMask & bit) != 0) {
            return true;
        }
        if (enterCb(userData)) {
            AudioStateSlot &slot = m_stateSlots[stateIdx];
            slot.m_enterCallback = enterCb;
            slot.m_exitCallback = exitCb;
            slot.m_userData = userData;
            slot.m_persistInCutscene = persistInCutscene;
            slot.m_ignoreCutscene = ignoreCutscene;
            m_activeStateMask |= bit;
            return true;
        }
    }
    return false;
}

// PC 1.04 zero-filled storage.
RoadSegment *g_RoadNetworkSegmentTable = 0; // 0x016DA834

// FUNCTION: DRIVER 0x0054BEC0
void SoundTransitionAmbienceService::DoTutorialPrompt(bool8_t active) {
    SoundAudioStateService *states = Engine::GetSingleton()->m_soundAudioStateService;
    bool isActive = states->IsStateActive(6);
    if (active) {
        if (!isActive) states->EnterAudioState(6, 0xA755FCC7u, 0xA62C2496u, 1, 0);
    } else if (isActive) {
        states->ExitState(6);
    }
}

// FUNCTION: DRIVER 0x0054BF20
void SoundTransitionAmbienceService::DoChapterTransition(bool8_t active) {
    SoundAudioStateService *states = Engine::GetSingleton()->m_soundAudioStateService;
    bool isActive = states->IsStateActive(7);
    if (active) {
        if (!isActive) states->EnterAudioState(7, 0x9A4AB5D5u, 0xE7B0C8E2u, 0, 0);
    } else if (isActive) {
        states->ExitState(7);
    }
}
