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

#include "zap/ZapVisualComponent.h"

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

#endif // DSF_DECOMP_ZAP_VISUAL_CONTROLLER_H
