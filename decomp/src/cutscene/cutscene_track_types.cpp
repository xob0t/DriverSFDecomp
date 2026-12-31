#include "cutscene/CutsceneTrackTypes.h"

// FUNCTION: DRIVER 0x00828330
CutsceneTrackPtr __cdecl CutsceneActiveCameraTrack_Create(uint32_t trackUid, CutsceneScenePtr scene) {
    CutsceneTrackPtr track = ClassFactory_Create<CutsceneTrackBase>(0xD2);
    if (track.m_ptr != 0) {
        track->Init(1, scene.m_ptr, trackUid, 0, 0);
        CutsceneChannelPtr ch = CutsceneChannel_CreateFromDescriptor(&g_CutsceneActiveCameraTrack_ChannelDesc, scene->AllocKeyframeStream().m_ptr);
        track->AddChannel(ch.m_ptr);
    }
    return track;
}

// FUNCTION: DRIVER 0x008284A0
__declspec(noinline) void CutsceneCameraTrack::ResetShake() {
    m_shakeLayers[0].Reset();
    m_shakeLayers[1].Reset();
    m_shakeLayers[2].Reset();

    m_shakeTransScale.Set(1.0f, 1.0f, 1.0f);
    m_shakeRotScale.Set(1.0f, 1.0f, 1.0f);
    m_shakeMasterInfluence = 1.0f;
    m_shakeGlobalSpace = 0;
}

// FUNCTION: DRIVER 0x00828560
void CutsceneCameraTrack::Activate() {
    CutsceneTrackBase::Activate();
    ResetShake();
}

// FUNCTION: DRIVER 0x00828600
bool CutsceneCameraTrack::IsParentReady() {
    bool ready = CutsceneTransformTrackBase::IsParentReady();
    if (m_targetTrack.m_ptr != 0) {
        ready &= (m_targetTrack->m_handleOrParentId != -1);
    }
    return ready;
}

// FUNCTION: DRIVER 0x00828620
void CutsceneCameraTrack::StepShakeLayer(CameraShakeLayer *layer, CutsceneChannelPtr channel, int32_t valueOffset) {
    const float *vals = static_cast<const float *>(channel->m_currentValuePtr);
    if (vals != 0) {
        float freqNorm = vals[valueOffset] * 0.01f;
        float jitter = vals[valueOffset + 1] * 0.01f;
        float amp = vals[valueOffset + 2] * 0.01f;
        float freq = (g_CameraShakeFreqMax - g_CameraShakeFreqMin) * freqNorm + g_CameraShakeFreqMin;
        float dt = freq * (1.0f / 120.0f);
        float *phase = layer->m_phase;
        for (int i = 0; i < 3; ++i) {
            phase[i] += dt;
        }
        layer->m_amplitude = amp;
        for (int i = 0; i < 3; ++i) {
            phase[i] += (FastRand_NextFloat01() * jitter) * freq * (1.0f / 120.0f);
        }
        // The fourth word is a flag. Even -0.0f has nonzero bits.
        uint32_t enabledBits;
        memcpy(&enabledBits, &vals[valueOffset + 3], sizeof(enabledBits));
        layer->m_enabled = (enabledBits != 0) ? 1 : 0;
    }
}

// FUNCTION: DRIVER 0x00828D50
CutsceneTrackPtr __cdecl CutsceneCameraTrack_Create(uint32_t trackUid, CutsceneScenePtr scene) {
    CutsceneTrackPtr track = ClassFactory_Create<CutsceneTrackBase>(0xD1);
    if (track.m_ptr != 0) {
        CutsceneCameraTrack *cam = static_cast<CutsceneCameraTrack *>(track.m_ptr);
        track->Init(0, scene.m_ptr, trackUid, &g_CutsceneCameraTrack_PropTable, cam->m_properties);
        const CutsceneChannelDesc *desc = g_CutsceneCameraTrack_ChannelDescs;
        for (int i = 0; i < 11; ++i, ++desc) {
            CutsceneChannelPtr ch = CutsceneChannel_CreateFromDescriptor(desc, scene->AllocKeyframeStream().m_ptr);
            track->AddChannel(ch.m_ptr);
        }
    }
    return track;
}

