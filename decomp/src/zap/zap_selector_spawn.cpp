#include "zap/ZapSelectorSpawn.h"

#pragma comment(linker, "/alternatename:?SetTarget@ZapTargetSelector@@QAEXUGameVehicleHandleCopy@@_N@Z=?SetTarget@ZapTargetSelector@@QAEXPAVGameVehicle@@_N@Z")

// FUNCTION: DRIVER 0x007BDEA0
int32_t ZapSpawnValidator::IsZapSpawnActive() const {
    if (!m_owner->m_inputController.IsZapSpawnInProcess() && !m_spawnInProgress) {
        return 0;
    }
    return 1;
}

// FUNCTION: DRIVER 0x007BDED0
void ZapSpawnValidator::InvokeLuaStartZap(GameVehicle *gv) {
    lua_getfield(g_lua_State, -10002, "zapSpawnStartZap");
    lua_createtable(g_lua_State, 0, 0);
    lua_pushstring(g_lua_State, "GameVehicle");
    Lua_PushGameVehicle(g_lua_State, GameVehicleHandleCopy(gv));
    lua_rawset(g_lua_State, -3);
    lua_pushstring(g_lua_State, "localID");
    lua_pushinteger(g_lua_State, m_owner->m_localId);
    lua_rawset(g_lua_State, -3);
    Lua_PCall(g_lua_State, 1, 0, 1);
}

// FUNCTION: DRIVER 0x007BE780
ZapSpawnValidator::~ZapSpawnValidator() {
    MinimapMarkerManager *mgr = GetEngineSingleton()->m_minimapMarkerManager;
    mgr->DeleteWorldMarker(m_validMarkerHandle, false);
    mgr->DeleteWorldMarker(m_invalidMarkerHandle, false);
}

// TODO(match): DRIVER 0x007BE7D0 (currently fz=74.2% in spike)

