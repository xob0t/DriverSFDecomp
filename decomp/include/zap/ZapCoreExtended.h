#ifndef DSF_SPIKE_ZAP_REM_A_H
#define DSF_SPIKE_ZAP_REM_A_H

#include "dsf_decomp.h"
#include "common/LaggedFibRng.h"
#include "zap/ZapShieldZoneMgr.h"
#include "zap/ZapCameraHandle.h"
#include "common/DeletionListenerPtr.h"
#include "network/ObjPtrHandle.h"
#include "zap/ZapComponentBase.h"
#include "zap/ZapVehiclePool.h"
#include "camera/CameraPtr.h"
#include "zap/ZapLevelSettings.h"
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <float.h>

#pragma intrinsic(fmod)

inline void * __cdecl operator new(size_t, void *p) { return p; }
inline void __cdecl operator delete(void *, void *) {}

#define DSF_ASSERT(expr) __assume(expr)
#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_sa_##name[(cond) ? 1 : -1]

class GameVehicle;
class RoadSegment;
class PlayerZapController;
class Camera;
class SNV;
struct lua_State;

static inline Vec4f Vec4Make(float vx, float vy, float vz, float vw) {
    Vec4f v;
    v.x = vx;
    v.y = vy;
    v.z = vz;
    v.w = vw;
    return v;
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

struct ZapLevel {
    static const ZapLevel Zero;
    static const ZapLevel One;
    static const ZapLevel Two;
    static const ZapLevel Three;
    static const ZapLevel Four;
    static const ZapLevel Five;
    static const ZapLevel Six;
    static const ZapLevel Seven;
    static const ZapLevel Eight;

    int32_t m_value;

    ZapLevel() {}
    ZapLevel(const ZapLevel &rhs) : m_value(rhs.m_value) {}
    explicit ZapLevel(int32_t v) : m_value(v) {}

    static bool IsValidValue(int32_t v) {
        return (v >= 0 && v <= Five.m_value) ||
               v == Six.m_value ||
               v == Seven.m_value ||
               v == Eight.m_value;
    }

    __forceinline ZapLevel &operator=(const ZapLevel &rhs) {
        if (this != &rhs) {
            if (IsValidValue(rhs.m_value)) {
                m_value = rhs.m_value;
            }
        }
        return *this;
    }

    bool operator==(const ZapLevel &rhs) const { return m_value == rhs.m_value; }
    bool operator!=(const ZapLevel &rhs) const { return m_value != rhs.m_value; }
    bool operator<(const ZapLevel &rhs) const { return m_value < rhs.m_value; }
    bool operator>(const ZapLevel &rhs) const { return m_value > rhs.m_value; }

    __declspec(noinline) ZapLevel operator++();
    __declspec(noinline) ZapLevel operator--();
};

typedef WeakHandle<GameVehicle> GameVehicleHandle;
typedef WeakHandle<Camera>      CameraHandle;
typedef WeakHandle<SNV>         SNVHandle;

struct SpatialRoadProxy {
    uint8_t      m_pad_00[0x78];
    RoadSegment *m_roadSegment; // +0x78
};

class IVehicleDeletionListener {
public:
    virtual ~IVehicleDeletionListener() {}
    virtual void OnVehicleDeleted(GameVehicle *veh) = 0;
};

class GameVehicle {
public:
    WeakHandle<SpatialRoadProxy> GetSpatialRoadProxy() const;
    bool IsActive() const;
    const Mat44f *GetWorldMatrix();
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);
    void SetZapAttackGlowAlpha(float alpha);
    void SetZapAttackGlowEnabled(bool enabled);
};

struct ZeroVec4 {
    uint32_t m_bits[4];
    ZeroVec4() {
        m_bits[0] = 0;
        m_bits[1] = 0;
        m_bits[2] = 0;
        m_bits[3] = 0;
    }
};

class RoadSegment {
public:
    float m_totalLength; // +0x00

    void GetFrameAtDistanceInPlace(Mat44f *outMat, float distance, const ZeroVec4 *inPos);
    void *GetJunction(int32_t endIndex);
};

class Camera {
public:
    uint8_t m_pad_000[0x4BC];
    float   m_zapTargetHeight; // +0x4BC
    float   m_orbitYawRad;     // +0x4C0
    uint8_t m_pad_4C4[0x20];
    bool    m_zapHeightDirty;  // +0x4E4

    const Mat44f &GetMatrix() const;
    void SetPrevMatrix(const Mat44f &mat);
    float GetNearZ() const;
    float GetFarZ() const;
    void SetNearZ(float z);
    void SetFarZ(float z);

    void SetZapTargetHeight(float h) {
        m_zapTargetHeight = h;
        m_zapHeightDirty = true;
    }
};

// ZapTransitionEnterL0.h supplies the public Camera base. Only the base is used here.
class ZapCamera : public Camera {};

class CameraSystem {
public:
    CameraPtr GetCameraByViewport(int32_t viewportId);
};

class ShiftCoronaRenderer {
public:
    void SetPanOffset(Vec4f offset);
    void SetModeTransition(uint32_t targetMode, float duration, bool resetProgress);
    void SetVisible(bool visible);
};

struct CityStateSlot {
    uint8_t              m_pad_00[0x0C];
    ShiftCoronaRenderer *m_coronaRenderer; // +0x0C
    uint8_t              m_pad_10[0x2EA0]; // total 0x2EB0

    ShiftCoronaRenderer *GetCoronaRenderer() const {
        ShiftCoronaRenderer *p = m_coronaRenderer;
        DSF_ASSERT(p != 0);
        return p;
    }
};
DSF_STATIC_ASSERT(sizeof(CityStateSlot) == 0x2EB0, CityStateSlot_size);

class SoundTransitionAmbienceService {
public:
    void PlayZapZoomDeniedSound(bool isZoomOut);
};

