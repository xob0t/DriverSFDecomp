#include "audio/CommentaryManagerCore.h"

// =========================================================================
// 1. CommentaryCharacterBank_Dtor
// =========================================================================

// FUNCTION: DRIVER 0x00730ED0
CommentaryCharacterBank::~CommentaryCharacterBank() {
    ResetEvents();
    memset(m_bankName, 0, sizeof(m_bankName));
    m_bankId = -1;
    m_field38C = -1;
    m_field390 = 0;
    m_field398 = -1;
}

// =========================================================================
// 2. CommentaryEvent (16 functions)
// =========================================================================

// FUNCTION: DRIVER 0x00730F30
CommentaryEvent::CommentaryEvent() {
    m_data = 0;
}

// FUNCTION: DRIVER 0x00730F70
int32_t CommentaryEvent::GetField89() const {
    return m_data->m_field89;
}

// FUNCTION: DRIVER 0x00730F90
void CommentaryEvent::Reset() {
    m_data = 0;
}

// FUNCTION: DRIVER 0x00730FA0
uint32_t CommentaryEvent::GetFallbackLine(int32_t index, uint32_t *outSubtitleId) const {
    if (outSubtitleId != 0) {
        *outSubtitleId = 0;
    }
    if (index >= 0 && static_cast<uint32_t>(index) < 2u) {
        return m_data->m_fallbackWwiseIds[index];
    }
    return 0;
}

// FUNCTION: DRIVER 0x007310A0
void CommentaryEvent::SetCurrentPriority(uint8_t priority) {
    m_data->m_currentPriority = priority;
}

// FUNCTION: DRIVER 0x007310E0
bool CommentaryEvent::IsInterruptible() const {
    return m_data->m_interruptible != 0;
}

// FUNCTION: DRIVER 0x00731110
void CommentaryEvent::AdvanceVariation(bool8_t allowLoop, int32_t forcedIndex) {
    if (m_data->m_basePriority != 1) {
        if (forcedIndex >= 0) {
            m_data->m_lastVariationIdx = static_cast<uint8_t>(forcedIndex);
            m_data->m_currentVariationIdx = static_cast<uint8_t>(forcedIndex);
        } else {
            m_data->m_lastVariationIdx = m_data->m_currentVariationIdx;
            m_data->m_currentVariationIdx = static_cast<uint8_t>(m_data->m_currentVariationIdx + 1);
        }
        if (m_data->m_currentVariationIdx == 3) {
            m_data->m_exhausted = 1;
        }
        if (allowLoop && m_data->m_currentVariationIdx == 3 && m_data->HasLoopFlag()) {
            m_data->m_currentVariationIdx = 0;
        }
    }
}

// FUNCTION: DRIVER 0x007311A0
bool CommentaryEvent::HasPlayed() const {
    return m_data->m_playCount > 0;
}

// FUNCTION: DRIVER 0x007311B0
void CommentaryEvent::IncrementPlayCount() {
    ++m_data->m_playCount;
}

// FUNCTION: DRIVER 0x007311C0
void CommentaryEvent::ResetPlayProgress() {
    m_data->m_playCount = 0;
    m_data->m_currentVariationIdx = 0;
}

// FUNCTION: DRIVER 0x007311F0
void CommentaryEvent::SetSpeakerRole(uint8_t role) {
    m_data->m_speakerRole = role;
}

// FUNCTION: DRIVER 0x00731210
bool CommentaryEvent::IsExhausted() const {
    return m_data->m_exhausted != 0;
}

// FUNCTION: DRIVER 0x00731220
void CommentaryEvent::ClearExhausted() {
    m_data->m_exhausted = 0;
}

// FUNCTION: DRIVER 0x00731230
void CommentaryEvent::DisableLoopFlag() {
    if (m_data->m_loop) {
        m_data->m_loop = 0;
    }
}

