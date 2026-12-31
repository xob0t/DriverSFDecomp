#include "cutscene/CutsceneDirectorAudio.h"

// FUNCTION: DRIVER 0x00822990 SIZE 0x38
uint32_t __cdecl CutsceneInterp_GetCurveType(uint32_t interpMode) {
    switch (interpMode) {
    case 1:
    case 3:
    case 4:
    case 5:
        return 1;
    case 2:
    case 6:
    case 7:
    case 8:
        return 2;
    default:
        return 0;
    }
}

// FUNCTION: DRIVER 0x008229D0 SIZE 0x40
uint32_t __cdecl CutsceneInterp_GetEasingType(uint32_t interpMode) {
    switch (interpMode) {
    case 3:
    case 6:
        return 1;
    case 4:
    case 7:
        return 2;
    case 5:
    case 8:
        return 3;
    default:
        return 0;
    }
}

// FUNCTION: DRIVER 0x00822D80
void __cdecl EulerYXZ_ToQuat(const Vec3f *euler, Quatf *outQuat) {
    float hx = euler->x * 0.5f;
    float hy = euler->y * 0.5f;
    float hz = euler->z * 0.5f;

    float cx = cosf(hx);
    float sx = sinf(hx);
    float cy = cosf(hy);
    float sy = sinf(hy);
    float cz = cosf(hz);
    float sz = sinf(hz);

    float cy_sx = cy * sx;
    float sy_cx = sy * cx;
    float cy_cx = cy * cx;
    float sy_sx = sy * sx;

    float qy = sy_cx * cz - cy_sx * sz;
    float qx = sy_cx * sz + cy_sx * cz;
    // Keep the component stores in X, Y, Z, W order.
    volatile Quatf &result = *outQuat;
    result.x = qx;
    result.y = qy;
    result.z = cy_cx * sz - sy_sx * cz;
    result.w = sy_sx * sz + cy_cx * cz;
}

// FUNCTION: DRIVER 0x00823230
void __cdecl Color_UnpackARGB8888ToVec4(Vec4f *outColor, uint32_t argb) {
    const float inv255 = 1.0f / 255.0f;
    *outColor = Vec4fInit(
        static_cast<float>((argb >> 16) & 0xFFu) * inv255,
        static_cast<float>((argb >> 8) & 0xFFu) * inv255,
        static_cast<float>(argb & 0xFFu) * inv255,
        static_cast<float>(argb >> 24) * inv255
    );
}

// FUNCTION: DRIVER 0x00823530
CutsceneSpanScanner::CutsceneSpanScanner()
    : m_stream(0),
      m_componentIndex(0),
      m_targetValue(0),
      m_defaultEndTime(0.0f),
      m_currentKeyIndex(0),
      m_inMatchingSpan(0),
      m_spanEndTime(0.0f),
      m_spanStartTime(0.0f) {
}

// FUNCTION: DRIVER 0x00823560
__declspec(noinline) bool CutsceneSpanScanner::AdvanceToNextTransition() {
    m_inMatchingSpan = (m_stream->GetEntry(m_currentKeyIndex)->m_values[m_componentIndex] == m_targetValue) ? 1 : 0;
    m_spanStartTime = m_stream->GetEntry(m_currentKeyIndex)->m_time;

    for (uint32_t idx = m_currentKeyIndex + 1; idx < m_stream->m_keyCount; ++idx) {
        CutsceneKeyframeEntry *entry = m_stream->GetEntry(idx);
        if ((entry->m_values[m_componentIndex] == m_targetValue) != m_inMatchingSpan) {
            m_currentKeyIndex = idx;
            m_spanEndTime = entry->m_time;
            return true;
        }
    }

    m_spanEndTime = m_defaultEndTime;
    return false;
}