class OneShotSoundManager {
public:
    uint32_t PlayUIOrCountdownByEventId(uint32_t eventId, bool8_t preventDuplicate);
    void Stop(uint32_t handle);
    uint32_t PlayAtPositionByEventId(uint32_t eventId, const Vec4f *pos, const Vec4f *fwd, const Vec4f *vel, int32_t p5, bool p6);
    void UpdatePosition(uint32_t handle, const Vec4f *pos, const Vec4f *fwd, const Vec4f *vel);
};

class MinimapMarkerManager {
public:
    void SetWorldMarkerVisible(uint32_t handle, bool visible);
    void SetWorldMarkerPosition(uint32_t handle, const Vec4f *pos);
    void SetWorldMarkerScale(uint32_t handle, const Vec4f *scale);
    void SetWorldMarkerColour(uint32_t handle, const Vec4f *colour);
};

class CityLockManager {
public:
    void SetShaderFocusOverride(Vec4f focusPos);
};

class SNV {
public:
    uint8_t m_pad_00[0x10];
    int32_t m_snvId;               // +0x10
    uint8_t m_pad_14[0xA8];
    int32_t m_trafficLaneTrackId;  // +0xBC
    int32_t m_trafficVehicleIndex; // +0xC0
};

class SNVMgr {
public:
    SNVHandle FindById(uint32_t id);
    ObjPtrHandle<SNV> FindByGameVehicle(ObjPtrHandle<GameVehicle> veh);
};

class NetworkController {
public:
    void DBGSendMSG(const void *msg, bool reliable, uint8_t targetPlayer);
};

class PlayerGamePlay {
public:
    uint8_t m_pad_00[4];
    uint8_t m_localPlayerIds[2]; // +0x04
    uint8_t m_pad_06[6];         // +0x06..+0x0B, Zap's view ends partway through the active flags

    uint8_t GetLocalPlayerId() const { return m_localPlayerIds[0]; }
    char *GetPlayerName(uint8_t playerId);
};

DSF_STATIC_ASSERT(offsetof(PlayerGamePlay, m_localPlayerIds) == 0x04, off_zap_player_ids);
DSF_STATIC_ASSERT(sizeof(((PlayerGamePlay *)0)->m_localPlayerIds) == 2, size_zap_player_ids);
DSF_STATIC_ASSERT(offsetof(PlayerGamePlay, m_pad_06) == 0x06, off_zap_player_tail);
DSF_STATIC_ASSERT(sizeof(PlayerGamePlay) == 0x0C, size_zap_player_prefix);

class SpriteRes {
public:
    void *GetTextureSlot();
};

struct SpriteNode {
    uint8_t    m_pad_00[0x1C];
    SpriteRes *m_spriteRes; // +0x1C
};

struct TextureSlotHandle {
    void *ptr;
    TextureSlotHandle(void *p) : ptr(p) {}
    TextureSlotHandle(const TextureSlotHandle &o) : ptr(o.ptr) {}
};

class MenuScreenLayout {
public:
    virtual void vslot0() = 0;
    virtual void vslot1() = 0;
    virtual void vslot2() = 0;
    virtual void vslot3() = 0;
    virtual void vslot4() = 0;
    virtual SpriteNode *FindSprite(const char *name, int32_t a, int32_t b) = 0; // +0x14
};

struct MenuSceneNode {
    uint8_t           m_pad_00[0x280];
    MenuScreenLayout *m_layout; // +0x280
};

class MenuController {
public:
    virtual void vslot0() = 0;
    virtual void vslot1() = 0;
    virtual void vslot2() = 0;
    virtual void vslot3() = 0;
    virtual void vslot4() = 0;
    virtual void vslot5() = 0;
    virtual void SetIntProperty(const char *name, int32_t value) = 0; // +0x18
    virtual void vslot7() = 0;
    virtual void vslot8() = 0;
    virtual void vslot9() = 0;
    virtual void vslot10() = 0;
    virtual void SetStringProperty(const char *name, const char *val) = 0; // +0x2C

    MenuSceneNode *GetSceneNode() const {
        MenuSceneNode *p = m_sceneNode;
        DSF_ASSERT(p != 0);
        return p;
    }

    uint8_t        m_pad_04[0x04];
    MenuSceneNode *m_sceneNode; // +0x08
};

class OnlineIconManager {
public:
    int32_t GetPlayerIconId(uint8_t playerId);
    void BindToTextureSlot(TextureSlotHandle slot, int32_t iconId);
};

class Engine {
public:
    uint8_t                         m_pad_000[0x284];
    SoundTransitionAmbienceService *m_soundTransitionAmbienceService; // +0x284
    uint8_t                         m_pad_288[0xAC];
    CityStateSlot                  *m_cityState;                      // +0x334
    uint8_t                         m_pad_338[0x10];
    CameraSystem                   *m_cameraSystem;                   // +0x348
    uint8_t                         m_pad_34C[0x44];
    OnlineIconManager              *m_onlineIconManager;              // +0x390
    uint8_t                         m_pad_394[0x1F4];
    NetworkController              *m_netzNetworkController;          // +0x588
    uint8_t                         m_pad_58C[0xCC];
    SNVMgr                         *m_snvManager;                     // +0x658
    uint8_t                         m_pad_65C[0x1C];
    PlayerZapController            *m_zapController;                  // +0x678
    uint8_t                         m_pad_67C[0x10];
    CityLockManager                *m_cityLockManager;                // +0x68C
    uint8_t                         m_pad_690[0x98];
    OneShotSoundManager            *m_oneShotSoundManager;            // +0x728
    uint8_t                         m_pad_72C[0x10];
    PlayerGamePlay                 *m_playerGamePlayManager;          // +0x73C
    uint8_t                         m_pad_740[0x24];
    MinimapMarkerManager           *m_minimapMarkerManager;           // +0x764

    static Engine *s_instance;
    static Engine * __cdecl GetSingletonSlow();

    static inline Engine *Get() {
        if (s_instance == 0) {
            s_instance = GetSingletonSlow();
        }
        return s_instance;
    }

    SoundTransitionAmbienceService *GetSoundTransitionAmbienceService() const {
        SoundTransitionAmbienceService *p = m_soundTransitionAmbienceService;
        DSF_ASSERT(p != 0);
        return p;
    }

