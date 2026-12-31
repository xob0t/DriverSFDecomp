#ifndef DSF_ZAP_VISUAL_COMPONENT_H
#define DSF_ZAP_VISUAL_COMPONENT_H

#include "dsf_decomp.h"
#include "zap/ZapCameraHandle.h"
#include "zap/ZapComponentBase.h"

// Keep the class or struct tag supplied by each caller. VC9 encodes it in the symbol.
__if_not_exists(ZapLevel) { struct ZapLevel; }
class GameVehicle;

class IVehicleDeletionListener {
public:
    virtual ~IVehicleDeletionListener() {}
    virtual void OnVehicleDeleted(GameVehicle *veh) = 0;
};

struct RenderContextHandle {
    void *ptr;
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

template <typename T>
struct ClassFactoryPtr {
    T *m_ptr;
    void Release();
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

// 0x007B8BC0 installs 0x00E2DF88 at +0 and 0x00E2DF80 at +0x14.
// The listener destructor thunk at 0x007BA250 adjusts this by -0x14.
class ZapVisualController : public ZapComponentBase, public IVehicleDeletionListener {
public:
    __declspec(noinline) int32_t HasShiftRenderEffect() const;

    ZapVisualController();
    virtual void Init(PlayerZapController *owner);
    virtual ~ZapVisualController();
    virtual void SetEnabled(bool enabled);
    virtual void Update();
    virtual void OnVehicleDeleted(GameVehicle *veh);

    ZapClipPlaneController m_clipPlaneCtrl;        // +0x18..+0x3B
    Vec4f                  m_primarySelectionColour;   // +0x3C
    Vec4f                  m_secondarySelectionColour; // +0x4C
    uint8_t                m_pad_5C[0x4C];
    float                  m_selectionHeightOffset;
    float                  m_selectionRadiusMinor;
    float                  m_selectionRadiusMajor;
    float                  m_selectionParamB4;
    float                  m_blockedFadeTimer;     // +0xB8
    uint8_t                m_pad_BC[4];            // +0xBC
    GameVehicle           *m_highlightedVehicle;   // +0xC0
    uint8_t                m_pad_C4[4];            // +0xC4
    bool8_t                m_gamerTagHudEnabled;   // +0xC8
    uint8_t                m_pad_C9[3];            // +0xC9
    bool8_t                m_targetBlockedFlag;    // +0xCC
    uint8_t                m_pad_CD[2];            // +0xCD
    bool8_t                m_coronaVisible;        // +0xCF
    uint8_t                m_pad_D0;
    bool8_t                m_flagD1;
    uint8_t                m_pad_D2[2];
    ClassFactoryPtr<ZapShiftTargetVisual> m_shiftRenderEffect; // +0xD4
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
    void SetOrOverrideCorona(uint32_t coronaType, float unusedParam, bool8_t isOverride);
    void PlayZoomInDeniedSound();
    void PlayZoomOutDeniedSound();
    void DestroyShiftRenderEffect();
    void SyncClipPlanesWithCamera(WeakHandle<ZapCamera> zapCamera);
    ZapVisualController *ScalarDeletingDtor(uint8_t flags);
};

#define ZAP_VISUAL_STATIC_ASSERT(cond, name) typedef char assert_zap_visual_##name[(cond) ? 1 : -1]
ZAP_VISUAL_STATIC_ASSERT(sizeof(ZapShiftTargetVisual) == 0x20, target_size);
ZAP_VISUAL_STATIC_ASSERT(sizeof(ZapClipPlaneController) == 0x24, clip_size);
ZAP_VISUAL_STATIC_ASSERT(sizeof(ZapVisualController) == 0xF0, size);
ZAP_VISUAL_STATIC_ASSERT(offsetof(ZapVisualController, m_selectionHeightOffset) == 0xA8, ZapVisualController_m_selectionHeightOffset);
ZAP_VISUAL_STATIC_ASSERT(offsetof(ZapVisualController, m_selectionRadiusMinor) == 0xAC, ZapVisualController_m_selectionRadiusMinor);
ZAP_VISUAL_STATIC_ASSERT(offsetof(ZapVisualController, m_selectionRadiusMajor) == 0xB0, ZapVisualController_m_selectionRadiusMajor);
ZAP_VISUAL_STATIC_ASSERT(offsetof(ZapVisualController, m_selectionParamB4) == 0xB4, ZapVisualController_m_selectionParamB4);
ZAP_VISUAL_STATIC_ASSERT(offsetof(ZapVisualController, m_flagD1) == 0xD1, ZapVisualController_m_flagD1);
#undef ZAP_VISUAL_STATIC_ASSERT
typedef char ZapVisualAlignment[(__alignof(ZapVisualController) == 4) ? 1 : -1];
// VC9 supports offsetof on these non-standard-layout types.
#if defined(_MSC_VER) && !defined(__clang__)
typedef char ZapVisualClipOffset[(offsetof(ZapVisualController, m_clipPlaneCtrl) == 0x18) ? 1 : -1];
typedef char ZapVisualPrimaryOffset[(offsetof(ZapVisualController, m_primarySelectionColour) == 0x3C) ? 1 : -1];
typedef char ZapVisualSecondaryOffset[(offsetof(ZapVisualController, m_secondarySelectionColour) == 0x4C) ? 1 : -1];
typedef char ZapVisualHudOffset[(offsetof(ZapVisualController, m_gamerTagHudEnabled) == 0xC8) ? 1 : -1];
typedef char ZapVisualBlockedOffset[(offsetof(ZapVisualController, m_targetBlockedFlag) == 0xCC) ? 1 : -1];
typedef char ZapVisualEffectOffset[(offsetof(ZapVisualController, m_shiftRenderEffect) == 0xD4) ? 1 : -1];
#endif

#endif
