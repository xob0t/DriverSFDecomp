#ifndef DSF_DECOMP_ZAP_SELECTOR_SPAWN_H
#define DSF_DECOMP_ZAP_SELECTOR_SPAWN_H

#include "dsf_decomp.h"
#include "common/VehicleDeletionListener.h"
#include "zap/ZapCamera.h"
#include "zap/ZapComponentBase.h"
#include "zap/FixedList.h"
#include "zap/ZapLevelSettings.h"
#include <new>

#include <stddef.h>

class GameVehicle;
class PlayerZapController;
class MinimapMarkerManager;
struct lua_State;

struct GameVehicleHandle {
    GameVehicle *ptr;
    GameVehicleHandle() {}
    GameVehicleHandle(GameVehicle *p) : ptr(p) {}
    GameVehicleHandle(const GameVehicleHandle &other) : ptr(other.ptr) {}
};

#include "zap/ZapHelperTypes.h"

struct EngineDirectory {
    uint8_t               m_pad_00[0x764];
    MinimapMarkerManager *m_minimapMarkerManager; // +0x764
};

extern EngineDirectory *g_Engine;
extern EngineDirectory * __cdecl Engine_GetSingleton();

static inline EngineDirectory *GetEngineSingleton() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

static inline MinimapMarkerManager *GetMarkerManager() {
    return GetEngineSingleton()->m_minimapMarkerManager;
}

class MinimapMarkerManager {
public:
    void DeleteWorldMarker(uint32_t markerId, bool immediate);
    void SetWorldMarkerPosition(uint32_t markerId, const Vec4f *pos);
    void SetWorldMarkerColour(uint32_t markerId, const Vec4f *colour);
    void SetWorldMarkerVisible(uint32_t markerId, int32_t visible);
    void SetWorldMarkerFadeState(uint32_t markerId, bool state);
};

#include "common/IActiveLifeBehaviour.h"

class GameVehicle {
public:
    void *m_vftable; // +0x00
    bool IsActive() const;
    const Mat44f *GetWorldMatrix();
    bool IsArtic() const;
    void RegisterDeletionListener(PointerArgHandle listener, int32_t priority);
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);
};

class ZapInputController : public ZapComponentBase {
public:
    uint8_t m_pad_14[0x30]; // total 0x44
    bool IsZapSpawnInProcess() const;
};

class PlayerZapState : public ZapComponentBase {
public:
    int32_t m_currentLevel;       // +0x14
    int32_t m_requestedLevel;     // +0x18
    int32_t m_level1C;            // +0x1C
    float   m_cameraLevelFloat;   // +0x20
    int32_t m_committedLevel;     // +0x24
    float   m_transitionProgress; // +0x28
    bool8_t m_flag2C;             // +0x2C
    bool8_t m_overrideAltitude;   // +0x2D
    uint8_t m_pad_2E[2];
};

class ZapCameraTargetController {
public:
    uint8_t m_pad_00[0x40];
    Vec4f   m_targetPos;          // +0x40
    float   m_groundHeightOffset; // +0x50
    uint8_t m_pad_54[0x34];       // total 0x88

    Vec4f GetTargetPos() const;
};

// ZapSelectorRangeTable provided by zap/ZapHelperTypes.h

struct ZapSettings {
    ZapLevelSettings      m_levels[9];          // +0x000..+0x2F3
    ZapSelectorRangeTable m_selectorRangeTable; // +0x2F4 (owner +0xE4C)
    uint8_t               m_pad_310[0x70];      // total 0x380
};

class PlayerZapController {
public:
    uint8_t                   m_pad_00[0xC4];
    ZapInputController        m_inputController;   // +0xC4 (0x44)
    uint8_t                   m_pad_108[0x294];
    PlayerZapState            m_zapState;          // +0x39C (0x30)
    ZapCameraTargetController m_cameraTargetCtrl;  // +0x3CC (0x88)
    uint8_t                   m_pad_454[0x704];
    ZapSettings               m_settings;          // +0xB58 (0x380)
    int32_t                   m_localId;           // +0xED8
    ZapCamera                *m_zapCamera;         // +0xEDC
    uint8_t                   m_pad_EE0[0x04];     // +0xEE0..+0xEE3 (PC 1.04 sizeof == 0xEE4)

    float GetZapSelectionRadius() const;
    void SetZapSelectionRadius(float value);
    float GetZapSelectionReleaseRadius() const;
    void SetZapSelectionReleaseRadius(float value);
    float GetZapSelectionRadiusHigherZap() const;
    void SetZapSelectionRadiusHigherZap(float value);
    float GetZapSelectionReleaseRadiusHigherZap() const;
    void SetZapSelectionReleaseRadiusHigherZap(float value);
    ZapCamera *GetZapCamera() const { return m_zapCamera; }
};

class ZapSpawnValidator : public ZapComponentBase {
public:
    virtual void Init(PlayerZapController *owner);
    virtual ~ZapSpawnValidator();
    virtual void Update();
    virtual void SetOwnerController(PlayerZapController *owner) {}
    virtual bool IsTargetNearValidRoad() { return false; }

    bool8_t  m_spawnActiveFlag;     // +0x14
    bool8_t  m_spawnInProgress;     // +0x15
    uint8_t  m_pad_16[2];
    float    m_clearDelaySec;       // +0x18
    float    m_lastBlockedTime;     // +0x1C
    uint32_t m_validMarkerHandle;   // +0x20
    uint32_t m_invalidMarkerHandle; // +0x24
    uint32_t m_markerState;         // +0x28

