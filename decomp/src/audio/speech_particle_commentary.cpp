#include "audio/SpeechParticleCommentary.h"

// =========================================================================
// 1. OneShotSoundManager & OneShotSoundPool
// =========================================================================

// FUNCTION: DRIVER 0x0072E0A0
AkPlayingID OneShotSoundManager::PlayGUI(const char *eventName, bool8_t preventDuplicate) {
    AkUniqueID eventId = AK::SoundEngine::GetIDFromString(eventName);
    AudioEmitter *emitter = m_guiEmitter;
    if (eventId == 0) {
        return 0;
    }
    if (preventDuplicate != 0 && emitter->IsPlayingEventId(eventId)) {
        return 0;
    }
    return emitter->PostEvent(eventId, AudioEmitterUserCallback(), 0, 5);
}

// FUNCTION: DRIVER 0x0072E0F0
AkPlayingID OneShotSoundManager::PlayUIOrCountdownByEventId(AkUniqueID eventId, bool8_t preventDuplicate) {
    AudioEmitter *emitter = m_player2dEmitters[0];
    if (eventId == 0) {
        return 0;
    }
    if (preventDuplicate != 0 && emitter->IsPlayingEventId(eventId)) {
        return 0;
    }
    return emitter->PostEvent(eventId, AudioEmitterUserCallback(), 0, 5);
}

// FUNCTION: DRIVER 0x0072E130
AkPlayingID OneShotSoundManager::PlayMotionByName(const char *eventName, int32_t playerIndex, bool8_t preventDuplicate) {
    AkUniqueID eventId = AK::SoundEngine::GetIDFromString(eventName);
    return PlayMotionByEventId(eventId, playerIndex, preventDuplicate);
}

// FUNCTION: DRIVER 0x0072E160
OneShotSoundManager::OneShotSoundManager() {
    m_player2dEmitters[1] = 0;
    m_player2dEmitters[0] = 0;
    m_guiEmitter = 0;
    m_motionEmitters[1] = 0;
    m_motionEmitters[0] = 0;
}

// FUNCTION: DRIVER 0x0072E1E0
AkPlayingID OneShotSoundManager::PlayUIOrCountdown(const char *eventName, bool8_t preventDuplicate) {
    AkUniqueID eventId = AK::SoundEngine::GetIDFromString(eventName);
    AudioEmitter *emitter = m_player2dEmitters[0];
    if (eventId == 0) {
        return 0;
    }
    if (preventDuplicate != 0 && emitter->IsPlayingEventId(eventId)) {
        return 0;
    }
    return emitter->PostEvent(eventId, AudioEmitterUserCallback(), 0, 5);
}

// FUNCTION: DRIVER 0x0072EC40
AkPlayingID OneShotSoundManager::PlayAtPosition(const char *eventName, const Vec4f *pos, const Vec4f *front, const Vec4f *vel, uint32_t category, bool8_t preventDuplicate) {
    AkUniqueID eventId = AK::SoundEngine::GetIDFromString(eventName);
    return PlayAtPositionByEventId(eventId, pos, front, vel, category, preventDuplicate);
}

// FUNCTION: DRIVER 0x0072EC80
void OneShotSoundPool13::PopBack() {
    IntrusiveNode<OneShotSoundEntry> *node = m_sentinel.prev;
    IntrusiveNode<OneShotSoundEntry> *prev = node->prev;
    node->prev = m_poolFreeHead;
    ++m_freeCount;
    --m_activeCount;
    m_poolFreeHead = node;
    prev->next = reinterpret_cast<IntrusiveNode<OneShotSoundEntry> *>(&m_sentinel);
    m_sentinel.prev = prev;
}

// FUNCTION: DRIVER 0x0072ECF0
void OneShotSoundPool13::PushBack(const OneShotSoundEntry &entry) {
    IntrusiveNode<OneShotSoundEntry> *node = AllocNode(entry);
    IntrusiveNode<OneShotSoundEntry> *end = reinterpret_cast<IntrusiveNode<OneShotSoundEntry> *>(&m_sentinel);
    node->prev = m_sentinel.prev;
    node->next = end;
    m_sentinel.prev->next = node;
    m_sentinel.prev = node;
}

