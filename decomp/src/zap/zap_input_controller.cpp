#include "zap/ZapInputController.h"

extern "C" double __cdecl fabs(double x);
#pragma intrinsic(fabs)

// FUNCTION: DRIVER 0x007BA2B0
float ZapInputController::GetPanX() const {
    return m_panX;
}

// FUNCTION: DRIVER 0x007BA2C0
float ZapInputController::GetPanY() const {
    return m_panY;
}

// FUNCTION: DRIVER 0x007BA2D0
bool8_t ZapInputController::IsZoomOutTriggered() const {
    return m_zoomOutTriggered;
}

// FUNCTION: DRIVER 0x007BA2E0
bool8_t ZapInputController::IsZoomInTriggered() const {
    return m_zoomInTriggered;
}

// FUNCTION: DRIVER 0x007BA2F0
bool8_t ZapInputController::IsZapInTriggered() const {
    return m_zapInTriggered;
}

// FUNCTION: DRIVER 0x007BA300
bool8_t ZapInputController::IsZapAttackTriggered() const {
    return m_zapAttackTriggered;
}

// FUNCTION: DRIVER 0x007BA310
bool8_t ZapInputController::ConsumeZapSpawnHoldTriggered() {
    bool8_t val = m_zapSpawnHoldTriggered;
    m_zapSpawnHoldTriggered = 0;
    return val;
}

// FUNCTION: DRIVER 0x007BA320
bool8_t ZapInputController::ConsumeZapSpawnTapTriggered() {
    bool8_t val = m_zapSpawnTapTriggered;
    m_zapSpawnTapTriggered = 0;
    return val;
}

// FUNCTION: DRIVER 0x007BA330
void ZapInputController::InjectOverrideInput(float panY, float panX, bool8_t zapIn) {
    m_panY = panY;
    m_panX = panX;
    m_zapInTriggered = zapIn;
    m_overrideActive = 1;
}

// FUNCTION: DRIVER 0x007BA360
float ZapInputController::GetCameraRotateInput() const {
    return m_cameraRotate;
}

// FUNCTION: DRIVER 0x007BA370
int32_t ZapInputController::HasAnyActiveInput() const {
    if (static_cast<float>(fabs(m_panX)) > 0.01f ||
        fabs(m_panY) > 0.01 ||
        m_zapInTriggered ||
        m_zoomOutTriggered ||
        m_zoomInTriggered ||
        m_zapSpawnTapTriggered ||
        m_zapAttackTriggered) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x007BA3C0
void ZapInputController::SuppressZapInUntilRelease() {
    m_suppressZapInUntilRelease = 1;
}

// FUNCTION: DRIVER 0x007BA410
bool ZapInputController::IsZapSpawnInProcess() const {
    return m_zapSpawnHoldTimer <= 0.0f;
}

// FUNCTION: DRIVER 0x007BA440
ZapInputController::ZapInputController()
    : ZapInputComponentBase()
    , m_inputActionMap()
{
    m_prevZoomAxis = 0.0f;
    m_panX = 0.0f;
    m_panY = 0.0f;
    m_cameraRotate = 0.0f;
    m_zapInTriggered = 0;
    m_zoomOutTriggered = 0;
    m_zoomInTriggered = 0;
    m_zapSpawnTapTriggered = 0;
    m_zapSpawnHoldTriggered = 0;
    m_zapAttackTriggered = 0;
    m_overrideActive = 0;
    m_suppressZapInUntilRelease = 0;
    m_zapInHoldPreviewActive = 0;
    m_field21 = 0;
    m_zapAttackHoldArmed = 0;
    m_anyAxisMoved = 0;
    m_zapAttackHoldDuration = 0.6f;
    m_zapAttackHoldTimer = 0.6f;
    m_zapSpawnHoldDuration = 0.6f;
    m_zapSpawnHoldTimer = 0.6f;
}

// FUNCTION: DRIVER 0x007BA4C0
int32_t ZapInputController::IsZapAttackButtonHeld() const {
    if (m_inputActionMap->FindAction(0x69).GetValue() != 0.0f) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x007BA540
void ZapInputController::Initialize(PlayerZapController *owner, uint32_t localId) {
    m_owner = owner;
    ClassFactoryHandle h = ClassFactory_MakeObject(0x0B);
    InputActionMap *map = static_cast<InputActionMap *>(h.m_ptr);
    ClassFactory_GetClassInfo(0x0B);
    m_inputActionMap = map;
    map->Init(localId, 0x86);
}

// FUNCTION: DRIVER 0x007BA910
void ZapInputController::DestroyActionMap() {
    if (m_inputActionMap != 0) {
        m_inputActionMap.Release();
        m_inputActionMap = 0;
    }
}

// FUNCTION: DRIVER 0x007BA970
ZapInputController::~ZapInputController() {
    DestroyActionMap();
}

// FUNCTION: DRIVER 0x007BA990
int32_t InputActionMap::IsActionJustReleased(uint32_t actionId) {
    if (GetDigitalAction(actionId).m_prevPressed != 0) {
        if (FindAction(actionId).GetValue() == 0.0f) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x007BA9F0
ZapInputController *ZapInputController::ScalarDeletingDtor(uint32_t flags) {
    this->ZapInputController::~ZapInputController();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}
