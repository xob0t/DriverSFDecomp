#ifndef DSF_DECOMP_ZAP_REM_B_H
#define DSF_DECOMP_ZAP_REM_B_H

#include "dsf_decomp.h"
#include "common/DeletionListenerPtr.h"
#include "zap/ZapComponentBase.h"
#include "zap/FixedList.h"
#include "camera/CameraPtr.h"
#include "zap/ZapLevelSettings.h"
#include <stddef.h>
#include <math.h>
#include <float.h>

#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

class GameVehicle;
class PlayerZapController;
class ZapCamera;
class Camera;
class CameraSystem;
class CameraController;
class PlayerVehicleMgr;
class SoundTransitionAmbienceService;
class OnlineSessionBaseManager;
class AIManager;
class SNVEntry;
struct lua_State;

extern void __cdecl GameAllocator_Free(void *ptr);

// ---------------------------------------------------------------------------
// Basic value wrappers & handles
// ---------------------------------------------------------------------------

struct Vec4fOps {
    float x;
    float y;
    float z;
    float w;
};

static inline Vec4f Vec4MakeZero() {
    Vec4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
    return v;
}

static inline Vec4f Vec4Make(float x, float y, float z, float w) {
    Vec4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

static inline Vec4f Vec4Sub(const Vec4f &a, const Vec4f &b) {
    Vec4f out;
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
    out.w = a.w - b.w;
    return out;
}

struct Vec4Point {
    Vec4f value;
    Vec4Point() {
        value = Vec4Make(0.0f, 0.0f, 0.0f, 1.0f);
    }
};

struct Vec4Vector {
    Vec4f value;
    Vec4Vector() {
        value = Vec4Make(0.0f, 0.0f, 0.0f, 0.0f);
    }
};

struct GameVehicleHandle {
    GameVehicle *ptr;
    GameVehicleHandle() {}
    GameVehicleHandle(GameVehicle *p) : ptr(p) {}
};

struct GameVehicleHandleCopy {
    GameVehicle *ptr;
    GameVehicleHandleCopy() : ptr(0) {}
    GameVehicleHandleCopy(GameVehicle *p) : ptr(p) {}
    GameVehicleHandleCopy(const GameVehicleHandleCopy &o) : ptr(o.ptr) {}
};

struct RouteQueryHandle {
    int32_t value;
    RouteQueryHandle() {
        *const_cast<int32_t volatile *>(&value) = -1;
    }
    RouteQueryHandle &operator=(int32_t v) {
        value = v;
        return *this;
    }
    bool operator!=(int32_t v) const { return value != v; }
    int32_t *Ptr() { return &value; }
};

template <typename T>
static inline void ClearSlot(T *&slot) {
    *const_cast<T * volatile *>(&slot) = 0;
}

struct SNVHandle {
    SNVEntry *ptr;
    SNVHandle() {}
    SNVHandle(SNVEntry *p) : ptr(p) {}
};

struct TowingLink {
    GameVehicle *m_tractor;
};

struct TowingLinkHandle {
    TowingLink *ptr;
};

struct ZapRayHitResult {
    float   m_param0;
    float   m_score;
    bool8_t m_hit;
    uint8_t m_pad_09[3];
};

class ZapLevel {
public:
    int32_t value;

    ZapLevel() {}
    ZapLevel(int32_t v) : value(v) {}
    ZapLevel(const ZapLevel &rhs) : value(rhs.value) {}

    bool operator==(const ZapLevel &rhs) const { return value == rhs.value; }
    bool operator!=(const ZapLevel &rhs) const { return value != rhs.value; }
    bool operator<=(const ZapLevel &rhs) const { return value <= rhs.value; }
    bool operator<(const ZapLevel &rhs) const { return value < rhs.value; }
    bool operator>(const ZapLevel &rhs) const { return value > rhs.value; }

    __forceinline ZapLevel &operator=(const ZapLevel &rhs);
};

extern ZapLevel g_ZapLevel_Zero;
extern const ZapLevel g_ZapLevel_One;
extern const ZapLevel g_ZapLevel_Four;
extern ZapLevel g_ZapLevel_Five;
extern ZapLevel g_ZapLevel_Six;
extern ZapLevel g_ZapLevel_Seven;
extern ZapLevel g_ZapLevel_Eight;

__forceinline ZapLevel &ZapLevel::operator=(const ZapLevel &rhs) {
    if (this != &rhs) {
        if ((rhs.value >= 0 && rhs.value <= g_ZapLevel_Five.value) ||
            rhs.value == g_ZapLevel_Six.value ||
            rhs.value == g_ZapLevel_Seven.value ||
            rhs.value == g_ZapLevel_Eight.value) {
            value = rhs.value;
        }
    }
    return *this;
}

struct ZapCameraMode {
    int32_t value;
    ZapCameraMode() : value(10) {}
    ZapCameraMode(int32_t v) : value(v) {}
};

// ---------------------------------------------------------------------------
// External engine / Lua / Math / ClassFactory functions
// ---------------------------------------------------------------------------

extern lua_State *g_lua_State;
extern uint32_t g_ZapLeaveLevel0PlayerPosParam;
extern float g_ZapStandardTransitionGain;
extern Vec4f g_AxisX; // { 1.0f, 0.0f, 0.0f, 0.0f }

extern void __cdecl lua_getfield(lua_State *L, int32_t idx, const char *k);
extern void __cdecl lua_createtable(lua_State *L, int32_t narr, int32_t nrec);
extern void __cdecl lua_pushstring(lua_State *L, const char *s);
extern void __cdecl Lua_PushGameVehicle(lua_State *L, GameVehicleHandleCopy gv);
extern void __cdecl lua_rawset(lua_State *L, int32_t idx);
extern void __cdecl lua_pushinteger(lua_State *L, int32_t n);
extern int32_t __cdecl Lua_PCall(lua_State *L, int32_t nargs, int32_t nresults, int32_t errfunc);
extern bool __cdecl Lua_PushGlobalTableFunction(lua_State *L, const char *tableName, const char *funcName);
extern void __cdecl CallLuaFunction(const char *funcName, const char *sig, ...);

extern void __cdecl ClassFactory_MakeObject(void **outObj, uint32_t classId);
extern void * __cdecl ClassFactory_GetClassInfo(uint32_t classId);
extern int32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(int32_t classId, void *obj);

extern float __cdecl Math_FastSin(float rad);
extern float __cdecl FastMath_Acos(float x);
extern void __fastcall Vec4_SetWFromSelectMask(Vec4f *v);
extern void __fastcall Vec4_SetYFromSelect(Vec4f *v);

struct Vec4Self : public Vec4f {
    void SetYFromSelect();
    void Normalize(const Vec4f *src);
};

template <typename T>
inline T *ClassFactory_CreateTask(uint32_t classId) {
    void *raw;
    ClassFactory_MakeObject(&raw, classId);
    T *obj = static_cast<T *>(raw);
    ClassFactory_GetClassInfo(classId);
    return obj;
}

template <typename T>
inline void ClassFactory_DestroyObject(T *obj) {
    int32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->~T();
        ClassFactory_FreeObject(classId, obj);
    } else {
        delete obj;
    }
}

