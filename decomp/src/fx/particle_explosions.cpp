#include "fx/ParticleExplosions.h"
#include "fx/ShiftCoronaRenderer.h"
#include "fx/ExplosionManager.h"

// FUNCTION: DRIVER 0x005140F0
int32_t Mat44fEx::IsAffineOrthonormal(float eps) const {
    if (fabsf(row0.w) < eps &&
        fabsf(row1.w) < eps &&
        fabsf(row2.w) < eps &&
        fabsf(row3.w - 1.0f) < eps &&
        IsOrthonormalUpper3x3(eps)) {
        return 1;
    }
    return 0;
}

CollisionDebrisManager::~CollisionDebrisManager() {
    m_asyncTaskGroup->Wait();
    m_asyncTaskGroup->Wait();
    m_asyncTaskGroup->Release();
}

// FUNCTION: DRIVER 0x00514390
CollisionDebrisManager *CollisionDebrisManager::ScalarDeletingDtor(uint8_t flags) {
    this->CollisionDebrisManager::~CollisionDebrisManager();
    if (flags & 1) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x005148D0
void VehicleExplosionManager::UpdateLights() {
    const Vec4f initialColor = { 1.0f, 0.57f, 0.0f, 1.0f };
    Vec4f color = initialColor;
    for (int i = 0; i < 8; ++i) {
        if (m_flashTimers[i] > 0.0f) {
            float intensity = m_flashTimers[i] * 5.0f;
            if (intensity > 1.0f) {
                intensity = 1.0f;
            } else if (intensity < 0.0f) {
                intensity = 0.0f;
            }
            color.w = intensity;
            DynamicLightPoolManager *dlm = GetDynamicLightPoolManagerVolatile();
            _ReadWriteBarrier();
            dlm->AddPointLight(&m_explosionPositions[i], &color, -1);
            m_flashTimers[i] -= 1.0f / 60.0f;
        }
    }
}

// FUNCTION: DRIVER 0x00514A00
ExplosionManager::~ExplosionManager() {
}

// FUNCTION: DRIVER 0x00514A50
bool Explosion::Init(const char *moviePath) {
    m_worldPosition = Vec4Ctor(-200.0f, 50.0f, 1500.0f, 1.0f);
    m_billboardWorldMatrix.SetIdentity();
    m_billboardWidth = 1300.0f;
    m_billboardHeight = 700.0f;
    if (!GetMoviePlayerVolatile()->OpenFile(moviePath)) {
        m_playbackState = 0;
        return false;
    }
    m_playbackState = 1;
    return true;
}

// FUNCTION: DRIVER 0x00514B70
void Explosion::Stop() {
    if (m_playbackState != 0) {
        MoviePlayer *mp = GetParticleEngine()->movie_player;
        mp->StopAndClose();
        mp->SetShaderUID(m_shaderUid);
        m_playbackState = 4;
    }
}

// FUNCTION: DRIVER 0x00514DC0
void Explosion::Render(CameraHandle cam) {
    if (m_playbackState == 2 || m_playbackState == 3) {
        RenderStateStack_PushLayerB(11);
        MoviePlayer *mp = GetParticleEngine()->movie_player;
        const Mat44f *viewMat = cam.ptr->GetViewMatrix();
        DrawSortKey key;
        DrawSortKey_BuildFromCameraDepth(&key, 1, &m_worldPosition, viewMat, 0, 1, 0);
        mp->DrawCenteredUnitQuad(cam.ptr, &m_billboardWorldMatrix, reinterpret_cast<uint32_t>(&key), 1);
        RenderStateStack_PopLayerB();
    }
}

// FUNCTION: DRIVER 0x00514E70
ZapLevel PlayerZapControllerArray::GetRequestedLevel(int32_t playerIndex) {
    return m_players[playerIndex].m_zapState.GetRequestedLevel();
}

// FUNCTION: DRIVER 0x00515430
void ParticleRibbonPool::RecreateMesh() {
    ParticleRibbonMeshGen gen(256);
    GetGraphicsManagerVolatile()->UpdateDynamicMeshBuffers(&m_templateMeshHandle, 0x1000, 0x2A00, DynamicMeshFillCallbackRef(&gen));
}

// FUNCTION: DRIVER 0x00515540
ParticleRibbonPool::ParticleRibbonPool() {
    Init();
}

// FUNCTION: DRIVER 0x00515B00
void ParticleRibbonPool::Shutdown() {
    GraphicsManager *gm = GetGraphicsManagerVolatile();
    gm->ReleaseDynamicMesh(m_templateMeshHandle);
    ReleaseDynamicBuffer();
}

// FUNCTION: DRIVER 0x005168C0
Vec4f *Vec4fEx::QuatSlerpScalar(Vec4f *out, const Vec4f *other, float t) const {
    Vec4Ctor tVec;
    tVec = Vec4Ctor(t);
    QuatSlerpVec4(out, other, &tVec);
    return out;
}

// FUNCTION: DRIVER 0x00517640
void LitterManager::UpdatePendingGroundRaycasts(LitterSimContext *simCtx, LitterFrameContext *frameCtx) {
    for (uint32_t i = 0; i < 8; ++i) {
        if (frameCtx->frame->active_counts[i] > 0 && simCtx->state->pending_raycast_counts[i] > 0) {
            RaycastSlotGroundHeights(i, simCtx, frameCtx);
        }
    }
}

// FUNCTION: DRIVER 0x00519080
void LitterManager::Tick() {
    m_tickCounter++;
    if ((m_tickCounter & 1) != 0) {
        m_asyncTaskGroup->Wait();
        {
            LitterSimContext simCtx;
            simCtx.state = &m_simState;
            LitterFrameContext frameCtx;
            frameCtx.frame = &m_frameBuffers[m_tripleBufferIndices[2]];
            UpdateActiveRoadSegments(&simCtx, &frameCtx);
            UpdatePendingGroundRaycasts(&simCtx, &frameCtx);
        }
        int32_t tmp0 = m_tripleBufferIndices[0];
        int32_t tmp2 = m_tripleBufferIndices[2];
        m_tripleBufferIndices[0] = m_tripleBufferIndices[1];
        m_tripleBufferIndices[1] = tmp2;
        m_tripleBufferIndices[2] = tmp0;
        DispatchSimStep();
    }
}

// FUNCTION: DRIVER 0x00519560
LitterManager::~LitterManager() {
    m_asyncTaskGroup->Wait();
    m_asyncTaskGroup->Wait();
    m_asyncTaskGroup->Release();
}

// FUNCTION: DRIVER 0x005195B0
LitterManager::LitterManager()
    : TaskNodeLink((void *)&LitterManager_TaskCallback) {
    new (&m_simState) LitterSimState(0);
    m_litterModelUids[0] = 0xFFFFFFFF;
    m_litterModelUids[1] = 0xFFFFFFFF;
    m_activeRoadSegmentCount = 0;
    m_asyncTaskGroup = g_AsyncTaskManager->Acquire(&m_asyncTaskGroup);
    Init();
}

// FUNCTION: DRIVER 0x00519650
LitterManager *LitterManager::ScalarDeletingDtor(uint8_t flags) {
    this->LitterManager::~LitterManager();
    if (flags & 1) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00519910
ParticleSystemDesc DustRestingParticleSystem::GetDesc() {
    ParticleSystemDesc desc;
    desc.solver_type = 2;
    desc.CopyEmitter(*GetEmitterDesc());
    desc.render = m_renderDesc;
    desc.enable_collisions = m_enableCollisions;
    desc.viscosity_constant = m_viscosityConstant;
    desc.gravity_vector = m_gravityVector;
    desc.start_sound_event_id = m_extra850;
    desc.stop_sound_event_id = m_extra854;
    return desc;
}

struct FloatArrayElemRef {
    const float *arr;
    int32_t      idx;
};

inline float FloatMaxHelper(float a, float b) {
    return (b < a) ? a : b;
}

// FUNCTION: DRIVER 0x00519BE0
float __cdecl Math_FloatArrayElemMax(FloatArrayElemRef ref, float curMax) {
    return FloatMaxHelper(ref.arr[ref.idx], curMax);
}

// FUNCTION: DRIVER 0x0051AB40
ParticleSystemDesc DustVortexParticleSystem::GetDesc() {
    ParticleSystemDesc desc;
    desc.solver_type = 3;
    desc.CopyEmitter(*GetEmitterDesc());
    desc.render = m_renderDesc;
    desc.enable_collisions = m_enableCollisions;
    desc.viscosity_constant = m_viscosityConstant;
    desc.gravity_vector = m_gravityVector;
    desc.CopyVortex(m_vortexParams);
    desc.start_sound_event_id = m_extra438;
    desc.stop_sound_event_id = m_extra43C;
    return desc;
}

// FUNCTION: DRIVER 0x0051AD90
ParticleSystemBase8 *ParticleSystemBase8::ScalarDeletingDtor(uint8_t flags) {
    IParticleSimBackend *be = &m_backend;
    be->Release(0);
    this->IActiveLifeBehaviour::~IActiveLifeBehaviour();
    if (flags & 1) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x0051B030
ParticleSystemDesc FluidParticleSystem::GetDesc() {
    ParticleSystemDesc desc;
    desc.solver_type = 6;
    desc.CopyEmitter(*GetEmitterDesc());
    desc.render = m_renderDesc;
    desc.enable_collisions = m_enableCollisions;
    desc.viscosity_constant = m_viscosityConstant;
    desc.gravity_vector = m_gravityVector;
    desc.CopyDoubleDensity(m_doubleDensity);
    desc.impulse_scale_factor = m_impulseScaleFactor;
    desc.start_sound_event_id = m_extra420;
    desc.stop_sound_event_id = m_extra424;
    return desc;
}

// FUNCTION: DRIVER 0x0051B4E0
ParticleSystemDesc GenericParticleSystem::GetDesc() {
    ParticleSystemDesc desc;
    desc.solver_type = 0;
    desc.CopyEmitter(*GetEmitterDesc());
    desc.render = m_renderDesc;
    desc.enable_collisions = m_enableCollisions;
    desc.CopyGenericSolver(m_solverParams);
    desc.start_sound_event_id = m_extra4F8;
    desc.stop_sound_event_id = m_extra4FC;
    return desc;
}

// FUNCTION: DRIVER 0x0051B960
ParticleSystemDesc RainParticleSystem::GetDesc() {
    ParticleSystemDesc desc;
    desc.solver_type = 1;
    desc.CopyEmitter(*GetEmitterDesc());
    desc.render = m_renderDesc;
    desc.enable_collisions = m_enableCollisions;
    desc.viscosity_constant = m_viscosityConstant;
    desc.gravity_vector = m_gravityVector;
    desc.min_split_mass = m_minSplitMass;
    desc.min_split_size = m_minSplitSize;
    desc.start_sound_event_id = m_extra640;
    desc.stop_sound_event_id = m_extra644;
    return desc;
}

// FUNCTION: DRIVER 0x0051BE40
ParticleSystemDesc SandParticleSystem::GetDesc() {
    ParticleSystemDesc desc;
    desc.CopyEmitter(*GetEmitterDesc());
    desc.render = m_renderDesc;
    desc.enable_collisions = m_enableCollisions;
    desc.solver_type = 5;
    desc.viscosity_constant = m_viscosityConstant;
    desc.gravity_vector = m_gravityVector;
    desc.rest_area = m_restArea;
    desc.rest_speed = m_restSpeed;
    desc.start_sound_event_id = m_extra400;
    desc.stop_sound_event_id = m_extra404;
    return desc;
}

// FUNCTION: DRIVER 0x0051C5A0
ParticleSystemBase16 *ParticleSystemBase16::ScalarDeletingDtor(uint8_t flags) {
    IParticleSimBackend *be = &m_backend;
    be->Release(0);
    this->IActiveLifeBehaviour::~IActiveLifeBehaviour();
    if (flags & 1) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x0051C620
void WireParticleSystem::StepSimulation(float dt, uint32_t b, uint32_t c, bool useFast) {
    IParticleSimBackend *be = &m_backend;
    if (useFast) {
        be->StepFast(dt, b, c);
    } else {
        be->StepSlow(dt, b, c);
    }
}

// FUNCTION: DRIVER 0x0051C660
void WireParticleSystem::EnableVisibility() {
    m_isVisible = 1;
}

// FUNCTION: DRIVER 0x0051C670
void WireParticleSystem::DisableVisibility() {
    m_isVisible = 0;
}

// FUNCTION: DRIVER 0x0051C680
void WireParticleSystem::SetPosition(const Vec4f *pos) {
    m_position = *pos;
}

// FUNCTION: DRIVER 0x0051C6D0
void WireParticleSystem::SetVisibility(bool visible) {
    m_isVisible = visible;
}

// FUNCTION: DRIVER 0x0051C6E0
void WireParticleSystem::SetUniformEmissionVelocity(const Vec4f *vel) {
    Mat44fEx tmp;
    tmp.SetRows(vel, vel, vel, vel);
    m_emissionVelocity = tmp;
}

// FUNCTION: DRIVER 0x0051C710
void WireParticleSystem::SetParticleSize(float size) {
    m_particleSize = size;
}

// FUNCTION: DRIVER 0x0051C730
void WireParticleSystem::SetEmissionRate(const Vec4f *rate) {
    m_emissionRate = *rate;
}

// FUNCTION: DRIVER 0x0051CBF0
WireParticleSystem *WireParticleSystem::ScalarDeletingDtor(uint8_t flags) {
    IParticleSimBackend *be = &m_backend;
    be->Release(0);
    this->IActiveLifeBehaviourB::~IActiveLifeBehaviourB();
    this->IActiveLifeBehaviour::~IActiveLifeBehaviour();
    if (flags & 1) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x0051CC80
void BlastCloudSlot::ApplyDirtyDesc(const BlastCloudDesc *desc) {
    if (desc->dirty_position) {
        position = desc->position;
    }
    if (desc->dirty_direction) {
        direction = desc->direction;
    }
    if (desc->dirty_camera_jitter) {
        camera_jitter_extents = desc->camera_jitter_extents;
    }
    if (desc->dirty_vehicle) {
        attached_vehicle = desc->attached_vehicle;
    }
    if (desc->dirty_extra_param) {
        extra_param = desc->extra_param;
    }
    if (desc->dirty_intensity) {
        intensity = desc->intensity;
    }
    if (desc->dirty_emit_period) {
        emit_period = desc->emit_period;
    }
    if (desc->dirty_emit_variance) {
        emit_period_variance = desc->emit_period_variance;
    }
    if (desc->dirty_use_attachments) {
        use_vehicle_attachments = desc->use_vehicle_attachments;
    }
    if (desc->dirty_particle_event) {
        particle_event_id = desc->particle_event_id;
    }
    if (desc->dirty_one_shot) {
        one_shot = desc->one_shot;
    }
    if (desc->dirty_camera_relative) {
        camera_relative = desc->camera_relative;
    }
    if (desc->dirty_keep_upright) {
        keep_upright = desc->keep_upright;
    }
}

// FUNCTION: DRIVER 0x0051CD60
BlastCloudSlot *BlastCloudManager::GetActiveSlotByOrdinal(int32_t ordinal) {
    if (ordinal < 10) {
        int32_t i = 0;
        int32_t count = 0;
        for (; i < 10; ++i) {
            if (m_slots[i].cloud_id != -1 && count++ == ordinal) {
                return &m_slots[i];
            }
        }
        return 0;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0051CDA0
int32_t BlastCloudManager::FindSlotById(int32_t cloudId) const {
    for (int32_t i = 0; i < 10; ++i) {
        if (m_slots[i].cloud_id == cloudId) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: DRIVER 0x0051CDD0
void BlastCloudManager::Init() {
    for (int32_t i = 0; i < 10; ++i) {
        m_slots[i].cloud_id = -1;
        m_slots[i].attached_vehicle = 0;
    }
}

// FUNCTION: DRIVER 0x0051CF50
void BlastCloudManager::BindSlotVehicle(int32_t slotIndex, GameVehicleHandle vehicle) {
    if (vehicle.ptr != 0) {
        if (FindSlotByVehicle(vehicle.ptr) == -1) {
            vehicle.ptr->RegisterDeletionListener(PointerArgHandle(this), 0);
        }
        m_slots[slotIndex].attached_vehicle = vehicle.ptr;
    }
}

// FUNCTION: DRIVER 0x0051D0F0
void BlastCloudManager::UnbindSlotVehicle(int32_t slotIndex) {
    GameVehicle *veh = m_slots[slotIndex].attached_vehicle;
    if (veh != 0) {
        m_slots[slotIndex].attached_vehicle = 0;
        if (GetParticleEngine()->game_vehicle_manager != 0) {
            if (FindSlotByVehicle(veh) == -1) {
                veh->UnregisterDeletionListener(DeletionListenerPtr(this), 0);
            }
        }
    }
}

// FUNCTION: DRIVER 0x0051D290
bool BlastCloudManager::Destroy(int32_t cloudId) {
    int32_t idx = FindSlotById(cloudId);
    if (idx == -1) {
        return false;
    }
    ReplaySystem *replay = GetParticleEngine()->replay_manager;
    if (replay != 0) {
        ReplaySFXClient *client = replay->FindClientById(9);
        client->RecordDestroyBlastCloud(cloudId);
    }
    m_slots[idx].cloud_id = -1;
    UnbindSlotVehicle(idx);
    return true;
}

// FUNCTION: DRIVER 0x0051D310
bool BlastCloudManager::AttachToVehicle(int32_t cloudId, GameVehicleHandle vehicle) {
    int32_t idx = FindSlotById(cloudId);
    if (idx == -1) {
        return false;
    }
    ReplaySystem *replay = GetParticleEngine()->replay_manager;
    if (replay != 0) {
        ReplaySFXClient *client = replay->FindClientById(9);
        client->RecordAttachBlastCloudToVehicle(cloudId, vehicle);
    }
    UnbindSlotVehicle(idx);
    BindSlotVehicle(idx, vehicle);
    m_slots[idx].position = Vec4Ctor(0.0f, 0.0f, 0.0f, 1.0f);
    return true;
}

// FUNCTION: DRIVER 0x0051D3E0
bool BlastCloudManager::StopAndDetachVehicle(int32_t cloudId) {
    int32_t idx = FindSlotById(cloudId);
    if (idx == -1) {
        return false;
    }
    BlastCloudSlot *slot = &m_slots[idx];
    ReplaySystem *replay = GetParticleEngine()->replay_manager;
    if (replay != 0) {
        ReplaySFXClient *client = replay->FindClientById(9);
        client->RecordStopBlastCloud(cloudId);
    }
    if (slot->attached_vehicle != 0) {
        Mat44fEx worldMat;
        worldMat = *slot->attached_vehicle->GetWorldMatrix();
        Vec4Ctor tmp;
        slot->position = *worldMat.TransformVec4(&tmp, &slot->position);
        UnbindSlotVehicle(idx);
    }
    return true;
}

// FUNCTION: DRIVER 0x0051D4B0
bool BlastCloudManager::Update(int32_t cloudId, const BlastCloudDesc *desc) {
    if (desc->dirty_particle_event && desc->particle_event_id == -1) {
        return false;
    }
    int32_t idx = FindSlotById(cloudId);
    if (idx == -1) {
        return false;
    }
    m_slots[idx].ApplyDirtyDesc(desc);
    ReplaySystem *replay = GetParticleEngine()->replay_manager;
    if (replay != 0) {
        ReplaySFXClient *client = replay->FindClientById(9);
        client->RecordUpdateBlastCloud(&m_slots[idx]);
    }
    return true;
}

// FUNCTION: DRIVER 0x0051D540
void BlastCloudManager::ClearAll() {
    if (GetParticleEngine()->replay_manager != 0) {
        GetParticleEngine()->replay_manager->FindClientById(9)->RecordClearAllBlastClouds();
    }
    for (int32_t i = 0; i < 10; ++i) {
        m_slots[i].cloud_id = -1;
        UnbindSlotVehicle(i);
    }
}

uint32_t g_CityStateZapLevelPresets[9]; // 0x0122B458

// FUNCTION: DRIVER 0x005E32F0
void ShiftCoronaRenderer::SetPanOffset(Vec4f offset) {
    m_panInputVec = offset;
}

// FUNCTION: DRIVER 0x005E3380
void ShiftCoronaRenderer::SetModeTransition(uint32_t targetMode, float duration, bool resetProgress) {
    if (m_coronaMode != static_cast<int32_t>(targetMode)) {
        if (m_coronaMode == 1) m_prevPresetOrLevel = g_CityStateZapLevelPresets[m_prevPresetOrLevel];
        m_coronaMode = targetMode;
        m_requestedPresetOrLevel = targetMode;
        m_invTransitionDuration = 1.0f / duration;
        if (resetProgress) m_transitionProgress = 0.0f;
    }
}
