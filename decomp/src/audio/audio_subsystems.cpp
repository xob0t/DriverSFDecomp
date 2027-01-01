#include "audio/SoundTransitionAmbienceService.h"
#include "audio/ImaAdpcm.h"
#include "audio/AudioSubsystems.h"
#include "audio/ParticleSoundEmitter.h"

// Static offset checks
typedef char assert_motion_detached[offsetof(WwiseMotionManager, m_deviceDetachedState) == 0x04 ? 1 : -1];
typedef char assert_motion_timers[offsetof(WwiseMotionManager, m_motionTimers) == 0x0C ? 1 : -1];
typedef char assert_motion_suppressed[offsetof(WwiseMotionManager, m_playerSuppressed) == 0x14 ? 1 : -1];
typedef char assert_motion_port[offsetof(WwiseMotionManager, m_controllerPort) == 0x18 ? 1 : -1];
typedef char assert_motion_disabled[offsetof(WwiseMotionManager, m_isDisabled) == 0x20 ? 1 : -1];
typedef char assert_sbm_sentinel[offsetof(SoundBankManager, m_banks) + offsetof(SoundBankPoolList, sentinel) == 0x128 ? 1 : -1];
typedef char assert_csb_size[sizeof(ChunkSoundBank) == 0x18 ? 1 : -1];
typedef char assert_scr_size[sizeof(SoundChunkResource) == 0x0C ? 1 : -1];
typedef char assert_emitter_size[sizeof(AudioEmitter) == 0x170 ? 1 : -1];
typedef char assert_engine_pm[offsetof(Engine, m_profileManager) == 0x36C ? 1 : -1];

// =========================================================================
// WwiseMotionManager (7 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0084B040
WwiseMotionManager::~WwiseMotionManager() {
}

// FUNCTION: DRIVER 0x0084B050
void WwiseMotionManager::Shutdown() {
    if (m_isInitialized) {
        for (int i = 0; i < 2; ++i) {
            if (m_deviceDetachedState[i] == 0) {
                int32_t port = m_controllerPort[i];
                if (port != -1 && port < 4) {
                    AK::MotionEngine::RemovePlayerMotionDevice(static_cast<uint8_t>(port), 0, 0x196);
                }
                m_deviceDetachedState[i] = 1;
                m_controllerPort[i] = -1;
            }
        }
        m_isInitialized = 0;
    }
}

// FUNCTION: DRIVER 0x0084B0B0
WwiseMotionManager::WwiseMotionManager() {
    m_isInitialized = 0;
    m_isDisabled = 0;
    for (int i = 0; i < 2; ++i) {
        m_vibrationEnabled[i] = GetEngine()->m_platformHost->GetDefaultVibrationEnabled();
        m_motionTimers[i] = 0.0f;
        m_playerSuppressed[i] = 0;
        m_controllerPort[i] = -1;
    }
}

// FUNCTION: DRIVER 0x0084B120
void WwiseMotionManager::Init() {
    AK::SoundEngine::SetListenerPipeline(0, true, true);
    ProfileManager *pm = GetEngine()->m_profileManager;
    for (int i = 0; i < 2; ++i) {
        m_deviceDetachedState[i] = 1;
        m_vibrationEnabled[i] = pm->m_activeBlob.m_playerSettings[i].m_vibrationEnabled;
        m_playerSuppressed[i] = 0;
        m_controllerPort[i] = -1;
    }
    m_isInitialized = 1;
}

// FUNCTION: DRIVER 0x0084B2F0
void WwiseMotionManager::SetPlayerVibrationEnabled(bool8_t enabled, uint8_t playerIndex) {
    if (!enabled && m_vibrationEnabled[playerIndex] && !m_playerSuppressed[playerIndex]) {
        PadBindingInfo binding;
        InputManager *im = GetEngine()->m_inputMgr;
        im->GetPadBindingForUser(playerIndex, &binding);
        if (binding.m_userId != -1 && binding.m_userId < 4) {
            AK::MotionEngine::RemovePlayerMotionDevice(binding.m_userId, 0, 0x196);
        }
        m_deviceDetachedState[playerIndex] = 1;
        m_controllerPort[playerIndex] = -1;
    }
    m_vibrationEnabled[playerIndex] = enabled;
}

// FUNCTION: DRIVER 0x0084B3B0
void WwiseMotionManager::Disable() {
    if (!m_isDisabled) {
        AudioManager *am1 = GetEngine()->m_audioManager;
        am1->PostDefaultEvent(0xFB44E4D8u);
        AudioManager *am2 = GetEngine()->m_audioManager;
        am2->PostDefaultEvent(0x762BDE55u);
        m_isDisabled = true;
    }
}

// FUNCTION: DRIVER 0x0084B410
void WwiseMotionManager::Enable() {
    if (m_isDisabled) {
        AudioManager *am1 = GetEngine()->m_audioManager;
        am1->PostDefaultEvent(0xA1572694u);
        AudioManager *am2 = GetEngine()->m_audioManager;
        am2->PostDefaultEvent(0xF19826D3u);
        m_isDisabled = false;
    }
}

