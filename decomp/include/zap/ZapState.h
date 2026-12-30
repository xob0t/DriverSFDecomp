#ifndef DSF_DECOMP_ZAP_STATE_H
#define DSF_DECOMP_ZAP_STATE_H

#include "dsf_decomp.h"
#include "zap/ZapComponentBase.h"
#include "zap/ZapSettings.h"

class PlayerZapController;
class GameVehicle;
class Camera;
class CameraSystem;
class Engine;

#include "vehicle/GameVehicleHandle.h"

class Camera {
public:
    uint32_t m_pad_000[0x82]; // +0x000..+0x207 (PC 1.04 Camera sizeof == 0x208, align 4)

    const Mat44f &GetMatrix() const;
    void SetPrevMatrix(const Mat44f &mat);
};

class ZapCamera : public Camera {
public:
    uint8_t m_pad_208[0x2B4]; // +0x208..+0x4BB
    float   m_param4BC;       // +0x4BC
    uint8_t m_pad_4C0[0x24];
    bool8_t m_flag4E4;        // +0x4E4
    uint8_t m_pad_4E5[0x17];  // +0x4E5..+0x4FB (PC 1.04 0x00D48041: pool 0x20 size 0x4FC)

    void SetZapTargetHeight(float h) {
        m_param4BC = h;
        m_flag4E4 = 1;
    }
};

class Engine {
public:
    uint8_t       m_pad_000[0x348];
    CameraSystem *m_cameraSystem; // +0x348
};

extern Engine *g_EngineSingleton;
extern Engine * __cdecl Engine_GetSingleton();

static inline Engine *GetEngine() {
    if (g_EngineSingleton == 0) {
        g_EngineSingleton = Engine_GetSingleton();
    }
    return g_EngineSingleton;
}

class ZapLevel {
public:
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
            if ((rhs.m_value >= 0 && rhs.m_value <= Five.m_value) ||
                rhs.m_value == Six.m_value ||
                rhs.m_value == Seven.m_value ||
                rhs.m_value == Eight.m_value) {
                m_value = rhs.m_value;
            }
        }
        return *this;
    }

    bool operator==(const ZapLevel &rhs) const {
        return m_value == rhs.m_value;
    }

    bool operator!=(const ZapLevel &rhs) const {
        return m_value != rhs.m_value;
    }

    bool operator<(const ZapLevel &rhs) const {
        return m_value < rhs.m_value;
    }

    bool operator>(const ZapLevel &rhs) const {
        return m_value > rhs.m_value;
    }

    ZapLevel operator++();
    ZapLevel operator--();
};

class PlayerZapTransitionMgr : public ZapComponentBase {
public:
    int32_t m_state; // +0x14 (PlayerZapController+0x378)
    uint8_t m_pad_18[0x20];

    void AbortActiveTask();
};

#include "zap/ZapVisualComponent.h"

#include "zap/ZapCallbackMgr.h"

typedef char ZapCallbackMgrSize[(sizeof(ZapCallbackMgr) == 0x28) ? 1 : -1];
typedef char ZapCallbackMgrOwnerOffset[(offsetof(ZapCallbackMgr, m_owner) == 0x04) ? 1 : -1];
typedef char ZapCallbackMgrContextOffset[(offsetof(ZapCallbackMgr, m_callbackCtx) == 0x08) ? 1 : -1];

class ZapCameraHeightController : public ZapComponentBase {
public:
    uint8_t m_pad_14[0x10];
    float   m_targetHeight; // +0x24 (PlayerZapController+0x590)
    uint8_t m_pad_28[0x14];

    void SetTargetHeight(float h) {
        m_targetHeight = h;
    }
};

class PlayerZapState : public ZapComponentBase {
public:
    ZapLevel m_currentLevel;       // +0x14
    ZapLevel m_requestedLevel;     // +0x18
    ZapLevel m_level1C;            // +0x1C
    float    m_cameraLevelFloat;   // +0x20
    ZapLevel m_committedLevel;     // +0x24
    float    m_transitionProgress; // +0x28
    bool     m_flag2C;             // +0x2C
    bool     m_overrideAltitude;   // +0x2D
    uint8_t  m_pad_2E[2];          // +0x2E

    PlayerZapState();
    virtual void Init(PlayerZapController *owner);
    virtual ~PlayerZapState();
    virtual void Update();

    float GetTransitionProgress() const;

    bool StepRequestedLevelUp();
    bool StepRequestedLevelDown();
    void ProcessZoomInput();
    void UpdateTransitionMetrics();

