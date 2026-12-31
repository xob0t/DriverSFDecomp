#include "zap/ZapLevelConstants.h"
#include "zap/ZapListsSettings.h"

// FUNCTION: DRIVER 0x007BB8F0
bool8_t ZapVehicleListMgr::GetAllVehiclesLocked() const {
    return m_allVehiclesLockedByDefault;
}

// FUNCTION: DRIVER 0x007BB910
ZapVehicleListMgr::~ZapVehicleListMgr() {
    m_challengePoolA.Clear();
    m_challengePoolB.Clear();
    m_lockedPool.Clear();
    m_unlockedPool.Clear();
    m_allVehiclesLockedByDefault = 0;
}

// FUNCTION: DRIVER 0x007BBA60
bool ZapVehicleListMgr::RemoveChallengeVehicle(GameVehicle *veh) {
    uint32_t prevCount = m_challengePoolA.active_count;
    m_challengePoolA.Remove(veh);
    m_challengePoolB.Remove(veh);
    return prevCount == m_challengePoolA.active_count + 1;
}

// FUNCTION: DRIVER 0x007BBB80
bool ZapVehicleListMgr::AddChallengeVehicle(GameVehicle *veh) {
    if (m_challengePoolA.active_count < 32) {
        m_challengePoolA.PushBack(veh);
        m_challengePoolB.PushBack(veh);
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x007BBBF0
bool ZapVehicleListMgr::AddLockedVehicle(GameVehicle *veh) {
    if (m_lockedPool.active_count < 15) {
        veh->RegisterDeletionListener(GetDeletionListenerHandle(), 0);
        m_lockedPool.PushBack(veh);
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x007BBC90
ZapVehicleListMgr::ZapVehicleListMgr() {
    m_challengePoolA.Clear();
    m_challengePoolB.Clear();
    m_lockedPool.Clear();
    m_unlockedPool.Clear();
    m_missionAudioPreviewRangeSq = 10000.0f;
    m_allVehiclesLockedByDefault = 0;
}

// FUNCTION: DRIVER 0x007BBF00
bool ZapVehicleListMgr::AddUnlockedVehicle(GameVehicle *veh) {
    IntrusiveNode<GameVehicle *> *it = m_unlockedPool.Begin();
    while (it != m_unlockedPool.End() && it->value != veh) {
        it = it->next;
    }
    if (it == m_unlockedPool.End()) {
        if (m_unlockedPool.active_count < 16) {
            veh->RegisterDeletionListener(GetDeletionListenerHandle(), 0);
            m_unlockedPool.PushBack(veh);
            return true;
        }
        return false;
    }
    return true;
}

// FUNCTION: DRIVER 0x007BBF70
template <>
void FixedPoolList<GameVehicle *, 15>::Remove(GameVehicle *const &val) {
    IntrusiveNode<GameVehicle *> *end = reinterpret_cast<IntrusiveNode<GameVehicle *> *>(&sentinel);
    IntrusiveNode<GameVehicle *> *it = sentinel.next;
    while (it != end) {
        if (it->value == val) {
            IntrusiveNode<GameVehicle *> *prev = it->prev;
            IntrusiveNode<GameVehicle *> *next = it->next;
            next->prev = prev;
            prev->next = next;
            it->prev = pool_free_head;
            ++free_count;
            --active_count;
            pool_free_head = it;
            it = next;
        } else {
            it = it->next;
        }
    }
}

// FUNCTION: DRIVER 0x007BBFC0
template <>
void FixedPoolList<GameVehicle *, 16>::Remove(GameVehicle *const &val) {
    IntrusiveNode<GameVehicle *> *end = reinterpret_cast<IntrusiveNode<GameVehicle *> *>(&sentinel);
    IntrusiveNode<GameVehicle *> *it = sentinel.next;
    while (it != end) {
        if (it->value == val) {
            IntrusiveNode<GameVehicle *> *prev = it->prev;
            IntrusiveNode<GameVehicle *> *next = it->next;
            next->prev = prev;
            prev->next = next;
            it->prev = pool_free_head;
            ++free_count;
            --active_count;
            pool_free_head = it;
            it = next;
        } else {
            it = it->next;
        }
    }
}

// FUNCTION: DRIVER 0x007BC010
template <>
void FixedPoolList<GameVehicle *, 15>::PushBack(GameVehicle *const &val) {
    IntrusiveNode<GameVehicle *> *node = pool_free_head;
    if (free_count != 0) {
        IntrusiveNode<GameVehicle *> *nextFree = node->prev;
        new (&node->value) GameVehicle *(val);
        --free_count;
        pool_free_head = nextFree;
    } else {
        new (&node->value) GameVehicle *(val);
        ++pool_free_head;
    }
    ++active_count;
    IntrusiveNode<GameVehicle *> *end = reinterpret_cast<IntrusiveNode<GameVehicle *> *>(&sentinel);
    node->prev = sentinel.prev;
    node->next = end;
    sentinel.prev->next = node;
    sentinel.prev = node;
}

// FUNCTION: DRIVER 0x007BC0A0
float ZapSettings::GetInterpolatedMinHeight() const {
    ZapLevel cur = m_ownerPlayerZap->m_zapState.GetCurrentLevel();
    ZapLevel req = m_ownerPlayerZap->m_zapState.GetRequestedLevel();
    float t = m_ownerPlayerZap->m_zapState.GetTransitionProgress();
    return (1.0f - t) * m_levels[cur.value].m_minHeight + m_levels[req.value].m_minHeight * t;
}

// FUNCTION: DRIVER 0x007BC110
float ZapSettings::GetInterpolatedPanSpeed() const {
    ZapLevel cur = m_ownerPlayerZap->m_zapState.GetCurrentLevel();
    ZapLevel req = m_ownerPlayerZap->m_zapState.GetRequestedLevel();
    float t = m_ownerPlayerZap->m_zapState.GetTransitionProgress();
    return (1.0f - t) * m_levels[cur.value].m_panSpeed + m_levels[req.value].m_panSpeed * t;
}

// FUNCTION: DRIVER 0x007BC180
float ZapSettings::GetInterpolatedZoomRate34() const {
    ZapLevel cur = m_ownerPlayerZap->m_zapState.GetCurrentLevel();
    ZapLevel req = m_ownerPlayerZap->m_zapState.GetRequestedLevel();
    float t = m_ownerPlayerZap->m_zapState.GetTransitionProgress();
    return (1.0f - t) * m_levels[cur.value].m_zoomRate34 + m_levels[req.value].m_zoomRate34 * t;
}

// FUNCTION: DRIVER 0x007BC1F0
float ZapSettings::GetInterpolatedZoomRate38() const {
    ZapLevel cur = m_ownerPlayerZap->m_zapState.GetCurrentLevel();
    ZapLevel req = m_ownerPlayerZap->m_zapState.GetRequestedLevel();
    float t = m_ownerPlayerZap->m_zapState.GetTransitionProgress();
    return (1.0f - t) * m_levels[cur.value].m_zoomRate38 + m_levels[req.value].m_zoomRate38 * t;
}

// FUNCTION: DRIVER 0x007BC260
float ZapSettings::GetInterpolatedMaxRange3C() const {
    ZapLevel cur = m_ownerPlayerZap->m_zapState.GetCurrentLevel();
    ZapLevel req = m_ownerPlayerZap->m_zapState.GetRequestedLevel();
    float t = m_ownerPlayerZap->m_zapState.GetTransitionProgress();
    return (1.0f - t) * m_levels[cur.value].m_range3C + m_levels[req.value].m_range3C * t;
}

// FUNCTION: DRIVER 0x007BC2D0
float ZapSettings::GetInterpolatedPitchAngle() const {
    ZapLevel cur = m_ownerPlayerZap->m_zapState.GetCurrentLevel();
    ZapLevel req = m_ownerPlayerZap->m_zapState.GetRequestedLevel();
    float t = m_ownerPlayerZap->m_zapState.GetTransitionProgress();
    return (1.0f - t) * m_levels[cur.value].m_fovRad + m_levels[req.value].m_fovRad * t;
}

// FUNCTION: DRIVER 0x007BC340
float ZapSettings::GetInterpolatedReticleScale() const {
    ZapLevel cur = m_ownerPlayerZap->m_zapState.GetCurrentLevel();
    ZapLevel req = m_ownerPlayerZap->m_zapState.GetRequestedLevel();
    float t = m_ownerPlayerZap->m_zapState.GetTransitionProgress();
    return (1.0f - t) * m_levels[cur.value].m_reticleScale + m_levels[req.value].m_reticleScale * t;
}

// TODO(match): DRIVER 0x007BD820 (currently fz=50.0% in spike)

int32_t g_ZapLevel_One = 1; // 0x00F2DD70
int32_t g_ZapLevel_Two = 2; // 0x00F2DD74
int32_t g_ZapLevel_Three = 3; // 0x00F2DD78
int32_t g_ZapLevel_Four = 4; // 0x00F2DD7C
int32_t g_ZapLevel_Five = 5; // 0x00F2DD80
int32_t g_ZapLevel_Six = 6; // 0x00F2DD84
int32_t g_ZapLevel_Seven = 7; // 0x00F2DD88
int32_t g_ZapLevel_Eight = 8; // 0x00F2DD8C

// FUNCTION: DRIVER 0x007BB9C0 SIZE 158
void ZapVehicleListMgr::Init(PlayerZapController *owner) {
    m_owner = owner;
    m_challengePoolA.Clear();
    m_challengePoolB.Clear();
    m_lockedPool.Clear();
    m_unlockedPool.Clear();
    m_allVehiclesLockedByDefault = 0;
}

// FUNCTION: DRIVER 0x007BBB40 SIZE 57
void ZapVehicleListMgr::OnVehicleDeleted(GameVehicle *veh) {
    GameVehicle *value = *static_cast<GameVehicle *volatile *>(&veh);
    m_lockedPool.Remove(value);
    value = *static_cast<GameVehicle *volatile *>(&veh);
    m_unlockedPool.Remove(value);
}