    CityStateSlot *GetCityStateArray() const {
        CityStateSlot *p = m_cityState;
        DSF_ASSERT(p != 0);
        return p;
    }

    CameraSystem *GetCameraSystem() const {
        CameraSystem *p = m_cameraSystem;
        DSF_ASSERT(p != 0);
        return p;
    }

    OnlineIconManager *GetOnlineIconManager() const {
        OnlineIconManager *p = m_onlineIconManager;
        DSF_ASSERT(p != 0);
        return p;
    }

    NetworkController *GetNetzNetworkController() const {
        NetworkController *p = m_netzNetworkController;
        DSF_ASSERT(p != 0);
        return p;
    }

    SNVMgr *GetSNVManager() const {
        SNVMgr *p = m_snvManager;
        DSF_ASSERT(p != 0);
        return p;
    }

    CityLockManager *GetCityLockManager() const {
        CityLockManager *p = m_cityLockManager;
        DSF_ASSERT(p != 0);
        return p;
    }

    CityLockManager *ReadCityLockManager() const {
        return *const_cast<CityLockManager * const volatile *>(&m_cityLockManager);
    }

    OneShotSoundManager *GetOneShotSoundManager() const {
        OneShotSoundManager *p = m_oneShotSoundManager;
        DSF_ASSERT(p != 0);
        return p;
    }

    PlayerGamePlay *GetPlayerGamePlayManager() const {
        PlayerGamePlay *p = m_playerGamePlayManager;
        DSF_ASSERT(p != 0);
        return p;
    }

    PlayerGamePlay *ReadPlayerGamePlayManager() const {
        return *const_cast<PlayerGamePlay * const volatile *>(&m_playerGamePlayManager);
    }

    MinimapMarkerManager *GetMinimapMarkerManager() const {
        MinimapMarkerManager *p = m_minimapMarkerManager;
        DSF_ASSERT(p != 0);
        return p;
    }

    static inline CityStateSlot *GetCityState(int32_t localId) {
        return &Get()->GetCityStateArray()[localId];
    }

    static inline CameraPtr GetViewportCamera(int32_t localId) {
        return Get()->GetCameraSystem()->GetCameraByViewport(localId);
    }
};
DSF_STATIC_ASSERT(offsetof(Engine, m_soundTransitionAmbienceService) == 0x284, off_eng_sound_amb);
DSF_STATIC_ASSERT(offsetof(Engine, m_cityState) == 0x334, off_eng_citystate);
DSF_STATIC_ASSERT(offsetof(Engine, m_cameraSystem) == 0x348, off_eng_camsys);
DSF_STATIC_ASSERT(offsetof(Engine, m_onlineIconManager) == 0x390, off_eng_icon);
DSF_STATIC_ASSERT(offsetof(Engine, m_netzNetworkController) == 0x588, off_eng_netz);
DSF_STATIC_ASSERT(offsetof(Engine, m_snvManager) == 0x658, off_eng_snv);
DSF_STATIC_ASSERT(offsetof(Engine, m_zapController) == 0x678, off_eng_zap);
DSF_STATIC_ASSERT(offsetof(Engine, m_cityLockManager) == 0x68C, off_eng_citylock);
DSF_STATIC_ASSERT(offsetof(Engine, m_oneShotSoundManager) == 0x728, off_eng_oneshot);
DSF_STATIC_ASSERT(offsetof(Engine, m_playerGamePlayManager) == 0x73C, off_eng_pgp);
DSF_STATIC_ASSERT(offsetof(Engine, m_minimapMarkerManager) == 0x764, off_eng_minimap);

// ---- FloatArrayIter ----
struct FloatArrayIter {
    float  *m_data;
    int32_t m_index;

    Vec4f *DivSplatVec4(Vec4f *out, const FloatArrayIter *other) const;
};

// ---- ZapAutoPilot ----
struct RouteStep {
    RoadSegment *m_roadSegment;
    uint32_t     m_direction;
};

struct ZapAutoPilotRoute {
    RouteStep m_steps[8];
    uint32_t  m_count;
};

class ZapAutoPilot {
public:
    LaggedFibRng      m_rng;                     // +0x00
    int32_t           m_autopilotMode;           // +0x48
    ZapAutoPilotRoute m_plannedRoute;            // +0x4C
    Vec4f             m_destinationPos;          // +0x90
    Vec4f             m_currentPos;              // +0xA0
    Mat44f            m_lookaheadNear;           // +0xB0
    Mat44f            m_lookaheadFar;            // +0xF0
    RoadSegment      *m_destinationRoadSegment;  // +0x130
    RoadSegment      *m_currentRoadSegment;      // +0x134
    uint32_t          m_roadDirection;           // +0x138
    float             m_distanceAlongRoad;       // +0x13C
    void             *m_activeJunctionTurn;      // +0x140
    uint8_t           m_pad_144[0x24];           // +0x144..+0x167
    int32_t           m_vehicleFollowTimerTicks; // +0x168
    GameVehicle      *m_followedVehicle;         // +0x16C
    float             m_followedVehicleZapTimer; // +0x170
    GameVehicle      *m_targetVehicle;           // +0x174

    void ResolveDirectionToTargetVehicle();
    void CheckTargetVehicleProximityCapture();
    void Reset();
    void UpdateFreeRoamMode();
    void UpdateTargetChaseMode();
    void Update();
};
DSF_STATIC_ASSERT(offsetof(ZapAutoPilot, m_autopilotMode) == 0x48, off_ap_mode);
DSF_STATIC_ASSERT(offsetof(ZapAutoPilot, m_currentPos) == 0xA0, off_ap_pos);
DSF_STATIC_ASSERT(offsetof(ZapAutoPilot, m_currentRoadSegment) == 0x134, off_ap_seg);
DSF_STATIC_ASSERT(offsetof(ZapAutoPilot, m_vehicleFollowTimerTicks) == 0x168, off_ap_ticks);
DSF_STATIC_ASSERT(offsetof(ZapAutoPilot, m_targetVehicle) == 0x174, off_ap_target);