// =========================================================================
// 2. SpeechChannel & SpeechManager
// =========================================================================

// FUNCTION: DRIVER 0x0072ED50
void SpeechChannel::Reset() {
    m_eventId = 0;
    m_playingId = 0;
    m_gameObjId = 0xFFFFFFFFu;
    m_state = 0;
    m_luaCb.m_ref = -1;
    m_luaCb.m_arg = 0;
    m_cbPending = 0;
    m_subtitleId = 0;
    m_subtitleFlag = 0;
    m_subtitlePending = 0;
    m_subtitleDuration = 0.0f;
}

// FUNCTION: DRIVER 0x0072ED80
void SpeechManager::SetSubtitleCallback(SubtitleMarkerCallbackFn cb, void *userData) {
    m_subtitleMarkerCb = cb;
    m_subtitleMarkerUserData = userData;
}

// FUNCTION: DRIVER 0x0072EE10
void SpeechChannel::ParseSubtitleIdFromMarker(const char *marker) {
    if (marker != 0 && strlen(marker) != 0) {
        char buf[32];
        char *dst = buf;
        char c = *marker;
        while (c != '\0') {
            *dst = c;
            ++marker;
            ++dst;
            if (*marker == '_') {
                dst = buf;
                ++marker;
            }
            c = *marker;
        }
        *dst = '\0';
        if (sscanf(buf, "%u", &m_subtitleId) == 0) {
            m_subtitleId = 0;
            m_subtitleFlag = 0;
        }
    }
}

