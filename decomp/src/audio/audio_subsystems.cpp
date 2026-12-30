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
typedef char assert_engine_pm[offsetof(EngineDirectory, m_profileManager) == 0x36C ? 1 : -1];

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
        PadBinding binding;
        InputManager *im = GetEngine()->m_inputMgr;
        im->GetPadBindingForUser(playerIndex, &binding);
        if (binding.m_controllerPort != -1 && binding.m_controllerPort < 4) {
            AK::MotionEngine::RemovePlayerMotionDevice(binding.m_controllerPort, 0, 0x196);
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
    return (m_sourceType == 1 || m_sourceType == 2 || (m_sourceType == 3 && m_parent->RequiresAsyncCopy()));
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
            struct CallbackPayload {
                int32_t type;
                AkEventCallbackInfo *info;
            } payload;
            payload.type = callbackType;
            payload.info = callbackInfo;
            found->m_callback(1, &payload, found->m_cookie);
        }
        if (callbackType == 1) {
            m_activeEvents.Erase(found);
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