// FUNCTION: DRIVER 0x00823600
void CutsceneSpanScanner::Init(CutsceneKeyframeStream *stream, uint32_t compIdx, uint32_t targetVal, float defaultEndTime) {
    m_stream = stream;
    m_componentIndex = compIdx;
    m_targetValue = targetVal;
    m_defaultEndTime = defaultEndTime;
    m_currentKeyIndex = 0;
    AdvanceToNextTransition();
}

// FUNCTION: DRIVER 0x00823630
__declspec(noinline) CutsceneChannelPtr __cdecl CutsceneChannel_CreateFromDescriptor(const CutsceneChannelDesc *desc, CutsceneKeyframeStream *stream) {
    CutsceneChannelPtr ch(0);
    switch (desc->m_kind) {
    case 1:
        ch = ClassFactory_Create<CutsceneChannelBase>(0xD7);
        break;
    case 3:
        ch = ClassFactory_Create<CutsceneChannelBase>(0xD9);
        break;
    case 4:
        ch = ClassFactory_Create<CutsceneChannelBase>(0xD8);
        break;
    default:
        ch = ClassFactory_Create<CutsceneChannelBase>(0xD6);
        break;
    }
    if (ch.m_ptr != 0) {
        ch->Init(desc, stream);
    }
    return ch;
}

// FUNCTION: DRIVER 0x00823C10 SIZE 0xCC
ZapLevel __cdecl Cutscene_ResolveEffectiveZapLevel(int32_t overrideMode, float *outHeight) {
    ZapLevel level(ZapLevel::Zero);
    switch (overrideMode) {
    case 1:
        level.AssignValidated(ZapLevel::Zero);
        break;
    case 2:
        level.AssignValidated(ZapLevel::One);
        break;
    case 3:
        level.AssignValidated(ZapLevel::Two);
        break;
    case 4:
        level.AssignValidated(ZapLevel::Three);
        break;
    case 5:
        level.AssignValidated(ZapLevel::Four);
        break;
    case 6:
        level.AssignValidated(ZapLevel::Five);
        break;
    default:
        break;
    }

    float height = static_cast<float>(level.m_value);
    if (overrideMode == 0) {
        level = Cutscene_ComputeAutoZapLevel(&height);
    }
    if (outHeight != 0) {
        *outHeight = height;
    }
    return level;
}

// FUNCTION: DRIVER 0x00823CE0
bool CutsceneDirector::IsPreloadedIndexValid(int32_t cutsceneId) const {
    int32_t idx = -1 - cutsceneId;
    return idx >= 0 && idx < static_cast<int32_t>(m_preloadedCutsceneCount);
}

// FUNCTION: DRIVER 0x00823D00
void CutsceneDirector::LoadPreloadedBin() {
    int32_t handle = FileLayer_Open("Media/CutscenesPreloaded.bin", 0);
    if (handle != -1) {
        m_preloadedBinSize = FileLayer_GetSize(handle);
        m_preloadedBinBuffer = _aligned_malloc(m_preloadedBinSize, 4);
        FileLayer_Read(handle, m_preloadedBinBuffer, m_preloadedBinSize);
        while (FileLayer_IsBusy(handle)) {
        }
        FileLayer_Close(handle);
    }
    if (m_preloadedBinBuffer != 0) {
        uint32_t *hdr = static_cast<uint32_t *>(m_preloadedBinBuffer);
        m_preloadedOffsetTable = hdr;
        m_preloadedCutsceneCount = *hdr;
        m_preloadedOffsetTable = hdr + 1;
    }
}

// FUNCTION: DRIVER 0x00823D80
void CutsceneDirector::FreePreloadedBin() {
    if (m_preloadedBinBuffer != 0) {
        _aligned_free(m_preloadedBinBuffer);
        m_preloadedBinBuffer = 0;
    }
    m_preloadedCutsceneCount = 0;
}

// FUNCTION: DRIVER 0x00823DB0
void CutsceneDirector::SetOnCompleteCallback(int32_t luaRef) {
    if (m_onCompleteLuaCbRef != -1) {
        LuaCallback_ReleaseRef(g_lua_State, m_onCompleteLuaCbRef);
    }
    m_onCompleteLuaCbRef = luaRef;
}

