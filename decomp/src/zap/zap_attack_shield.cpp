#include "zap/ZapAttackShield.h"

// FUNCTION: DRIVER 0x007B1090
bool ZapShieldZoneMgr::IsPointZappable(Vec4f pt) const {
    bool res = true;
    if (m_blockZapEnabled) {
        float dx = pt.x - m_center.x;
        float dy = pt.y - m_center.y;
        float dz = pt.z - m_center.z;
        float distSq = dx * dx;
        distSq += dz * dz;
        distSq += dy * dy;
        pt.x = distSq;
        double dist = sqrt((double)pt.x);
        bool inside = false;
        if (dist < m_radius) {
            inside = true;
        }
        res = !inside;
    }
    return res;
}

// FUNCTION: DRIVER 0x007B1100
ZapShieldZoneMgr::~ZapShieldZoneMgr() {
    MinimapMarkerManager *mm = Engine::Get()->GetMinimapMarkerManager();
    mm->DeleteWorldMarker(ReadWorldMarkerHandle(), false);
}

// FUNCTION: DRIVER 0x007B12E0
void ZapShieldZoneMgr::Delete() {
    m_center = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_radius = 0.0f;
    m_blockZapEnabled = 0;
    m_isCreated = 0;
    MinimapMarkerManager *mm = Engine::Get()->GetMinimapMarkerManager();
    mm->SetWorldMarkerVisible(ReadWorldMarkerHandle(), false);
    Engine::Get()->GetCityLockManager()->m_maskUvTransform = g_cityLockDefaultOverlayUV;
    Engine::Get()->GetCityLockManager()->RestoreCameraFocusTracking();
}

// FUNCTION: DRIVER 0x007B16B0
void ZapShieldZoneMgr::UpdateRadius(float radius) {
    m_radius = radius;
    MinimapMarkerManager *mm = Engine::Get()->GetMinimapMarkerManager();
    Vec4f scale = Vec4fInit(m_radius, 1.0f, m_radius, 1.0f);
    mm->SetWorldMarkerScale(m_worldMarkerHandle, &scale);
    SyncCityLockOverlayUV();
}

// FUNCTION: DRIVER 0x007B1740
ZapShieldZoneMgr * __cdecl ZapShieldZoneMgr::CreateInstance() {
    return new ZapShieldZoneMgr();
}

// FUNCTION: DRIVER 0x007B17C0
void ZapAttackController::SetHudCursorState(int32_t state) {
    if (state != m_hudCursorState) {
        MenuController *ctrl = MenuRegistry_GetControllerByName("Online_HUD");
        ctrl->SetIntProperty("iZap_Attack_Cursor", state);
        m_hudCursorState = state;
    }
}

// FUNCTION: DRIVER 0x007B1900
bool ZapAttackController::HasQueuedAttacker(uint8_t attackerId) const {
    const IntrusiveNode<uint8_t> *it = m_attackerHudQueue.sentinel.next;
    const IntrusiveNode<uint8_t> *end = reinterpret_cast<const IntrusiveNode<uint8_t> *>(&m_attackerHudQueue.sentinel);
    while (it != end) {
        if (it->value == attackerId) {
            return true;
        }
        it = it->next;
    }
    return false;
}

// FUNCTION: DRIVER 0x007B1930
void ZapAttackController::InvokeLuaReticuleOffVehicle(GameVehicleHandle gv) {
    lua_pushinteger(g_lua_State, m_luaCallbackRefs[1]);
    lua_gettable(g_lua_State, -10000);
    Lua_PushGameVehicle(g_lua_State, gv);
    Lua_PCall(g_lua_State, 1, 0, 1);
}

// FUNCTION: DRIVER 0x007B1990
void ZapAttackController::InvokeLuaReticuleOnVehicle(GameVehicleHandle gv) {
    lua_pushinteger(g_lua_State, m_luaCallbackRefs[0]);
    lua_gettable(g_lua_State, -10000);
    Lua_PushGameVehicle(g_lua_State, gv);
    Lua_PCall(g_lua_State, 1, 0, 1);
}

// FUNCTION: DRIVER 0x007B2230
void ZapAttackController::StartChargeLoopSound() {
    if (m_soundHandles[3] == 0) {
        m_soundHandles[3] = Engine::Get()->GetOneShotSoundManager()->PlayMotionByEventId(0x80B34738u, 0, true);
    }
}

// FUNCTION: DRIVER 0x007B2270
void ZapAttackController::StopChargeLoopSound() {
    if (m_soundHandles[3] != 0) {
        Engine::Get()->GetOneShotSoundManager()->PlayMotionByEventId(0x0E1BF38Au, 0, true);
        m_soundHandles[3] = 0;
    }
}