// FUNCTION: DRIVER 0x0072EE80
bool SpeechManager::IsPlaying() {
    if (!m_isStopped) {
        for (uint32_t i = 0; i < 2; ++i) {
            if (m_channels[i].m_state != 0) {
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x0072EEB0
SpeechChannel *SpeechManager::GetActiveChannel() {
    if (!m_isStopped) {
        for (uint32_t i = 0; i < 2; ++i) {
            if (m_channels[i].m_state != 0) {
                return &m_channels[i];
            }
        }
        return 0;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0072EEE0
void SpeechChannel::StopOrCancel() {
    if (m_playingId != 0) {
        AK::SoundEngine::StopPlayingID(m_playingId);
        m_state = 4;
        return;
    }
    m_luaCb.InvokeAndClear();
    m_eventId = 0;
    m_playingId = 0;
    m_gameObjId = 0xFFFFFFFFu;
    m_state = 0;
    m_luaCb.m_ref = -1;
    m_luaCb.m_arg = 0;
    m_cbPending = 0;
    m_subtitleId = 0;
    m_subtitleFlag = 0;
    m_subtitlePending = 0;
    m_subtitleDuration = 0.0f;
}

// FUNCTION: DRIVER 0x0072F070
SpeechManager::SpeechManager()
    : m_nextChannelIndex(0)
    , m_isStopped(0) {
}

// FUNCTION: DRIVER 0x0072F0E0
void SpeechManager::Initialize() {
    char nameBuf[32];
    for (uint32_t i = 0; i < 2; ++i) {
        m_gameObjIds[i] = i - 5;
        Game_Snprintf(nameBuf, sizeof(nameBuf), "Speech Default %d", i);
        AK::SoundEngine::RegisterGameObj(m_gameObjIds[i], nameBuf);
    }
    for (uint32_t i = 0; i < 2; ++i) {
        m_channels[i].Reset();
    }
    m_nextChannelIndex = 0;
    m_isStopped = 1;
    GetEngine()->m_frameScheduler->RegisterTask(this, 15.0f);
    m_subtitleMarkerCb = 0;
    m_subtitleMarkerUserData = 0;
    GetEngine()->m_subtitleManager->Initialize();
}

// FUNCTION: DRIVER 0x0072F1E0
void SpeechManager::Shutdown() {
    GetEngine()->m_subtitleManager->Shutdown();
    GetEngine()->m_frameScheduler->UnregisterTask(this);
    for (uint32_t i = 0; i < 2; ++i) {
        AK::SoundEngine::CancelEventCallbackCookie(&m_channels[i]);
        AK::SoundEngine::UnregisterGameObj(m_gameObjIds[i]);
    }
}

// FUNCTION: DRIVER 0x0072F360
void SpeechManager::PostChannelEvent(SpeechChannel *channel) {
    AkPlayingID playingId = AK::SoundEngine::PostEvent(
        channel->m_eventId,
        channel->m_gameObjId,
        0x0D,
        SpeechChannel_WwiseCallback,
        channel,
        0,
        0);
    channel->m_playingId = playingId;
    if (playingId != 0) {
        channel->m_state = 3;
        AudioManager *audioMgr = GetEngine()->m_audioManager;
        audioMgr->m_pipSpeechFlags[0] = 1;
        audioMgr->UpdatePipSpeechRtpc();
        return;
    }
    channel->m_cbPending = 1;
    channel->m_state = 0;
}

// FUNCTION: DRIVER 0x0072F3D0
void SpeechManager::Stop() {
    for (uint32_t i = 0; i < 2; ++i) {
        GetEngine()->m_subtitleManager->ClearCompletionCallback(&m_channels[i]);
        m_channels[i].StopOrCancel();
    }
    m_isStopped = 1;
}

// FUNCTION: DRIVER 0x0072F420
void SpeechManager::Update() {
    bool anyPlaying = false;
    for (int32_t i = 0; i < 2; ++i) {
        SpeechChannel &ch = m_channels[i];
        if (ch.m_cbPending != 0) {
            ch.m_luaCb.InvokeAndClear();
            ch.m_cbPending = 0;
        }
        if (ch.m_subtitlePending != 0) {
            if (m_subtitleMarkerCb != 0) {
                m_subtitleMarkerCb(ch.m_subtitleFlag, ch.m_subtitleId, ch.m_subtitleDuration, m_subtitleMarkerUserData);
            }
            ch.m_subtitlePending = 0;
        }
        if (ch.m_state == 2) {
            PostChannelEvent(&ch);
        }
        if (ch.m_playingId != 0) {
            anyPlaying = true;
        }
    }
    if (!anyPlaying) {
        AudioManager *audioMgr = GetEngine()->m_audioManager;
        audioMgr->m_pipSpeechFlags[0] = 0;
        audioMgr->UpdatePipSpeechRtpc();
    }
    GetEngine()->m_subtitleManager->Update();
}

// FUNCTION: DRIVER 0x0072F520
int32_t SpeechManager::Play(const char *eventName, int32_t a, int32_t b, int32_t c) {
    return PlayByEventId(AK::SoundEngine::GetIDFromString(eventName), a, b, c);
}

// =========================================================================
// 3. VoiceAudioStream
// =========================================================================

// FUNCTION: DRIVER 0x0072F5E0
void VoiceAudioStream::Initialize() {
    g_VoiceAudioStream = this;
    m_gameObjId = 0xFFFFFFF9u;
    AK::SoundEngine::RegisterGameObj(0xFFFFFFF9u, "VOIP");
    memset(m_pcmRingBuffer, 0, sizeof(m_pcmRingBuffer));
    m_writeIndex = 0;
    m_readIndex = 0;
    m_availableWriteSamples = 0x6000;
    m_playingId = 0;
    m_initialized = 1;
}

// FUNCTION: DRIVER 0x0072F640
void VoiceAudioStream::Shutdown() {
    AudioVoiceStream_SetCallbacks(0, 0, 0);
    AK::SoundEngine::UnregisterGameObj(m_gameObjId);
    g_VoiceAudioStream = 0;
    m_initialized = 0;
}

// FUNCTION: DRIVER 0x0072F670
void VoiceAudioStream::Stop() {
    if (m_playingId != 0) {
        AudioVoiceStream_SetCallbacks(0, 0, 0);
        AK::SoundEngine::PostEvent(0x556AD162u, m_gameObjId, 0, 0, 0, 0, 0);
        m_playingId = 0;
    }
}

// FUNCTION: DRIVER 0x0072F770
void VoiceAudioStream::Start() {
    if (m_playingId == 0) {
        m_writeIndex = 0;
        m_readIndex = 0;
        m_availableWriteSamples = 0x6000;
        AudioVoiceStream_SetCallbacks(
            reinterpret_cast<void *>(&VoiceAudioStream_WwiseExecuteCallback),
            reinterpret_cast<void *>(&VoiceAudioStream_WwiseFormatCallback),
            0);
        m_playingId = AK::SoundEngine::PostEvent(0xF2FC21CCu, m_gameObjId, 0, 0, 0, 0, 0);
    }
}

// =========================================================================
// 4. ParticleSoundEmitter / ParticleSoundManager & STL Sort Helpers
// =========================================================================

// FUNCTION: DRIVER 0x0072F850
void ParticleSoundEmitter::StopPlayback() {
    if (m_wwiseEmitter != 0) {
        if (m_playingId != 0) {
            m_wwiseEmitter->StopPlayingID(m_playingId);
            m_playingId = 0;
        }
        m_state = 2;
    }
}

// FUNCTION: DRIVER 0x0072F890
void ParticleSoundManager::UpdateEmitterPosition(uint32_t handle, const Vec4Union *pos) {
    for (ParticleSoundEmitter *it = m_emitters.Begin(); it < m_emitters.End(); ++it) {
        if (it->m_particleHandle == handle) {
            it->m_worldPos = *pos;
            return;
        }
    }
}

// FUNCTION: DRIVER 0x0072F8E0
void ParticleSoundEmitter::Initialize(uint32_t handle) {
    m_particleHandle = handle;
    if (handle != 0) {
        m_wwiseEmitter = GetAudioManagerRef()->CreateEmitter("particleSystem").m_ptr;
        m_worldPos.value = GetParticleSystemManagerRef()->GetSystemDesc(m_particleHandle).position;
    }
    m_playingId = 0;
}

// FUNCTION: DRIVER 0x0072F980
void ParticleSoundEmitter::Release() {
    m_particleHandle = 0;
    _ReadWriteBarrier();
    if (m_wwiseEmitter != 0) {
        GetEngine()->m_audioManager->ReleaseEmitter(&m_wwiseEmitter);
        m_wwiseEmitter = 0;
    }
}

// FUNCTION: DRIVER 0x0072FAD0
void ParticleSoundEmitter::Start() {
    if (m_wwiseEmitter != 0 && m_particleHandle != 0) {
        ParticleSystemManager *psm = GetEngine()->m_particleSystemManager;
        if (psm->IsSystemActive(m_particleHandle)) {
            AkUniqueID eventId = psm->GetSystemDesc(m_particleHandle).start_sound_event_id;
            if (eventId != 0) {
                Vec4f front;
                Vec4f vel;
                Vec4_InitUnitX(&front);
                Vec4_MakeZero(&vel);
                m_wwiseEmitter->SetTransform(&m_worldPos.value, &front, &vel, 0xFFFFFFFFu);
                m_playingId = m_wwiseEmitter->PostEventSimple(eventId);
                m_state = (m_playingId != 0) ? 1 : 4;
            }
        }
    }
}

// FUNCTION: DRIVER 0x0072FB80
void ParticleSoundEmitter::Stop() {
    if (m_wwiseEmitter != 0 && m_particleHandle != 0) {
        ParticleSystemManager *psm = GetEngine()->m_particleSystemManager;
        if (!psm->IsSystemActive(m_particleHandle)) {
            m_particleHandle = 0;
            _ReadWriteBarrier();
            if (m_wwiseEmitter != 0 && m_playingId != 0) {
                m_wwiseEmitter->StopPlayingID(m_playingId);
                m_playingId = 0;
                m_state = 4;
                return;
            }
        } else {
            AkUniqueID stopId = psm->GetSystemDesc(m_particleHandle).stop_sound_event_id;
            if (stopId != 0) {
                AkPlayingID id = m_wwiseEmitter->PostEvent(
                    stopId,
                    &ParticleSoundEmitter_StopCallback,
                    this,
                    5);
                m_state = (id != 0) ? 3 : 4;
                return;
            }
            if (m_playingId != 0) {
                m_wwiseEmitter->StopPlayingID(m_playingId);
            }
        }
        m_state = 4;
    }
}

// FUNCTION: DRIVER 0x0072FC90
void ParticleSoundManager::RegisterParticle(ParticleHandle handle) {
    ParticleSystemManager *psm = GetEngine()->m_particleSystemManager;
    if (psm->IsSystemActiveHandle(handle)) {
        if (psm->GetSystemDesc(handle.m_id).start_sound_event_id != 0) {
            for (ParticleSoundEmitter *it = m_emitters.Begin(); it != m_emitters.End(); ++it) {
                if (handle.m_id == it->m_particleHandle) {
                    return;
                }
            }
            if (m_emitters.m_count < 16) {
                m_emitters.PushBack(ParticleSoundEmitter());
                m_emitters.Back().Initialize(handle.m_id);
            }
        }
    }
}

// 0x0072FD90 (ParticleSoundManager::UnregisterParticle) moved to wip.cpp (100.00% fuzzy, 85/85B, 6B eax<->ecx swap)

// FUNCTION: DRIVER 0x00730150
void __cdecl StdSort_ParticleSound_Med3(
    ParticleSoundIter first,
    ParticleSoundIter mid,
    ParticleSoundIter last,
    ParticleSoundDistanceLess pred)
{
    if (pred(*mid, *first)) {
        std::iter_swap(mid, first);
    }
    if (pred(*last, *mid)) {
        std::iter_swap(last, mid);
    }
    if (pred(*mid, *first)) {
        std::iter_swap(mid, first);
    }
}

// FUNCTION: DRIVER 0x00730240
void __cdecl StdSort_ParticleSound_PushHeap(
    ParticleSoundIter first,
    ptrdiff_t hole,
    ptrdiff_t top,
    ParticleSoundEmitter val,
    ParticleSoundDistanceLess pred)
{
    for (ptrdiff_t idx = (hole - 1) / 2;
         top < hole && pred(first.m_ptr[idx], val);
         idx = (hole - 1) / 2)
    {
        first.m_ptr[hole] = first.m_ptr[idx];
        hole = idx;
    }
    first.m_ptr[hole] = val;
}

// FUNCTION: DRIVER 0x007302C0
ParticleSoundIter __cdecl StdPartition_ParticleSound(
    ParticleSoundIter first,
    ParticleSoundIter last,
    ParticleSoundPredFn pred)
{
    for (; ; ++first) {
        for (; first != last && pred(*first); ++first)
            ;
        if (first == last) {
            break;
        }
        for (; first != --last && !pred(*last); )
            ;
        if (first == last) {
            break;
        }
        std::iter_swap(first, last);
    }
    return first;
}

// FUNCTION: DRIVER 0x00730480 SIZE 0xD5
template <>
void __cdecl std::_Adjust_heap(
    ParticleSoundIter first,
    ptrdiff_t hole,
    ptrdiff_t bottom,
    ParticleSoundEmitter val,
    ParticleSoundDistanceLess pred)
{
    ptrdiff_t top = hole;
    ptrdiff_t idx = 2 * hole + 2;
    for (; idx < bottom; idx = 2 * idx + 2) {
        if (pred(*(first + idx), *(first + (idx - 1)))) {
            --idx;
        }
        *(first + hole) = *(first + idx);
        hole = idx;
    }
    if (idx == bottom) {
        *(first + hole) = *(first + (bottom - 1));
        hole = bottom - 1;
    }
    StdSort_ParticleSound_PushHeap(first, hole, top, val, pred);
}

// FUNCTION: DRIVER 0x007308F0
void __cdecl StdSort_ParticleSound_MakeHeap(
    ParticleSoundIter first,
    ParticleSoundIter last,
    ParticleSoundDistanceLess pred)
{
    ptrdiff_t bottom = last - first;
    for (ptrdiff_t hole = bottom / 2; 0 < hole; ) {
        --hole;
        std::_Adjust_heap(first, hole, bottom, *(first + hole), pred);
    }
}

// FUNCTION: DRIVER 0x00730970 SIZE 0xED
void __cdecl StdSort_ParticleSound_InsertionSort(
    ParticleSoundIter first,
    ParticleSoundIter last,
    ParticleSoundDistanceLess pred)
{
    if (first != last) {
        for (ParticleSoundIter next = first; ++next != last; ) {
            ParticleSoundIter next1 = next;
            ParticleSoundEmitter val = *next;
            if (pred(val, *first)) {
                StdCopyBackward_ParticleSound_Ext(
                    first, next, ++next1,
                    std::forward_iterator_tag(),
                    std::_Nonscalar_ptr_iterator_tag(),
                    std::_Range_checked_iterator_tag());
                *first = val;
            } else {
                for (ParticleSoundIter first1 = next1; pred(val, *--first1); next1 = first1) {
                    *next1 = *first1;
                }
                *next1 = val;
            }
        }
    }
}

// FUNCTION: DRIVER 0x00730A70
void __cdecl StdSort_ParticleSound_SortHeap(
    ParticleSoundIter first,
    ParticleSoundIter last,
    ParticleSoundDistanceLess pred)
{
    for (; 1 < last - first; --last) {
        std::pop_heap(first, last, pred);
    }
}

// =========================================================================
// 5. CommentaryCharacterBank
// =========================================================================

// FUNCTION: DRIVER 0x00730D20
CommentaryEvent *CommentaryCharacterBank::FindEventByName(const char *name) {
    for (int32_t i = 0; i < m_eventCount; ++i) {
        if (strcmp(m_events[i].GetName(), name) == 0) {
            return &m_events[i];
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00730D90
CommentaryEvent *CommentaryCharacterBank::GetEnabledEvent(int32_t index) {
    if (index < m_eventCount && m_events[index].GetEffectivePriority()) {
        return &m_events[index];
    }
    return 0;
}

// FUNCTION: DRIVER 0x00730DC0
CommentaryEvent *CommentaryCharacterBank::AllocEventSlot() {
    CommentaryEvent *slot = 0;
    if (m_eventCount < 210) {
        slot = &m_events[m_eventCount++];
    }
    return slot;
}

// FUNCTION: DRIVER 0x00730DE0
void CommentaryCharacterBank::ResetEvents() {
    for (int32_t i = 0; i < m_eventCount; ++i) {
        m_events[i].Reset();
    }
    m_eventCount = 0;
}

// FUNCTION: DRIVER 0x00730E20
CommentaryCharacterBank::CommentaryCharacterBank()
    : m_bankId(-1)
    , m_field38C(-1)
    , m_field390(0)
    , m_eventCount(0)
    , m_field398(-1) {
    memset(m_bankName, 0, sizeof(m_bankName));
    ResetEvents();
}

// FUNCTION: DRIVER 0x00730E90
void CommentaryCharacterBank::Clear() {
    ResetEvents();
    memset(m_bankName, 0, sizeof(m_bankName));
    m_bankId = -1;
    m_field38C = -1;
    m_field390 = 0;
    m_field398 = -1;
}

// FUNCTION: DRIVER 0x00845EE0
ParticleSoundIter __cdecl StdCopyBackward_ParticleSound_Ext(
    ParticleSoundIter first,
    ParticleSoundIter last,
    ParticleSoundIter dest,
    std::forward_iterator_tag,
    std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag) {
    while (first != last) {
        *--dest = *--last;
    }
    return dest;
}

// FUNCTION: DRIVER 0x0041CCD0
void __cdecl Vec4_InitUnitX(Vec4f *out) {
    Vec4f tmp;
    tmp.x = 1.0f;
    tmp.y = 0.0f;
    tmp.z = 0.0f;
    tmp.w = 0.0f;
    *out = tmp;
}

// PC 1.04 zero-filled storage.
VoiceAudioStream *g_VoiceAudioStream = 0; // 0x0124A7DC

// FUNCTION: DRIVER 0x0072F820 SIZE 0x1C
void __cdecl ParticleSoundEmitter_StopCallback(int32_t callbackType, void *callbackInfo, void *cookie) {
    if (callbackType == 1 && static_cast<const AudioEmitterCallbackPayload *>(callbackInfo)->type == 1) {
        static_cast<ParticleSoundEmitter *>(cookie)->m_state = 4;
    }
}
