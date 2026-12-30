#include "common/VcallTwoHopLeaves.h"

// =========================================================================
// 1. ReplaySystemTail (0x00737C20)
// =========================================================================

// FUNCTION: DRIVER 0x00737C20 SIZE 0x23
void ReplaySystemTail::WriteAllClientKeyframes() {
    for (ReplayClientMapNode *node = m_system.m_clientListHead; node != 0; node = node->m_iterNext) {
        node->m_client->WriteKeyframe();
    }
}

// =========================================================================
// 2. D3D9 Render Primitives
// =========================================================================

// FUNCTION: DRIVER 0x00BB8BA0
D3DSurfaceView::~D3DSurfaceView() {
    if (d3d_surface != 0) {
        d3d_surface->Release();
        d3d_surface = 0;
    }
}

// FUNCTION: DRIVER 0x00BB8C10
void D3DSurfaceView::Lock(int32_t lock_mode) {
    D3DLockedRect rect;
    uint32_t flags = 0;
    if (lock_mode == 2) {
        flags = 0x10u;
    }
    d3d_surface->LockRect(&rect, 0, flags);
    locked_pitch = rect.Pitch;
    locked_bits = rect.pBits;
}

// FUNCTION: DRIVER 0x00BB8C50
void D3DSurfaceView::Unlock() {
    d3d_surface->UnlockRect();
    locked_pitch = 0;
    locked_bits = 0;
}

// FUNCTION: DRIVER 0x00BB9000
void D3DIndexBuffer::Lock() {
    uint32_t flags = 0;
    if (is_dynamic != 0) {
        flags = 0x2000u;
    }
    d3d_ib->Lock(0, 0, &locked_ptr, flags);
    is_locked = 1;
}

// FUNCTION: DRIVER 0x00BB90E0
void D3DVertexBuffer::Lock() {
    uint32_t flags = 0;
    if (is_dynamic != 0) {
        flags = 0x2000u;
    }
    d3d_vb->Lock(0, 0, &locked_ptr, flags);
    is_locked = 1;
}

// FUNCTION: DRIVER 0x00BAF4F0
void D3D9Device::LockPresent() {
    EnterCriticalSection(&m_presentLock);
}

// =========================================================================
// 7. Array_CopyConstructRange (0x0071DBA0, 55 B)
// =========================================================================

typedef void (__thiscall *CopyCtorFn)(void *dst, const void *src);

// FUNCTION: DRIVER 0x0071DBA0
void __stdcall Array_CopyConstructRange(
    void *dst, const void *src, uint32_t elemSize, int32_t count, void *copyCtor)
{
    while (--count >= 0) {
        reinterpret_cast<CopyCtorFn>(copyCtor)(dst, src);
        uint8_t *d = static_cast<uint8_t *>(dst);
        d += elemSize;
        dst = d;
        const uint8_t *s = static_cast<const uint8_t *>(src);
        s += elemSize;
        src = s;
    }
}

// =========================================================================
// 8. VirtualKeyboardBuffer::ConvertWideToAscii (0x008359D0, 36 B)
//    ReplayDirectorHUD::SetTimelineProgress (0x006D9D00, 35 B)
// =========================================================================

// FUNCTION: DRIVER 0x008359D0
const char *VirtualKeyboardBuffer::ConvertWideToAscii() {
    WideCharToMultiByte(0, 0, m_wideText, -1, m_ansiText, sizeof(m_ansiText), 0, 0);
    return m_ansiText;
}

// FUNCTION: DRIVER 0x006D9D00
void ReplayDirectorHUD::SetTimelineProgress(float progress) {
    SetFloatVar("timelineProgressPercent", progress * 100.0f);
}

// =========================================================================
// 9. LocalePackageManager::SignalLanguageChanged (0x008478F0, 23 B)
//    OnlinePassManager::InvokeCallbackActivated (0x004DBA60, 18 B)
// =========================================================================

// FUNCTION: DRIVER 0x008478F0
void LocalePackageManager::SignalLanguageChanged() {
    ReleaseSemaphore(m_signalSemaphore, 1, 0);
    m_languageChanged = 1;
}

typedef void (__cdecl *OnlinePassCallbackFn)(int32_t activated, int32_t arg1, int32_t arg2, int32_t arg3);

// FUNCTION: DRIVER 0x004DBA60
void OnlinePassManager::InvokeCallbackActivated(void *callbackFn) {
    reinterpret_cast<OnlinePassCallbackFn>(callbackFn)(1, 0, 0, 0);
}

// FUNCTION: DRIVER 0x00847870
void LocalePackageManager::RequestPackage(int32_t localeId, void (__cdecl *cb)(void *), void *userData) {
    if (m_activeRequest.m_localeId != localeId) {
        m_pendingRequest.m_localeId = localeId;
        m_pendingRequest.m_callback = cb;
        m_pendingRequest.m_userData = userData;
    } else if (!m_loadState && cb) {
        cb(userData);
    }
}

// FUNCTION: DRIVER 0x008478C0
void LocalePackageManager::RequestGlobalPackage(void (__cdecl *cb)(void *), void *userData) {
    if (m_activeRequest.m_localeId != -2) {
        m_pendingRequest.m_localeId = -2;
        m_pendingRequest.m_callback = cb;
        m_pendingRequest.m_userData = userData;
    }
}