// FUNCTION: DRIVER 0x007BF850
ZapSpawnValidator *ZapSpawnValidator::ScalarDeletingDtor(uint32_t flags) {
    this->ZapSpawnValidator::~ZapSpawnValidator();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007C2830
ZapTargetSelector::~ZapTargetSelector() {
}

// FUNCTION: DRIVER 0x007C2850
void ZapTargetSelector::SetTarget(GameVehicle *veh, bool isOverride) {
    if (isOverride) {
        if (m_overrideVehicle != 0) {
            m_overrideVehicle->UnregisterDeletionListener(ActiveLifeListenerArg<DeletionListenerPtr>(this), 0);
        }
        m_overrideVehicle = veh;
        if (veh != 0) {
            m_overrideVehicle->RegisterDeletionListener(ActiveLifeListenerArg<PointerArgHandle>(this), 0);
        }
    } else {
        if (m_rayTargetVehicle != 0) {
            m_rayTargetVehicle->UnregisterDeletionListener(ActiveLifeListenerArg<DeletionListenerPtr>(this), 0);
        }
        m_rayTargetVehicle = veh;
        if (veh != 0) {
            m_rayTargetVehicle->RegisterDeletionListener(ActiveLifeListenerArg<PointerArgHandle>(this), 0);
        }
    }
    m_targetDirty = 1;
}

// TODO(match): DRIVER 0x007C2B30 (currently fz=97.3% in spike)

// FUNCTION: DRIVER 0x007C2CB0
void ZapTargetSelector::CommitCandidateTarget(GameVehicleHandle candidate) {
    if (m_rayTargetVehicle == candidate.ptr) {
        m_candidateDwellTime = 0.0f;
    }
    if (m_candidateVehicle == 0 || m_candidateVehicle != candidate.ptr) {
        if (m_candidateVehicle != 0) {
            m_candidateVehicle->UnregisterDeletionListener(ActiveLifeListenerArg<DeletionListenerPtr>(this), 0);
        }
        m_candidateVehicle = candidate.ptr;
        if (candidate.ptr != 0) {
            m_candidateVehicle->RegisterDeletionListener(ActiveLifeListenerArg<PointerArgHandle>(this), 0);
        }
        m_candidateDwellTime = 0.0f;
    }
    if (m_candidateVehicle != 0) {
        m_candidateDwellTime += (float)m_tickInterval * (1.0f / 120.0f);
        if (m_rayTargetVehicle != 0 && m_prevSelectionSuppressed != m_selectionSuppressed) {
            return;
        }
        if (m_rayTargetVehicle == 0) {
            m_targetDirty = 1;
        } else {
            m_rayTargetVehicle->UnregisterDeletionListener(ActiveLifeListenerArg<DeletionListenerPtr>(this), 0);
        }
        m_rayTargetVehicle = m_candidateVehicle;
        m_rayTargetVehicle->RegisterDeletionListener(ActiveLifeListenerArg<PointerArgHandle>(this), 0);
    } else {
        ClearTargets();
    }
}

// TODO(match): DRIVER 0x007C3530 (currently fz=95.2% in spike)

// FUNCTION: DRIVER 0x007C3630
GameVehicleHandle ZapTargetSelector::PickNearestVehicle(const FixedVehicleList10 &candidates) const {
    Vec4f targetPos = m_owner->m_cameraTargetCtrl.GetTargetPos();
    GameVehicleHandle result(0);
    FindNearestVehicleInList(candidates, &result);
    return result;
}

// FUNCTION: DRIVER 0x007C3A50
void ZapTargetSelector::Update() {
    if (!m_selectionSuppressed) {
        SelectBestVehicle();
    }
    m_prevSelectionSuppressed = m_selectionSuppressed;
}

// FUNCTION: DRIVER 0x007C3AA0
template <>
void FixedList<GameVehicle *, 10>::PopBack() {
    Node *tail = static_cast<Node *>(m_sentinel.prev);
    Link *prev = tail->prev;
    tail->nextFree = m_nextFreeOrBump;
    m_freeCount++;
    m_count--;
    m_nextFreeOrBump = tail;
    prev->next = &m_sentinel;
    m_sentinel.prev = prev;
}

// FUNCTION: DRIVER 0x007C3AD0
bool __cdecl FixedVehicleList_Contains(
    VehicleListIter begin,
    VehicleListIter end,
    GameVehicle *const &target) {
    while (begin != end) {
        if (*begin++ == target) {
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x007C3B00
ZapTargetSelector *ZapTargetSelector::ScalarDeletingDtor(uint32_t flags) {
    this->ZapTargetSelector::~ZapTargetSelector();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007C3B30
template <>
void FixedList<GameVehicle *, 10>::PushBack(GameVehicle *const &value) {
    Node *node = m_nextFreeOrBump;
    if (m_freeCount != 0) {
        Node *nextFree = node->nextFree;
        new (&node->value) GameVehicle *(value);
        m_freeCount--;
        m_nextFreeOrBump = nextFree;
    } else {
        new (&node->value) GameVehicle *(value);
        ++m_nextFreeOrBump;
    }
    m_count++;
    node->prev = m_sentinel.prev;
    node->next = &m_sentinel;
    m_sentinel.prev->next = node;
    m_sentinel.prev = node;
}

// FUNCTION: DRIVER 0x007C3B90
template <>
void FixedList<float, 10>::PushBack(const float &value) {
    Node *node = m_nextFreeOrBump;
    if (m_freeCount != 0) {
        Node *nextFree = node->nextFree;
        new (&node->value) float(value);
        m_freeCount--;
        m_nextFreeOrBump = nextFree;
    } else {
        new (&node->value) float(value);
        ++m_nextFreeOrBump;
    }
    m_count++;
    node->prev = m_sentinel.prev;
    node->next = &m_sentinel;
    m_sentinel.prev->next = node;
    m_sentinel.prev = node;
}

// FUNCTION: DRIVER 0x007C2C80 SIZE 0x25
void ZapTargetSelector::SetEnabled(bool enabled) {
    if (m_enabled && !enabled)
        ClearTargets();
    m_enabled = enabled;
    m_tickCountdown = m_tickInterval;
}

// FUNCTION: DRIVER 0x007C3A70 SIZE 0x28
void ZapTargetSelector::Init(PlayerZapController *owner) {
    m_owner = owner;
    m_targetDirty = 0;
    m_rayTargetVehicle = 0;
    m_candidateVehicle = 0;
    m_candidateDwellTime = 0.0f;
    m_tickInterval = 4;
    m_tickCountdown = 4;
}

// FUNCTION: DRIVER 0x007CBFC0 SIZE 7
float PlayerZapController::GetZapSelectionRadius() const {
    return m_settings.m_selectorRangeTable.m_values[0];
}

// FUNCTION: DRIVER 0x007CBFD0 SIZE 17
void PlayerZapController::SetZapSelectionRadius(float value) {
    m_settings.m_selectorRangeTable.m_values[0] = value;
}

// FUNCTION: DRIVER 0x007CBFF0 SIZE 7
float PlayerZapController::GetZapSelectionReleaseRadius() const {
    return m_settings.m_selectorRangeTable.m_values[1];
}

// FUNCTION: DRIVER 0x007CC000 SIZE 17
void PlayerZapController::SetZapSelectionReleaseRadius(float value) {
    m_settings.m_selectorRangeTable.m_values[1] = value;
}

// FUNCTION: DRIVER 0x007CC020 SIZE 7
float PlayerZapController::GetZapSelectionRadiusHigherZap() const {
    return m_settings.m_selectorRangeTable.m_values[2];
}

// FUNCTION: DRIVER 0x007CC030 SIZE 17
void PlayerZapController::SetZapSelectionRadiusHigherZap(float value) {
    m_settings.m_selectorRangeTable.m_values[2] = value;
}

// FUNCTION: DRIVER 0x007CC050 SIZE 7
float PlayerZapController::GetZapSelectionReleaseRadiusHigherZap() const {
    return m_settings.m_selectorRangeTable.m_values[3];
}

// FUNCTION: DRIVER 0x007CC060 SIZE 17
void PlayerZapController::SetZapSelectionReleaseRadiusHigherZap(float value) {
    m_settings.m_selectorRangeTable.m_values[3] = value;
}
