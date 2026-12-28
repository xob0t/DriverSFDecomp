#ifndef DSF_DECOMP_ZAP_VISUAL_CONTROLLER_H
#define DSF_DECOMP_ZAP_VISUAL_CONTROLLER_H

#include "dsf_decomp.h"
#include "zap/ZapCameraHandle.h"
#include "zap/ZapComponentBase.h"
#include "zap/ZapSettings.h"

class GameVehicle;
class PlayerZapController;

struct ZapLevel {
    int32_t value;
    ZapLevel() {}
    ZapLevel(int32_t v) : value(v) {}
    bool operator==(const ZapLevel &other) const { return value == other.value; }
    bool operator!=(const ZapLevel &other) const { return value != other.value; }
};

extern const ZapLevel g_ZapLevel_One;
extern const ZapLevel g_ZapLevel_Two;
extern const ZapLevel g_ZapLevel_Three;
extern const ZapLevel g_ZapLevel_Four;
extern const ZapLevel g_ZapLevel_Five;

extern void __cdecl WorldLightmap_SetChannelEnabled(bool8_t terrainEnabled, bool8_t buildingEnabled);
extern float __cdecl CameraClipPreset_GetNearPlane(int32_t level);

extern void *__cdecl ClassFactory_MakeObject(void **outObj, int32_t classId);
extern void *__cdecl ClassFactory_GetClassInfo(int32_t classId);
extern int32_t __cdecl ClassFactory_ClassOf(const void *obj);
extern void __cdecl ClassFactory_FreeObject(int32_t classId, void *obj);
extern void __cdecl GameAllocator_Free(void *ptr);

struct RenderContextHandle {
    void *ptr;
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
    uint8_t              m_pad_10[0x2EA0];
};

class GamerTagManager {
public:
    virtual void vslot00() = 0;
    virtual void vslot01() = 0;
    virtual void vslot02() = 0;
    virtual void vslot03() = 0;
    virtual void vslot04() = 0;
    virtual void vslot05() = 0;
    virtual void vslot06() = 0;
    virtual void vslot07() = 0;
    virtual void vslot08() = 0;
    virtual void vslot09() = 0;
    virtual void vslot10() = 0;
    virtual void vslot11() = 0;
    virtual void vslot12() = 0;
    virtual void vslot13() = 0;
    virtual void vslot14() = 0;
    virtual void vslot15() = 0;
    virtual void vslot16() = 0;
    virtual void vslot17() = 0;
    virtual void vslot18() = 0;
    virtual void vslot19() = 0;
    virtual void vslot20() = 0;
    virtual void vslot21() = 0;
    virtual void vslot22() = 0;
    virtual void vslot23() = 0;
    virtual void vslot24() = 0;
    virtual void SetZapHUDVisibility(bool visible, bool blocked, int32_t localPlayerId) = 0; // +0x64
};

class SoundTransitionAmbienceService {
public:
    void PlayZapZoomDeniedSound(bool isZoomOut);
};

class OneShotSoundManager {
public:
    uint32_t PlayUIOrCountdownByEventId(uint32_t eventId, bool flag);
};

class Engine {
public:
    uint8_t                         m_pad_000[0x284];
    SoundTransitionAmbienceService *m_soundTransitionAmbienceService; // +0x284
    uint8_t                         m_pad_288[0xAC];
    CityStateSlot                  *m_cityState;                      // +0x334
    uint8_t                         m_pad_338[0x3E0];
    GamerTagManager                *m_gamerTagManager;                // +0x718
    uint8_t                         m_pad_71C[0x0C];
    OneShotSoundManager            *m_oneShotSoundManager;            // +0x728

    static Engine *s_instance;
    static Engine *__cdecl GetSingletonSlow();

    static inline Engine *GetSingleton() {
        if (s_instance == 0) {
            s_instance = GetSingletonSlow();
        }
        return s_instance;
    }
};

class GameVehicle {
public:
    void ClearPlayerFlashEffect(int32_t localPlayerId);
};

class ZapShiftTargetVisual {
public:
    virtual ~ZapShiftTargetVisual();

    int32_t      m_viewportIndex; // +0x04
    GameVehicle *m_targetVehicle; // +0x08
    Vec4f        m_focusPos;      // +0x0C
    bool8_t      m_isActive;      // +0x1C

    void Update();
    void Render(RenderContextHandle renderCtx);
};

class IVehicleDeletionListener {
public:
    virtual ~IVehicleDeletionListener() {}
    virtual void OnVehicleDeleted(GameVehicle *veh) = 0;
};

class ZapInputController : public ZapComponentBase {
public:
    uint8_t m_pad_14[0x30];
    float GetPanX() const;
    float GetPanY() const;
};