struct SimpleZapLevel {
    int32_t value;
    SimpleZapLevel() {}
    SimpleZapLevel(int32_t v) : value(v) {}
    SimpleZapLevel(const SimpleZapLevel &rhs) : value(rhs.value) {}
    SimpleZapLevel &operator=(const SimpleZapLevel &rhs) {
        value = rhs.value;
        return *this;
    }
    bool operator<(const SimpleZapLevel &rhs) const { return value < rhs.value; }
    bool operator<=(const SimpleZapLevel &rhs) const { return value <= rhs.value; }
};

extern SimpleZapLevel g_SimpleZapLevel_One;
extern SimpleZapLevel g_SimpleZapLevel_Four;

// ---------------------------------------------------------------------------
// Interfaces & listeners
// ---------------------------------------------------------------------------

class IActiveLifeBehaviour {
public:
    virtual ~IActiveLifeBehaviour() {}
};

class IVehicleDeletionListener {
public:
    virtual ~IVehicleDeletionListener() {}
    virtual void OnVehicleDeleted(GameVehicle *veh) = 0;
};

class IRoutePathCallback {
public:
    virtual ~IRoutePathCallback() {}
};

struct RoutePathCallbackHandle {
    IRoutePathCallback *ptr;
    RoutePathCallbackHandle() {}
    RoutePathCallbackHandle(class ZapTransitionTask_EnterLevel0 *p);
};

// ---------------------------------------------------------------------------
// Engine & Subsystems
// ---------------------------------------------------------------------------

class HighLevelAIRouteManager {
public:
    void   **m_vftable; // +0x00
    uint8_t  m_data[0x101FC]; // +0x04

    void CancelRequest(int32_t *queryHandle);
};

class AIManager {
public:
    uint8_t                 m_pad_000[0x550];
    HighLevelAIRouteManager m_highLevelRouteManager; // +0x550
};

class SoundTransitionAmbienceService {
public:
    void OnZapTargetLevelChanged(int32_t level, int32_t localId);
    void OnZapModeChanged(bool8_t isPointTracking, int32_t localId);
};

class Camera {
public:
    virtual void vslot0() = 0;
    virtual void vslot1() = 0;
    virtual void vslot2() = 0;
    virtual void vslot3() = 0;
    virtual void vslot4() = 0;
    virtual void vslot5() = 0;
    virtual void vslot6() = 0;
    virtual void vslot7() = 0; // +0x1C
    virtual void vslot8(int32_t arg) = 0; // +0x20

    uint32_t GetHandle() const;
    void SetFov(float fov);
};

class ZapCamera : public Camera {
public:
    uint8_t m_pad_004[0x498];
    Vec4f   m_targetVec;              // +0x49C
    Vec4f   m_rawOrbitPos;            // +0x4AC
    float   m_param4BC;               // +0x4BC
    float   m_orbitYawRad;            // +0x4C0
    float   m_height;                 // +0x4C4
    uint8_t m_pad_4C8[0x18];
    int32_t m_localId;                // +0x4E0
    bool8_t m_flag4E4;                // +0x4E4
    bool8_t m_lowLevelFlagA;          // +0x4E5
    bool8_t m_lowLevelFlagB;          // +0x4E6
    bool8_t m_preserveSlantDist;      // +0x4E7

    void SetTargetVec(Vec4f v) {
        m_targetVec = v;
        m_flag4E4 = 1;
    }