    void ForceLevelAndProgress(ZapLevel current, ZapLevel requested, float progress, bool abortTransition);
    void ForceLevelsExact(ZapLevel current, ZapLevel requested, float progress, float cameraLevelFloat, bool abortTransition);
    void SnapToLevel(ZapLevel level, bool emitArriveEvent, bool abortTransition);
    void SetCurrentLevel(ZapLevel level);
    void RequestLevel(ZapLevel level);
};

class ZapTimeController : public ZapComponentBase {
public:
    float    m_slowMotionMultiplier; // +0x14
    float    m_desiredSimSpeed;      // +0x18
    float    m_appliedSimSpeed;      // +0x1C
    float    m_param20;              // +0x20
    ZapLevel m_savedLevel24;         // +0x24
    bool     m_timeControlDisabled;  // +0x28
    bool     m_forceApplySpeed;      // +0x29
    bool     m_forceSlowMoAtLevel0;  // +0x2A
    uint8_t  m_pad_2B;               // +0x2B

    ZapTimeController();
    virtual void Init(PlayerZapController *owner);
    virtual ~ZapTimeController();
    virtual void Update();

    void SetTimeControlDisabled(bool8_t disabled);
};

class PlayerZapController {
public:
    uint8_t                   m_pad_000[0x364];
    PlayerZapTransitionMgr    m_transitionMgr;          // +0x364 (size 0x38)
    PlayerZapState            m_zapState;               // +0x39C (size 0x30)
    uint8_t                   m_pad_3CC[0x88];
    ZapVisualController       m_visualController;       // +0x454 (size 0xF0)
    ZapCallbackMgr            m_callbackMgr;            // +0x544 (size 0x28)
    ZapCameraHeightController m_cameraHeightController; // +0x56C (size 0x3C)
    uint8_t                   m_pad_5A8[0x538];
    ZapTimeController         m_timeController;         // +0xAE0 (size 0x2C)
    uint8_t                   m_pad_B0C[0x4C];
    ZapSettings               m_settings;               // +0xB58 (size 0x380)
    int32_t                   m_localId;                // +0xED8
    ZapCamera                *m_zapCamera;              // +0xEDC
    bool                      m_flagEE0;                // +0xEE0
    uint8_t                   m_pad_EE1[3];

    void                 ForceLevelsExact(ZapLevel currentLevel, ZapLevel requestedLevel, float progress, float cameraLevel);             // +0xEE1
};

typedef char ZapVisualPlayerSize[(sizeof(PlayerZapController) == 0xEE4) ? 1 : -1];
// VC9 supports offsetof on these non-standard-layout types.
#if defined(_MSC_VER) && !defined(__clang__)
typedef char ZapVisualPlayerOffset[(offsetof(PlayerZapController, m_visualController) == 0x454) ? 1 : -1];
#endif

#include <stddef.h>
#define DSF_ZAP_STATE_STATIC_ASSERT(cond, name) typedef char dsf_zap_state_sa_##name[(cond) ? 1 : -1]
DSF_ZAP_STATE_STATIC_ASSERT(sizeof(PlayerZapTransitionMgr) == 0x38, PlayerZapTransitionMgr_size);
DSF_ZAP_STATE_STATIC_ASSERT(sizeof(ZapCameraHeightController) == 0x3C, ZapCameraHeightController_size);
DSF_ZAP_STATE_STATIC_ASSERT(sizeof(PlayerZapState) == 0x30, PlayerZapState_size);
DSF_ZAP_STATE_STATIC_ASSERT(sizeof(ZapTimeController) == 0x2C, ZapTimeController_size);
DSF_ZAP_STATE_STATIC_ASSERT(sizeof(PlayerZapController) == 0xEE4, PlayerZapController_size);
DSF_ZAP_STATE_STATIC_ASSERT(sizeof(Camera) == 0x208, Camera_size);
DSF_ZAP_STATE_STATIC_ASSERT(sizeof(ZapCamera) == 0x4FC, ZapCamera_size);
DSF_ZAP_STATE_STATIC_ASSERT(offsetof(ZapCamera, m_param4BC) == 0x4BC, ZapCamera_m_param4BC);
DSF_ZAP_STATE_STATIC_ASSERT(offsetof(ZapCamera, m_flag4E4) == 0x4E4, ZapCamera_m_flag4E4);
DSF_ZAP_STATE_STATIC_ASSERT(offsetof(Engine, m_cameraSystem) == 0x348, Engine_m_cameraSystem);
#undef DSF_ZAP_STATE_STATIC_ASSERT

#endif // DSF_DECOMP_ZAP_STATE_H
