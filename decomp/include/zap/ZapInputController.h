#ifndef DSF_DECOMP_ZAP_INPUT_CONTROLLER_H
#define DSF_DECOMP_ZAP_INPUT_CONTROLLER_H

#include "dsf_decomp.h"
#include "common/InputActionMap.h"

class PlayerZapController;

class IInputActionEvaluator {
public:
    virtual void vslot0() = 0;
    virtual float GetValue() const = 0; // +0x04
};

struct InputActionHandle {
    IInputActionEvaluator *m_eval;

    InputActionHandle() {}
    InputActionHandle(IInputActionEvaluator *e) : m_eval(e) {}
    float GetValue() const { return m_eval->GetValue(); }
};

struct DigitalActionState {
    IInputActionEvaluator *m_eval;
    bool8_t                m_prevPressed;
    uint8_t                m_pad_05[3];

    DigitalActionState() {}
};

#include "common/ClassFactoryHandle.h"

extern ClassFactoryHandle __cdecl ClassFactory_MakeObject(uint32_t classId);
extern const char * __cdecl ClassFactory_GetClassInfo(uint32_t classId);
extern int32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(int32_t classId, void *obj);

#include "common/ClassFactoryPtr.h"

class __declspec(novtable) ZapInputComponentBase {
public:
    PlayerZapController *m_owner;         // +0x04
    bool8_t              m_enabled;       // +0x08
    uint8_t              m_pad_09[3];     // +0x09
    uint32_t             m_updateCounter; // +0x0C
    uint32_t             m_updatePeriod;  // +0x10

    ZapInputComponentBase()
        : m_owner(0), m_enabled(0), m_updateCounter(1), m_updatePeriod(1) {}

    virtual void Init(PlayerZapController *owner);
    virtual ~ZapInputComponentBase();
    virtual void SetEnabled(bool enabled);
    virtual void Update();
};

class ZapInputController : public ZapInputComponentBase {
public:
    ClassFactoryPtr<InputActionMap> m_inputActionMap;           // +0x14
    bool8_t                         m_zapInTriggered;           // +0x18
    bool8_t                         m_zoomOutTriggered;         // +0x19
    bool8_t                         m_zoomInTriggered;          // +0x1A
    bool8_t                         m_zapSpawnTapTriggered;     // +0x1B
    bool8_t                         m_zapSpawnHoldTriggered;    // +0x1C
    bool8_t                         m_zapAttackTriggered;       // +0x1D
    bool8_t                         m_overrideActive;           // +0x1E
    bool8_t                         m_suppressZapInUntilRelease;// +0x1F
    bool8_t                         m_zapInHoldPreviewActive;   // +0x20
    bool8_t                         m_field21;                  // +0x21
    bool8_t                         m_zapAttackHoldArmed;       // +0x22
    bool8_t                         m_anyAxisMoved;             // +0x23
    float                           m_prevZoomAxis;             // +0x24
    float                           m_panX;                     // +0x28
    float                           m_panY;                     // +0x2C
    float                           m_cameraRotate;             // +0x30
    float                           m_zapAttackHoldDuration;    // +0x34
    float                           m_zapAttackHoldTimer;       // +0x38
    float                           m_zapSpawnHoldDuration;     // +0x3C
    float                           m_zapSpawnHoldTimer;        // +0x40

    ZapInputController();
    virtual ~ZapInputController();
    virtual void SetEnabled(bool enabled);
    virtual void Update();

    float GetPanX() const;
    float GetPanY() const;
    bool8_t IsZoomOutTriggered() const;
    bool8_t IsZoomInTriggered() const;
    bool8_t IsZapInTriggered() const;
    bool8_t IsZapAttackTriggered() const;
    bool8_t ConsumeZapSpawnHoldTriggered();
    bool8_t ConsumeZapSpawnTapTriggered();
    void InjectOverrideInput(float panY, float panX, bool8_t zapIn);
    float GetCameraRotateInput() const;
    int32_t HasAnyActiveInput() const;
    void SuppressZapInUntilRelease();
    bool IsZapSpawnInProcess() const;
    int32_t IsZapAttackButtonHeld() const;
    void Initialize(PlayerZapController *owner, uint32_t localId);
    void DestroyActionMap();
    ZapInputController *ScalarDeletingDtor(uint32_t flags);
};

#include <stddef.h>
#define DSF_ZAP_INPUT_CTRL_STATIC_ASSERT(cond, name) typedef char dsf_zap_input_ctrl_sa_##name[(cond) ? 1 : -1]
DSF_ZAP_INPUT_CTRL_STATIC_ASSERT(sizeof(DigitalActionState) == 0x08, DigitalActionState_size);
DSF_ZAP_INPUT_CTRL_STATIC_ASSERT(offsetof(DigitalActionState, m_eval) == 0, DigitalActionState_m_eval);
DSF_ZAP_INPUT_CTRL_STATIC_ASSERT(offsetof(DigitalActionState, m_prevPressed) == 0x04, DigitalActionState_m_prevPressed);
DSF_ZAP_INPUT_CTRL_STATIC_ASSERT(sizeof(ZapInputComponentBase) == 0x14, ZapInputComponentBase_size);
DSF_ZAP_INPUT_CTRL_STATIC_ASSERT(sizeof(ZapInputController) == 0x44, ZapInputController_size);
#undef DSF_ZAP_INPUT_CTRL_STATIC_ASSERT

#endif // DSF_DECOMP_ZAP_INPUT_CONTROLLER_H