    Vec4f GetPosition() const;
    void SetOrbitYaw(float yaw);
    void SnapFiltersToTarget();
    void Tick();
};

class CameraSystem {
public:
    void SetBehaviourDynamicVehicleChase(uint32_t camId, GameVehicleHandle veh, int32_t localId);
    void SetBehaviourDynamicVehicleBumper(uint32_t camId, GameVehicleHandle veh, int32_t localId);
    void SetBehaviourDriverEye(uint32_t camId, GameVehicleHandle veh, int32_t localId);
    void SetBehaviourBonnet(uint32_t camId, GameVehicleHandle veh, int32_t localId);
    CameraPtr GetCameraByHandle(uint32_t camId);
};

class CameraController {
public:
    uint32_t AllocateCameraId();
    void DeleteCamera(uint32_t camId);
};

class OnlineSessionBaseManager {
public:
    uint8_t m_pad_00[0x3C];
    int32_t m_onlineSessionActive; // +0x3C
};

class PlayerVehicleMgr {
public:
    Vec4f GetPlayerPosition(uint32_t localId);
};

class SNVEntry {
public:
    uint8_t m_pad_00[0x10];
    int32_t m_modelId; // +0x10
};

class SNVMgr {
public:
    SNVHandle FindByGameVehicle(GameVehicleHandleCopy veh);
};

struct EngineDirectory {
    uint8_t                                   m_pad_000[0x138];
    AIManager                                *m_aiManager;                    // +0x138
    uint8_t                                   m_pad_13C[0x148];
    SoundTransitionAmbienceService * volatile m_soundTransitionAmbience;      // +0x284
    uint8_t                                   m_pad_288[0x0C0];
    CameraSystem * volatile                   m_cameraSystem;                 // +0x348
    CameraController                         *m_cameraController;             // +0x34C
    uint8_t                                   m_pad_350[0x2E0];
    OnlineSessionBaseManager                 *m_onlineSessionBaseManager;     // +0x630
    uint8_t                                   m_pad_634[0x024];
    SNVMgr                                   *m_snvMgr;                       // +0x658
    uint8_t                                   m_pad_65C[0x028];
    PlayerVehicleMgr * volatile               m_playerVehicleMgr;             // +0x684
};

extern EngineDirectory *g_Engine;
extern EngineDirectory * __cdecl Engine_GetSingleton();

static inline EngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

class GameVehicle {
public:
    bool IsActive() const;
    const Mat44f *GetWorldMatrix();
    bool IsArtic();
    TowingLinkHandle GetTowingLink() const;
    void RegisterDeletionListener(PointerArgHandle listener, int32_t priority);
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);
};

class AIRoute {
public:
    void Clear();
    ~AIRoute() { Clear(); }
};

class VehicleTracker6A {
public:
    virtual ~VehicleTracker6A();
    virtual void Stop() = 0; // +0x04
};

// ---------------------------------------------------------------------------
// Zap Component Hierarchy
// ---------------------------------------------------------------------------

struct AsymmetricFloatFilter {
    float m_current;  // +0x00
    float m_target;   // +0x04
    float m_lerpUp;   // +0x08
    float m_lerpDown; // +0x0C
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

class ZapRoadTracker : public ZapComponentBase {
public:
    ZapRoadTracker();
    virtual ~ZapRoadTracker();
    void UpdateProjection();

    uint8_t m_pad_14[0xAC]; // total 0xC0
};

class ZapInputController : public ZapComponentBase {
public:
    ZapInputController();
    virtual ~ZapInputController();

    uint8_t m_pad_14[0x30]; // total 0x44
};

class ZapAttackController : public ZapComponentBase, public IVehicleDeletionListener {
public:
    ZapAttackController();
    virtual void OnVehicleDeleted(GameVehicle *veh);

    IntrusiveCallbackNode m_globalEventNode; // +0x18
    uint8_t               m_pad_24[0x20C];   // total 0x230
};

class ZapTargetSelector : public ZapComponentBase, public IActiveLifeBehaviour {
public:
    ZapTargetSelector() {
        m_rayTargetVehicle = 0;
        m_overrideVehicle = 0;
        m_candidateVehicle = 0;
        m_candidateDwellTime = 0.0f;
        m_selectionSuppressed = 0;
        m_prevSelectionSuppressed = 0;
        m_targetDirty = 0;
    }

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

    void              SetTarget(GameVehicleHandleCopy veh, bool isOverride);
    GameVehicleHandle GetTarget() const;
    bool              IsCurrentTargetInRange() const;
    void              ClearTargets();
    GameVehicleHandle PickVehicleByCameraRay(const FixedVehicleList10 &candidates) const;
    bool              IsVehicleOnScreenAndInHeightBounds(GameVehicle *veh) const;
    bool              IsVehicleWithinCityLockSafety(GameVehicle *veh) const;
    ZapRayHitResult   IntersectVehicleOBB(GameVehicle *veh, const Vec4f &rayStart, const Vec4f &rayEnd) const;
};

// ---------------------------------------------------------------------------
// Transition Tasks
// ---------------------------------------------------------------------------

class IZapTransitionTaskBase {
public:
    PlayerZapController *m_owner; // +0x04