// =========================================================================
// SoundChunkResource (2 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0084B5A0
void SoundChunkResource::LoadFromChunk(ChunkReader *reader, int32_t entryIndex) {
    m_dataSize = reader->Size(entryIndex);
    m_dataPtr = reader->Ptr(entryIndex);
}

// FUNCTION: DRIVER 0x0084B610
SoundChunkResource::SoundChunkResource() {
    m_dataPtr = 0;
    m_dataSize = 0;
}

// =========================================================================
// Wwise Prepare / Unprepare & SoundBank Callbacks (5 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0084B680
__declspec(noinline) bool __cdecl Wwise_UnprepareEvent(AkUniqueID eventId, AkBankCallbackFunc callback, void *cookie) {
    AkUniqueID id = eventId;
    AkResultEnum res;
    if (callback != 0) {
        res = AK::SoundEngine::PrepareEvent(1, &id, 1, callback, cookie);
    } else {
        res = AK::SoundEngine::PrepareEvent(1, &id, 1);
    }
    return res == AK_Success;
}

// FUNCTION: DRIVER 0x0084B6D0
bool __cdecl Wwise_PrepareBank(AkBankID bankId, AkBankContent flags, AkBankCallbackFunc callback, void *cookie) {
    AKRESULT res;
    if (callback != 0) {
        res = AK::SoundEngine::PrepareBank(0, bankId, callback, cookie, flags);
    } else {
        res = AK::SoundEngine::PrepareBank(0, bankId, flags);
    }
    return res == 1;
}

// FUNCTION: DRIVER 0x0084B720
bool __cdecl Wwise_UnprepareBank(AkBankID bankId, AkBankContent flags, AkBankCallbackFunc callback, void *cookie) {
    return ((callback != 0)
        ? AK::SoundEngine::PrepareBank(1, bankId, callback, cookie, flags)
        : AK::SoundEngine::PrepareBank(1, bankId, flags)) == 1;
}

// FUNCTION: DRIVER 0x0084B770
void __cdecl SoundBank_OnLoadCallback(AkBankID bankId, AKRESULT result, int32_t memPoolId, void *cookie) {
    SoundBankEntry *entry = static_cast<SoundBankEntry *>(cookie);
    if (entry != 0 && entry->m_state == 1) {
        entry->m_state = (result == 1) ? 4 : 3;
        if (entry->m_callback != 0) {
            entry->m_callback(bankId, result == 1, entry->m_cookie);
            entry->m_callback = 0;
            entry->m_cookie = 0;
        }
    }
}

// FUNCTION: DRIVER 0x0084B7C0
void __cdecl SoundBank_OnUnloadCallback(AkBankID bankId, AKRESULT result, int32_t memPoolId, void *cookie) {
    SoundBankEntry *entry = static_cast<SoundBankEntry *>(cookie);
    if (entry != 0 && entry->m_state == 2) {
        entry->m_state = 3;
        if (entry->m_callback != 0) {
            entry->m_callback(bankId, result == 1, entry->m_cookie);
            entry->m_callback = 0;
            entry->m_cookie = 0;
        }
    }
}

// =========================================================================
// SoundBankManager (5 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0084B9A0
bool SoundBankManager::AreStaticBanksLoaded() {
    IntrusiveNode<SoundBankEntry> *it = m_banks.sentinel.next;
    IntrusiveNode<SoundBankEntry> *end = reinterpret_cast<IntrusiveNode<SoundBankEntry> *>(&m_banks.sentinel);
    bool allLoaded = true;
    while (it != end) {
        if (it->value.m_category == 1 && it->value.m_state == 1) {
            allLoaded = false;
            break;
        }
        it = it->next;
    }
    return allLoaded;
}

// FUNCTION: DRIVER 0x0084B9D0
void SoundBankManager::UnloadBanksByCategory(uint32_t category) {
    IntrusiveNode<SoundBankEntry> *end = reinterpret_cast<IntrusiveNode<SoundBankEntry> *>(&m_banks.sentinel);
    for (IntrusiveNode<SoundBankEntry> *it = m_banks.sentinel.next; it != end; it = it->next) {
        if (it->value.m_category == category) {
            it->value.m_state = 2;
            it->value.UnloadFromWwise();
        }
    }
    if (category == 0 || category == 1) {
        bool anyUnloading;
        do {
            AsyncSpoolJobManager_Update();
            LoadingPump_TickOnce();
            anyUnloading = false;
            IntrusiveNode<SoundBankEntry> *it = m_banks.sentinel.next;
            while (it != end) {
                if (it->value.m_category == category) {
                    if (it->value.m_state == 2) {
                        anyUnloading = true;
                        break;
                    }
                    IntrusiveNode<SoundBankEntry> *prev = it->prev;
                    IntrusiveNode<SoundBankEntry> *next = it->next;
                    prev->next = next;
                    next->prev = prev;
                    it->prev = reinterpret_cast<IntrusiveNode<SoundBankEntry> *>(m_banks.pool_free_head);
                    m_banks.free_count++;
                    m_banks.active_count--;
                    m_banks.pool_free_head = it;
                    it = next;
                } else {
                    it = it->next;
                }
            }
        } while (anyUnloading);
    }
}

