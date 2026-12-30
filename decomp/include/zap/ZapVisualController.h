#ifndef DSF_DECOMP_ZAP_VISUAL_CONTROLLER_H
#define DSF_DECOMP_ZAP_VISUAL_CONTROLLER_H

#include "world/WorldLightmap.h"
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

extern float __cdecl CameraClipPreset_GetNearPlane(int32_t level);

extern void *__cdecl ClassFactory_MakeObject(void **outObj, int32_t classId);
extern void *__cdecl ClassFactory_GetClassInfo(int32_t classId);
extern int32_t __cdecl ClassFactory_ClassOf(const void *obj);
extern void __cdecl ClassFactory_FreeObject(int32_t classId, void *obj);
extern void __cdecl GameAllocator_Free(void *ptr);

#include "zap/ZapVisualComponent.h"

#include <stddef.h>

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

    ShiftCoronaRenderer *GetCoronaRenderer() const;
};

#include "common/GamerTagManager.h"

class SoundTransitionAmbienceService {
public:
    void PlayZapZoomDeniedSound(bool isZoomOut);
    void OnZapTargetLevelChanged(int32_t level, int32_t localId);
    void OnZapModeChanged(bool8_t isPointTracking, int32_t localId);
};

class OneShotSoundManager;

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
    void *m_vftable; // +0x00
    void ClearPlayerFlashEffect(int32_t localPlayerId);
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

typedef char ZapVisualPlayerSize[(sizeof(PlayerZapController) == 0xEE4) ? 1 : -1];
// VC9 supports offsetof on these non-standard-layout types.
#if defined(_MSC_VER) && !defined(__clang__)
typedef char ZapVisualPlayerOffset[(offsetof(PlayerZapController, m_visualController) == 0x454) ? 1 : -1];
#endif

#define DSF_ZAP_VISUAL_CTRL_STATIC_ASSERT(cond, name) typedef char dsf_zap_visual_ctrl_sa_##name[(cond) ? 1 : -1]
DSF_ZAP_VISUAL_CTRL_STATIC_ASSERT(sizeof(CityStateSlot) == 0x2EB0, CityStateSlot_size);
DSF_ZAP_VISUAL_CTRL_STATIC_ASSERT(offsetof(CityStateSlot, m_coronaRenderer) == 0x0C, CityStateSlot_m_coronaRenderer);
DSF_ZAP_VISUAL_CTRL_STATIC_ASSERT(offsetof(Engine, m_soundTransitionAmbienceService) == 0x284, Engine_m_soundTransitionAmbienceService);
DSF_ZAP_VISUAL_CTRL_STATIC_ASSERT(offsetof(Engine, m_cityState) == 0x334, Engine_m_cityState);
DSF_ZAP_VISUAL_CTRL_STATIC_ASSERT(offsetof(Engine, m_gamerTagManager) == 0x718, Engine_m_gamerTagManager);
DSF_ZAP_VISUAL_CTRL_STATIC_ASSERT(offsetof(Engine, m_oneShotSoundManager) == 0x728, Engine_m_oneShotSoundManager);
DSF_ZAP_VISUAL_CTRL_STATIC_ASSERT(sizeof(ZapInputController) == 0x44, ZapInputController_size);
DSF_ZAP_VISUAL_CTRL_STATIC_ASSERT(sizeof(PlayerZapState) == 0x30, PlayerZapState_size);
DSF_ZAP_VISUAL_CTRL_STATIC_ASSERT(sizeof(PlayerZapController) == 0xEE4, PlayerZapController_size);
#undef DSF_ZAP_VISUAL_CTRL_STATIC_ASSERT

#endif // DSF_DECOMP_ZAP_VISUAL_CONTROLLER_H