    IZapTransitionTaskBase() : m_owner(0) {}
    virtual ~IZapTransitionTaskBase() {}
};

class IZapTransitionTask : public IZapTransitionTaskBase {
public:
    virtual void vslot1();                                                // +0x04
    virtual void vslot2();                                                // +0x08
    virtual void Init(PlayerZapController *owner);                        // +0x0C
    virtual void vslot4();                                                // +0x10
    virtual void Abort();                                                 // +0x14
    virtual void vslot6();                                                // +0x18
    virtual void RetargetPoint(const Vec4f *pt, float param);             // +0x1C
    virtual void vslot8();                                                // +0x20
    virtual void InitLeaveLevel0(PlayerZapController *owner, float param); // +0x24
};

class ZapTransitionTask_Standard : public IZapTransitionTask {
public:
    void UpdateFov();
    void StepHeight(float cur, float target, float scale);
    void StepCameraPitch(float cur, float target, float scale);
};

class ZapTransitionTask_LeaveLevel0 : public IZapTransitionTaskBase {
public:
    float   m_elapsedTime;         // +0x08
    float   m_duration;            // +0x0C
    bool8_t m_isComplete;          // +0x10
    bool8_t m_isAborted;           // +0x11
    bool8_t m_startPitchCaptured;  // +0x12
    bool8_t m_useEaseInT8;         // +0x13
    float   m_startCameraParam4BC; // +0x14

    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void InitLeaveLevel0(PlayerZapController *owner, float param); // +0x24

    void StepCameraPitch(float cur, float target, float duration);
};

class ZapTransitionTask_EnterLevel0Base : public IZapTransitionTaskBase, public IVehicleDeletionListener {
public:
    GameVehicle *m_targetVehicle;          // +0x0C
    GameVehicle *m_sourceVehicle;          // +0x10
    Camera      *m_targetCamera;           // +0x14
    bool8_t      m_isFinalized;            // +0x18
    bool8_t      m_transitionOverEmitted;  // +0x19
    bool8_t      m_isComplete;             // +0x1A
    uint8_t      m_pad_1B;
    float        m_durationSec;            // +0x1C
    float        m_phase1Duration;         // +0x20
    float        m_curveInputOffset;       // +0x24
    float        m_curveEvalOffset;        // +0x28
    float        m_curveInputScale;        // +0x2C
    float        m_curveEvalScale;         // +0x30
    uint32_t     m_transitionCameraHandle; // +0x34
    Mat44f       m_startCameraMatrix;      // +0x38
    float        m_startCameraFov;         // +0x78
    bool8_t      m_isPointTracking;        // +0x7C
    bool8_t      m_useDelayedRotBlend;     // +0x7D
    bool8_t      m_rotBlendStarted;        // +0x7E
    uint8_t      m_pad_7F;
    float        m_rotBlendDelaySec;       // +0x80
    float        m_rotBlendStartT;         // +0x84
    float        m_rotBlendInvSpan;        // +0x88
    float        m_savedSlowMoMult;        // +0x8C
    bool8_t      m_restorePlayerFlag450;   // +0x90
    uint8_t      m_pad_91[3];
    float        m_elapsedSec;             // +0x94

    ZapTransitionTask_EnterLevel0Base();
    virtual ~ZapTransitionTask_EnterLevel0Base();
    virtual void vslot1();
    virtual void vslot2();
    virtual void InitDefault(PlayerZapController *owner); // +0x0C
    virtual void vslot4();
    virtual void OnComplete();                            // +0x14
    virtual void vslot6();
    virtual void RetargetPoint(const Vec4f *pt, float yawRad); // +0x1C
    virtual void vslot8();
    virtual void InitExtended(
        PlayerZapController *owner,
        GameVehicleHandleCopy targetVeh,
        bool8_t flag3,
        bool8_t flag4,
        bool8_t flag5,
        bool8_t isPointTracking,
        const Vec4f *pt,
        float param8); // +0x24

    virtual void OnVehicleDeleted(GameVehicle *veh);

    bool IsCameraInsideTargetVehicle();
    void CleanupTransitionCamera();
    void ApplyTargetVehicleCameraBehaviour(uint32_t camId, GameVehicleHandle veh);
    void CreateTargetVehicleCamera();
    ZapTransitionTask_EnterLevel0Base *ScalarDeletingDtor(uint8_t flags);
};

// Separate base declaration with extern ctor for ZapTransitionTask_EnterLevel0 (different TU in Driver.exe)
class ZapTransitionTask_EnterLevel0BaseExtern : public IZapTransitionTaskBase, public IVehicleDeletionListener {
public:
    GameVehicle *m_targetVehicle;          // +0x0C
    GameVehicle *m_sourceVehicle;          // +0x10
    Camera      *m_targetCamera;           // +0x14
    bool8_t      m_isFinalized;            // +0x18
    bool8_t      m_transitionOverEmitted;  // +0x19
    bool8_t      m_isComplete;             // +0x1A
    uint8_t      m_pad_1B;
    float        m_durationSec;            // +0x1C
    float        m_phase1Duration;         // +0x20
    float        m_curveInputOffset;       // +0x24
    float        m_curveEvalOffset;        // +0x28
    float        m_curveInputScale;        // +0x2C
    float        m_curveEvalScale;         // +0x30
    uint32_t     m_transitionCameraHandle; // +0x34
    Mat44f       m_startCameraMatrix;      // +0x38
    float        m_startCameraFov;         // +0x78
    bool8_t      m_isPointTracking;        // +0x7C
    bool8_t      m_useDelayedRotBlend;     // +0x7D
    bool8_t      m_rotBlendStarted;        // +0x7E
    uint8_t      m_pad_7F;
    float        m_rotBlendDelaySec;       // +0x80
    float        m_rotBlendStartT;         // +0x84
    float        m_rotBlendInvSpan;        // +0x88
    float        m_savedSlowMoMult;        // +0x8C
    bool8_t      m_restorePlayerFlag450;   // +0x90
    uint8_t      m_pad_91[3];
    float        m_elapsedSec;             // +0x94