// FUNCTION: DRIVER 0x00823DE0
void CutsceneDirector::SetOnHoldEndCallback(int32_t luaRef) {
    if (m_onHoldEndLuaCbRef != -1) {
        LuaCallback_ReleaseRef(g_lua_State, m_onHoldEndLuaCbRef);
    }
    m_onHoldEndLuaCbRef = luaRef;
}

// FUNCTION: DRIVER 0x00823E10
void CutsceneDirector::SetOnDisposeCallback(int32_t luaRef) {
    if (m_onDisposeLuaCbRef != -1) {
        LuaCallback_ReleaseRef(g_lua_State, m_onDisposeLuaCbRef);
    }
    m_onDisposeLuaCbRef = luaRef;
}

// FUNCTION: DRIVER 0x00823EA0
bool CutsceneDirector::HideAndSaveVehicle(GameVehicleCopyHandle veh) {
    if (m_hiddenVehicleCount >= 32) {
        return false;
    }
    veh->SetControlMode(0);
    veh->SetHideFlagBit1(1);
    veh->SetCutscenePhysicsLock();
    m_hiddenVehicles[m_hiddenVehicleCount].m_vehicle = veh.m_ptr;
    m_hiddenVehicles[m_hiddenVehicleCount].m_savedControlMode = veh->m_controlMode;
    ++m_hiddenVehicleCount;
    return true;
}

// FUNCTION: DRIVER 0x00823F10
void CutsceneDirector::RemovePreloadCallback(int32_t cutsceneId) {
    CutsceneMapLink *it = m_preloadCallbackMap.Find(cutsceneId);
    if (it != m_preloadCallbackMap.End()) {
        LuaCallback_ReleaseRef(g_lua_State, static_cast<CutsceneMapEntry *>(it)->callbackRef);
        m_preloadCallbackMap.EraseNode(it);
    }
}

// FUNCTION: DRIVER 0x00823F80
void CutsceneDirector::DispatchReadyCallback() {
    if (m_readyCallbackCutsceneId != 0x7FFFFFFF) {
        CutsceneMapLink *it = m_preloadCallbackMap.Find(m_readyCallbackCutsceneId);
        if (it != m_preloadCallbackMap.End()) {
            LuaCallback_InvokeVoid(g_lua_State, static_cast<CutsceneMapEntry *>(it)->callbackRef);
            LuaCallback_ReleaseRef(g_lua_State, static_cast<CutsceneMapEntry *>(it)->callbackRef);
            m_preloadCallbackMap.EraseNode(it);
        }
        m_readyCallbackCutsceneId = 0x7FFFFFFF;
    }
}

// FUNCTION: DRIVER 0x008241D0
void CutsceneDirector::ResumeAudioAndMotion() {
    GetEngine()->m_soundAudioStateService->ResumeFromCutscene();
    GetEngine()->m_wwiseMotionManager->Enable();
}

// FUNCTION: DRIVER 0x00824560
void CutsceneDirector::RegisterPreloadCallback(int32_t cutsceneId, int32_t luaRef) {
    CutsceneMapLink *it = m_preloadCallbackMap.Find(cutsceneId);
    if (it != m_preloadCallbackMap.End()) {
        LuaCallback_ReleaseRef(g_lua_State, static_cast<CutsceneMapEntry *>(it)->callbackRef);
    }
    m_preloadCallbackMap[cutsceneId] = luaRef;
}