// ---- RoadNavProbeResult & ZapRoadTracker ----
struct RoadNavProbeResult {
    Vec4f    m_vec00;        // +0x00 (0,0,0,1)
    Vec4f    m_closestPoint; // +0x10 (FLT_MAX, FLT_MAX, FLT_MAX, 1)
    Vec4f    m_vec20;        // +0x20 (1,0,0,0)
    Vec4f    m_vec30;        // +0x30 (0,0,0,1)
    uint16_t m_roadId;       // +0x40 (0xFFFF)
    bool8_t  m_isValid;      // +0x42 (0)
    uint8_t  m_pad_43;

    __declspec(noinline) RoadNavProbeResult();
    const Vec4f *GetClosestPointPtr() const {
        const Vec4f *p = &m_closestPoint;
        DSF_ASSERT(p != 0);
        return p;
    }
    const Vec4f &GetClosestPoint() const { return m_closestPoint; }
};
DSF_STATIC_ASSERT(sizeof(RoadNavProbeResult) == 0x44, RoadNavProbeResult_size);

struct ZapRoadProjection {
    float        m_distanceAlongRoad; // +0x00
    float        m_lateralOffset;     // +0x04
    Vec4f        m_position;          // +0x08
    ZeroVec4     m_tangent;           // +0x18
    RoadSegment *m_roadSegment;       // +0x28
    uint16_t     m_roadId;            // +0x2C
    uint8_t      m_pad_2E[2];         // +0x2E (size 0x30)

    ZapRoadProjection() {}
};
DSF_STATIC_ASSERT(sizeof(ZapRoadProjection) == 0x30, ZapRoadProjection_size);

class ZapRoadTracker : public ZapComponentBase {
public:
    RoadNavProbeResult m_lastProbeResult;  // +0x14..+0x57
    ZapRoadProjection  m_roadProjection0;  // +0x58..+0x87
    ZapRoadProjection  m_roadProjection1;  // +0x88..+0xB7
    uint32_t           m_fieldB8;          // +0xB8 (0xC)
    uint32_t           m_fieldBC;          // +0xBC (2)

    ZapRoadTracker();
    virtual void Init(PlayerZapController *owner);
    virtual ~ZapRoadTracker();
    virtual void Update();

    void ProjectPointToRoad(Vec4f pt, bool8_t findOverlap, ZapRoadProjection *outProj, int32_t flags);
};
DSF_STATIC_ASSERT(sizeof(ZapRoadTracker) == 0xC0, ZapRoadTracker_size);

// ---- ZapInputController ----
class ZapInputController : public ZapComponentBase {
public:
    uint8_t m_pad_14[0x0C];
    bool8_t m_zapInHoldPreviewActive; // +0x20 (PlayerZapController +0xE4)
    bool8_t m_field21;                // +0x21 (PlayerZapController +0xE5)
    uint8_t m_pad_22[0x22];           // total 0x44

    float GetPanX() const;
    float GetPanY() const;
    bool8_t IsZoomOutTriggered() const;
    bool8_t IsZoomInTriggered() const;
    bool8_t IsZapAttackTriggered() const;

    bool IsPreviewInactive() const {
        return !m_zapInHoldPreviewActive && !m_field21;
    }
};
DSF_STATIC_ASSERT(sizeof(ZapInputController) == 0x44, ZapInputController_size);

// ---- AsymmetricFloatFilter ----
struct AsymmetricFloatFilter {
    float m_current;  // +0x00
    float m_target;   // +0x04
    float m_lerpUp;   // +0x08
    float m_lerpDown; // +0x0C

    void StepTo(float target) {
        m_target = target;
        float rate = (target - m_current > 0.0f) ? m_lerpUp : m_lerpDown;
        m_current = m_current - (m_current - target) * rate;
    }
};

// ---- ZapAttackController ----
struct ZapAttackPayload {
    uint8_t m_byte0;
    uint8_t m_byte1;
    uint8_t m_pad[2];
    float   m_float4;
};

struct NetMsg_ZapAttackAction {
    void   **m_vftable;             // +0x00
    uint8_t  m_msgId;               // +0x04 (0x1E)
    uint8_t  m_pad_05[3];
    uint8_t  m_attackType;          // +0x08
    uint8_t  m_pad_09[3];
    uint32_t m_targetSnvId;         // +0x0C
    int32_t  m_trafficLaneTrackId;  // +0x10
    int32_t  m_trafficVehicleIndex; // +0x14
    uint8_t  m_payload0;            // +0x18
    uint8_t  m_payload1;            // +0x19
    uint8_t  m_payloadPct;          // +0x1A
    uint8_t  m_pad_1B;

    void SetPayload(ZapAttackPayload *p) {
        if (p != 0) {
            m_payload0 = p->m_byte0;
            m_payload1 = p->m_byte1;
            m_payloadPct = (uint8_t)(int32_t)(p->m_float4 * 100.0f);
        } else {
            m_payload0 = 0;
            m_payload1 = 0;
            m_payloadPct = 0;
        }
    }
};

struct NetMsg_ZapAttackTargetState {
    void   **m_vftable;     // +0x00
    uint8_t  m_msgId;       // +0x04 (0x1D)
    uint8_t  m_pad_05[3];
    uint32_t m_targetSnvId; // +0x08
    uint8_t  m_stateByte;   // +0x0C
    uint8_t  m_pad_0D[3];
};

struct ZapAttackSlot {
    GameVehicle *m_target;
    uint32_t     m_field04;
    uint32_t     m_state;
};