    int32_t IsZapSpawnActive() const;
    void InvokeLuaStartZap(GameVehicle *gv);
    void UpdateMarkerVisual(int32_t visible, uint32_t markerHandle, Vec4f pos, Vec4f colour);
    ZapSpawnValidator *ScalarDeletingDtor(uint32_t flags);
};

class ZapTargetSelector : public ZapComponentBase, public IActiveLifeBehaviour {
public:
    virtual void Init(PlayerZapController *owner);
    virtual ~ZapTargetSelector();
    virtual void SetEnabled(bool enabled);
    virtual void Update();

    GameVehicle *m_rayTargetVehicle;        // +0x18
    GameVehicle *m_overrideVehicle;         // +0x1C
    GameVehicle *m_candidateVehicle;        // +0x20
    float        m_candidateDwellTime;      // +0x24
    bool8_t      m_selectionSuppressed;     // +0x28
    bool8_t      m_prevSelectionSuppressed; // +0x29
    bool8_t      m_targetDirty;             // +0x2A
    uint8_t      m_pad_2B;

    void SetTarget(GameVehicle *veh, bool isOverride);
    bool IsCurrentTargetInRange() const;
    void ClearTargets();
    void CommitCandidateTarget(GameVehicleHandle candidate);
    GameVehicleHandle PickVehicleByCameraRay(const FixedVehicleList10 &candidates) const;
    GameVehicleHandle PickNearestVehicle(const FixedVehicleList10 &candidates) const;
    ZapTargetSelector *ScalarDeletingDtor(uint32_t flags);

    bool IsVehicleOnScreenAndInHeightBounds(GameVehicle *veh) const;
    bool IsVehicleWithinCityLockSafety(GameVehicle *veh) const;
    ZapRayHitResult IntersectVehicleOBB(GameVehicle *veh, const Vec4f &rayStart, const Vec4f &rayEnd) const;
    bool FindNearestVehicleInList(const FixedVehicleList10 &candidates, GameVehicleHandle *outVeh) const;
    void SelectBestVehicle();
};

extern lua_State *g_lua_State;

extern "C" {
void __cdecl lua_getfield(lua_State *L, int32_t idx, const char *k);
void __cdecl lua_createtable(lua_State *L, int32_t narr, int32_t nrec);
void __cdecl lua_pushstring(lua_State *L, const char *s);
void __cdecl lua_pushinteger(lua_State *L, int32_t n);
}
extern void __cdecl Lua_PushGameVehicle(lua_State *L, GameVehicleHandle gv);
extern void __cdecl lua_rawset(lua_State *L, int32_t idx);
extern int32_t __cdecl Lua_PCall(lua_State *L, int32_t nargs, int32_t nresults, int32_t errfunc);

struct VehicleListIter {
    const FixedVehicleList10::Link *m_node;

    VehicleListIter(const FixedVehicleList10::Link *n) : m_node(n) {}
    bool operator!=(const VehicleListIter &other) const { return m_node != other.m_node; }
    GameVehicle *const &operator*() const { return static_cast<const FixedVehicleList10::Node *>(m_node)->value; }
    VehicleListIter operator++(int) {
        VehicleListIter tmp = *this;
        m_node = m_node->next;
        return tmp;
    }
};

bool __cdecl FixedVehicleList_Contains(
    VehicleListIter begin,
    VehicleListIter end,
    GameVehicle *const &target);

#include <stddef.h>
#define DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT(cond, name) typedef char dsf_zap_selector_spawn_sa_##name[(cond) ? 1 : -1]
DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT(sizeof(ZapInputController) == 0x44, ZapInputController_size);
DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT(sizeof(PlayerZapState) == 0x30, PlayerZapState_size);
DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT(sizeof(ZapCameraTargetController) == 0x88, ZapCameraTargetController_size);
DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT(offsetof(ZapCameraTargetController, m_targetPos) == 0x40, ZapCameraTargetController_m_targetPos);
DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT(offsetof(ZapCameraTargetController, m_groundHeightOffset) == 0x50, ZapCameraTargetController_m_groundHeightOffset);
DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT(sizeof(ZapSpawnValidator) == 0x2C, ZapSpawnValidator_size);
DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT(sizeof(ZapTargetSelector) == 0x2C, ZapTargetSelector_size);
DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT(sizeof(ZapRayHitResult) == 0xC, ZapRayHitResult_size);
DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT(offsetof(ZapRayHitResult, m_param0) == 0, ZapRayHitResult_m_param0);
DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT(offsetof(ZapRayHitResult, m_score) == 4, ZapRayHitResult_m_score);
DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT(offsetof(ZapRayHitResult, m_hit) == 8, ZapRayHitResult_m_hit);
DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT(offsetof(EngineDirectory, m_minimapMarkerManager) == 0x764, EngineDirectory_m_minimapMarkerManager);
DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT(sizeof(ZapSettings) == 0x380, ZapSettings_size);
DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT(offsetof(ZapSettings, m_levels) == 0, ZapSettings_m_levels);
DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT(offsetof(ZapSettings, m_selectorRangeTable) == 0x2F4, ZapSettings_m_selectorRangeTable);
DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT(sizeof(PlayerZapController) == 0xEE4, PlayerZapController_size);
#undef DSF_ZAP_SELECTOR_SPAWN_STATIC_ASSERT

#endif // DSF_DECOMP_ZAP_SELECTOR_SPAWN_H