    ZapTransitionTask_EnterLevel0BaseExtern();
    virtual ~ZapTransitionTask_EnterLevel0BaseExtern();
    virtual void vslot1();
    virtual void vslot2();
    virtual void InitDefault(PlayerZapController *owner);
    virtual void vslot4();
    virtual void OnComplete();
    virtual void vslot6();
    virtual void RetargetPoint(const Vec4f *pt, float yawRad);
    virtual void vslot8();
    virtual void InitExtended(
        PlayerZapController *owner,
        GameVehicleHandle targetVeh,
        bool8_t flag3,
        bool8_t flag4,
        bool8_t flag5,
        bool8_t isPointTracking,
        const Vec4f *pt,
        float param8);
    virtual void OnVehicleDeleted(GameVehicle *veh);
};

class ZapTransitionTask_EnterLevel0 : public ZapTransitionTask_EnterLevel0BaseExtern, public IRoutePathCallback {
public:
    bool8_t           m_isLongDistance;            // +0x9C
    bool8_t           m_useEasedCurve;             // +0x9D
    bool8_t           m_useFastZapNonResidentFx;   // +0x9E
    bool8_t           m_isTwoPhaseLongZap;         // +0x9F
    bool8_t           m_useSplinePath;             // +0xA0
    bool8_t           m_phase2Active;              // +0xA1
    uint8_t           m_pad_A2[2];
    RouteQueryHandle  m_pathQueryHandle;           // +0xA4
    AIRoute          *m_splinePathObj;             // +0xA8
    VehicleTracker6A *m_vehicleTracker6A;          // +0xAC
    float             m_fieldB0;                   // +0xB0
    float             m_fieldB4;                   // +0xB4
    float             m_fieldB8;                   // +0xB8
    float             m_fieldBC;                   // +0xBC
    float             m_fieldC0;                   // +0xC0
    Vec4Point         m_vecC4;                     // +0xC4..+0xD3
    bool8_t           m_fieldD4;                   // +0xD4
    bool8_t           m_isZapReturn;               // +0xD5
    bool8_t           m_sourceVehicleHidden;       // +0xD6
    bool8_t           m_zapInputDisabled;          // +0xD7
    bool8_t           m_screenFadeActive;          // +0xD8
    bool8_t           m_savedHudVisFlag;           // +0xD9
    bool8_t           m_abortHandled;              // +0xDA
    bool8_t           m_isAborted;                 // +0xDB

    ZapTransitionTask_EnterLevel0();
    virtual ~ZapTransitionTask_EnterLevel0();
    virtual void RetargetPoint(const Vec4f *pt, float yawRad);

    void Init(
        PlayerZapController *owner,
        GameVehicleHandle targetVeh,
        bool8_t flag4,
        bool8_t isZapReturn,
        bool8_t flag6,
        bool8_t isLongDistance,
        bool8_t isTwoPhaseLongZap,
        bool8_t isPointTracking,
        const Vec4f *pt,
        float param11);

    void Init(
        PlayerZapController *owner,
        GameVehicleHandleCopy targetVeh,
        bool8_t flag4,
        bool8_t isZapReturn,
        bool8_t flag6,
        bool8_t isLongDistance,
        bool8_t isTwoPhaseLongZap,
        bool8_t isPointTracking,
        const Vec4f *pt,
        float param11);

    void ReleasePathResources();
    ZapTransitionTask_EnterLevel0 *ScalarDeletingDtor(uint8_t flags);
};

class PlayerZapTransitionMgr : public ZapComponentBase {
public:
    int32_t               m_state;               // +0x14
    IZapTransitionTask   *m_activeTask;          // +0x18
    GameVehicle          *m_attachedVehicle;     // +0x1C
    ZapCameraMode         m_savedCameraType;     // +0x20
    ZapCameraMode         m_requestedCameraMode; // +0x24
    AsymmetricFloatFilter m_fovFilter;           // +0x28..+0x37

    PlayerZapTransitionMgr();
    virtual ~PlayerZapTransitionMgr();

    void SetAttachedVehicle(GameVehicle *veh) { m_attachedVehicle = veh; }

    int32_t GetResolvedCameraMode() const;
    void DestroyActiveTask();
    void ResetForNewTask();
    void CameraHandoff();
    void CreateStandardTask();
    void CreateLeaveLevel0Task(float param);
    void CreateLeaveLevel5Task();
    void CreateEnterLevel5Task();
    void CreateSimpleEnterLevel0Task(GameVehicleHandle targetVeh);
    void ZapTransitionToPointTracking(const Vec4f *pt, bool8_t isLongDistance, float yawRad);
    void CreateEnterLevel0Task(
        GameVehicleHandle targetVeh,
        bool8_t isZapReturn,
        bool8_t flag4,
        bool8_t isLongDistance,
        bool8_t isTwoPhaseLongZap,
        bool8_t flag6,
        float param8);
    void Dispatch(const ZapLevel &fromLevel, const ZapLevel &toLevel);
};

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