class ZapAttackController : public ZapComponentBase, public IVehicleDeletionListener {
public:
    uint8_t               m_globalEventNode[0x0C];     // +0x18
    ZapAttackSlot         m_attackerSlots[8];          // +0x24..+0x83
    int32_t               m_state;                     // +0x84 (PlayerZapController +0x18C)
    AsymmetricFloatFilter m_fovSmoother;               // +0x88..+0x97
    uint8_t               m_pad_98[0x08];              // +0x98..+0x9F
    uint32_t              m_chargeTicks;               // +0xA0
    int32_t               m_postAttackCooldownTicks;   // +0xA4
    uint8_t               m_pad_A8[0x0C];              // +0xA8..+0xB3
    float                 m_reticleChargeScale;        // +0xB4
    uint8_t               m_pad_B8[0x1C];              // +0xB8..+0xD3
    bool8_t               m_hasReticleTarget;          // +0xD4
    bool8_t               m_overchargeShakeMode;       // +0xD5
    bool8_t               m_wasLocalPlayerAttacked;    // +0xD6
    uint8_t               m_pad_D7;
    float                 m_lastBeingAttackedMoodT;    // +0xD8
    float                 m_chargePanDamping;          // +0xDC
    float                 m_chargeZoomRate;            // +0xE0
    uint8_t               m_pad_E4[0x78];              // +0xE4..+0x15B
    bool8_t               m_beingAttackedSoundActive;  // +0x15C
    uint8_t               m_pad_15D[0x17];             // +0x15D..+0x173
    float                 m_savedLevel1CamParams[2];   // +0x174..+0x17B
    GameVehicle          *m_targetVehicle;             // +0x17C
    uint8_t               m_pad_180[0x10];             // +0x180..+0x18F
    int32_t               m_luaCallbackRefs[4];        // +0x190..+0x19F
    uint32_t              m_soundHandles[4];           // +0x1A0..+0x1AF
    uint8_t               m_pad_1B0[0x78];             // +0x1B0..+0x227
    float                 m_hudCursorTimer;            // +0x228
    int32_t               m_hudCursorState;            // +0x22C

    bool IsIdleOrDone() const { return m_state == 0 || m_state == 6; }

    void BroadcastAttackEvent(uint32_t attackType, uint32_t targetId, bool isVehicleOrFlag, ZapAttackPayload *payload);
    void ShowAttackerHudIndicator(uint8_t playerId);
    void UpdateBeingAttackedSound(Vec4f pos);
    void UpdateIdle();
    void SetLocalAttackTargetAndBroadcast(GameVehicleHandle target, uint32_t state);
    void CancelAndReset();
    virtual void Update();
    virtual void OnVehicleDeleted(GameVehicle *veh);

    void BeginCharge();
    void SetPlayerAttackTargetState(uint8_t playerId, GameVehicle *target, uint32_t state);
    void SetMoodFocusOverride(int32_t mode, bool immediate);
    void StopWindupSound(bool firedSuccessfully);
    void UpdateFovAndImpactMarker();
    void StartChargeLoopSound();
    void StopChargeLoopSound();
    void UpdateWindup();
    void UpdateCharging();
    void ResolveAttack();
};
DSF_STATIC_ASSERT(sizeof(ZapAttackController) == 0x230, ZapAttackController_size);
DSF_STATIC_ASSERT(offsetof(ZapAttackController, m_state) == 0x84, off_atk_state);
DSF_STATIC_ASSERT(offsetof(ZapAttackController, m_chargePanDamping) == 0xDC, off_atk_dc);
DSF_STATIC_ASSERT(offsetof(ZapAttackController, m_savedLevel1CamParams) == 0x174, off_atk_saved);
DSF_STATIC_ASSERT(offsetof(ZapAttackController, m_targetVehicle) == 0x17C, off_atk_target);
DSF_STATIC_ASSERT(offsetof(ZapAttackController, m_hudCursorState) == 0x22C, off_atk_hud);

// ---- ZapTargetSelector ----
class ZapTargetSelector : public ZapComponentBase {
public:
    uint8_t m_pad_14[0x14];
    bool8_t m_selectionSuppressed; // +0x28 (PlayerZapController +0x360)
    uint8_t m_pad_29[3];           // total 0x2C

    void ClearTargets();
};
DSF_STATIC_ASSERT(sizeof(ZapTargetSelector) == 0x2C, ZapTargetSelector_size);

// ---- PlayerZapTransitionMgr ----
class PlayerZapTransitionMgr : public ZapComponentBase {
public:
    int32_t m_state; // +0x14 (PlayerZapController +0x378)
    uint8_t m_pad_18[0x20]; // total 0x38
};
DSF_STATIC_ASSERT(sizeof(PlayerZapTransitionMgr) == 0x38, PlayerZapTransitionMgr_size);

// ---- PlayerZapState ----
class PlayerZapState : public ZapComponentBase {
public:
    ZapLevel m_currentLevel;       // +0x14
    ZapLevel m_requestedLevel;     // +0x18
    ZapLevel m_level1C;            // +0x1C
    float    m_cameraLevelFloat;   // +0x20
    ZapLevel m_committedLevel;     // +0x24
    float    m_transitionProgress; // +0x28
    bool8_t  m_flag2C;             // +0x2C
    bool8_t  m_overrideAltitude;   // +0x2D
    uint8_t  m_pad_2E[2];

    virtual void Init(PlayerZapController *owner);
    virtual ~PlayerZapState() {}
    virtual void Update();
    ZapLevel GetCurrentLevel() const;
    ZapLevel GetRequestedLevel() const;
    bool StepRequestedLevelUp();
    bool StepRequestedLevelDown();
    void ProcessZoomInput();
    void ForceLevelAndProgress(ZapLevel current, ZapLevel requested, float progress, bool abortTransition);
    void SnapToLevel(ZapLevel level, bool emitArriveEvent, bool abortTransition);
    void SetCurrentLevel(ZapLevel level);
    PlayerZapState *ScalarDeletingDtor(uint8_t flags);
};
DSF_STATIC_ASSERT(sizeof(PlayerZapState) == 0x30, PlayerZapState_size);

// ---- ZapCameraTargetController ----
class ZapCameraTargetController : public ZapComponentBase {
public:
    uint8_t m_pad_14[0x74]; // total 0x88

    bool8_t IsTargetOverClearRoad() const;
};
DSF_STATIC_ASSERT(sizeof(ZapCameraTargetController) == 0x88, ZapCameraTargetController_size);