// FUNCTION: DRIVER 0x007B23F0
void ZapAttackController::StartWindupSound() {
    if (m_soundHandles[0] == 0) {
        m_soundHandles[0] = Engine::Get()->GetOneShotSoundManager()->PlayUIOrCountdownByEventId(0x3CC8BDEEu, true);
    }
}

// FUNCTION: DRIVER 0x007B2430
void ZapAttackController::StopBeingAttackedSound() {
    if (m_soundHandles[1] != 0 && m_beingAttackedSoundActive) {
        OneShotSoundManager *sm = Engine::Get()->GetOneShotSoundManager();
        sm->PostStopEvent(m_soundHandles[1], 0x476A1120u);
        m_beingAttackedSoundActive = 0;
        m_soundHandles[1] = 0;
    }
}

// FUNCTION: DRIVER 0x007B24D0
void ZapAttackController::StopWindupSound(bool firedSuccessfully) {
    if (m_soundHandles[0] != 0) {
        OneShotSoundManager *sm = Engine::Get()->GetOneShotSoundManager();
        if (sm->IsPlaying(m_soundHandles[0])) {
            uint32_t evt = firedSuccessfully ? 0x196A0DA2u : 0xDAA9E945u;
            Engine::Get()->GetOneShotSoundManager()->PlayUIOrCountdownByEventId(evt, true);
            OneShotSoundManager *sm3 = Engine::Get()->GetOneShotSoundManager();
            sm3->PlayUIOrCountdownByEventId(0x9EBFA0C8u, true);
        }
        m_soundHandles[0] = 0;
    }
}

// FUNCTION: DRIVER 0x007B2C30
void ZapAttackController::BeginCharge() {
    SetMoodFocusOverride(1, true);
    lua_pushinteger(g_lua_State, m_luaCallbackRefs[2]);
    lua_gettable(g_lua_State, -10000);
    Lua_PCall(g_lua_State, 0, 0, 1);
    StartWindupSound();
}

// FUNCTION: DRIVER 0x007B2F80
bool ZapAttackController::IsVehicleFullyLockedOn(GameVehicleHandle gv) {
    if (RaycastTargetVehicle().ptr == gv.ptr) {
        double t = -1.0;
        bool ok = false;
        CallLuaFunction("tzGetLockOnTValue", ">bd", &ok, &t);
        if (ok && t >= 1.0) {
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x007B5170
void ZapAttackController::ZapAttackCancel() {
    CallLuaFunction("tzResetLockOnTimers", ">");
    CancelAndReset();
}

// FUNCTION: DRIVER 0x007B5220
VehicleDeletionListenerHandle::VehicleDeletionListenerHandle(ZapAttackController *ctrl) {
    ptr = ctrl;
}

// FUNCTION: DRIVER 0x007B5240
void SigmoidCurve::SetParams(float bias, float steepness) {
    m_bias = bias;
    m_steepness = steepness;
    float s0 = 1.0f / (1.0f + (float)exp(-(m_domainMin * steepness + bias)));
    m_normMin = s0;
    float s1 = 1.0f / (1.0f + (float)exp(-(m_domainMax * steepness + bias)));
    m_normMax = s1;
    m_invRange = 1.0f / (s1 - s0);
}

// FUNCTION: DRIVER 0x007B52C0
template <>
void ZapFixedPoolList<uint8_t, 8>::PushBack(const uint8_t &val) {
    IntrusiveNode<uint8_t> *node = pool_free_head;
    if (free_count != 0) {
        IntrusiveNode<uint8_t> *nextFree = node->prev;
        new (&node->value) uint8_t(val);
        --free_count;
        pool_free_head = nextFree;
    } else {
        new (&node->value) uint8_t(val);
        ++pool_free_head;
    }
    ++active_count;
    node->prev = sentinel.prev;
    node->next = reinterpret_cast<IntrusiveNode<uint8_t> *>(&sentinel);
    sentinel.prev->next = node;
    sentinel.prev = node;
}

// FUNCTION: DRIVER 0x007B5310
void VehicleNetSync::ResetSyncFlagAndTimestamp() {
    m_syncDirty = 0;
    m_lastSyncTimestamp = Engine::Get()->m_networkClock->GetSimTimeSec();
}

// FUNCTION: DRIVER 0x007CD640
ZapAttackController *ZapAttackController::ScalarDeletingDtor(uint8_t flags) {
    this->ZapAttackController::~ZapAttackController();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x005CCCB0
float SigmoidCurve::Evaluate(float t) const {
    if (t <= 0)
        return 0;
    if (t >= 1)
        return 1;
    float x = (m_domainSpan * t + m_domainMin) * m_steepness + m_bias;
    return (1.0f / (1.0f + exp(-x)) - m_normMin) * m_invRange;
}