    PlayerZapState();
    virtual ~PlayerZapState();

    ZapLevel GetCurrentLevel() const;
    ZapLevel GetRequestedLevel() const;
    ZapLevel GetLevel1C() const { return m_level1C; }
    bool IsAtOrBelowLevel1() const { return m_level1C <= g_ZapLevel_One; }
    void RequestLevel(ZapLevel level);
    void SnapToLevel(ZapLevel level, bool8_t emitArrive, bool8_t abortTrans);
    void UpdateTransitionMetrics();
};

class ZapCameraTargetController : public ZapComponentBase, public IVehicleDeletionListener {
public:
    Vec4f                 m_lerpTargetPos;           // +0x18
    Vec4f                 m_lerpStartPos;            // +0x28
    float                 m_lerpDuration;            // +0x38
    float                 m_lerpElapsed;             // +0x3C
    Vec4Point             m_targetPos;               // +0x40
    float                 m_groundHeightOffset;      // +0x50
    Vec4Vector            m_velocity;                // +0x54
    AsymmetricFloatFilter m_groundHeightSmoother;    // +0x64
    int32_t               m_mode;                    // +0x74
    int32_t               m_field78;                 // +0x78
    GameVehicle          *m_trackedVehicle;          // +0x7C
    GameVehicle          *m_secondaryTrackedVehicle; // +0x80
    bool8_t               m_flag84;                  // +0x84
    bool8_t               m_selectionEnabled;        // +0x85
    bool8_t               m_allowWallSlide;          // +0x86
    bool8_t               m_breakTrackOnInput;       // +0x87

    ZapCameraTargetController();
    virtual ~ZapCameraTargetController();
    virtual void OnVehicleDeleted(GameVehicle *veh);

    Vec4f GetTargetPos() const;
    void SetTargetPos(const Vec4f &pos);
    void SyncGroundHeight();
    void StartPointTracking(const Vec4f &pt, float duration);
    void SetZapActionTrackVehicle(GameVehicleHandle vehicle, bool8_t stopOnInput);
};

class ZapVisualController : public ZapComponentBase {
public:
    ZapVisualController();
    virtual ~ZapVisualController();

    uint8_t m_pad_14[0xB4];
    bool8_t m_flagC8; // +0xC8 (PlayerZapController + 0x51C)
    uint8_t m_pad_C9[0x27]; // total 0xF0

    void SetCoronaVisible(bool8_t visible);
};

class ZapEventDispatcher {
public:
    ZapEventDispatcher();
    ~ZapEventDispatcher();

    void               **m_vftable;            // +0x00, 0x00E2DA10
    PlayerZapController *m_owner;              // +0x04, set via slot +4 at 0x007CBAAC
    uint8_t              m_callbackCtx[0x20];  // +0x08, cleared by 0x007AD2E0

    void EmitTransitionStarted();
    void OnLevelChanged(const ZapLevel &fromLevel, const ZapLevel &toLevel);
    void OnArriveLevel0(const ZapLevel &level, GameVehicleHandle veh, bool8_t a, bool8_t b, bool8_t c);
};

class ZapCameraHeightController : public ZapComponentBase {
public:
    ZapCameraHeightController();
    virtual ~ZapCameraHeightController();

    AsymmetricFloatFilter m_heightSmoother; // +0x14
    float                 m_baseHeight;     // +0x24 (PlayerZapController + 0x590)
    float                 m_maxHeight;      // +0x28
    uint8_t               m_pad_2C[0x10];   // total 0x3C
};

class ZapCameraYawController : public ZapComponentBase {
public:
    ZapCameraYawController();
    virtual ~ZapCameraYawController();

    uint8_t m_pad_14[0x1C]; // total 0x30

    void StartTimedTransition(float targetYaw, float duration);
};

class ZapCameraRollController : public ZapComponentBase {
public:
    ZapCameraRollController();
    virtual ~ZapCameraRollController();

    uint8_t m_pad_14[0x10]; // total 0x24
};

class ZapVehicleListMgr : public ZapComponentBase {
public:
    ZapVehicleListMgr();
    virtual ~ZapVehicleListMgr();

    uint8_t m_pad_14[0x4D0]; // total 0x4E4
};

class ZapTimeController : public ZapComponentBase {
public:
    ZapTimeController();
    virtual ~ZapTimeController();

    float    m_slowMotionMultiplier; // +0x14
    float    m_desiredSimSpeed;      // +0x18
    float    m_appliedSimSpeed;      // +0x1C
    float    m_param20;              // +0x20
    ZapLevel m_savedLevel24;         // +0x24
    bool8_t  m_timeControlDisabled;  // +0x28
    bool8_t  m_forceApplySpeed;      // +0x29
    bool8_t  m_forceSlowMoAtLevel0;  // +0x2A
    uint8_t  m_pad_2B;               // total 0x2C

    void SetForceSlowMoAtLevel0(bool8_t flag) { m_forceSlowMoAtLevel0 = flag; }
    void SetTimeControlDisabled(bool8_t disabled);
};