// FUNCTION: DRIVER 0x0084BA80
void SoundBankManager::WaitForStaticBanks() {
    do {
        AsyncSpoolJobManager_Update();
        LoadingPump_TickOnce();
    } while (!AreStaticBanksLoaded());
}

// FUNCTION: DRIVER 0x0084BAD0 SIZE 0x8D
void SoundBankManager::UnloadBankById(AkBankID bankId) {
    IntrusiveNode<SoundBankEntry> *it = FindBank(bankId);
    IntrusiveNode<SoundBankEntry> *end = reinterpret_cast<IntrusiveNode<SoundBankEntry> *>(&m_banks.sentinel);
    if (it != end) {
        it->value.m_state = 2;
        if (it->value.UnloadFromWwise() == 1 && (it->value.m_category == 0 || it->value.m_category == 1)) {
            while (it->value.m_state == 2) {
                AsyncSpoolJobManager_Update();
                LoadingPump_TickOnce();
            }
            IntrusiveNode<SoundBankEntry> *prev = it->prev;
            IntrusiveNode<SoundBankEntry> *next = it->next;
            prev->next = next;
            next->prev = prev;
            it->prev = reinterpret_cast<IntrusiveNode<SoundBankEntry> *>(m_banks.pool_free_head);
            m_banks.free_count++;
            m_banks.active_count--;
            m_banks.pool_free_head = it;
        }
    }
}

// FUNCTION: DRIVER 0x0084BD20
void SoundBankManager::LoadBankByName(const char *name, int32_t category) {
    AkBankID bankId = AK::SoundEngine::GetIDFromString(name);
    if (LoadBankAsync(bankId, category) && category == 0) {
        IntrusiveNode<SoundBankEntry> *it = FindBank(bankId);
        IntrusiveNode<SoundBankEntry> *end = reinterpret_cast<IntrusiveNode<SoundBankEntry> *>(&m_banks.sentinel);
        if (it != end) {
            while (it->value.m_state == 1) {
                AsyncSpoolJobManager_Update();
                LoadingPump_TickOnce();
            }
            if (it->value.m_state == 3) {
                IntrusiveNode<SoundBankEntry> *prev = it->prev;
                IntrusiveNode<SoundBankEntry> *next = it->next;
                prev->next = next;
                next->prev = prev;
                it->prev = reinterpret_cast<IntrusiveNode<SoundBankEntry> *>(m_banks.pool_free_head);
                m_banks.free_count++;
                m_banks.active_count--;
                m_banks.pool_free_head = it;
            }
        }
    }
}

// =========================================================================
// ChunkReader & ChunkSoundBank (8 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0084BE10
bool ChunkReader::RequiresAsyncCopy() {
    return (m_sourceMode == 1 || m_sourceMode == 2 || (m_sourceMode == 3 && m_parentReader->RequiresAsyncCopy()));
}

// FUNCTION: DRIVER 0x0084BE40
ChunkResourceBase::~ChunkResourceBase() {
}

// FUNCTION: DRIVER 0x0084BE90
ChunkSoundBank::ChunkSoundBank() {
    m_dataPtr = 0;
    m_dataSize = 0;
    m_wwiseBankId = 0;
    m_ownedAlignedBuf = 0;
    m_loadState = 0;
}

// FUNCTION: DRIVER 0x0084BEB0
bool ChunkSoundBank::LoadIntoWwise() {
    m_loadState = 2;
    AKRESULT res = AK::SoundEngine::LoadBank(m_dataPtr, m_dataSize, ChunkSoundBank_OnLoadCallback, this, m_wwiseBankId);
    if (res != 1) {
        m_wwiseBankId = 0;
        m_loadState = 4;
        return false;
    }
    return true;
}