// FUNCTION: DRIVER 0x00824610
__declspec(noinline) void CutsceneDirector::RegisterLoadedScene(CutsceneScenePtr scene) {
    KeyedMapSceneKeySlot keySlot;

    keySlot.id = scene->m_cutsceneId;
    KeyedMap16SceneExtern *map = &m_loadedCutsceneMap;
    CutsceneMapLink *it = map->Find(keySlot.id);
    if (it != m_loadedCutsceneMap.End()) {
        ClassFactory_Delete(static_cast<CutsceneMapEntry *>(it)->scenePtr);
    }

    const int32_t id = scene->m_cutsceneId;
    keySlot.id = id;
    CutsceneScene **loaded;
    {
        // End the temporary lookup before storing the scene through the selected slot.
        KeyedMapRange<int32_t, int32_t> range = map->EqualRange(keySlot.id);
        CutsceneMapLink *pos = range.bounds.first;
        if (pos != range.bounds.second) {
            loaded = &static_cast<CutsceneMapEntry *>(pos)->scenePtr;
        } else {
            _ReadBarrier();
            range.pair.key = id;
            range.pair.value = scene.m_ptr;
            KeyedMapSceneIterPod *result = new (&keySlot.iter) KeyedMapSceneIterPod;
            loaded = &map->InsertOut(result, pos, range.pair)->node->scenePtr;
        }
    }
    *loaded = scene.m_ptr;

    if (m_requestedCutsceneId == scene->m_cutsceneId) {
        m_readyCallbackCutsceneId = m_requestedCutsceneId;
    }
}

// FUNCTION: DRIVER 0x00824710
__declspec(noinline) CutsceneScenePtr CutsceneDirector::FindLoadedScene(int32_t cutsceneId) {
    CutsceneMapLink *it = m_loadedCutsceneMap.Find(cutsceneId);
    if (it != m_loadedCutsceneMap.End()) {
        return static_cast<CutsceneMapEntry *>(it)->scenePtr;
    }
    return CutsceneScenePtr(0);
}

// FUNCTION: DRIVER 0x00824890
CutsceneScenePtr CutsceneDirector::RegisterPreloaded(int32_t cutsceneId) {
    int32_t idx = -1 - cutsceneId;
    if (idx >= 0 && idx < static_cast<int32_t>(m_preloadedCutsceneCount)) {
        CutsceneScenePtr scene = CutsceneScene_DeserializeCtsn(
            static_cast<const uint8_t *>(m_preloadedBinBuffer) + m_preloadedOffsetTable[idx],
            m_preloadedOffsetTable[idx + 1] - m_preloadedOffsetTable[idx]
        );
        RegisterLoadedScene(scene);
        return scene;
    }
    return CutsceneScenePtr(0);
}

// FUNCTION: DRIVER 0x00824900
void CutsceneDirector::DetachTowedPlayerVehicle() {
    PlayerVehicleMgr *pvm = GetEngine()->m_playerVehicleMgr;
    _ReadWriteBarrier();
    GameVehiclePtr veh = pvm->GetPlayerVehicle(0);
    if (veh.m_ptr != 0 && veh->IsBeingTowed()) {
        veh->DetachTrailer(1);
        CallLuaFunction("restorePlayerControl", ">");
    }
}

// FUNCTION: DRIVER 0x00824A70
void CutsceneDirector::RestoreHiddenVehicles() {
    for (uint32_t i = 0; i < m_hiddenVehicleCount; ++i) {
        GameVehicle *veh = m_hiddenVehicles[i].m_vehicle;
        if (veh->IsActive() &&
            veh->m_state5B8 == 2 &&
            m_hiddenVehicles[m_hiddenVehicleCount].m_savedControlMode != 2 &&
            veh->m_controlMode != 2) {
            veh->SetControlMode(m_hiddenVehicles[i].m_savedControlMode);
            veh->ClearCutscenePhysicsLock();
            if (veh->IsTowing()) {
                GameVehicle *trailer = veh->GetTowingLink()->m_trailer;
                trailer->ClearCutscenePhysicsLock();
                trailer->SetHideFlagBit1(0);
            }
        }
        veh->SetHideFlagBit1(0);
    }
    GetEngine()->m_aiManager->m_isPaused = 0;
}