class ZapSpawnValidator : public ZapComponentBase {
public:
    ZapSpawnValidator();
    virtual ~ZapSpawnValidator();

    uint8_t m_pad_14[0x18]; // total 0x2C
};

class ZapCameraRoadBoundaryController : public ZapComponentBase {
public:
    ZapCameraRoadBoundaryController();
    virtual ~ZapCameraRoadBoundaryController();

    int32_t m_collisionState;  // +0x14
    float   m_cooldownElapsed; // +0x18
    bool8_t m_flag1C;          // +0x1C
    uint8_t m_pad_1D[3];       // total 0x20

    void ResolveCollision();
};

struct ZapSelectorRangeTable {
    float m_values[7];
};

class ZapSettings {
public:
    ZapSettings();

    ZapLevelSettings      m_levels[9];          // +0x000..+0x2F3
    ZapSelectorRangeTable m_selectorRangeTable; // +0x2F4..+0x30F
    uint8_t               m_pad_310[0x50];      // +0x310..+0x35F
    float                 m_leaveLevel0Param;   // +0x360
    float                 m_param364;           // +0x364
    float                 m_angleRateClamp;     // +0x368 (PlayerZapController + 0xEC0)
    PlayerZapController  *m_ownerPlayerZap;     // +0x36C
    float                 m_boostVelScale;      // +0x370
    float                 m_boostVelFactor;     // +0x374
    float                 m_boostDotMin;        // +0x378
    float                 m_boostDotGain;       // +0x37C
};

class ZapCutsceneStateSnapshot {
public:
    bool8_t  m_componentEnabled00;  // +0x00
    bool8_t  m_componentEnabled01;  // +0x01
    bool8_t  m_componentEnabled02;  // +0x02
    bool8_t  m_componentEnabled03;  // +0x03
    bool8_t  m_componentEnabled04;  // +0x04
    bool8_t  m_componentEnabled05;  // +0x05
    bool8_t  m_componentEnabled06;  // +0x06
    bool8_t  m_componentEnabled07;  // +0x07
    bool8_t  m_componentEnabled08;  // +0x08
    bool8_t  m_componentEnabled09;  // +0x09
    bool8_t  m_componentEnabled10;  // +0x0A
    bool8_t  m_componentEnabled11;  // +0x0B
    bool8_t  m_componentEnabled12;  // +0x0C
    bool8_t  m_componentEnabled13;  // +0x0D
    bool8_t  m_componentEnabled14;  // +0x0E
    bool8_t  m_timeControlDisabled; // +0x0F
    bool8_t  m_selectionSuppressed; // +0x10
    uint8_t  m_pad_11[3];           // +0x11..+0x13
    ZapLevel m_savedCurrentLevel;   // +0x14
    ZapLevel m_savedRequestedLevel; // +0x18
};

class PlayerZapController {
public:
    PlayerZapController();
    virtual ~PlayerZapController();

    ZapRoadTracker                  m_roadTracker;            // +0x004 (0xC0)
    ZapInputController              m_inputController;        // +0x0C4 (0x44)
    ZapAttackController             m_attackController;       // +0x108 (0x230)
    ZapTargetSelector               m_targetSelector;         // +0x338 (0x2C)
    PlayerZapTransitionMgr          m_transitionMgr;          // +0x364 (0x38)
    PlayerZapState                  m_zapState;               // +0x39C (0x30)
    ZapCameraTargetController       m_cameraTargetController; // +0x3CC (0x88)
    ZapVisualController             m_visualController;       // +0x454 (0xF0)
    ZapEventDispatcher              m_eventDispatcher;        // +0x544 (0x28)
    ZapCameraHeightController       m_cameraHeightController; // +0x56C (0x3C)
    ZapCameraYawController          m_yawController;          // +0x5A8 (0x30)
    ZapCameraRollController         m_rollController;         // +0x5D8 (0x24)
    ZapVehicleListMgr               m_vehicleLists;           // +0x5FC (0x4E4)
    ZapTimeController               m_timeController;         // +0xAE0 (0x2C)
    ZapSpawnValidator               m_spawnController;        // +0xB0C (0x2C)
    ZapCameraRoadBoundaryController m_roadBoundaryController; // +0xB38 (0x20)
    ZapSettings                     m_settings;               // +0xB58 (0x380)
    int32_t                         m_localId;                // +0xED8
    ZapCamera                      *m_zapCamera;              // +0xEDC
    bool8_t                         m_flagEE0;                // +0xEE0
    uint8_t                         m_pad_EE1[3];

    ZapCamera *GetZapCamera() const { return m_zapCamera; }
    ZapLevelSettings *GetLevelSettings(ZapLevel level);
    bool IsCameraInsideVehicleBounds(uint32_t camHandle, GameVehicle *veh);
    void SetAllComponentsEnabled(bool enabled);
    void EnterZapLevel(ZapLevel level);
    void SyncCameraAndGroundHeight();
    void SetActionPointTracking(const Vec4f *pt, float yawRad, float duration, bool8_t snapLevel, bool8_t emitArrive);
    void CaptureCutsceneState(ZapCutsceneStateSnapshot *outSnapshot);
};

// ---------------------------------------------------------------------------
// Events
// ---------------------------------------------------------------------------

class IZapEvent {
public:
    void                *m_callbackCtx; // +0x04
    PlayerZapController *m_owner;       // +0x08

