#include "audio/AudioManager.h"
#include "common/Vec4fInit.h"

// Static offset checks
typedef char assert_pad_0x30[offsetof(AudioManager, m_isWwiseInitialized) == 0x30 ? 1 : -1];
typedef char assert_pad_0x60[offsetof(AudioManager, m_mixDuckVolumes) == 0x60 ? 1 : -1];
typedef char assert_pad_0x7C[offsetof(AudioManager, m_mixDuckFadeRamps) == 0x7C ? 1 : -1];
typedef char assert_pad_0x104[offsetof(AudioManager, m_localePackageIO) == 0x104 ? 1 : -1];
typedef char assert_pad_0x948[offsetof(AudioManager, m_localePackageMgr) == 0x948 ? 1 : -1];
typedef char assert_pad_0x9E4[offsetof(AudioManager, m_listenerPositions) == 0x9E4 ? 1 : -1];
typedef char assert_pad_0xA40[offsetof(AudioManager, m_defaultGameObjId) == 0xA40 ? 1 : -1];
typedef char assert_pad_0xA4C[offsetof(AudioManager, m_deferredEmitterPool) == 0xA4C ? 1 : -1];
typedef char assert_pad_0xE98[offsetof(AudioManager, m_emitterPool) == 0xE98 ? 1 : -1];
typedef char assert_pad_0x92DC[offsetof(AudioManager, m_streamedBankPool) == 0x92DC ? 1 : -1];
typedef char assert_pad_0x9548[offsetof(AudioManager, m_soundEngineInitialized) == 0x9548 ? 1 : -1];
typedef char assert_emitter_size[sizeof(AudioEmitter) == 0x170 ? 1 : -1];
typedef char assert_io_head[offsetof(CAkFilePackageLowLevelIO, m_packages) == 0x838 ? 1 : -1];

// FUNCTION: DRIVER 0x00848030
void AudioManager::RequestLocalePackage(int32_t chapterId, void (__cdecl *cb)(void *), void *userData) {
    m_localePackageMgr.RequestPackage(chapterId, cb, userData);
}

// FUNCTION: DRIVER 0x00848040
void AudioManager::RequestGlobalLocalePackage(void (__cdecl *cb)(void *), void *userData) {
    m_localePackageMgr.RequestGlobalPackage(cb, userData);
}

// FUNCTION: DRIVER 0x00848210
void *AudioManager::AlignedAlloc16(size_t size) {
    return _aligned_malloc(size, 16);
}

// FUNCTION: DRIVER 0x00848230
void AudioManager::AlignedFree(void *ptr) {
    _aligned_free(ptr);
}

// FUNCTION: DRIVER 0x00848240
float AudioManager::GetMixDuckVolume(int32_t channel) const {
    return m_mixDuckVolumes[channel];
}

// FUNCTION: DRIVER 0x008482B0
float AudioManager::GetBinkSpeechVolume() const {
    return m_mixDuckVolumes[1] * m_userVolumes[1] * 0.8912f;
}

// FUNCTION: DRIVER 0x008482C0
float AudioManager::GetBinkMainVolume() const {
    return m_mixDuckVolumes[0] * m_userVolumes[0] * 0.70789796f;
}

// FUNCTION: DRIVER 0x008482D0
void AudioManager::UpdatePipSpeechRtpc() {
    float val = 0.0f;
    if (m_pipSpeechFlags[0] || m_pipSpeechFlags[1]) {
        val = m_userVolumes[1];
    }
    AK::SoundEngine::SetRTPCValue(0x731CA47Eu, val, 0xFFFFFFFFu);
}

// FUNCTION: DRIVER 0x00848310
AkListenerPosition *AudioManager::GetListenerPosition(int32_t index) {
    return &m_listenerPositions[index];
}

// FUNCTION: DRIVER 0x00848330
AKRESULT __cdecl AudioManager_ClearPreparedEvents() {
    return AK::SoundEngine::ClearPreparedEvents();
}