class PlayerZapState : public ZapComponentBase {
public:
    int32_t m_currentLevel;       // +0x14
    int32_t m_requestedLevel;     // +0x18
    int32_t m_activeLevel;        // +0x1C
    float   m_cameraLevelFloat;   // +0x20
    int32_t m_committedLevel;     // +0x24
    float   m_transitionProgress; // +0x28
    uint32_t m_pad_2C;            // +0x2C

    ZapLevel GetCurrentLevel() const;
    ZapLevel GetRequestedLevel() const;
    float GetTransitionProgress() const;
};

class ZapClipPlaneController {
public:
    float                m_nearZ[4]; // +0x00 {curr, start, target, default}
    float                m_farZ[4];  // +0x10 {curr, start, target, default}
    PlayerZapController *m_owner;    // +0x20

    void SetTargetForLevel(const ZapLevel &fromLevel, const ZapLevel &toLevel);
    void SyncWithZapCamera(ZapCameraHandle zapCamera);
    void ApplyToViewportCamera(const ZapLevel &currentLevel, const ZapLevel &requestedLevel, float progress);
    void UpdateLerpAndApply();
};

class ZapVisualController : public ZapComponentBase, public IVehicleDeletionListener {
public:
    virtual void Init(PlayerZapController *owner);
    virtual ~ZapVisualController();
    virtual void SetEnabled(bool enabled);
    virtual void Update();
    virtual void OnVehicleDeleted(GameVehicle *veh);

    ZapClipPlaneController m_clipPlaneCtrl;        // +0x18..+0x3B
    uint8_t                m_pad_3C[0x7C];         // +0x3C..+0xB7
    float                  m_blockedFadeTimer;     // +0xB8
    uint8_t                m_pad_BC[4];            // +0xBC
    GameVehicle           *m_highlightedVehicle;   // +0xC0
    uint8_t                m_pad_C4[4];            // +0xC4
    bool8_t                m_gamerTagHudEnabled;   // +0xC8
    uint8_t                m_pad_C9[3];            // +0xC9
    bool8_t                m_targetBlockedFlag;    // +0xCC
    uint8_t                m_pad_CD[2];            // +0xCD
    bool8_t                m_coronaVisible;        // +0xCF
    uint8_t                m_pad_D0[4];            // +0xD0
    ZapShiftTargetVisual  *m_shiftRenderEffect;    // +0xD4
    uint8_t                m_pad_D8[4];            // +0xD8
    float                  m_defaultCoronaParam;   // +0xDC
    float                  m_overrideCoronaParam;  // +0xE0
    uint32_t               m_baseCoronaType;       // +0xE4
    uint32_t               m_overrideCoronaType;   // +0xE8
    bool8_t                m_coronaOverrideActive; // +0xEC
    uint8_t                m_pad_ED[3];            // +0xED..+0xEF

    void UpdateLevel5RenderDetail();
    void OnLevelChanged_UpdateClipPlanes(const ZapLevel &fromLevel, const ZapLevel &toLevel);
    void ClearHighlightedVehicleFlash();
    int32_t IsShiftRenderEffectActive() const;
    void UpdateShiftRenderEffect();
    void RenderShiftEffect(RenderContextHandle renderCtx);
    void CreateShiftRenderEffect();
    void SetCoronaVisible(bool visible);
    void UpdateGamerTagHUDVisibility();
    void UpdateCoronaFromPanInput();
    void SetOrOverrideCorona(uint32_t coronaType, float unusedParam, bool isOverride);
    void PlayZoomInDeniedSound();
    void PlayZoomOutDeniedSound();
    void DestroyShiftRenderEffect();
    void SyncClipPlanesWithCamera(WeakHandle<ZapCamera> zapCamera);
    ZapVisualController *ScalarDeletingDtor(uint8_t flags);
};

class PlayerZapController {
public:
    uint8_t            m_pad_000[0xC4];
    ZapInputController m_inputController;  // +0x0C4..+0x107
    uint8_t            m_pad_108[0x294];
    PlayerZapState     m_zapState;         // +0x39C..+0x3CB
    uint8_t            m_pad_3CC[0x88];
    ZapVisualController m_visualController;// +0x454..+0x543
    uint8_t            m_pad_544[0x614];
    ZapSettings        m_settings;         // +0xB58..+0xED7
    int32_t            m_localId;          // +0xED8
    ZapCamera         *m_zapCamera;        // +0xEDC
    bool8_t            m_enterLevel0Active;// +0xEE0
    uint8_t            m_pad_EE1[3];
};

#endif // DSF_DECOMP_ZAP_VISUAL_CONTROLLER_H