// ---- ZapShiftTargetVisual & ZapClipPlaneController & ZapVisualController ----
class ZapShiftTargetVisual {
public:
    virtual ~ZapShiftTargetVisual();
};

extern int32_t __cdecl ClassFactory_ClassOf(const void *obj);
extern void __cdecl ClassFactory_FreeObject(int32_t classId, void *obj);

template <typename T>
struct ClassFactoryPtr {
    T *m_ptr;
    void Release() {
        T *obj = m_ptr;
        int32_t classId = ClassFactory_ClassOf(obj);
        if (classId != 0x5B) {
            obj->~T();
            ClassFactory_FreeObject(classId, obj);
        } else {
            delete obj;
        }
    }
};

class ZapClipPlaneController {
public:
    float                m_nearZ[4]; // +0x00
    float                m_farZ[4];  // +0x10
    PlayerZapController *m_owner;    // +0x20

    void SyncWithZapCamera(ZapCameraHandle zapCamera);
};

class ZapVisualController : public ZapComponentBase, public IVehicleDeletionListener {
public:
    ZapClipPlaneController                m_clipPlaneCtrl;        // +0x18..+0x3B
    uint8_t                               m_pad_3C[0x7C];         // +0x3C..+0xB7
    float                                 m_blockedFadeTimer;     // +0xB8
    uint8_t                               m_pad_BC[0x10];         // +0xBC..+0xCB
    bool8_t                               m_targetBlockedFlag;    // +0xCC (PlayerZapController +0x520)
    uint8_t                               m_pad_CD[2];
    bool8_t                               m_coronaVisible;        // +0xCF
    uint8_t                               m_pad_D0[4];
    ClassFactoryPtr<ZapShiftTargetVisual> m_shiftRenderEffect;    // +0xD4
    uint8_t                               m_pad_D8[4];
    float                                 m_defaultCoronaParam;   // +0xDC
    float                                 m_overrideCoronaParam;  // +0xE0
    uint32_t                              m_baseCoronaType;       // +0xE4
    uint32_t                              m_overrideCoronaType;   // +0xE8
    bool8_t                               m_coronaOverrideActive; // +0xEC
    uint8_t                               m_pad_ED[3];

    virtual void Init(PlayerZapController *owner);
    virtual ~ZapVisualController();
    virtual void SetEnabled(bool enabled);
    virtual void Update();
    virtual void OnVehicleDeleted(GameVehicle *veh);
    void UpdateLevel5RenderDetail();
    void SetCoronaVisible(bool visible);
    void UpdateCoronaFromPanInput();
    void SetOrOverrideCorona(uint32_t coronaType, float unusedParam, bool8_t isOverride);
    void PlayZoomInDeniedSound();
    void PlayZoomOutDeniedSound();
    void DestroyShiftRenderEffect();
    void OnLevelChanged_UpdateClipPlanes(const ZapLevel &cur, const ZapLevel &req);
};
DSF_STATIC_ASSERT(sizeof(ZapVisualController) == 0xF0, ZapVisualController_size);

// ---- ZapCallbackMgr ----
class ZapCallbackMgr {
public:
    void               **m_vftable;            // +0x00, 0x00E2DA10
    PlayerZapController *m_owner;              // +0x04, set via slot +4 at 0x007CBAAC
    uint8_t              m_callbackCtx[0x20];  // +0x08, cleared by 0x007AD2E0

    void OnLeaveLevel(const ZapLevel &level);
    void OnArriveLevel0(const ZapLevel &level, GameVehicleHandle veh, bool a, bool b, bool c);
};
DSF_STATIC_ASSERT(sizeof(ZapCallbackMgr) == 0x28, ZapCallbackMgr_size);
DSF_STATIC_ASSERT(offsetof(ZapCallbackMgr, m_owner) == 0x04, off_cb_owner);
DSF_STATIC_ASSERT(offsetof(ZapCallbackMgr, m_callbackCtx) == 0x08, off_cb_ctx);

// ---- ZapCameraHeightController, Yaw, Roll ----
class ZapCameraHeightController : public ZapComponentBase {
public:
    uint8_t m_pad_14[0x10];
    float   m_baseHeight;      // +0x24 (PlayerZapController +0x590)
    float   m_maxHeight;       // +0x28
    bool8_t m_obstructionAvoid;// +0x2C
    bool8_t m_isOverheadClear; // +0x2D (PlayerZapController +0x599)
    uint8_t m_pad_2E[0x0E];    // total 0x3C

    void SetBaseHeight(float h) { m_baseHeight = h; }
    bool IsOverheadClear() const { return m_isOverheadClear != 0; }
};
DSF_STATIC_ASSERT(sizeof(ZapCameraHeightController) == 0x3C, ZapCameraHeightController_size);

class ZapCameraYawController : public ZapComponentBase {
public:
    int32_t m_mode;               // +0x14
    float   m_transitionState[6]; // +0x18..+0x2F

    void StartTimedTransition(float targetYawRad, float duration);
};
DSF_STATIC_ASSERT(sizeof(ZapCameraYawController) == 0x30, ZapCameraYawController_size);

class ZapCameraRollController : public ZapComponentBase {
public:
    uint8_t m_pad_14[0x10]; // total 0x24
};
DSF_STATIC_ASSERT(sizeof(ZapCameraRollController) == 0x24, ZapCameraRollController_size);

// ---- ZapVehicleListMgr ----
class ZapVehicleListMgr : public ZapComponentBase, public IVehicleDeletionListener {
public:
    FixedPoolList<GameVehicle *, 32> m_challengePoolA;             // +0x18
    FixedPoolList<GameVehicle *, 32> m_challengePoolB;             // +0x1AC
    FixedPoolList<GameVehicle *, 15> m_lockedPool;                 // +0x340
    FixedPoolList<GameVehicle *, 16> m_unlockedPool;               // +0x408
    float                            m_missionAudioPreviewRangeSq; // +0x4DC
    bool8_t                          m_allVehiclesLockedByDefault; // +0x4E0
    uint8_t                          m_pad_4E1[3];