// FUNCTION: DRIVER 0x00731260
void CommentaryEvent::ResetRuntimeState() {
    m_data->m_currentPriority = m_data->m_basePriority;
    m_data->m_field8B = 0xFF;
    m_data->m_playCount = 0;
    m_data->m_currentVariationIdx = 0;
    m_data->m_lastVariationIdx = 0;
    m_data->m_exhausted = 0;
}

// FUNCTION: DRIVER 0x007312C0
void CommentaryEvent::BindData(CommentaryEventData *data) {
    m_data = data;
    m_data->m_currentPriority = m_data->m_basePriority;
    m_data->m_field8B = 0xFF;
    m_data->m_playCount = 0;
    m_data->m_currentVariationIdx = 0;
    m_data->m_lastVariationIdx = 0;
    m_data->m_exhausted = 0;
    if (m_data->m_loop) {
        uint8_t r = static_cast<uint8_t>(FastRand_NextFloat01() * 100.0f);
        uint32_t rem = r % static_cast<size_t>(3);
        m_data->m_currentVariationIdx = static_cast<uint8_t>(rem);
    }
}

// =========================================================================
// 3. CommentaryBankPool<20> & CommentaryBankPool<60> (16 functions)
// =========================================================================

// FUNCTION: DRIVER 0x00731370 SIZE 44
template <>
void CommentaryBankPool<20>::ResetAllBanks() {
    for (int32_t i = 0; i < 20; ++i)
        m_banks[i].Clear();
    m_count = 0;
}

// FUNCTION: DRIVER 0x00731470 SIZE 27
template <>
CommentaryCharacterBank *CommentaryBankPool<20>::GetBank(int32_t index) {
    return index < 20 ? &m_banks[index] : 0;
}

// FUNCTION: DRIVER 0x00731490 SIZE 57
template <>
void CommentaryBankPool<20>::ReleaseByCharacterId(int32_t characterId) {
    for (int32_t i = 0; i < 20; ++i) {
        if (m_banks[i].m_bankId == characterId) {
            m_banks[i].Clear();
            --m_count;
        }
    }
}

// FUNCTION: DRIVER 0x007314D0 SIZE 44
template <>
void CommentaryBankPool<60>::ResetAllBanks() {
    for (int32_t i = 0; i < 60; ++i)
        m_banks[i].Clear();
    m_count = 0;
}

// FUNCTION: DRIVER 0x007315D0 SIZE 27
template <>
CommentaryCharacterBank *CommentaryBankPool<60>::GetBank(int32_t index) {
    return index < 60 ? &m_banks[index] : 0;
}

// FUNCTION: DRIVER 0x007315F0 SIZE 57
template <>
void CommentaryBankPool<60>::ReleaseByCharacterId(int32_t characterId) {
    for (int32_t i = 0; i < 60; ++i) {
        if (m_banks[i].m_bankId == characterId) {
            m_banks[i].Clear();
            --m_count;
        }
    }
}

// FUNCTION: DRIVER 0x00731630 SIZE 0x52
template <>
__declspec(noinline) CommentaryBankPool<20>::CommentaryBankPool() {
    m_count = 0;
    for (int i = 0; i < 20; ++i)
        m_banks[i].Clear();
    m_count = 0;
}

// FUNCTION: DRIVER 0x007316F0 SIZE 0x52
template <>
__declspec(noinline) CommentaryBankPool<60>::CommentaryBankPool() {
    m_count = 0;
    for (int i = 0; i < 60; ++i)
        m_banks[i].Clear();
    m_count = 0;
}

// FUNCTION: DRIVER 0x007313A0
template <>
void CommentaryBankPool<20>::ReleaseSlot(int32_t index) {
    if (m_count != 0 && index >= 0 && index < 20) {
        m_banks[index].Clear();
        --m_count;
    }
}