// FUNCTION: DRIVER 0x00829100
CutsceneCameraTrack::CutsceneCameraTrack()
    : CutsceneCameraTrackBase(),
      m_targetTrack(),
      m_shadowNearOverride(0),
      m_clipNearZ(0.0035f),
      m_clipFarZ(20000.0f) {
    m_properties[0] = 0;
    m_properties[1] = 0;
    m_properties[2] = 0;
    m_properties[3] = 1;
    ResetShake();
}

// FUNCTION: DRIVER 0x00829220
void *CutsceneTrackBase::EvaluateChannelValuePtr(uint32_t channelIndex, float time) {
    CutsceneChannelPtr ch = GetChannel(channelIndex);
    ch->Evaluate(time);
    return ch->m_currentValuePtr;
}

// FUNCTION: DRIVER 0x00829250
CutsceneCharacterTrack::CutsceneCharacterTrack()
    : CutsceneTransformTrackBase(),
      m_propC8(),
      m_propCC(0),
      m_activeCharNameId(0),
      m_charDesc(0),
      m_spawnedCharacter(0),
      m_animClipHandle() {
}

// FUNCTION: DRIVER 0x008292A0
CutsceneTrackPtr __cdecl CutsceneCharacterTrack_Create(uint32_t trackUid, CutsceneScenePtr scene) {
    CutsceneTrackPtr track = ClassFactory_Create<CutsceneTrackBase>(0xE0);
    if (track.m_ptr != 0) {
        CutsceneCharacterTrack *chr = static_cast<CutsceneCharacterTrack *>(track.m_ptr);
        track->Init(0xF, scene.m_ptr, trackUid, &g_CutsceneCharacterTrack_PropTable, &chr->m_propC8.m_val);
        const CutsceneChannelDesc *desc = g_CutsceneCharacterTrack_ChannelDescs;
        for (int i = 0; i < 8; ++i, ++desc) {
            CutsceneChannelPtr ch = CutsceneChannel_CreateFromDescriptor(desc, scene->AllocKeyframeStream().m_ptr);
            track->AddChannel(ch.m_ptr);
        }
    }
    return track;
}

// FUNCTION: DRIVER 0x00829340
void CutsceneCharacterTrack::DespawnCharacter() {
    if (m_spawnedCharacter != 0) {
        GetEngine()->m_characterManager->DespawnCutsceneCharacter(&m_spawnedCharacter);
        m_spawnedCharacter = 0;
    }
    m_activeCharNameId = 0;
    m_charDesc = 0;
}