    virtual ~ZapVehicleListMgr();
    virtual void OnVehicleDeleted(GameVehicle *veh);
    bool RemoveLockedVehicle(GameVehicle *veh, bool8_t skipUnregister);
    bool RemoveUnlockedVehicle(GameVehicle *veh, bool8_t skipUnregister);
    ZapVehicleListMgr *ScalarDeletingDtor(uint8_t flags);
};
DSF_STATIC_ASSERT(sizeof(ZapVehicleListMgr) == 0x4E4, ZapVehicleListMgr_size);

// ---- ZapTimeController ----
class ZapTimeController : public ZapComponentBase {
public:
    float    m_slowMotionMultiplier; // +0x14
    float    m_desiredSimSpeed;      // +0x18
    float    m_appliedSimSpeed;      // +0x1C
    float    m_param20;              // +0x20
    ZapLevel m_savedLevel24;         // +0x24
    bool8_t  m_timeControlDisabled;  // +0x28
    bool8_t  m_forceApplySpeed;      // +0x29
    bool8_t  m_forceSlowMoAtLevel0;  // +0x2A
    uint8_t  m_pad_2B;

    virtual void Init(PlayerZapController *owner);
    virtual ~ZapTimeController() {}
    void SetTimeControlDisabled(bool8_t disabled);
    virtual void Update();
    ZapTimeController *ScalarDeletingDtor(uint8_t flags);
};
DSF_STATIC_ASSERT(sizeof(ZapTimeController) == 0x2C, ZapTimeController_size);

// ---- ZapSpawnController ----
class ZapSpawnController : public ZapComponentBase {
public:
    uint8_t m_pad_14[0x18]; // total 0x2C

    bool IsTargetNearValidRoad();
};
DSF_STATIC_ASSERT(sizeof(ZapSpawnController) == 0x2C, ZapSpawnController_size);

// ---- ZapCameraRoadBoundaryController ----
struct CameraSweepResult {
    uint8_t m_data[0x64];
    bool8_t m_hit; // +0x64
    uint8_t m_pad_65[3];
};

class ZapCameraRoadBoundaryController : public ZapComponentBase {
public:
    int32_t m_collisionState;  // +0x14
    float   m_cooldownElapsed; // +0x18
    bool8_t m_flag1C;          // +0x1C
    uint8_t m_pad_1D[3];

    CameraSweepResult SweepCameraSegment(Vec4f startPos, Vec4f endPos);
    bool CanCameraMoveToPosition(const Vec4f &startPos, const Vec4f &endPos);
};
DSF_STATIC_ASSERT(sizeof(ZapCameraRoadBoundaryController) == 0x20, ZapCameraRoadBoundaryController_size);

// ---- ZapSettings ----
DSF_STATIC_ASSERT(sizeof(ZapLevelSettings) == 0x54, ZapLevelSettings_size);

struct ZapCameraShakeSub {
    uint8_t m_pad_00[0x38];
    float   m_cameraShakeX; // +0x38 (ZapSettings +0x358, PlayerZapController +0xEB0)
    float   m_cameraShakeY; // +0x3C (ZapSettings +0x35C, PlayerZapController +0xEB4)

    void ResetShake() {
        m_cameraShakeX = 0.0f;
        m_cameraShakeY = 0.0f;
    }
};

class ZapSettings {
public:
    ZapLevelSettings     m_levels[9];       // +0x000..+0x2F3
    float                m_param2F4;        // +0x2F4
    float                m_param2F8;        // +0x2F8
    uint8_t              m_pad_2FC[8];      // +0x2FC..+0x303
    float                m_param304;        // +0x304
    float                m_param308;        // +0x308
    float                m_param30C;        // +0x30C
    float                m_param310;        // +0x310
    float                m_param314;        // +0x314
    float                m_param318;        // +0x318
    bool8_t              m_flag31C;         // +0x31C
    uint8_t              m_pad_31D[3];      // +0x31D..+0x31F
    ZapCameraShakeSub    m_shakeSub;        // +0x320..+0x35F
    float                m_leaveLevel0Param;// +0x360
    float                m_param364;        // +0x364
    float                m_angleRateClamp;  // +0x368
    PlayerZapController *m_ownerPlayerZap;  // +0x36C
    float                m_boostVelScale;   // +0x370
    float                m_boostVelFactor;  // +0x374
    float                m_boostDotMin;     // +0x378
    float                m_boostDotGain;    // +0x37C

    const ZapLevelSettings *GetLevelPtr(int32_t lvl) const {
        const ZapLevelSettings *p = &m_levels[lvl];
        DSF_ASSERT(p != 0);
        return p;
    }
    void GetLevelHeights(int32_t lvl, float &outMin, float &outTarget) const {
        outMin = m_levels[lvl].m_minHeight;
        outTarget = m_levels[lvl].m_targetHeight;
    }
    float GetLevelMinHeight(int32_t lvl) const { return m_levels[lvl].m_minHeight; }
    float GetLevelTargetHeight(int32_t lvl) const { return m_levels[lvl].m_targetHeight; }
    void PopulateDefaultLevelTable();
    void Initialize(PlayerZapController *owner);
};
DSF_STATIC_ASSERT(sizeof(ZapSettings) == 0x380, ZapSettings_size);

// ---- PlayerZapController ----
class PlayerZapController {
public:
    virtual ~PlayerZapController();