// FUNCTION: DRIVER 0x00731430
template <>
CommentaryCharacterBank *CommentaryBankPool<20>::FindById(int32_t id) {
    for (int32_t i = 0; i < 20; ++i) {
        if (m_banks[i].m_bankId == id) {
            return &m_banks[i];
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00731500
template <>
void CommentaryBankPool<60>::ReleaseSlot(int32_t index) {
    if (m_count != 0 && index >= 0 && index < 60) {
        m_banks[index].Clear();
        --m_count;
    }
}

// FUNCTION: DRIVER 0x00731590
template <>
CommentaryCharacterBank *CommentaryBankPool<60>::FindById(int32_t id) {
    for (int32_t i = 0; i < 60; ++i) {
        if (m_banks[i].m_bankId == id) {
            return &m_banks[i];
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00731690 SIZE 0x5C
template <>
CommentaryBankPool<20>::~CommentaryBankPool() {
    for (int32_t i = 0; i < 20; ++i) {
        m_banks[i].Clear();
    }
    m_count = 0;
}

// FUNCTION: DRIVER 0x00731750 SIZE 0x5C
template <>
CommentaryBankPool<60>::~CommentaryBankPool() {
    for (int32_t i = 0; i < 60; ++i) {
        m_banks[i].Clear();
    }
    m_count = 0;
}

// FUNCTION: DRIVER 0x007317B0
template <>
void *CommentaryBankPool<20>::ScalarDeletingDtor(uint8_t flags) {
    this->CommentaryBankPool<20>::~CommentaryBankPool();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007317D0
template <>
void *CommentaryBankPool<60>::ScalarDeletingDtor(uint8_t flags) {
    this->CommentaryBankPool<60>::~CommentaryBankPool();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// =========================================================================
// 4. CommentaryEventHistory3 (3 functions)
// =========================================================================

// FUNCTION: DRIVER 0x007317F0
void CommentaryEventHistory3::PushShortAmbient(CommentaryEventExtern *ev) {
    if (ev != 0 && strcmp(ev->GetName(), "ZAP") != 0 && strlen(ev->GetName()) <= 5) {
        m_events[2] = m_events[1];
        m_events[1] = m_events[0];
        m_events[0] = ev;
        m_timer = 0.0f;
    }
}

// FUNCTION: DRIVER 0x00731870
bool CommentaryEventHistory3::Contains(const char *name) const {
    for (int32_t i = 0; i < 3; ++i) {
        if (m_events[i] != 0 && strcmp(m_events[i]->GetName(), name) == 0) {
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x007318E0
void CommentaryEventHistory3::PushFelonyEvent(CommentaryEventExtern *ev) {
    if (ev != 0 && strstr(ev->GetName(), "Fel") != 0) {
        if (_stricmp(ev->GetName(), "FelDstry") == 0 ||
            _stricmp(ev->GetName(), "FelJoin") == 0 ||
            _stricmp(ev->GetName(), "FelLost") == 0 ||
            _stricmp(ev->GetName(), "FelErng") == 0) {
            m_events[2] = m_events[1];
            m_events[1] = m_events[0];
            m_events[0] = ev;
            m_timer = 0.0f;
        }
    }
}

// =========================================================================
// 5. CommentaryManager (15 functions)
// =========================================================================

// FUNCTION: DRIVER 0x00731AD0
void CommentaryManager::FlushEvents() {
    m_queueHead = 0;
    m_queueTail = 0;
    m_queueCount = 0;
    m_eventHistory[0] = 0;
    m_eventHistory[1] = 0;
    m_eventHistory[2] = 0;
    m_activeLuaCallback.m_ref = -1;
    for (int32_t i = 0; i < 11; ++i) {
        m_eventQueue[i].m_timestamp = -1.0f;
        m_eventQueue[i].m_name[0] = '\0';
        m_eventQueue[i].m_event = 0;
        m_eventQueue[i].m_flag48 = 0;
        m_eventQueue[i].m_luaCbRef = -1;
    }
}

// FUNCTION: DRIVER 0x00731B30
void CommentaryManager::ExpireNonCriticalQueueEntries() {
    for (int32_t i = 0; i < 11; ++i) {
        if (m_eventQueue[i].m_event != 0 &&
            !m_eventQueue[i].m_event->HasStickyQueueFlag() &&
            (m_eventQueue[i].m_event->GetEffectivePriority() != 1 || m_eventQueue[i].m_flag48 != 0)) {
            m_eventQueue[i].m_timestamp = -1.0f;
        }
    }
}

// NOTE: 0x00731D60 (Commentary_StartMission, 197 B) is in wip.cpp
// (197/197 B, identical instructions, 3-way {ebx,ebp,edi} register permutation).

// FUNCTION: DRIVER 0x00731E90
void CommentaryManager::ClearActiveCandidates() {
    for (int32_t i = 0; i < 250; ++i) {
        m_activeEventCandidates[i] = 0;
    }
}

// FUNCTION: DRIVER 0x00731EB0
CommentaryEventExtern *CommentaryManager::FindActiveEvent(const char *name, bool8_t requireCurrentLine) {
    CommentaryEventExtern *fallback = 0;
    for (int32_t i = 0; i < 250; ++i) {
        if (m_activeEventCandidates[i] != 0 &&
            m_activeEventCandidates[i]->GetName() != 0 &&
            _stricmp(m_activeEventCandidates[i]->GetName(), name) == 0) {
            if (!requireCurrentLine || m_activeEventCandidates[i]->GetCurrentLine(0) != 0) {
                return m_activeEventCandidates[i];
            }
            if (fallback != 0) {
                if (fallback->GetField8A() > 0) {
                    return fallback;
                }
                return m_activeEventCandidates[i];
            }
            fallback = m_activeEventCandidates[i];
        }
    }
    return fallback;
}

// FUNCTION: DRIVER 0x00732240
void CommentaryManager::DisableCommentary(bool8_t disable, bool8_t flush) {
    if (m_disableFlags.m_disabledTrigger != disable) {
        if (disable) {
            if (flush) {
                FlushEvents();
                m_disableFlags.m_disabledTrigger = disable;
                return;
            }
            PruneEventQueue();
        }
        m_disableFlags.m_disabledTrigger = disable;
    }
}

// FUNCTION: DRIVER 0x00732290
void CommentaryManager::SelectGenericBankByName(const char *name) {
    CommentaryCharacterBank *found = 0;
    int32_t i = 0;
    while (found == 0) {
        CommentaryCharacterBank *bank = m_genericEventBanks.GetBank(i++);
        if (bank == 0) {
            break;
        }
        if (_stricmp(name, bank->m_bankName) == 0) {
            found = bank;
        }
    }
    if (found != 0) {
        Str_CopySafe(m_currentCharacterName, sizeof(m_currentCharacterName), found->m_bankName);
        ClearActiveCandidates();
        int32_t outIdx = 0;
        for (int32_t j = 0; j < found->m_eventCount; ++j) {
            CommentaryEventExtern *ev = found->GetEnabledEvent(j);
            if (ev != 0) {
                m_activeEventCandidates[outIdx++] = ev;
            }
        }
    }
}

// FUNCTION: DRIVER 0x00732340
void CommentaryManager::SetTannerInMission(bool8_t value) {
    m_tannerInMission = value;
}

// FUNCTION: DRIVER 0x00732350
void CommentaryManager::OverrideZapTransition(bool8_t value) {
    m_overrideZapTransition = value;
}

// FUNCTION: DRIVER 0x00732360
void CommentaryManager::NotifySurfaceEvent() {
    m_surfaceEvent = 1;
}

// FUNCTION: DRIVER 0x007323B0
void CommentaryManager::ClearPlayerVehicle() {
    m_playerVehicle.Clear();
}

// FUNCTION: DRIVER 0x007323C0
void CommentaryManager::TryFlushDeferredEvent() {
    if (m_ambientCooldownTimer > 5.0f && m_deferredSlot.m_flag48 == 0) {
        if (m_queueCount >= 10) {
            PruneEventQueue();
        }
        m_eventQueue[m_queueTail].m_timestamp = m_deferredSlot.m_timestamp;
        Str_CopySafe(m_eventQueue[m_queueTail].m_name, 0x20, m_deferredSlot.m_name);
        m_eventQueue[m_queueTail].m_event = m_deferredSlot.m_event;
        m_eventQueue[m_queueTail].m_flag48 = 0;
        m_eventQueue[m_queueTail].m_luaCbRef = m_deferredSlot.m_luaCbRef;
        m_eventQueue[m_queueTail].m_luaCbArg = m_deferredSlot.m_luaCbArg;
        ++m_queueTail;
        ++m_queueCount;
        m_ambientCooldownTimer = 0.0f;
    }
}

// FUNCTION: DRIVER 0x007324A0
CommentaryManager::~CommentaryManager() {
    m_playerVehicle.m_ptr = 0;
    *reinterpret_cast<uint32_t volatile *>(&m_playerVehicle.m_slot) = 0;
}

// FUNCTION: DRIVER 0x00732520 SIZE 0x379
CommentaryManager::CommentaryManager()
    : m_field1C3B4(0.0f)
    , m_ambientCooldownTimer(0.0f)
    , m_currentTimestamp(0.0f)
    , m_queueCount(0)
    , m_tannerInMission(0)
    , m_overrideZapTransition(0)
    , m_blockAi(0) {
    for (int32_t i = 0; i < 11; ++i) {
        m_eventQueue[i].m_event = 0;
        m_eventQueue[i].m_luaCbRef = -1;
    }
    FlushEvents();
    m_eventHistory[0] = 0;
    m_eventHistory[1] = 0;
    m_eventHistory[2] = 0;
    m_activeLuaCallback.m_ref = -1;
    m_offroadWheelCount = 0;
    m_field1C264 = 0.0f;
    m_field1C268 = 0.0f;
    m_timeInCurrentVehicle = 0.0f;
    m_vehicleEnterCommentaryTimer = 0.0f;
    m_stationaryTimer = 0.0f;
    m_field1C278 = 0.0f;
    m_field1C27C = 0.0f;
    m_timeSinceLastCollision = 0.0f;
    m_sustainedActionTimer = 0.0f;
    m_field1C288 = 0.0f;
    m_airborneWheelCount = 0;
    m_isAirborneJump = 0;
    m_jumpTriggered = 0;
    m_highDamageTriggered = 0;
    m_pendingLanding = 0;
    m_surfaceEvent = 0;
    m_field1C3CC = -1;
    m_pendingLoadRequests.Clear();
    memset(m_currentCharacterName, 0, sizeof(m_currentCharacterName));
    m_currentMissionId = 0;
    m_currentPotId = 0;
    m_charMatchedEventCount = 0;
    char *failedPtr = m_failedTriggerHistory[0];
    memset(failedPtr, 0, 64);
    memset(failedPtr + 0x40, 0, 64);
    memset(failedPtr + 0x80, 0, 64);
    memset(failedPtr + 0xC0, 0, 64);
    memset(failedPtr + 0x100, 0, 64);
    m_showDebugText = 0;
    m_disablePips = 0;
    for (int32_t i = 0; i < 3; ++i) {
        m_shortNameHistory.m_events[i] = 0;
    }
    for (int32_t i = 0; i < 3; ++i) {
        m_felonyEventHistory.m_events[i] = 0;
    }
    m_disableFlags.m_disabledTrigger = 0;
    m_playerVehicleOverridden = 0;
    m_liabDebugMode = -1;
    m_liabAutoCycleState.m_bankIdx = 0;
    m_liabAutoCycleState.m_eventIdx = 0;
    m_liabAutoCycleState.m_lastSpeechId = 0;
    for (int32_t i = 0; i < 20; ++i) {
        m_liabAutoCycleState.m_seenIds[i] = 0;
    }
    m_liabAutoCycleState.m_seenCount = 0;
    m_liabAutoCycleState.m_waitTimer = 0.0f;
    memset(m_liabDebugState.m_characterName, 0, sizeof(m_liabDebugState.m_characterName));
    m_liabDebugState.m_enabled = 0;
    LargeInteger perfCount;
    QueryPerformanceCounter(&perfCount.Ticks);
    m_rng.Seed(perfCount.LowPart);
    m_pendingCollision.m_eventType = 0;
    m_pendingCollision.m_delayFrames = 0;
    m_deferredSlot.m_luaCbRef = -1;
    m_field828 = 0;
    m_deferredSlot.m_flag48 = 1;
}

// FUNCTION: DRIVER 0x007328A0
bool CommentaryManager::Available(bool8_t ignoreFollowUp) {
    PIPManager *pip = GetCommentaryEngine()->m_pipManager;
    if ((pip != 0 && pip->IsActive()) ||
        (GetCommentaryEngine()->m_moviePlayer != 0 &&
         (GetCommentaryEngine()->m_moviePlayer->m_pendingPlay != 0 ||
          GetCommentaryEngine()->m_moviePlayer->m_isPlaying != 0) &&
         (GetCommentaryEngine()->m_moviePlayer->m_playParam & 1) == 0)) {
        return false;
    }
    if (GetCommentaryEngine()->m_speechManager != 0 &&
        GetCommentaryEngine()->m_speechManager->IsPlaying()) {
        return false;
    }
    if (!ignoreFollowUp && m_eventHistory[0] != 0 &&
        strlen(m_eventHistory[0]->GetFollowUpEventName()) != 0) {
        return false;
    }
    return true;
}

// FUNCTION: DRIVER 0x00734100
void CommentaryManager::SetLIABDebugCharacter(const char *charName, bool8_t enable) {
    m_liabDebugState.m_enabled = enable;
    if (enable) {
        Str_CopySafe(m_liabDebugState.m_characterName, sizeof(m_liabDebugState.m_characterName), charName);
    }
    ForceEventChange();
}

// FUNCTION: DRIVER 0x00734140
void CommentaryManager::Init() {
    m_field1C3B4 = 3.0f;
    for (int32_t i = 0; i < 3; ++i) {
        m_shortNameHistory.m_events[i] = 0;
    }
    for (int32_t i = 0; i < 3; ++i) {
        m_felonyEventHistory.m_events[i] = 0;
    }
    ForceEventChange();
    m_pendingCollision.m_eventType = 0;
    m_pendingCollision.m_delayFrames = 0;
}

// FUNCTION: DRIVER 0x007319B0 SIZE 0x112
void CommentaryManager::PruneEventQueue() {
    m_queueHead = 0;
    m_queueTail = 0;
    m_queueCount = 0;
    for (int i = 0; i < 11; ++i) {
        CommentaryQueueEntry &entry = m_eventQueue[i];
        if (entry.m_event && ((entry.m_event->HasStickyQueueFlag() && !entry.m_flag48) ||
            (entry.m_event->GetEffectivePriority() == 1 && !entry.m_flag48))) {
            if (m_queueTail != i) {
                m_eventQueue[m_queueTail++] = entry;
                ++m_queueCount;
            } else {
                ++m_queueTail;
                ++m_queueCount;
                continue;
            }
        } else if (entry.m_event && entry.m_luaCbRef != -1 && !entry.m_flag48) {
            LuaCallback_InvokeInt(g_lua_State, entry.m_luaCbRef, entry.m_luaCbArg);
            LuaCallback_ReleaseRef(g_lua_State, entry.m_luaCbRef);
        }
        entry.m_timestamp = -1.0f;
        entry.m_name[0] = 0;
        entry.m_event = 0;
        entry.m_flag48 = 0;
        entry.m_luaCbRef = -1;
        entry.m_luaCbArg = 0;
    }
}
