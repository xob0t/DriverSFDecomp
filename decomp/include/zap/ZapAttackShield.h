#ifndef DSF_DECOMP_ZAP_ATTACK_SHIELD_H
#define DSF_DECOMP_ZAP_ATTACK_SHIELD_H

#include <stddef.h>
#include <math.h>
#include "dsf_decomp.h"
#include "zap/ZapShieldZoneMgr.h"
#include "zap/ZapComponentBase.h"

#pragma intrinsic(exp)

inline void * __cdecl operator new(size_t, void *p) {
    return p;
}

inline void __cdecl operator delete(void *, void *) {
}

struct Vec4fInit : public Vec4f {
    Vec4fInit() {}
    Vec4fInit(float vx, float vy, float vz, float vw) {
        x = vx;
        y = vy;
        z = vz;
        w = vw;
    }
};

class GameVehicle;
class PlayerZapController;

struct GameVehicleHandle {
    GameVehicle *ptr;
    GameVehicleHandle() {}
    GameVehicleHandle(GameVehicle *p) : ptr(p) {}
    GameVehicleHandle(const GameVehicleHandle &other) : ptr(other.ptr) {}
};

struct lua_State;

class MinimapMarkerManager {
public:
    void DeleteWorldMarker(uint32_t handle, bool unk);
    void SetWorldMarkerVisible(uint32_t handle, bool visible);
    void SetWorldMarkerScale(uint32_t handle, const Vec4f *scale);
};

class CityLockManager {
public:
    uint8_t m_pad_00[0x18];
    Vec4f   m_maskUvTransform; // +0x18

    void RestoreCameraFocusTracking();
};

class OneShotSoundManager {
public:
    uint32_t PlayMotionByEventId(uint32_t eventId, int32_t playerIndex, bool8_t preventDuplicate);
    uint32_t PlayUIOrCountdownByEventId(uint32_t eventId, bool8_t preventDuplicate);
    void PostStopEvent(uint32_t handle, uint32_t eventHash);
    bool IsPlaying(uint32_t handle);
};

class NetworkClock {
public:
    uint8_t m_pad_00[0x0C];
    float   m_simTimeSec; // +0x0C

    float GetSimTimeSec() const { return m_simTimeSec; }
};

class Engine {
public:
    uint8_t                        m_pad_000[0x584];
    NetworkClock                  *m_networkClock;         // +0x584
    uint8_t                        m_pad_588[0x104];
    CityLockManager               *m_cityLockManager;      // +0x68C
    uint8_t                        m_pad_690[0x98];
    OneShotSoundManager * volatile m_oneShotSoundManager;  // +0x728
    uint8_t                        m_pad_72C[0x38];
    MinimapMarkerManager          *m_minimapMarkerManager; // +0x764

    static Engine *s_instance;
    static Engine * __cdecl GetSingleton();

    static Engine *Get() {
        if (s_instance == 0) {
            s_instance = GetSingleton();
        }
        return s_instance;
    }

    MinimapMarkerManager *GetMinimapMarkerManager() const {
        return m_minimapMarkerManager;
    }

    OneShotSoundManager *GetOneShotSoundManager() const {
        return m_oneShotSoundManager;
    }

    CityLockManager *GetCityLockManager() const {
        return m_cityLockManager;
    }
};

typedef char assert_city_lock_manager[offsetof(Engine, m_cityLockManager) == 0x68C ? 1 : -1];
typedef char assert_one_shot_manager[offsetof(Engine, m_oneShotSoundManager) == 0x728 ? 1 : -1];
typedef char assert_marker_manager[offsetof(Engine, m_minimapMarkerManager) == 0x764 ? 1 : -1];

class MenuController {
public:
    virtual void vslot0() = 0;
    virtual void vslot1() = 0;
    virtual void vslot2() = 0;
    virtual void vslot3() = 0;
    virtual void vslot4() = 0;
    virtual void vslot5() = 0;
    virtual void SetIntProperty(const char *name, int32_t value) = 0; // +0x18
};

inline ZapShieldZoneMgr::ZapShieldZoneMgr() {
    m_center = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_radius = 0.0f;
    m_blockZapEnabled = 0;
    m_isCreated = 0;
    m_worldMarkerHandle = 0xFFFFFFFFu;
}