    ZapRoadTracker                  m_roadTracker;           // +0x004 (0xC0)
    ZapInputController              m_inputController;       // +0x0C4 (0x44)
    ZapAttackController             m_attackController;      // +0x108 (0x230)
    ZapTargetSelector               m_targetSelector;        // +0x338 (0x2C)
    PlayerZapTransitionMgr          m_transitionMgr;         // +0x364 (0x38)
    PlayerZapState                  m_zapState;              // +0x39C (0x30)
    ZapCameraTargetController       m_cameraTargetCtrl;      // +0x3CC (0x88)
    ZapVisualController             m_visualController;      // +0x454 (0xF0)
    ZapCallbackMgr                  m_callbackMgr;           // +0x544 (0x28)
    ZapCameraHeightController       m_cameraHeightCtrl;      // +0x56C (0x3C)
    ZapCameraYawController          m_yawController;         // +0x5A8 (0x30)
    ZapCameraRollController         m_rollController;        // +0x5D8 (0x24)
    ZapVehicleListMgr               m_vehicleLists;          // +0x5FC (0x4E4)
    ZapTimeController               m_timeController;        // +0xAE0 (0x2C)
    ZapSpawnController              m_spawnController;       // +0xB0C (0x2C)
    ZapCameraRoadBoundaryController m_roadBoundaryCtrl;      // +0xB38 (0x20)
    ZapSettings                     m_settings;              // +0xB58 (0x380)
    int32_t                         m_localId;               // +0xED8
    Camera                         *m_zapCamera;             // +0xEDC
    bool8_t                         m_enterLevel0Active;     // +0xEE0
    uint8_t                         m_pad_EE1[3];

    Vec4f GetZapCameraTargetPos() const;
    ZapRoadTracker *GetRoadTracker() { return &m_roadTracker; }
    ZapAttackController *GetAttackController() { return &m_attackController; }
    ZapInputController *GetInputController() { return &m_inputController; }
    PlayerZapState *GetZapState() { return &m_zapState; }
    ZapCallbackMgr *GetCallbackMgr() { return &m_callbackMgr; }
    ZapCameraHeightController *GetCameraHeightCtrl() { return &m_cameraHeightCtrl; }
    CameraHandle GetZapCameraHandle() const { return CameraHandle(m_zapCamera); }
    Camera *ReadZapCamera() const { return *const_cast<Camera * const volatile *>(&m_zapCamera); }
};

static inline Camera *PlayerZap_ReadCamera(const PlayerZapController *p) {
    return *const_cast<Camera * const volatile *>(&p->m_zapCamera);
}
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_roadTracker) == 0x004, off_pzc_road);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_inputController) == 0x0C4, off_pzc_input);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_attackController) == 0x108, off_pzc_attack);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_targetSelector) == 0x338, off_pzc_sel);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_transitionMgr) == 0x364, off_pzc_trans);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_zapState) == 0x39C, off_pzc_state);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_cameraTargetCtrl) == 0x3CC, off_pzc_camt);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_visualController) == 0x454, off_pzc_vis);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_callbackMgr) == 0x544, off_pzc_cb);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_cameraHeightCtrl) == 0x56C, off_pzc_ch);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_yawController) == 0x5A8, off_pzc_yaw);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_rollController) == 0x5D8, off_pzc_roll);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_vehicleLists) == 0x5FC, off_pzc_vl);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_timeController) == 0xAE0, off_pzc_time);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_spawnController) == 0xB0C, off_pzc_spawn);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_roadBoundaryCtrl) == 0xB38, off_pzc_rb);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_settings) == 0xB58, off_pzc_set);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_localId) == 0xED8, off_pzc_lid);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_zapCamera) == 0xEDC, off_pzc_cam);
DSF_STATIC_ASSERT(sizeof(PlayerZapController) == 0xEE4, PlayerZapController_size);

// ---- External globals & functions ----
extern void *g_vftable_NetMsg_ZapAttackAction;
extern void *g_vftable_NetMsg_ZapAttackTargetState;
extern float g_ZapRoadBoundary_YawCheckMaxLevelFloat;
extern float g_ZapRoadTracker_TrackSearchRadius;
extern float g_ZapRoadTracker_OverlapSearchRadius;
extern float g_ZapSpawnRoadSnapRadius;
extern float g_ZapSettings_Param310;
extern float g_ZapSettings_Param314;
extern float g_ZapSettings_Param318;
extern float g_ZapSettings_BoostVelScale;
extern float g_ZapSettings_BoostVelFactor;
extern float g_ZapSettings_BoostDotMin;
extern float g_ZapSettings_BoostDotGain;
extern lua_State *g_luaState;

extern void __cdecl WorldLightmap_SetChannelEnabled(bool8_t terrainEnabled, bool8_t buildingEnabled);
extern void __cdecl GameAllocator_Free(void *ptr);
extern void __cdecl Sim_SetSpeed(float speed);

extern void __cdecl lua_pushinteger(lua_State *L, int32_t n);
extern void __cdecl lua_gettable(lua_State *L, int32_t idx);
extern int32_t __cdecl Lua_PCall(lua_State *L, int32_t nargs, int32_t nresults, int32_t errfunc);
extern MenuController * __cdecl MenuRegistry_GetControllerByName(const char *name);
extern void __stdcall ZapAttack_DispatchLocalEvent(uint8_t localPlayerId, uint32_t attackType, uint32_t targetId, ZapAttackPayload *payload, int32_t flag);

struct RoadProjectionQuery {
    float    m_radius;
    uint32_t m_pad;
    RoadProjectionQuery(float r);
    ~RoadProjectionQuery();

    RoadSegment *TrackPointOnRoadOrNeighbors(RoadSegment *curSeg, const Vec4f *pt, ZapRoadProjection *outProj);
    RoadSegment *FindHighestOverlappingRoad(const Vec4f *pt, ZapRoadProjection *outProj, int32_t flags);
};

extern uint16_t __cdecl RoadSpatial_GetIdForJunction(void *junction);
extern uint16_t __cdecl RoadSpatial_GetIdForRoadSegment(RoadSegment *seg);

class RoadNavProbe {
public:
    virtual ~RoadNavProbe() {}
    RoadNavProbeResult ProbePointWithDirectedGroundHeight(
        uint16_t roadId,
        const Vec4f *pt,
        RoadSegment *roadSeg,
        float distAlong,
        float latOffset,
        const ZeroVec4 *tangent,
        float snapRadius,
        bool8_t flag);
};

#endif // DSF_SPIKE_ZAP_REM_A_H