// FUNCTION: DRIVER 0x0084BF00
bool ChunkSoundBank::UnloadFromWwise() {
    if (m_wwiseBankId != 0) {
        if (AK::SoundEngine::UnloadBank(m_wwiseBankId, ChunkSoundBank_OnUnloadCallback, this) != 1) {
            m_wwiseBankId = 0;
            return false;
        }
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0084BF30
void ChunkSoundBank::LoadFromChunk(ChunkReader *reader, int32_t entryIndex) {
    m_dataSize = reader->Size(entryIndex);
    if (reader->RequiresAsyncCopy()) {
        uint32_t readSize = reader->ReadSize(entryIndex, 0);
        m_ownedAlignedBuf = GetEngine()->m_audioManager->AlignedAlloc16(readSize);
        reader->ReadEntry(entryIndex, m_ownedAlignedBuf, 0);
        while (reader->Poll()) {
        }
        m_dataPtr = m_ownedAlignedBuf;
    } else {
        m_dataPtr = reader->Ptr(entryIndex);
    }
    m_loadState = 1;
    GetEngine()->m_audioManager->AppendBank(this);
}

// FUNCTION: DRIVER 0x0084BFF0
void ChunkSoundBank::BeginRelease() {
    m_loadState = 3;
    GetEngine()->m_audioManager->RemoveStreamedBank(this);
    if (m_wwiseBankId != 0) {
        AKRESULT res = AK::SoundEngine::UnloadBank(m_wwiseBankId, ChunkSoundBank_OnUnloadCallback, this);
        if (res != 1) {
            m_wwiseBankId = 0;
        }
    }
}

// FUNCTION: DRIVER 0x0084C040
bool ChunkSoundBank::PollRelease() {
    if (m_loadState == 3) {
        if (m_wwiseBankId == 0) {
            if (m_ownedAlignedBuf != 0) {
                AudioManager *am = GetEngine()->m_audioManager;
                am->AlignedFree(ReadOwnedAlignedBuf());
                m_ownedAlignedBuf = 0;
            }
            m_loadState = 4;
            return true;
        }
        return false;
    }
    return true;
}

// =========================================================================
// AudioEmitter (21 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0084C0E0
bool AudioEmitter::SetSwitch(AkSwitchGroupID switchGroup, AkSwitchStateID switchState) {
    if (AK::SoundEngine::SetSwitch(switchGroup, switchState, m_gameObjId) == 1) {
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0084C100
bool AudioEmitter::SetRTPC(AkRtpcID rtpcId, AkRtpcValue value) {
    if (AK::SoundEngine::SetRTPCValue(rtpcId, value, m_gameObjId) == 1) {
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0084C130
bool AudioEmitter::PostTrigger(AkTriggerID triggerId) {
    return AK::SoundEngine::PostTrigger(triggerId, m_gameObjId) == 1;
}

// FUNCTION: DRIVER 0x0084C150
void AudioEmitter::StopAll() {
    AK::SoundEngine::StopAll(m_gameObjId);
}

// FUNCTION: DRIVER 0x0084C160
void AudioEmitter::StopPlayingID(AkPlayingID playingId) {
    if (playingId != 0) {
        AK::SoundEngine::StopPlayingID(playingId);
    }
}

// FUNCTION: DRIVER 0x0084C180
void AudioEmitter::Unregister() {
    AK::SoundEngine::CancelEventCallbackCookie(this);
    AK::SoundEngine::UnregisterGameObj(m_gameObjId);
}

// FUNCTION: DRIVER 0x0084C1A0
void AudioEmitter::SetDopplerEnabled(bool8_t enabled) {
    m_dopplerEnabled = enabled;
    if (!enabled) {
        AK::SoundEngine::SetRTPCValue(0xC0DFB1CDu, 0.0f, m_gameObjId);
    }
}

// FUNCTION: DRIVER 0x0084C1E0
void AudioEmitter::SetAttenuationScalingFactor(float factor) {
    if (factor > 0.0f) {
        AK::SoundEngine::SetAttenuationScalingFactor(m_gameObjId, factor);
    }
}

// FUNCTION: DRIVER 0x0084C230
void AudioEmitter::SetActiveListeners(uint32_t mask) {
    AK::SoundEngine::SetActiveListeners(m_gameObjId, mask);
}

// FUNCTION: DRIVER 0x0084C2F0
void AudioEmitter::Register(const char *debugName) {
    (void)debugName;
    m_gameObjId = reinterpret_cast<AkGameObjectID>(this);
    AK::SoundEngine::RegisterGameObj(m_gameObjId);
    AK::SoundEngine::SetGameObjectEnvironmentsValues(m_gameObjId, g_AudioEmitterDefaultEnvironments, g_AudioEmitterDefaultEnvCount);
}

// FUNCTION: DRIVER 0x0084C320
bool AudioEmitter::HasActiveEvents() const {
    return m_activeEvents.m_count > 0;
}

// FUNCTION: DRIVER 0x0084C330 SIZE 0x3B
void AudioEmitter::ClearEventCallbacks() {
    AudioPlayingEvent *it = m_activeEvents.Begin();
    while (it != m_activeEvents.End()) {
        it->m_callback = 0;
        it->m_cookie = 0;
        ++it;
    }
}

// FUNCTION: DRIVER 0x0084C3B0
void AudioEmitter::SetEnvironments(AkEnvironmentValue *envs, uint32_t count) {
    g_AudioEmitterDefaultEnvironments = envs;
    g_AudioEmitterDefaultEnvCount = count;
    AK::SoundEngine::SetGameObjectEnvironmentsValues(m_gameObjId, envs, count);
}

// FUNCTION: DRIVER 0x0084C3E0
AudioEmitter::~AudioEmitter() {
    AudioPlayingEvent *it = m_activeEvents.Begin();
    while (it != m_activeEvents.End()) {
        AudioPlayingEvent ev = *it;
        if (ev.m_state == 2 || ev.m_state == 1) {
            Wwise_UnprepareEvent(ev.m_eventId, 0, 0);
        }
        ++it;
    }
}

// FUNCTION: DRIVER 0x0084C740
void AudioEmitter::UpdateListenerDistanceAndDoppler(const Vec4f *listenerVel, const Vec4f *listenerPos) {
    if (m_activeEvents.m_count != 0) {
        if (m_dopplerEnabled && !g_AudioDopplerDisabled) {
            UpdateDopplerAndSpeedRTPCs(listenerVel, listenerPos);
        }
        float dx = m_position.x - listenerPos->x;
        float dy = m_position.y - listenerPos->y;
        float dz = m_position.z - listenerPos->z;
        float distSq = dy * dy;
        distSq += dx * dx;
        distSq += dz * dz;
        // Round the SSE sum to single precision before the x87 square root.
        volatile float roundedDistSq = distSq;
        float dist = sqrtf(roundedDistSq);
        dist = ClampFloat(dist, 0.0f, 200.0f);
        AK::SoundEngine::SetRTPCValue(0x83449B11u, dist, m_gameObjId);
    }
}

// FUNCTION: DRIVER 0x0084C810
AudioEmitter::AudioEmitter() {
    m_pendingDestroy = 0;
    m_dopplerEnabled = 0;
    m_activeEvents.m_count = 0;
    m_velocity = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_position = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: DRIVER 0x0084C890
bool AudioEmitter::IsPlayingEventId(AkUniqueID eventId) const {
    const AudioPlayingEvent *end = m_activeEvents.End();
    const AudioPlayingEvent *begin = m_activeEvents.Begin();
    return FindPlayingEventByEventId(begin, end, eventId) != m_activeEvents.End();
}

// FUNCTION: DRIVER 0x0084C8E0
bool AudioEmitter::IsPlayingID(AkPlayingID playingId) const {
    AudioPlayingEventArray *events = const_cast<AudioPlayingEventArray *>(&m_activeEvents);
    AudioPlayingEvent *found = AudioEmitter_FindPlayingEventById(events->Begin(), events->End(), playingId);
    return found != events->End();
}

// FUNCTION: DRIVER 0x0084C920
void AudioEmitter::OnWwiseEventCallback(int32_t callbackType, AkEventCallbackInfo *callbackInfo) {
    AudioPlayingEvent *found = m_activeEvents.FindByPlayingId(callbackInfo->playingID);
    if (found != m_activeEvents.End()) {
        if (!m_pendingDestroy && found->m_callback != 0) {
            AudioEmitterCallbackPayload payload;
            payload.type = callbackType;
            payload.info = callbackInfo;
            found->m_callback(1, &payload, found->m_cookie);
        }
        if (callbackType == 1) {
            AudioPlayingEventIter iter = {found};
            m_activeEvents.Erase(iter);
        }
    }
}

// FUNCTION: DRIVER 0x0084CC90
AkPlayingID AudioEmitter::PostEvent(AkUniqueID eventId, AudioEmitterUserCallback callback, void *cookie, AkUInt32 flags) {
    if (m_activeEvents.m_count < 16) {
        AudioPlayingEvent ev;
        AkPlayingID playingId = AK::SoundEngine::PostEvent(
            eventId, m_gameObjId, flags, AudioEmitter_WwiseCallbackThunk, this, 0, 0);
        if (playingId != 0) {
            ev.m_eventId = eventId;
            ev.m_playingId = playingId;
            ev.m_callback = callback;
            ev.m_cookie = cookie;
            ev.m_state = 0;
            m_activeEvents.PushBack(ev);
            return playingId;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x0084CD20
float AudioEmitter::GetSquaredDistanceToListener0() const {
    AkListenerPosition *lp = GetEngine()->m_audioManager->GetListenerPosition(0);
    float dz = -lp->position.z - m_position.z;
    float dx = lp->position.x - m_position.x;
    float dy = lp->position.y - m_position.y;
    float distSq = dz * dz;
    distSq += dy * dy;
    distSq += dx * dx;
    volatile float res = distSq;
    return res;
}

// =========================================================================
// Particle sound distance comparison
// =========================================================================

struct BoolInVec4 {
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t w;

    bool GetAsBool() const {
        return (x != 0) && (y != 0) && (z != 0) && (w != 0);
    }
};

struct FloatInVec4 {
    float x;
    float y;
    float z;
    float w;

    FloatInVec4() {}
    FloatInVec4(float v) : x(v), y(v), z(v), w(v) {}

    BoolInVec4 operator<(const FloatInVec4 &rhs) const {
        BoolInVec4 res;
        res.x = (rhs.x > x) ? -1 : 0;
        res.y = (rhs.y > y) ? -1 : 0;
        res.z = (rhs.z > z) ? -1 : 0;
        res.w = (rhs.w > w) ? -1 : 0;
        return res;
    }
};

// FUNCTION: DRIVER 0x00730060
bool ParticleSoundDistanceLess::operator()(const ParticleSoundEmitter &a, const ParticleSoundEmitter &b) const {
    Vec4Union posA = a.GetPosition();
    float dax = posA.value.x - m_listenerPos.x;
    float daz = posA.value.z - m_listenerPos.z;

    Vec4Union posB = b.GetPosition();
    float dbx = posB.value.x - m_listenerPos.x;
    float dbz = posB.value.z - m_listenerPos.z;

    FloatInVec4 distB(dbz * dbz + dbx * dbx);
    FloatInVec4 distA(daz * daz + dax * dax);
    return (distA < distB).GetAsBool();
}

// FUNCTION: DRIVER 0x0084BE70 SIZE 0xC
void __cdecl ChunkSoundBank_OnLoadCallback(AkBankID, AKRESULT, int32_t, void *cookie) {
    static_cast<ChunkSoundBank *>(cookie)->m_loadState = 4;
}

// FUNCTION: DRIVER 0x0084BE80 SIZE 0xD
void __cdecl ChunkSoundBank_OnUnloadCallback(AkBankID, AKRESULT, int32_t, void *cookie) {
    ChunkSoundBank *bank = static_cast<ChunkSoundBank *>(cookie);
    bank->m_wwiseBankId = 0;
    bank->m_loadState = 0;
}

// Zero-filled .data in PC 1.04.
uint32_t g_AudioEmitterDefaultEnvCount = 0; // 0x0143D104
bool8_t g_AudioDopplerDisabled = 0; // 0x0143D108

// PC 1.04 zero-filled storage.
AkEnvironmentValue *g_AudioEmitterDefaultEnvironments = 0; // 0x0143D100

// FUNCTION: DRIVER 0x0048F740
SoundChunkResource *VehicleSoundBankProvider::FindGranularBank(int32_t id) const {
    for (VehicleBankLink *it = sentinel.next; it != &sentinel; it = it->next) {
        VehicleBankNode *node = static_cast<VehicleBankNode *>(it);
        if (node->entry->kind == 3 && node->entry->vehicle_model_id == id) {
            return &node->entry->granular;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x0048F780
bool VehicleSoundBankProvider::IsVehicleBankLoaded(int32_t id) const {
    for (VehicleBankLink *it = sentinel.next; it != &sentinel; it = it->next) {
        VehicleBankNode *node = static_cast<VehicleBankNode *>(it);
        if (node->entry->kind == 3 && node->entry->vehicle_model_id == id) {
            return node->entry->bank.IsLoaded();
        }
    }
    return false;
}

// The original translation units use separate copies of the same IMA tables.
#define IMA_INDEX_VALUES { -1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, \
    2, 4, 6, 8 }
#define IMA_STEP_VALUES { 7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, \
    23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, \
    73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, \
    230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, \
    724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, \
    2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, \
    7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, \
    22385, 24623, 27086, 29794, 32767 }

int32_t g_ImaAdpcmIndexTable_00F023D8[16] = IMA_INDEX_VALUES; // 0x00F023D8
int32_t g_ImaAdpcmStepTable_00F02418[89] = IMA_STEP_VALUES; // 0x00F02418
int32_t g_ImaAdpcm_IndexTable_00F033D8[16] = IMA_INDEX_VALUES; // 0x00F033D8
int32_t g_ImaAdpcm_StepTable_00F03418[89] = IMA_STEP_VALUES; // 0x00F03418
int32_t g_ImaAdpcm_IndexTable_TU1[16] = IMA_INDEX_VALUES; // 0x00F05870
int32_t g_ImaAdpcm_StepTable_TU1[89] = IMA_STEP_VALUES; // 0x00F058B0
int32_t g_ImaAdpcm_IndexTable_TU2[16] = IMA_INDEX_VALUES; // 0x00F05C40
int32_t g_ImaAdpcm_StepTable_TU2[89] = IMA_STEP_VALUES; // 0x00F05C80
int32_t g_ImaAdpcm_IndexTable_TU3[16] = IMA_INDEX_VALUES; // 0x00F05DF8
int32_t g_ImaAdpcm_StepTable_TU3[89] = IMA_STEP_VALUES; // 0x00F05E38
int32_t g_ImaAdpcmIndexTable_MusicTU[16] = IMA_INDEX_VALUES; // 0x00F060C8
int32_t g_ImaAdpcmStepTable_MusicTU[89] = IMA_STEP_VALUES; // 0x00F06108
int32_t g_ImaAdpcmIndexTable_SoundMgrTU[16] = IMA_INDEX_VALUES; // 0x00F062E8
int32_t g_ImaAdpcmStepTable_SoundMgrTU[89] = IMA_STEP_VALUES; // 0x00F06328
int32_t g_ImaAdpcmIndexTable_OneShotTU[16] = IMA_INDEX_VALUES; // 0x00F06650
int32_t g_ImaAdpcmStepTable_OneShotTU[89] = IMA_STEP_VALUES; // 0x00F06690
int32_t g_ImaAdpcmIndexTable_EngineRevTU[16] = IMA_INDEX_VALUES; // 0x00F06808
int32_t g_ImaAdpcmStepTable_EngineRevTU[89] = IMA_STEP_VALUES; // 0x00F06848
int32_t g_ImaAdpcmIndexTable_TU1_00F06A90[16] = IMA_INDEX_VALUES; // 0x00F06A90
int32_t g_ImaAdpcmStepTable_TU1_00F06AD0[89] = IMA_STEP_VALUES; // 0x00F06AD0
int32_t g_ImaAdpcmIndexTable_TU2_00F06C48[16] = IMA_INDEX_VALUES; // 0x00F06C48
int32_t g_ImaAdpcmStepTable_TU2_00F06C88[89] = IMA_STEP_VALUES; // 0x00F06C88
int32_t g_ImaAdpcmIndexTable_TU3_00F06E00[16] = IMA_INDEX_VALUES; // 0x00F06E00
int32_t g_ImaAdpcmStepTable_TU3_00F06E40[89] = IMA_STEP_VALUES; // 0x00F06E40
int32_t g_ImaAdpcmIndexTable_TU4_00F07020[16] = IMA_INDEX_VALUES; // 0x00F07020
int32_t g_ImaAdpcmStepTable_TU4_00F07060[89] = IMA_STEP_VALUES; // 0x00F07060
int32_t g_ImaAdpcmIndexTable_00F08760[16] = IMA_INDEX_VALUES; // 0x00F08760
int32_t g_ImaAdpcmStepTable_00F087A0[89] = IMA_STEP_VALUES; // 0x00F087A0
int32_t g_ImaAdpcm_IndexDeltaTable_TU10[16] = IMA_INDEX_VALUES; // 0x00F08FA0
int32_t g_ImaAdpcm_StepSizeTable_TU10[89] = IMA_STEP_VALUES; // 0x00F08FE0
int32_t kImaAdpcmIndexTable_TU10A[16] = IMA_INDEX_VALUES; // 0x00F09E30
int32_t kImaAdpcmStepTable_TU10A[89] = IMA_STEP_VALUES; // 0x00F09E70
int32_t kImaAdpcmIndexTable_TU10B[16] = IMA_INDEX_VALUES; // 0x00F0A8E0
int32_t kImaAdpcmStepTable_TU10B[89] = IMA_STEP_VALUES; // 0x00F0A920
int32_t g_Commentary_ImaAdpcmIndexTable[16] = IMA_INDEX_VALUES; // 0x00F0C960
int32_t g_Commentary_ImaAdpcmStepTable[89] = IMA_STEP_VALUES; // 0x00F0C9A0
int32_t g_Music_ImaAdpcmIndexTable[16] = IMA_INDEX_VALUES; // 0x00F0CC00
int32_t g_Music_ImaAdpcmStepTable[89] = IMA_STEP_VALUES; // 0x00F0CC40
int32_t g_OneShotSound_ImaAdpcmIndexTable[16] = IMA_INDEX_VALUES; // 0x00F0CE10
int32_t g_OneShotSound_ImaAdpcmStepTable[89] = IMA_STEP_VALUES; // 0x00F0CE50
int32_t g_Sound_ImaAdpcmIndexTable[16] = IMA_INDEX_VALUES; // 0x00F0D060
int32_t g_Sound_ImaAdpcmStepTable[89] = IMA_STEP_VALUES; // 0x00F0D0A0
int32_t g_Speech_ImaAdpcmIndexTable[16] = IMA_INDEX_VALUES; // 0x00F0D378
int32_t g_Speech_ImaAdpcmStepTable[89] = IMA_STEP_VALUES; // 0x00F0D3B8
int32_t g_ImaAdpcmIndexTable_00F176A8[16] = IMA_INDEX_VALUES; // 0x00F176A8
int32_t g_ImaAdpcmStepTable_00F176E8[89] = IMA_STEP_VALUES; // 0x00F176E8
int32_t g_ImaAdpcmIndexTable_TuA[16] = IMA_INDEX_VALUES; // 0x00F28900
int32_t g_ImaAdpcmStepTable_TuA[89] = IMA_STEP_VALUES; // 0x00F28940
int32_t g_ImaAdpcmIndexTable_00F28B30[16] = IMA_INDEX_VALUES; // 0x00F28B30
int32_t g_ImaAdpcmStepTable_00F28B70[89] = IMA_STEP_VALUES; // 0x00F28B70
int32_t g_ImaAdpcmIndexTable_00F2A470[16] = IMA_INDEX_VALUES; // 0x00F2A470
int32_t g_ImaAdpcmStepTable_00F2A4B0[89] = IMA_STEP_VALUES; // 0x00F2A4B0
int32_t g_ImaAdpcmIndexTable_TU1_00F2AB40[16] = IMA_INDEX_VALUES; // 0x00F2AB40
int32_t g_ImaAdpcmStepTable_TU1_00F2AB80[89] = IMA_STEP_VALUES; // 0x00F2AB80
int32_t g_ImaAdpcmIndexTable_TU2_00F2AFC8[16] = IMA_INDEX_VALUES; // 0x00F2AFC8
int32_t g_ImaAdpcmStepTable_TU2_00F2B008[89] = IMA_STEP_VALUES; // 0x00F2B008
int32_t g_ImaAdpcmIndexTable_TU3_00F2B1E0[16] = IMA_INDEX_VALUES; // 0x00F2B1E0
int32_t g_ImaAdpcmStepTable_TU3_00F2B220[89] = IMA_STEP_VALUES; // 0x00F2B220
int32_t g_ImaAdpcmIndexTable_TU4_00F2B420[16] = IMA_INDEX_VALUES; // 0x00F2B420
int32_t g_ImaAdpcmStepTable_TU4_00F2B460[89] = IMA_STEP_VALUES; // 0x00F2B460
int32_t g_ImaAdpcmIndexTable_TU5[16] = IMA_INDEX_VALUES; // 0x00F2B640
int32_t g_ImaAdpcmStepTable_TU5[89] = IMA_STEP_VALUES; // 0x00F2B680
int32_t g_ImaAdpcmIndexTable_Tu19a[16] = IMA_INDEX_VALUES; // 0x00F2BD60
int32_t g_ImaAdpcmStepTable_Tu19a[89] = IMA_STEP_VALUES; // 0x00F2BDA0
int32_t g_ImaAdpcmIndexTable_Tu19b[16] = IMA_INDEX_VALUES; // 0x00F2C410
int32_t g_ImaAdpcmStepTable_Tu19b[89] = IMA_STEP_VALUES; // 0x00F2C450
int32_t g_ImaAdpcmIndexTable_Tu19c[16] = IMA_INDEX_VALUES; // 0x00F2C718
int32_t g_ImaAdpcmStepTable_Tu19c[89] = IMA_STEP_VALUES; // 0x00F2C758
int32_t g_ImaAdpcmIndexTable_Tu19d[16] = IMA_INDEX_VALUES; // 0x00F2CD50
int32_t g_ImaAdpcmStepTable_Tu19d[89] = IMA_STEP_VALUES; // 0x00F2CD90
int32_t g_ImaAdpcmIndexTable_Tu19e[16] = IMA_INDEX_VALUES; // 0x00F2D100
int32_t g_ImaAdpcmStepTable_Tu19e[89] = IMA_STEP_VALUES; // 0x00F2D140
int32_t g_ImaAdpcmIndexTable_00F2D460[16] = IMA_INDEX_VALUES; // 0x00F2D460
int32_t g_ImaAdpcmStepTable_00F2D4A0[89] = IMA_STEP_VALUES; // 0x00F2D4A0
int32_t g_ImaAdpcmIndexTable_00F2DB40[16] = IMA_INDEX_VALUES; // 0x00F2DB40
int32_t g_ImaAdpcmStepTable_00F2DB80[89] = IMA_STEP_VALUES; // 0x00F2DB80
int32_t g_ImaAdpcm_IndexTable_TU21[16] = IMA_INDEX_VALUES; // 0x00F2E308
int32_t g_ImaAdpcm_StepTable_TU21[89] = IMA_STEP_VALUES; // 0x00F2E348
int32_t g_ImaAdpcmIndexTable_tu22[16] = IMA_INDEX_VALUES; // 0x00F2F910
int32_t g_ImaAdpcmStepTable_tu22[89] = IMA_STEP_VALUES; // 0x00F2F950
int32_t g_ImaAdpcm_IndexTable_00F30CE8[16] = IMA_INDEX_VALUES; // 0x00F30CE8
int32_t g_ImaAdpcm_StepTable_00F30D28[89] = IMA_STEP_VALUES; // 0x00F30D28
int32_t g_ImaAdpcmIndexTable_TU25[16] = IMA_INDEX_VALUES; // 0x00F3BB90
int32_t g_ImaAdpcmStepTable_TU25[89] = IMA_STEP_VALUES; // 0x00F3BBD0
int32_t g_ImaAdpcmIndexTable_TU26[16] = IMA_INDEX_VALUES; // 0x00F3C6A0
int32_t g_ImaAdpcmStepTable_TU26[89] = IMA_STEP_VALUES; // 0x00F3C6E0
int32_t g_ImaAdpcmIndexTable_TU0[16] = IMA_INDEX_VALUES; // 0x00F3CB98
int32_t g_ImaAdpcmStepTable_TU0[89] = IMA_STEP_VALUES; // 0x00F3CBD8
int32_t g_ImaAdpcmIndexTable_TU1_00F3CDB8[16] = IMA_INDEX_VALUES; // 0x00F3CDB8
int32_t g_ImaAdpcmStepTable_TU1_00F3CDF8[89] = IMA_STEP_VALUES; // 0x00F3CDF8
int32_t g_ImaAdpcmIndexTableA[16] = IMA_INDEX_VALUES; // 0x00F3DFC0
int32_t g_ImaAdpcmStepTableA[89] = IMA_STEP_VALUES; // 0x00F3E000
int32_t g_ImaAdpcmIndexTableB[16] = IMA_INDEX_VALUES; // 0x00F3E298
int32_t g_ImaAdpcmStepTableB[89] = IMA_STEP_VALUES; // 0x00F3E2D8
int32_t g_ImaAdpcmIndexTable_TU27[16] = IMA_INDEX_VALUES; // 0x00F3F460
int32_t g_ImaAdpcmStepTable_TU27[89] = IMA_STEP_VALUES; // 0x00F3F4A0

#undef IMA_INDEX_VALUES
#undef IMA_STEP_VALUES

// FUNCTION: DRIVER 0x0054C3B0
void SoundTransitionAmbienceService::RestoreAfterCutscene() {
    GetEngine()->m_audioManager->PostDefaultEvent(0x12E2057Du);
}