// FUNCTION: DRIVER 0x008293D0
uint32_t CutsceneCharacterTrack::CheckAssetsLoaded() {
    if (m_charDesc != 0) {
        AnimEntryLookup *lookup = GetEngine()->m_animEntryLookup;
        _ReadWriteBarrier();
        AnimEntryAPtr entryA = lookup->LookupEntryA(m_charDesc->m_animBankAId);
        if (entryA.m_ptr == 0) {
            return 1;
        }
        AnimResourceBankB *bankB = GetEngine()->m_animResourceBankB;
        _ReadWriteBarrier();
        if (bankB->LookupEntryB(m_charDesc->m_animHash.m_hash, entryA.m_ptr).m_ptr == 0) {
            return 2;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x008298B0
__declspec(noinline) CutsceneCharacterTrack::~CutsceneCharacterTrack() {
    if (m_spawnedCharacter != 0) {
        GetEngine()->m_characterManager->DespawnCutsceneCharacter(&m_spawnedCharacter);
        m_spawnedCharacter = 0;
    }
    m_activeCharNameId = 0;
    m_charDesc = 0;
}

// FUNCTION: DRIVER 0x00829980
void CutsceneCharacterTrack::Deactivate() {
    if (m_spawnedCharacter != 0) {
        GetEngine()->m_characterManager->DespawnCutsceneCharacter(&m_spawnedCharacter);
        m_spawnedCharacter = 0;
    }
    m_activeCharNameId = 0;
    m_charDesc = 0;
    m_isActive = 0;
}

// FUNCTION: DRIVER 0x00829A70
CutsceneCharacterTrack *CutsceneCharacterTrack::ScalarDeletingDtor(uint32_t flags) {
    this->CutsceneCharacterTrack::~CutsceneCharacterTrack();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00829A90 SIZE 0x56
uint32_t __cdecl CutsceneCharacterTable_FindByName(const char *name) {
    for (uint32_t i = 0; i < 0x15B; ++i) {
        if (strcmp(name, g_CutsceneCharacterNames[i]) == 0) {
            return i;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00829AF0
CutsceneCharacterDesc * __cdecl CutsceneCharacterTable_GetDesc(int32_t index) {
    return &g_CutsceneCharacterDescTable[index];
}

// FUNCTION: DRIVER 0x00829B00
const char * __cdecl CutsceneAnimTriggerTable_GetName(int32_t index) {
    return g_CutsceneAnimTriggerNames[index];
}

// FUNCTION: DRIVER 0x00829B10
void __cdecl CutsceneCharacterTable_InitDefaultAnims() {
    static AnimNameHash s_vehicleDefault("Vehicle Default");
    static AnimNameHash s_driverSaloon("DriverSaloon");

    for (uint32_t i = 0; i < 0x15B; ++i) {
        if (g_CutsceneCharacterDescTable[i].m_animHash == s_vehicleDefault) {
            g_CutsceneCharacterDescTable[i].m_animHash = s_driverSaloon;
        }
    }
}

// FUNCTION: DRIVER 0x00829BB0
CutsceneTrackPtr __cdecl CutsceneTriggerTrack_Create(uint32_t trackUid, CutsceneScenePtr scene) {
    CutsceneTrackPtr track = ClassFactory_Create<CutsceneTrackBase>(0xDE);
    if (track.m_ptr != 0) {
        CutsceneTriggerTrack *trig = static_cast<CutsceneTriggerTrack *>(track.m_ptr);
        track->Init(2, scene.m_ptr, trackUid, &g_CutsceneTriggerTrack_PropTable, trig->m_properties);
        CutsceneChannelPtr ch = CutsceneChannel_CreateFromDescriptor(&g_CutsceneTriggerTrack_ChannelDesc, scene->AllocKeyframeStream().m_ptr);
        track->AddChannel(ch.m_ptr);
    }
    return track;
}

// FUNCTION: DRIVER 0x00829DE0
CutsceneTrackBase *CutsceneTrackBase::ScalarDeletingDtor(uint32_t flags) {
    this->CutsceneTrackBase::~CutsceneTrackBase();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00829EB0
PtrHandle<CutsceneMovieTrack> __cdecl CutsceneMovieTrack_Create(uint32_t trackUid, CutsceneScenePtr scene) {
    PtrHandle<CutsceneMovieTrack> track = ClassFactory_Create<CutsceneMovieTrack>(0xDA);
    if (track.m_ptr != 0) {
        track->Init(5, scene.m_ptr, trackUid, 0, 0);
        const CutsceneChannelDesc *desc = g_CutsceneMovieTrack_ChannelDescs;
        for (int i = 0; i < 6; ++i, ++desc) {
            track->AddChannel(CutsceneChannel_CreateFromDescriptor(desc, scene->AllocKeyframeStream().m_ptr).m_ptr);
        }
    }
    return track;
}

// FUNCTION: DRIVER 0x00829F50
CutsceneMovieTrack::CutsceneMovieTrack()
    : IOverlayRenderable(),
      CutsceneTrackBase(),
      m_movieSpanScanner(),
      m_srcRect0(0.0f),
      m_srcRect1(0.0f),
      m_srcRect2(1.0f),
      m_srcRect3(1.0f),
      m_dstRect0(0.0f),
      m_dstRect1(0.0f),
      m_dstRect2(1.0f),
      m_dstRect3(1.0f),
      m_unk4C8(0),
      m_startOffsetSec(0.0f),
      m_unk4D0(1),
      m_syncStallFlag(0),
      m_unk4D8(0),
      m_catchupDeltaSec(0.0f),
      m_unk4E0(0),
      m_isPlayingFlag(0),
      m_catchupPending(1),
      m_catchupSpanScanner() {
    m_currentMovieFilename[0] = '\0';
    GetEngine()->m_overlayRenderLayer->AddOverlay(this);
}

// FUNCTION: DRIVER 0x0082A230
void CutsceneMovieTrack::StopMovie() {
    if (m_currentMovieFilename[0] != '\0') {
        GetEngine()->m_moviePlayer->StopAndClose();
        m_currentMovieFilename[0] = '\0';
    }
}

// FUNCTION: DRIVER 0x0082A270
__declspec(noinline) CutsceneMovieTrack::~CutsceneMovieTrack() {
    if (m_currentMovieFilename[0] != '\0') {
        GetEngine()->m_moviePlayer->StopAndClose();
        m_currentMovieFilename[0] = '\0';
    }
    GetEngine()->m_overlayRenderLayer->RemoveOverlay(this);
}

// FUNCTION: DRIVER 0x0082A2F0
void CutsceneMovieTrack::Deactivate() {
    if (m_currentMovieFilename[0] != '\0') {
        GetEngine()->m_moviePlayer->StopAndClose();
        m_currentMovieFilename[0] = '\0';
    }
    m_isActive = 0;
}

// FUNCTION: DRIVER 0x0082A330
void CutsceneMovieTrack::OpenMovie(const char *filename, float timeSec, bool8_t videoEnabled) {
    char pathBuf[1024];
    if (*filename != m_currentMovieFilename[0]) {
        if (m_currentMovieFilename[0] != '\0') {
            GetEngine()->m_moviePlayer->StopAndClose();
            m_currentMovieFilename[0] = '\0';
        }
        Game_Snprintf(pathBuf, 0x400, "COM:FMV\\%s", filename);
        MoviePlayer *player = GetEngine()->m_moviePlayer;
        if (player->OpenFile(pathBuf) != 0) {
            Game_StrncpySafe(m_currentMovieFilename, 0x400, filename, 0x3FF);
            m_currentMovieFilename[0x3FF] = '\0';
            float offset;
            if (m_movieSpanScanner.m_inMatchingSpan != 0 && timeSec > m_movieSpanScanner.m_spanStartTime) {
                offset = timeSec - m_movieSpanScanner.m_spanStartTime;
            } else {
                offset = 0.0f;
            }
            m_startOffsetSec = offset;
            player->SetVideoEnabled(videoEnabled);
        }
    }
}

// FUNCTION: DRIVER 0x0082AD60
CutsceneMovieTrack *CutsceneMovieTrack::ScalarDeletingDtor(uint32_t flags) {
    this->CutsceneMovieTrack::~CutsceneMovieTrack();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x0082AD80
CutsceneMoodTrack::CutsceneMoodTrack()
    : CutsceneTrackBase(),
      m_moodInstanceName(),
      m_moodApplied(0) {
    m_moodInstanceName.m_buf[0] = '\0';
    m_moodNameId = 0;
}

// FUNCTION: DRIVER 0x0082ADB0
CutsceneTrackPtr __cdecl CutsceneMoodTrack_Create(uint32_t trackUid, CutsceneScenePtr scene) {
    CutsceneTrackPtr track = ClassFactory_Create<CutsceneTrackBase>(0xDB);
    if (track.m_ptr != 0) {
        CutsceneMoodTrack *mood = static_cast<CutsceneMoodTrack *>(track.m_ptr);
        track->Init(4, scene.m_ptr, trackUid, &g_CutsceneMoodTrack_PropTable, &mood->m_moodNameId);
        CutsceneChannelPtr ch = CutsceneChannel_CreateFromDescriptor(&g_CutsceneMoodTrack_ChannelDesc, scene->AllocKeyframeStream().m_ptr);
        track->AddChannel(ch.m_ptr);
    }
    return track;
}

// FUNCTION: DRIVER 0x0082B040
__declspec(noinline) void CutsceneMoodTrack::DeactivateMood() {
    if (m_moodApplied != 0) {
        for (int32_t i = 0; i < GetLocalPlayerCountService()->m_count; ++i) {
            GetMoodManager()->RemoveMood(m_moodInstanceName, 0.0f, -1, i);
        }
        m_moodInstanceName.m_buf[0] = '\0';
        m_moodApplied = 0;
    }
}

// FUNCTION: DRIVER 0x0082B0E0
CutsceneMoodTrack::~CutsceneMoodTrack() {
    DeactivateMood();
}

// FUNCTION: DRIVER 0x0082B100
void CutsceneMoodTrack::Activate() {
    DeactivateMood();
    ActivateMood();
    CutsceneTrackBase::Activate();
}

// FUNCTION: DRIVER 0x0082B120
void CutsceneMoodTrack::Deactivate() {
    DeactivateMood();
    m_isActive = 0;
}

// FUNCTION: DRIVER 0x0082B180
CutsceneMoodTrack *CutsceneMoodTrack::ScalarDeletingDtor(uint32_t flags) {
    this->CutsceneMoodTrack::~CutsceneMoodTrack();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x0082B1B0
CutsceneVehicleOccupantTrack::CutsceneVehicleOccupantTrack()
    : CutsceneTrackBase(),
      m_vehicleTrackUid(0),
      m_seatIndex(0),
      m_activeClipSlot(0) {
}

// FUNCTION: DRIVER 0x0082B270
OccupantAnimController *CutsceneVehicleOccupantTrack::GetOccupantAnimController() {
    if (m_vehicleTrackUid != 0) {
        CutsceneTrackPtr track = m_ownerScene->FindTrackByUid(m_vehicleTrackUid);
        if (track.m_ptr != 0 && track->m_trackTypeId == 10) {
            CutsceneVehicleTrack *vt = static_cast<CutsceneVehicleTrack *>(track.m_ptr);
            GameVehicle *gv = vt->m_gameVehicle;
            if (gv != 0) {
                DynamicVehicleActor *actor = gv->m_dynamicActor;
                if (actor != 0) {
                    uint32_t seat = m_seatIndex;
                    _ReadWriteBarrier();
                    return actor->GetOccupantActor(seat);
                }
            }
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x0082B400
CutsceneTrackPtr __cdecl CutsceneVehicleOccupantTrack_Create(uint32_t trackUid, CutsceneScenePtr scene) {
    CutsceneTrackPtr track = ClassFactory_Create<CutsceneTrackBase>(0xDF);
    if (track.m_ptr != 0) {
        CutsceneVehicleOccupantTrack *occ = static_cast<CutsceneVehicleOccupantTrack *>(track.m_ptr);
        track->Init(0xC, scene.m_ptr, trackUid, &g_CutsceneVehicleOccupantTrack_PropTable, &occ->m_vehicleTrackUid);
        CutsceneChannelPtr ch = CutsceneChannel_CreateFromDescriptor(&g_CutsceneVehicleOccupantTrack_ChannelDesc, scene->AllocKeyframeStream().m_ptr);
        track->AddChannel(ch.m_ptr);
    }
    return track;
}

// FUNCTION: DRIVER 0x0082B490
CutsceneVehicleOccupantTrack *CutsceneVehicleOccupantTrack::ScalarDeletingDtor(uint32_t flags) {
    this->CutsceneVehicleOccupantTrack::~CutsceneVehicleOccupantTrack();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x0082B5E0
CutsceneTrackPtr __cdecl CutsceneCharacterPreloadTrack_Create(uint32_t trackUid, CutsceneScenePtr scene) {
    CutsceneTrackPtr track = ClassFactory_Create<CutsceneTrackBase>(0xE8);
    if (track.m_ptr != 0) {
        CutsceneCharacterPreloadTrack *pre = static_cast<CutsceneCharacterPreloadTrack *>(track.m_ptr);
        track->Init(0xD, scene.m_ptr, trackUid, &g_CutsceneCharacterPreloadTrack_PropTable, pre->m_properties);
        CutsceneChannelPtr ch = CutsceneChannel_CreateFromDescriptor(&g_CutsceneCharacterPreloadTrack_ChannelDesc, scene->AllocKeyframeStream().m_ptr);
        track->AddChannel(ch.m_ptr);
    }
    return track;
}

struct CharacterPreloadKey {
    float    m_time;
    uint32_t m_interpolation;
    uint16_t m_characterId;
};
DSF_STATIC_ASSERT(offsetof(CharacterPreloadKey, m_characterId) == 8, preload_character_id);

// FUNCTION: DRIVER 0x0082B670
bool CutsceneCharacterPreloadTrack::IsPreloaded() {
    CutsceneScene *scene = m_ownerScene;
    _ReadBarrier();
    if (scene->m_isStartedOrPreloading == 0 || !HasValidPreloadCondition()) {
        return true;
    }
    CutsceneChannelPtr ch = GetChannel(0);
    if (ch.m_ptr != 0 && ch->m_keyframeStream != 0 && ch->m_keyframeStream->m_keyCount != 0) {
        uint16_t charId;
        DSF_STATIC_ASSERT(sizeof(charId) == 2, preload_character_id_size);
        memcpy(&charId, ch->m_keyframeStream->m_keyData + offsetof(CharacterPreloadKey, m_characterId), sizeof(charId));
        if (charId == 0xFFFFu ||
            !Engine_GetSlot(0x81).As<SpoolSystem>()->IsEntityPresent(2, charId) ||
            !m_ownerScene->QueueCharacterUpgrade(charId) ||
            Engine_GetSlot(0x81).As<SpoolSystem>()->IsLoaded(2, charId)) {
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x0082B780
CutsceneEffectTrack::CutsceneEffectTrack()
    : CutsceneTrackBase() {
}

// FUNCTION: DRIVER 0x0082B7E0
CutsceneTrackBase *CutsceneEffectTrack::BuildEventMatrix(Mat44fOps *outMat, const CutsceneEffectEvent *evt) {
    EulerYXZ_ToMat44(Vec3fXYZ(evt->m_euler.x, evt->m_euler.y, evt->m_euler.z), outMat);
    outMat->row[3] = Vec4fOps(evt->m_pos.x, evt->m_pos.y, evt->m_pos.z, 1.0f);
    CutsceneTrackPtr parent = m_ownerScene->FindActiveTrackByUid(evt->m_parentTrackUid);
    if (parent.m_ptr != 0) {
        CutsceneTransformTrackBase *xform = static_cast<CutsceneTransformTrackBase *>(parent.m_ptr);
        *outMat = xform->GetWorldMatrix() * (*outMat);
        return parent.m_ptr;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0082BAA0
CutsceneTrackPtr __cdecl CutsceneEffectTrack_Create(uint32_t trackUid, CutsceneScenePtr scene) {
    CutsceneTrackPtr track = ClassFactory_Create<CutsceneTrackBase>(0xE9);
    if (track.m_ptr != 0) {
        track->Init(0x13, scene.m_ptr, trackUid, 0, 0);
        track->AddChannel(CutsceneChannel_CreateFromDescriptor(&g_CutsceneEffectTrack_ChannelDesc, scene->AllocKeyframeStream().m_ptr).m_ptr);
    }
    return track;
}

// FUNCTION: DRIVER 0x0082BB90
CutsceneEffectTrack *CutsceneEffectTrack::ScalarDeletingDtor(uint32_t flags) {
    this->CutsceneEffectTrack::~CutsceneEffectTrack();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x0082BC10
CutsceneTrackPtr __cdecl CutsceneParticleTrack_Create(uint32_t trackUid, CutsceneScenePtr scene) {
    CutsceneTrackPtr track = ClassFactory_Create<CutsceneTrackBase>(0xDD);
    if (track.m_ptr != 0) {
        CutsceneParticleTrack *part = static_cast<CutsceneParticleTrack *>(track.m_ptr);
        track->Init(0x11, scene.m_ptr, trackUid, &g_CutsceneParticleTrack_PropDesc, reinterpret_cast<uint32_t *>(&part->m_effectTableIndex));
        const CutsceneChannelDesc *desc = g_CutsceneParticleTrack_ChannelDescs;
        for (int i = 0; i < 7; ++i, ++desc) {
            CutsceneChannelPtr ch = CutsceneChannel_CreateFromDescriptor(desc, scene->AllocKeyframeStream().m_ptr);
            track->AddChannel(ch.m_ptr);
        }
    }
    return track;
}

// FUNCTION: DRIVER 0x0082C080
uint32_t CutsceneParticleTrack::GetFieldCC() {
    return m_fieldCC;
}

// FUNCTION: DRIVER 0x0082CB90
Vec4fOps CutscenePropTrack::GetStartVelocity() const {
    Vec4fOps out;
    out = Vec4fOps(m_startVelocity[0], m_startVelocity[1], m_startVelocity[2], 0.0f);
    return out;
}

// FUNCTION: DRIVER 0x0082E0C0 SIZE 0x50
uint16_t CutsceneVehicleTrack::GetPassengerModelId(int32_t seatIndex) const {
    uint16_t result = 5;
    switch (seatIndex) {
    case 0:
        result = static_cast<uint16_t>(m_passengerModels[0]);
        break;
    case 1:
        result = static_cast<uint16_t>(m_passengerModels[1]);
        break;
    case 2:
        result = static_cast<uint16_t>(m_passengerModels[2]);
        break;
    case 3:
        result = static_cast<uint16_t>(m_passengerModels[3]);
        break;
    default:
        break;
    }
    return result;
}

// FUNCTION: DRIVER 0x00830EA0
void CutsceneCoronaTrack::Activate() {
    CutsceneTrackBase::Activate();
    m_coronaHandle = -1;
}

// PC 1.04 initial values in .data.
float g_CameraShakeFreqMin = 0.392699093f; // 0x00F30F90
float g_CameraShakeFreqMax = 100.530968f; // 0x00F30F94

// FUNCTION: DRIVER 0x00829170 SIZE 7
uint32_t CutsceneCameraTrack::GetPropertyD4() const {
    return m_properties[1];
}

// FUNCTION: DRIVER 0x00829180 SIZE 12
int32_t CutsceneCameraTrack::IsPropertyD8Set() const {
    return m_properties[2] != 0;
}

// FUNCTION: DRIVER 0x00829190 SIZE 12
int32_t CutsceneCameraTrack::IsPropertyDCClear() const {
    return m_properties[3] == 0;
}

// FUNCTION: DRIVER 0x008291A0 SIZE 7
bool8_t CutsceneCameraTrack::GetShadowNearOverride() const {
    return m_shadowNearOverride;
}

// FUNCTION: DRIVER 0x008291B0 SIZE 7
float CutsceneCameraTrack::GetClipNearZ() const {
    return m_clipNearZ;
}

// FUNCTION: DRIVER 0x008291C0 SIZE 7
float CutsceneCameraTrack::GetClipFarZ() const {
    return m_clipFarZ;
}

// FUNCTION: DRIVER 0x0082CBF0 SIZE 7
uint32_t CutscenePropTrack::GetPropertyDC() const {
    return m_propertyDC;
}

// FUNCTION: DRIVER 0x0082CC00 SIZE 12
int32_t CutscenePropTrack::HasPropertyE0() const {
    return m_propertyE0 != 0;
}

// FUNCTION: DRIVER 0x0085DC60
AnimClipHandle::AnimClipHandle(void *clip) {
    m_clip = clip;
}

// FUNCTION: DRIVER 0x0085DD20
float AnimClipHandle::GetZeroFloat() const {
    return 0.0f;
}

// FUNCTION: DRIVER 0x0085DD60 SIZE 7
bool8_t AnimClipHandle::IsValid() const {
    return m_clip != 0;
}