// FUNCTION: DRIVER 0x00824B90
void CutsceneDirector::SetPaused(bool8_t paused) {
    if (m_isPausedForCameraScene != paused) {
        m_isPausedForCameraScene = paused;
        if (paused) {
            GetEngine()->m_cameraSceneManager->Suspend();
        } else {
            GetEngine()->m_cameraSceneManager->Resume();
        }
    }
}

// FUNCTION: DRIVER 0x00826540
bool CutsceneDirector::Dispose() {
    if (m_requestedCutsceneId != 0x7FFFFFFF) {
        int16_t entityId = static_cast<int16_t>(m_requestedCutsceneId);
        GetEngine()->m_spoolSystem->UnrequestEntityWrapper(6, entityId, 0, 2);
        UnloadScene(FindLoadedScene(m_requestedCutsceneId).m_ptr);
        m_requestedCutsceneId = 0x7FFFFFFF;
        if (m_onDisposeLuaCbRef != -1) {
            LuaCallback_InvokeVoid(g_lua_State, m_onDisposeLuaCbRef);
            LuaCallback_ReleaseRef(g_lua_State, m_onDisposeLuaCbRef);
            m_onDisposeLuaCbRef = -1;
        }
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x008265F0
__declspec(noinline) void CutsceneDirector::ClearHintedNext() {
    if (m_hintedNextCutsceneId != 0x7FFFFFFF) {
        int16_t entityId = static_cast<int16_t>(m_hintedNextCutsceneId);
        GetEngine()->m_spoolSystem->UnrequestEntityWrapper(6, entityId, 0, 2);
        UnloadScene(FindLoadedScene(m_hintedNextCutsceneId).m_ptr);
        m_hintedNextCutsceneId = 0x7FFFFFFF;
    }
}

// FUNCTION: DRIVER 0x00826660
bool CutsceneDirector::RequestCutscene(int32_t cutsceneId) {
    if (m_requestedCutsceneId == 0x7FFFFFFF) {
        if (cutsceneId != m_hintedNextCutsceneId) {
            ClearHintedNext();
        }
        m_hintedNextCutsceneId = 0x7FFFFFFF;
        int32_t key = cutsceneId;
        CutsceneMapLink *end = m_loadedCutsceneMap.End();
        if (m_loadedCutsceneMap.Find(key) != end) {
            m_requestedCutsceneId = cutsceneId;
            m_readyCallbackCutsceneId = cutsceneId;
            return true;
        }
        SpoolSystem *spool = GetEngine()->m_spoolSystem;
        if (spool->IsEntityPresent(6, static_cast<uint16_t>(cutsceneId))) {
            spool->RequestEntityChecked(6, cutsceneId, 0, 2);
            m_requestedCutsceneId = cutsceneId;
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x00826730
bool CutsceneDirector::HintNext(int32_t cutsceneId) {
    if (m_requestedCutsceneId == 0x7FFFFFFF) {
        ClearHintedNext();
        SpoolSystem *spool = GetEngine()->m_spoolSystem;
        if (spool->IsEntityPresent(6, static_cast<uint16_t>(cutsceneId))) {
            spool->RequestEntityChecked(6, cutsceneId, 0, 2);
            m_hintedNextCutsceneId = cutsceneId;
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x008267A0 SIZE 0x49
template <>
__declspec(noinline) KeyedMapRange<int32_t, int32_t> KeyedMap16<int32_t, int32_t, 64>::EqualRange(const int32_t &key) {
    CutsceneMapLink *first = sentinel.next;
    CutsceneMapLink *end = End();
    while (first != end && static_cast<CutsceneMapEntry *>(first)->key < key) {
        first = first->next;
    }
    CutsceneMapLink *second = first;
    while (second != end && !(key < static_cast<CutsceneMapEntry *>(second)->key)) {
        second = second->next;
    }
    return KeyedMapRange<int32_t, int32_t>(first, second);
}

// FUNCTION: DRIVER 0x00826850
bool CutsceneDirector::CanStartInCurrentFlowState() {
    FlowStateManager *mgr = GetEngine()->m_flowStateManager;
    if (mgr != 0) {
        FlowStateBase *state = mgr->m_currentState;
        return state != 0 &&
               state->IsActive() &&
               mgr->m_currentState->GetStateId() == 0x34;
    }
    return false;
}

// FUNCTION: DRIVER 0x008268D0
bool CutsceneMovieTrack::IsCatchupReady() {
    return m_isPlayingFlag != 0 && m_catchupSpanScanner.m_inMatchingSpan != 0;
}

// FUNCTION: DRIVER 0x008268F0
CutsceneClock::CutsceneClock()
    : m_isRunning(0),
      m_currentFrameTicks(0),
      m_targetFrameTicks(0),
      m_simStepTicks(0),
      m_targetSimTicks(0),
      m_simTicksAccum(0.0f),
      m_startSimClockTicks(0),
      m_pauseFramesRemaining(0) {
}

// FUNCTION: DRIVER 0x00826930
bool CutsceneClock::StepSimTick(CutsceneScene *scene) {
    if (m_pauseFramesRemaining != 0) {
        --m_pauseFramesRemaining;
    }
    if (m_simStepTicks == m_targetSimTicks) {
        Sim_SetSpeed(0.0f);
        return false;
    }
    ++m_simStepTicks;
    CutsceneWorldTrackPtr worldTrack = scene->FindWorldTrack();
    if (worldTrack.m_ptr != 0) {
        if (worldTrack->StepTimeCut(m_simStepTicks, &m_startSimClockTicks)) {
            scene->m_timeCutFlag = 1;
        }
    }
    scene->SyncTrafficOnTimeCut(worldTrack.m_ptr);
    return true;
}

// FUNCTION: DRIVER 0x00826AD0
void CutsceneClock::Start() {
    m_isRunning = 1;
    m_currentFrameTicks = 0;
    m_targetFrameTicks = 0;
    m_simStepTicks = 0;
    m_targetSimTicks = 0;
    m_simTicksAccum = 0.0f;
    int32_t ticks = GetEngine()->m_simClock120Hz->m_tickCount120Hz;
    m_pauseFramesRemaining = 0;
    m_startSimClockTicks = ticks;
}

// FUNCTION: DRIVER 0x008276B0
CutsceneTrackPtr __cdecl CutsceneAudioTrack_Create(uint32_t trackUid, CutsceneScenePtr scene) {
    CutsceneTrackPtr track = ClassFactory_Create<CutsceneTrackBase>(0xE6);
    if (track.m_ptr != 0) {
        track->Init(0x12, scene.m_ptr, trackUid, 0, 0);
        const CutsceneChannelDesc *desc = g_CutsceneAudioTrack_ChannelDescs;
        for (int i = 0; i < 5; ++i, ++desc) {
            CutsceneChannelPtr ch = CutsceneChannel_CreateFromDescriptor(desc, scene->AllocKeyframeStream().m_ptr);
            track->AddChannel(ch.m_ptr);
        }
    }
    return track;
}

// FUNCTION: DRIVER 0x00827740
CutsceneAudioTrack::CutsceneAudioTrack()
    : CutsceneTrackBase() {
    _WriteBarrier();
    m_audioOverrideState[0] = 0;
    m_audioOverrideState[1] = 0;
    m_audioOverrideState[2] = 0;
    m_audioOverrideState[3] = 3;
    _WriteBarrier();
    m_activeSoundList.free_count = 0;
    m_activeSoundList.active_count = 0;
    IntrusiveNode<AudioSoundPair> *end = m_activeSoundList.End();
    IntrusiveNode<AudioSoundPair> *base = &m_activeSoundList.nodes[0];
    m_activeSoundList.sentinel.next = end;
    m_activeSoundList.pool_free_head = base;
    m_activeSoundList.sentinel.prev = end;
}

// FUNCTION: DRIVER 0x00827880
void CutsceneAudioTrack::StopAllSounds() {
    IntrusiveNode<AudioSoundPair> *end = m_activeSoundList.End();
    for (IntrusiveNode<AudioSoundPair> *it = m_activeSoundList.sentinel.next; it != end; it = it->next) {
        OneShotSoundManager *ossm = GetEngine()->m_oneShotSoundManager;
        ossm->Stop(ReadVolatile(it->value.m_soundId));
    }
    m_activeSoundList.ResetEmpty();
}

// FUNCTION: DRIVER 0x008278F0
__declspec(noinline) void CutsceneAudioTrack::FlushRemainingOneShotEvents() {
    CutsceneEventChannel *ch = static_cast<CutsceneEventChannel *>(GetChannel(3).m_ptr);
    if (ch != 0) {
        CutsceneKeyframeStream *stream = ch->m_keyframeStream;
        if (stream != 0) {
            for (uint32_t idx = ch->m_nextEventIndex; idx < stream->m_keyCount; ++idx) {
                uint32_t *payload = stream->GetKeyPayload(idx);
                if (payload[0] == 2) {
                    OneShotSoundManager *ossm = GetEngine()->m_oneShotSoundManager;
                    ossm->PlayUIOrCountdownByEventId(ReadVolatile(payload[2]), 0);
                }
            }
            ch->m_nextEventIndex = stream->m_keyCount;
        }
    }
}

// FUNCTION: DRIVER 0x00827DD0
CutsceneAudioTrack::~CutsceneAudioTrack() {
    ResetAudioOverrides();
    FlushRemainingOneShotEvents();
}

// FUNCTION: DRIVER 0x00827E30
void CutsceneAudioTrack::Deactivate() {
    ResetAudioOverrides();
    FlushRemainingOneShotEvents();
    m_isActive = 0;
}

// FUNCTION: DRIVER 0x00827E50
template <>
void FixedPoolListEx<AudioSoundPair, 100>::PushBack(const AudioSoundPair &val) {
    IntrusiveNode<AudioSoundPair> *node = pool_free_head;
    if (free_count != 0) {
        IntrusiveNode<AudioSoundPair> *nextFree = node->prev;
        new (&node->value) AudioSoundPair(val);
        --free_count;
        pool_free_head = nextFree;
    } else {
        new (&node->value) AudioSoundPair(val);
        ++pool_free_head;
    }
    ++active_count;
    IntrusiveNode<AudioSoundPair> *end = reinterpret_cast<IntrusiveNode<AudioSoundPair> *>(&sentinel);
    node->prev = sentinel.prev;
    node->next = end;
    sentinel.prev->next = node;
    sentinel.prev = node;
}

// FUNCTION: DRIVER 0x00827EE0
CutsceneAudioTrack *CutsceneAudioTrack::ScalarDeletingDtor(uint32_t flags) {
    this->CutsceneAudioTrack::~CutsceneAudioTrack();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00555820
void VehicleAudioManager::RemovePriorityOverride(GameVehicleCopyHandle vehicle, bool8_t clearAll) {
    VehiclePriorityPool &pool = priority_override_pool;
    if (clearAll) {
        pool.freeCount = 0;
        pool.activeCount = 0;
        VehiclePriorityLink *end = &pool.sentinel;
        pool.freeHead = pool.nodes;
        pool.sentinel.next = end;
        end->prev = end;
        return;
    }
    VehiclePriorityLink *it = pool.sentinel.next;
    while (it != &pool.sentinel) {
        VehiclePriorityNode *node = static_cast<VehiclePriorityNode *>(it);
        if (node->vehicle == vehicle.m_ptr) {
            VehiclePriorityLink *prev = it->prev;
            VehiclePriorityLink *next = it->next;
            prev->next = next;
            next->prev = prev;
            it->prev = pool.freeHead;
            ++pool.freeCount;
            --pool.activeCount;
            pool.freeHead = node;
            return;
        }
        it = it->next;
    }
}

// FUNCTION: DRIVER 0x005557C0 SIZE 0xB
void VehicleAudioManager::SetChallengers() {
    challenger_vehicle_count = 0;
}