class IVehicleDeletionListener {
public:
    virtual void OnVehicleDeleted(GameVehicle *veh) = 0;
    ~IVehicleDeletionListener() {}
};

struct IntrusiveCallbackNode {
    IntrusiveCallbackNode *next;
    IntrusiveCallbackNode *prev;
    void                  *fn;

    ~IntrusiveCallbackNode() {
        prev->next = next;
        next->prev = prev;
    }
};

template <typename T, int Capacity>
struct ZapFixedPoolList {
    IntrusiveNode<T>         *pool_free_head;
    uint32_t                  free_count;
    uint32_t                  active_count;
    IntrusiveNode<T>          nodes[Capacity];
    IntrusiveListSentinel<T>  sentinel;

    void PushBack(const T &val);
};

class ZapAttackController;

struct VehicleDeletionListenerHandle {
    IVehicleDeletionListener *ptr;
    VehicleDeletionListenerHandle(ZapAttackController *ctrl);
};

class ZapAttackController : public ZapComponentBase, public IVehicleDeletionListener {
public:
    IntrusiveCallbackNode        m_globalEventNode;          // +0x18
    uint8_t                      m_pad_24[0x80];
    int32_t                      m_postAttackCooldownTicks;  // +0xA4
    uint8_t                      m_pad_A8[0xB4];
    bool8_t                      m_beingAttackedSoundActive; // +0x15C
    uint8_t                      m_pad_15D[0x33];
    int32_t                      m_luaCallbackRefs[4];       // +0x190
    uint32_t                     m_soundHandles[4];          // +0x1A0
    uint8_t                      m_pad_1B0[0x04];
    ZapFixedPoolList<uint8_t, 8> m_attackerHudQueue;         // +0x1B4 (sentinel @ +0x220)
    float                        m_hudCursorTimer;           // +0x228
    int32_t                      m_hudCursorState;           // +0x22C

    // Implicit virtual destructor matches compiler-generated scalar deleting destructor 0x007CD640
    ZapAttackController *ScalarDeletingDtor(uint8_t flags);

    void SetHudCursorState(int32_t state);
    bool HasQueuedAttacker(uint8_t attackerId) const;
    void InvokeLuaReticuleOffVehicle(GameVehicleHandle gv);
    void InvokeLuaReticuleOnVehicle(GameVehicleHandle gv);
    void StartChargeLoopSound();
    void StopChargeLoopSound();
    void StartWindupSound();
    void StopBeingAttackedSound();
    void StopWindupSound(bool firedSuccessfully);
    void BeginCharge();
    bool IsVehicleFullyLockedOn(GameVehicleHandle gv);
    void ZapAttackCancel();

    void SetMoodFocusOverride(int32_t mode, bool immediate);
    GameVehicleHandle RaycastTargetVehicle();
    void CancelAndReset();
};

class SigmoidCurve {
public:
    float m_bias;       // +0x00
    float m_steepness;  // +0x04
    float m_domainMin;  // +0x08
    float m_domainMax;  // +0x0C
    float m_domainSpan; // +0x10
    float m_normMin;    // +0x14
    float m_normMax;    // +0x18
    float m_invRange;   // +0x1C

    void SetParams(float bias, float steepness);
};

class VehicleNetSync {
public:
    uint8_t m_pad_00[0x48];
    float   m_lastSyncTimestamp; // +0x48
    uint8_t m_pad_4C[0x09];
    bool8_t m_syncDirty;         // +0x55

    void ResetSyncFlagAndTimestamp();
};

extern Vec4f g_cityLockDefaultOverlayUV;
extern lua_State *g_luaState;

extern void __cdecl GameAllocator_Free(void *ptr);
extern MenuController * __cdecl MenuRegistry_GetControllerByName(const char *name);
extern void __cdecl lua_pushinteger(lua_State *L, int32_t n);
extern void __cdecl lua_gettable(lua_State *L, int32_t idx);
extern void __cdecl Lua_PushGameVehicle(lua_State *L, GameVehicleHandle gv);
extern int32_t __cdecl Lua_PCall(lua_State *L, int32_t nargs, int32_t nresults, int32_t errfunc);
extern void __cdecl CallLuaFunction(const char *funcName, const char *sig, ...);

#endif // DSF_DECOMP_ZAP_ATTACK_SHIELD_H