// FUNCTION: DRIVER 0x00848340
bool AudioManager::IsChannelMuted(int32_t channel) const {
    return m_channelMuteRefcounts[channel] > 0;
}

// FUNCTION: DRIVER 0x00848350
void AudioManager::SetState(AkStateGroupID stateGroup, AkStateID state) {
    AK::SoundEngine::SetState(stateGroup, state);
}

// FUNCTION: DRIVER 0x00848370
void AudioManager::SetGlobalRTPC(AkRtpcID rtpcId, AkRtpcValue value) {
    AK::SoundEngine::SetRTPCValue(rtpcId, value, 0xFFFFFFFFu);
}

// FUNCTION: DRIVER 0x00848390
AkPlayingID AudioManager::PostDefaultEvent(AkUniqueID eventId) {
    if (eventId != 0) {
        return AK::SoundEngine::PostEvent(eventId, m_defaultGameObjId, 0, 0, 0, 0, 0);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00848400
void AudioManager::SetLoadingScreen(bool active) {
    if (active) {
        AK::SoundEngine::PostEvent(0xA6073B55u, m_defaultGameObjId, 0, 0, 0, 0, 0);
    } else {
        AK::SoundEngine::PostEvent(0x12E6FA03u, m_defaultGameObjId, 0, 0, 0, 0, 0);
    }
}

// FUNCTION: DRIVER 0x00848440
void AudioManager::SetGlobalRtpc1853F633(float value) {
    AK::SoundEngine::SetRTPCValue(0x1853F633u, value, 0xFFFFFFFFu);
}

// FUNCTION: DRIVER 0x00848CE0
bool AudioManager::ContainsEmitter(const AudioEmitter *emitter) const {
    const IntrusiveNode<AudioEmitter> *it = m_emitterPool.m_sentinel.next;
    const IntrusiveNode<AudioEmitter> *end = reinterpret_cast<const IntrusiveNode<AudioEmitter> *>(&m_emitterPool.m_sentinel);
    while (it != end) {
        if (&it->value == emitter) {
            return true;
        }
        it = it->next;
    }
    return false;
}

// FUNCTION: DRIVER 0x00848E90
void AudioManager::FadeMixDuckToUnity(float duration) {
    for (int i = 0; i < 3; ++i) {
        if (m_mixDuckVolumes[i] != 1.0f) {
            m_mixDuckFadeRamps[i].step = (1.0f - m_mixDuckVolumes[i]) / (duration * 50.0f);
            m_mixDuckFadeRamps[i].target = 1.0f;
        }
    }
}

// FUNCTION: DRIVER 0x008491B0
bool AudioManager::PauseAudio(AkUniqueID eventId) {
    if (eventId == 0) {
        eventId = 0x77435755u;
    }
    return PostDefaultEvent(eventId) != 0;
}

// FUNCTION: DRIVER 0x008491F0
bool AudioManager::ResumeAudio(AkUniqueID eventId) {
    if (eventId == 0) {
        eventId = 0xCD8D5DFCu;
    }
    return PostDefaultEvent(eventId) != 0;
}

// FUNCTION: DRIVER 0x00849230
void AudioManager::PostStopAllEvent() {
    AK::SoundEngine::PostEvent(0xB7F8E056u, m_defaultGameObjId, 0, 0, 0, 0, 0);
}

// FUNCTION: DRIVER 0x00849250
bool AudioManager::MuteChannel(int32_t channel) {
    AkPlayingID playingId = 0;
    if (m_isWwiseInitialized) {
        ++m_channelMuteRefcounts[channel];
        if (m_channelMuteRefcounts[channel] > 1) {
            return true;
        }
        if (m_channelMuteRefcounts[channel] == 1) {
            AkUniqueID eventId = 0;
            switch (channel) {
            case 0:
                eventId = 0xA90313D2u;
                break;
            case 1:
                eventId = 0x5680C688u;
                break;
            case 2:
                eventId = 0xD1933DEEu;
                break;
            }
            playingId = PostDefaultEvent(eventId);
        }
    }
    return playingId != 0;
}

// FUNCTION: DRIVER 0x008492D0
bool AudioManager::UnmuteChannel(int32_t channel) {
    AkPlayingID playingId = 0;
    if (m_isWwiseInitialized) {
        --m_channelMuteRefcounts[channel];
        if (m_channelMuteRefcounts[channel] < 0) {
            return true;
        }
        if (m_channelMuteRefcounts[channel] > 0) {
            return false;
        }
        if (m_channelMuteRefcounts[channel] == 0) {
            AkUniqueID eventId = 0;
            switch (channel) {
            case 0:
                eventId = 0x4DC96A83u;
                break;
            case 1:
                eventId = 0xB5BDCDA5u;
                break;
            case 2:
                eventId = 0xF875253Fu;
                break;
            }
            playingId = PostDefaultEvent(eventId);
        }
    }
    return playingId != 0;
}

// FUNCTION: DRIVER 0x008493C0
void AudioManager::SetGlobalEnvironments(AkEnvironmentValue *envs, uint32_t count) {
    IntrusiveNode<AudioEmitter> *end = reinterpret_cast<IntrusiveNode<AudioEmitter> *>(&m_emitterPool.m_sentinel);
    for (IntrusiveNode<AudioEmitter> *it = m_emitterPool.m_sentinel.next; it != end; it = it->next) {
        it->value.SetEnvironments(envs, count);
    }
    m_cachedEnvironments = envs;
    m_cachedEnvironmentCount = count;
}

// FUNCTION: DRIVER 0x008497A0
void AudioManager::SetListenerCount(uint32_t count) {
    uint32_t mask = 0;
    for (uint32_t i = 0; i < count; ++i) {
        mask |= (1u << i) | (1u << (i + 2));
    }
    SetActiveListenerMask(mask);
}

// FUNCTION: DRIVER 0x008497D0
void AudioManager::RemoveStreamedBank(ChunkSoundBankPtr bank) {
    typedef AudioPoolList<ChunkSoundBank *, 50> BankPool;
    BankPool::Link *end = &m_streamedBankPool.m_sentinel;
    BankPool::Link *it = m_streamedBankPool.m_sentinel.next;
    while (it != end) {
        BankPool::Node *node = static_cast<BankPool::Node *>(it);
        if (node->value == bank.m_ptr) {
            BankPool::Link *prev = it->prev;
            BankPool::Link *next = it->next;
            prev->next = next;
            next->prev = prev;
            node->nextFree = m_streamedBankPool.m_freeHead;
            ++m_streamedBankPool.m_freeCount;
            --m_streamedBankPool.m_activeCount;
            m_streamedBankPool.m_freeHead = node;
            return;
        }
        it = it->next;
    }
}

// FUNCTION: DRIVER 0x00849820
void AudioManager::ReleaseEmitter(AudioEmitter **emitterPtr) {
    if (!(*emitterPtr)->HasActiveEvents()) {
        AudioEmitterPoolRef ref;
        ref.m_pool = &m_emitterPool;
        ref.DestroyEmitter(*emitterPtr);
    } else {
        (*emitterPtr)->StopAll();
        (*emitterPtr)->m_pendingDestroy = 1;
        m_deferredEmitterPool.PushBack(*emitterPtr);
    }
}

// FUNCTION: DRIVER 0x00849870
void AudioManager::AppendBank(ChunkSoundBankPtr bank) {
    typedef AudioPoolList<ChunkSoundBank *, 50> BankPool;
    BankPool::Node *node = m_streamedBankPool.m_freeHead;
    if (m_streamedBankPool.m_freeCount != 0) {
        BankPool::Node *nextFree = node->nextFree;
        new (&node->value) ChunkSoundBank *(bank.m_ptr);
        --m_streamedBankPool.m_freeCount;
        m_streamedBankPool.m_freeHead = nextFree;
    } else {
        new (&node->value) ChunkSoundBank *(bank.m_ptr);
        ++m_streamedBankPool.m_freeHead;
    }
    ++m_streamedBankPool.m_activeCount;
    BankPool::Link *end = &m_streamedBankPool.m_sentinel;
    node->prev = end->prev;
    node->next = end;
    end->prev->next = node;
    end->prev = node;
}

// FUNCTION: DRIVER 0x00849AB0
void AudioManager::RegisterAsyncSpoolCallbacks() {
    AsyncSpoolTaskQueue *q = GetEngine()->m_asyncSpoolTaskQueue;
    q->EnqueueCallback(this, 0);
    q->EnqueueCallback(this, 1);
}

// FUNCTION: DRIVER 0x00849D70 SIZE 0x92
void AudioManager::FormatLanguageSubdir(int32_t langId, char *outBuf) {
    switch (langId) {
    case 0:
    case 0xB:
    case 0x11:
        Str_CopySafe(outBuf, 0x40, "english(US)");
        break;
    case 1:
        Str_CopySafe(outBuf, 0x40, "french(France)");
        break;
    case 3:
        Str_CopySafe(outBuf, 0x40, "spanish(Spain)");
        break;
    default:
        Str_CopySafe(outBuf, 0x40, GetEngine()->m_platformHost->GetAudioLanguageName());
        break;
    }
    Str_CatSafe(outBuf, 0x40, "/");
}

// FUNCTION: DRIVER 0x00849FF0
AudioManager::~AudioManager() {
    if (m_isWwiseInitialized) {
        ShutdownWwise();
    }
}

// FUNCTION: DRIVER 0x0084A090
void AudioManager::SetCurrentLanguage() {
    char langSubdir[64];
    int32_t langId = GetEngine()->m_platformHost->GetAudioLanguageId();
    FormatLanguageSubdir(langId, langSubdir);
    size_t len = strlen(langSubdir);
    wchar_t *wideSubdir = static_cast<wchar_t *>(_alloca((len + 1) * sizeof(wchar_t)));
    MultiByteToWideChar(0, 0, langSubdir, -1, wideSubdir, static_cast<int>(strlen(langSubdir) + 1));
    m_localePackageIO.SetCurrentLanguage(wideSubdir);
    m_localePackageMgr.SignalLanguageChanged();
}

// FUNCTION: DRIVER 0x0084A320
void AudioManager::SetMixDuckVolumesMasked(uint32_t mask, const float *volumes) {
    for (int i = 0; i < 3; ++i) {
        if ((mask & (1u << i)) != 0) {
            SetMixDuckVolume(i, volumes[i]);
        }
    }
}

// FUNCTION: DRIVER 0x0084A360
void AudioManager::SetAllMixDuckVolumes(float volume) {
    for (int i = 0; i < 3; ++i) {
        SetMixDuckVolume(i, volume);
    }
}

// FUNCTION: DRIVER 0x0084AA20
AudioEmitterPtr AudioManager::CreateEmitter(const char *debugName) {
    if (m_emitterPool.m_activeCount < 90) {
        m_emitterPool.PushBack(AudioEmitter());
        m_emitterPool.Back().Register(debugName);
        if (m_cachedEnvironments != 0) {
            m_emitterPool.Back().SetEnvironments(m_cachedEnvironments, m_cachedEnvironmentCount);
        }
        m_emitterPool.Back().SetActiveListeners(m_activeListenerMask);
        return AudioEmitterPtr(&m_emitterPool.Back());
    }
    return AudioEmitterPtr(0);
}

// FUNCTION: DRIVER 0x0084AAD0
template <>
void AudioPoolList<AudioEmitter, 90>::Clear() {
    IntrusiveNode<AudioEmitter> *end = reinterpret_cast<IntrusiveNode<AudioEmitter> *>(&m_sentinel);
    for (IntrusiveNode<AudioEmitter> *it = m_sentinel.next; it != end; it = it->next) {
        it->value.~AudioEmitter();
    }
    m_freeHead = m_storage;
    m_sentinel.next = end;
    m_freeCount = 0;
    m_activeCount = 0;
    m_sentinel.prev = end;
}

// FUNCTION: DRIVER 0x0084ABE0
CAkFilePackageLowLevelIO *CAkFilePackageLowLevelIO::ScalarDeletingDtor(uint32_t flags) {
    this->CAkFilePackageLowLevelIO::~CAkFilePackageLowLevelIO();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x0084AC20
void AudioEmitterPoolRef::DestroyEmitter(AudioEmitter *emitter) {
    IntrusiveNode<AudioEmitter> *it = m_pool->m_sentinel.next;
    IntrusiveNode<AudioEmitter> *end = reinterpret_cast<IntrusiveNode<AudioEmitter> *>(&m_pool->m_sentinel);
    while (it != end) {
        if (&it->value == emitter) {
            emitter->Unregister();
            IntrusiveNode<AudioEmitter> *prev = it->prev;
            IntrusiveNode<AudioEmitter> *next = it->next;
            AudioPoolList<AudioEmitter, 90> *pool = m_pool;
            prev->next = next;
            next->prev = prev;
            it->value.~AudioEmitter();
            it->prev = static_cast<IntrusiveNode<AudioEmitter> *>(pool->m_freeHead);
            ++pool->m_freeCount;
            --pool->m_activeCount;
            pool->m_freeHead = it;
            return;
        }
        it = it->next;
    }
}

// FUNCTION: DRIVER 0x0084AC80
template <>
void AudioPoolList<AudioEmitter *, 90>::PushBack(AudioEmitter * const &val) {
    Node *node = m_freeHead;
    if (m_freeCount != 0) {
        Node *nextFree = node->nextFree;
        new (&node->value) AudioEmitter *(val);
        --m_freeCount;
        m_freeHead = nextFree;
    } else {
        new (&node->value) AudioEmitter *(val);
        ++m_freeHead;
    }
    ++m_activeCount;
    Link *end = &m_sentinel;
    node->prev = end->prev;
    node->next = end;
    end->prev->next = node;
    end->prev = node;
}

// FUNCTION: DRIVER 0x0084ACE0
AKRESULT CAkFilePackageLowLevelIO::SetCurrentLanguage(const wchar_t *in_pszLanguageName) {
    AKRESULT res = CAkFileLocationBase::SetLangSpecificDirName(in_pszLanguageName);
    if (res == 1) {
        CAkFilePackage *pkg = m_packages.m_pFirst;
        while (pkg != 0) {
            AKRESULT pkgRes = SetPackageLanguage(pkg);
            pkg = pkg->pNextItem;
            if (pkgRes != 1) {
                res = pkgRes;
            }
        }
    }
    return res;
}

// FUNCTION: DRIVER 0x0084AE10
void CAkFilePackageLowLevelIO::UnloadAllFilePackages() {
    AkListBarePackages::IteratorEx it = m_packages.BeginEx();
    while (it != m_packages.End()) {
        CAkFilePackage *pPackage = *it;
        it = m_packages.Erase(it);
        WwiseFileLayer_CloseFile(pPackage->m_fileHandle);
        pPackage->Destroy();
    }
}

// FUNCTION: DRIVER 0x0084AE70
AudioEmitter::AudioEmitter(const AudioEmitter &rhs)
    : m_gameObjId(rhs.m_gameObjId),
      m_dopplerEnabled(rhs.m_dopplerEnabled),
      m_velocity(rhs.m_velocity),
      m_position(rhs.m_position),
      m_pendingDestroy(rhs.m_pendingDestroy),
      m_activeEvents(rhs.m_activeEvents) {
}

// FUNCTION: DRIVER 0x0084AEF0
void __cdecl Engine_DestroyWwiseMotionService(int32_t slotIndex) {
    WwiseMotionManager *obj = static_cast<WwiseMotionManager *>(GetEngine()->m_services[slotIndex]);
    int32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->~WwiseMotionManager();
        ClassFactory_FreeObject(classId, obj);
    } else {
        if (obj != 0) {
            obj->~WwiseMotionManager();
            operator delete(obj);
        }
    }
    GetEngine()->m_services[slotIndex] = 0;
}

// FUNCTION: DRIVER 0x0084AFC0
AudioManager *AudioManager::ScalarDeletingDtor(uint32_t flags) {
    this->AudioManager::~AudioManager();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x0084AFE0
template <>
void AudioPoolList<AudioEmitter, 90>::PushBack(const AudioEmitter &val) {
    IntrusiveNode<AudioEmitter> *node = static_cast<IntrusiveNode<AudioEmitter> *>(m_freeHead);
    if (m_freeCount != 0) {
        void *nextFree = node->prev;
        new (&node->value) AudioEmitter(val);
        --m_freeCount;
        m_freeHead = nextFree;
    } else {
        new (&node->value) AudioEmitter(val);
        m_freeHead = static_cast<uint8_t *>(m_freeHead) + sizeof(IntrusiveNode<AudioEmitter>);
    }
    ++m_activeCount;
    IntrusiveNode<AudioEmitter> *end = reinterpret_cast<IntrusiveNode<AudioEmitter> *>(&m_sentinel);
    node->prev = m_sentinel.prev;
    node->next = end;
    m_sentinel.prev->next = node;
    m_sentinel.prev = node;
}

// FUNCTION: DRIVER 0x00847CA0
void AkListBarePackages::AddFirst(CAkFilePackage *in_pItem) {
    if (m_pFirst == 0) {
        m_pFirst = in_pItem;
        in_pItem->pNextItem = 0;
    } else {
        in_pItem->pNextItem = m_pFirst;
        m_pFirst = in_pItem;
    }
}

// FUNCTION: DRIVER 0x00848F40
void AudioManager::GetListenerBasis(Vec4f *outPos, Vec4f *outFwd, Vec4f *outVel, int32_t listenerIdx) {
    *outPos = Vec4fInit(
        m_listenerPositions[listenerIdx].position.x,
        m_listenerPositions[listenerIdx].position.y,
        -m_listenerPositions[listenerIdx].position.z,
        0.0f);
    *outFwd = Vec4fInit(
        m_listenerPositions[listenerIdx].orientationFront.x,
        m_listenerPositions[listenerIdx].orientationFront.y,
        -m_listenerPositions[listenerIdx].orientationFront.z,
        0.0f);
    *outVel = m_defaultTransformVecs[1];
}

// FUNCTION: DRIVER 0x0084D880
AKRESULT CAkFilePackageLUT::Setup(const void *headerData, uint32_t headerSize) {
    const AkFilePackageHeader *hdr = static_cast<const AkFilePackageHeader *>(headerData);
    uint32_t totalSize = sizeof(AkFilePackageHeader);
    totalSize += hdr->m_languageMapSize;
    totalSize += hdr->m_soundBanksLutSize;
    totalSize += hdr->m_stmFilesLutSize;
    if (headerSize < totalSize) {
        return 2;
    }
    if (hdr->m_version < 1) {
        return 2;
    }
    headerData = static_cast<const uint8_t *>(headerData) + sizeof(AkFilePackageHeader);
    m_pLangMap = headerData;
    headerData = static_cast<const uint8_t *>(headerData) + hdr->m_languageMapSize;
    m_pSoundBanks = headerData;
    headerData = static_cast<const uint8_t *>(headerData) + hdr->m_soundBanksLutSize;
    m_pStmFiles = headerData;
    return 1;
}

// FUNCTION: DRIVER 0x0084DA20
void __cdecl CAkFilePackageLUT::StringMap::ToLower(wchar_t *str) {
    size_t len = wcslen(str);
    for (size_t i = 0; i < len; ++i) {
        if (str[i] >= L'A' && str[i] <= L'Z') {
            str[i] = static_cast<wchar_t>(str[i] + 0x20);
        }
    }
}