    virtual ~IZapEvent() = 0;
    virtual void Execute() {}
};

class ZapEvent_OnLeaveLevel : public IZapEvent {
public:
    ZapLevel m_level; // +0x0C

    virtual ~ZapEvent_OnLeaveLevel();
    virtual void Execute();
};

class ZapCallbackHelper {
public:
    uint32_t             m_pad_00;
    PlayerZapController *m_owner; // +0x04

    void EmitCallbackOnZapToVehicle(GameVehicle *veh, bool8_t showPreview);
};

// ---------------------------------------------------------------------------
// Static layout assertions
// ---------------------------------------------------------------------------

DSF_STATIC_ASSERT(sizeof(HighLevelAIRouteManager) == 0x10200, hlrm_size);
DSF_STATIC_ASSERT(offsetof(AIManager, m_highLevelRouteManager) == 0x550, aimgr_hl);
DSF_STATIC_ASSERT(sizeof(ZapRoadTracker) == 0xC0, sz_road);
DSF_STATIC_ASSERT(sizeof(ZapInputController) == 0x44, sz_input);
DSF_STATIC_ASSERT(sizeof(ZapAttackController) == 0x230, sz_attack);
DSF_STATIC_ASSERT(sizeof(ZapTargetSelector) == 0x2C, sz_target);
DSF_STATIC_ASSERT(sizeof(PlayerZapTransitionMgr) == 0x38, sz_trans);
DSF_STATIC_ASSERT(sizeof(PlayerZapState) == 0x30, sz_state);
DSF_STATIC_ASSERT(sizeof(ZapCameraTargetController) == 0x88, sz_camtarget);
DSF_STATIC_ASSERT(sizeof(ZapVisualController) == 0xF0, sz_visual);
DSF_STATIC_ASSERT(sizeof(ZapEventDispatcher) == 0x28, sz_events);
DSF_STATIC_ASSERT(offsetof(ZapEventDispatcher, m_owner) == 0x04, off_event_owner);
DSF_STATIC_ASSERT(sizeof(ZapCameraHeightController) == 0x3C, sz_height);
DSF_STATIC_ASSERT(sizeof(ZapCameraYawController) == 0x30, sz_yaw);
DSF_STATIC_ASSERT(sizeof(ZapCameraRollController) == 0x24, sz_roll);
DSF_STATIC_ASSERT(sizeof(ZapVehicleListMgr) == 0x4E4, sz_vehlists);
DSF_STATIC_ASSERT(sizeof(ZapTimeController) == 0x2C, sz_time);
DSF_STATIC_ASSERT(sizeof(ZapSpawnValidator) == 0x2C, sz_spawn);
DSF_STATIC_ASSERT(sizeof(ZapCameraRoadBoundaryController) == 0x20, sz_roadbound);
DSF_STATIC_ASSERT(sizeof(ZapSettings) == 0x380, sz_settings);
DSF_STATIC_ASSERT(sizeof(PlayerZapController) == 0xEE4, sz_pzc);

DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_roadTracker) == 0x004, off_road);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_inputController) == 0x0C4, off_input);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_attackController) == 0x108, off_attack);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_targetSelector) == 0x338, off_target);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_transitionMgr) == 0x364, off_trans);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_zapState) == 0x39C, off_state);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_cameraTargetController) == 0x3CC, off_camtarget);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_visualController) == 0x454, off_visual);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_eventDispatcher) == 0x544, off_events);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_cameraHeightController) == 0x56C, off_height);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_yawController) == 0x5A8, off_yaw);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_rollController) == 0x5D8, off_roll);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_vehicleLists) == 0x5FC, off_vehlists);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_timeController) == 0xAE0, off_time);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_spawnController) == 0xB0C, off_spawn);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_roadBoundaryController) == 0xB38, off_roadbound);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_settings) == 0xB58, off_settings);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_localId) == 0xED8, off_localid);
DSF_STATIC_ASSERT(offsetof(PlayerZapController, m_zapCamera) == 0xEDC, off_cam);

DSF_STATIC_ASSERT(offsetof(ZapTransitionTask_EnterLevel0Base, m_targetVehicle) == 0x0C, off_el0b_tv);
DSF_STATIC_ASSERT(offsetof(ZapTransitionTask_EnterLevel0Base, m_transitionCameraHandle) == 0x34, off_el0b_tch);
DSF_STATIC_ASSERT(offsetof(ZapTransitionTask_EnterLevel0Base, m_startCameraFov) == 0x78, off_el0b_fov);
DSF_STATIC_ASSERT(offsetof(ZapTransitionTask_EnterLevel0Base, m_elapsedSec) == 0x94, off_el0b_el);
DSF_STATIC_ASSERT(sizeof(ZapTransitionTask_EnterLevel0Base) == 0x98, sz_el0b);
DSF_STATIC_ASSERT(offsetof(ZapTransitionTask_EnterLevel0, m_isLongDistance) == 0x9C, off_el0_ld);
DSF_STATIC_ASSERT(offsetof(ZapTransitionTask_EnterLevel0, m_pathQueryHandle) == 0xA4, off_el0_pqh);
DSF_STATIC_ASSERT(offsetof(ZapTransitionTask_EnterLevel0, m_isAborted) == 0xDB, off_el0_ab);

#endif // DSF_DECOMP_ZAP_REM_B_H
