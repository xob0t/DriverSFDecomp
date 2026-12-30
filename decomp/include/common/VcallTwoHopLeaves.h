#ifndef DSF_SPIKE_000F07D4_H
#define DSF_SPIKE_000F07D4_H

#include "render/D3D9BufferViews.h"

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "common/dsf_base.h"
#include <stddef.h>
#include <string.h>

// =========================================================================
// External Win32 / Engine Imports & Callees
// =========================================================================

typedef void *HANDLE;
typedef long LONG;
typedef LONG *LPLONG;

struct CriticalSection {
    void     *m_debugInfo;
    int32_t   m_lockCount;
    int32_t   m_recursionCount;
    void     *m_owningThread;
    void     *m_lockSemaphore;
    uint32_t  m_spinCount;
};

DSF_LAYOUT_ASSERT(sizeof(CriticalSection) == 0x18, crit_sec_size);

extern "C" {
    __declspec(dllimport) int __stdcall WideCharToMultiByte(
        uint32_t CodePage,
        uint32_t dwFlags,
        const uint16_t *lpWideCharStr,
        int cchWideChar,
        char *lpMultiByteStr,
        int cbMultiByte,
        const char *lpDefaultChar,
        int *lpUsedDefaultChar);
    __declspec(dllimport) int __stdcall ReleaseSemaphore(
        HANDLE hSemaphore,
        LONG lReleaseCount,
        LPLONG lpPreviousCount);
    __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection *lpCriticalSection);

    void __stdcall Array_CopyConstructRange(
        void *dst,
        const void *src,
        uint32_t elemSize,
        int32_t count,
        void *copyCtor);
}

// =========================================================================
// 1. ReplaySystem & ReplaySystemTail (0x007379D0, 0x00737C20)
// =========================================================================

class IReplayClient {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void WriteKeyframe() = 0; // +0x0C
    virtual void vslot10() = 0;
    virtual void vslot14() = 0;
    virtual void vslot18() = 0;
    virtual void vslot1C() = 0;
    virtual bool IsSpooling() = 0;    // +0x20
};

struct ReplayClientMapNode {
    ReplayClientMapNode *m_bucketNext; // +0x00
    ReplayClientMapNode *m_iterNext;   // +0x04
    uint32_t             m_clientId;   // +0x08
    IReplayClient       *m_client;     // +0x0C
};

DSF_LAYOUT_ASSERT(sizeof(ReplayClientMapNode) == 0x10, rcmn_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayClientMapNode, m_iterNext) == 0x04, rcmn_iter);
DSF_LAYOUT_ASSERT(offsetof(ReplayClientMapNode, m_client) == 0x0C, rcmn_client);

class ReplaySystem {
public:
    uint8_t                   m_pad_00000[0x4E580];
    ReplayClientMapNode      *m_clientListHead;      // +0x4E580
    uint8_t                   m_pad_4E584[4];
    int32_t                   m_mode;                // +0x4E588
    uint8_t                   m_pad_4E58C[0x484];    // -> total 0x4EA10
};

DSF_LAYOUT_ASSERT(offsetof(ReplaySystem, m_clientListHead) == 0x4E580, rs_clients);
DSF_LAYOUT_ASSERT(offsetof(ReplaySystem, m_mode) == 0x4E588, rs_mode);
DSF_LAYOUT_ASSERT(sizeof(ReplaySystem) == 0x4EA10, rs_size);

class ReplaySystemTail {
public:
    ReplaySystem m_system;                // +0x00000
    int32_t      m_filmDirectorCurState;  // +0x4EA10
    int32_t      m_filmDirectorNextState; // +0x4EA14

    void WriteAllClientKeyframes();
};

DSF_LAYOUT_ASSERT(offsetof(ReplaySystemTail, m_system) == 0x00000, rst_sys);
DSF_LAYOUT_ASSERT(offsetof(ReplaySystemTail, m_filmDirectorCurState) == 0x4EA10, rst_cur);

// =========================================================================
// 2. D3D9 Render Primitives (0x00BB8C10, 0x00BB8C50, 0x00BB9000, 0x00BB90E0, 0x00BAF4F0)
// =========================================================================

struct D3DLockedRect {
    int32_t Pitch;
    void   *pBits;
};

DSF_LAYOUT_ASSERT(sizeof(D3DLockedRect) == 0x08, d3dlr_size);

struct IDirect3DSurface9 {
    virtual int32_t __stdcall vslot00() = 0; // +0x00
    virtual int32_t __stdcall vslot04() = 0; // +0x04
    virtual int32_t __stdcall vslot08() = 0; // +0x08
    virtual int32_t __stdcall vslot0C() = 0; // +0x0C
    virtual int32_t __stdcall vslot10() = 0; // +0x10
    virtual int32_t __stdcall vslot14() = 0; // +0x14
    virtual int32_t __stdcall vslot18() = 0; // +0x18
    virtual int32_t __stdcall vslot1C() = 0; // +0x1C
    virtual int32_t __stdcall vslot20() = 0; // +0x20
    virtual int32_t __stdcall vslot24() = 0; // +0x24
    virtual int32_t __stdcall vslot28() = 0; // +0x28
    virtual int32_t __stdcall vslot2C() = 0; // +0x2C
    virtual int32_t __stdcall vslot30() = 0; // +0x30
    virtual int32_t __stdcall LockRect(D3DLockedRect *pLockedRect, const void *pRect, uint32_t Flags) = 0; // +0x34
    virtual int32_t __stdcall UnlockRect() = 0; // +0x38
};

struct IDirect3DBuffer9 {
    virtual int32_t __stdcall vslot00() = 0; // +0x00
    virtual int32_t __stdcall vslot04() = 0; // +0x04
    virtual int32_t __stdcall vslot08() = 0; // +0x08
    virtual int32_t __stdcall vslot0C() = 0; // +0x0C
    virtual int32_t __stdcall vslot10() = 0; // +0x10
    virtual int32_t __stdcall vslot14() = 0; // +0x14
    virtual int32_t __stdcall vslot18() = 0; // +0x18
    virtual int32_t __stdcall vslot1C() = 0; // +0x1C
    virtual int32_t __stdcall vslot20() = 0; // +0x20
    virtual int32_t __stdcall vslot24() = 0; // +0x24
    virtual int32_t __stdcall vslot28() = 0; // +0x28
    virtual int32_t __stdcall Lock(uint32_t OffsetToLock, uint32_t SizeToLock, void **ppbData, uint32_t Flags) = 0; // +0x2C
};

DSF_LAYOUT_ASSERT(sizeof(D3DSurfaceView) == 0x2C, d3dsv_size);
DSF_LAYOUT_ASSERT(offsetof(D3DSurfaceView, d3d_surface) == 0x20, d3dsv_surf);
DSF_LAYOUT_ASSERT(offsetof(D3DSurfaceView, locked_pitch) == 0x24, d3dsv_pitch);
DSF_LAYOUT_ASSERT(offsetof(D3DSurfaceView, locked_bits) == 0x28, d3dsv_bits);

DSF_LAYOUT_ASSERT(offsetof(D3DIndexBuffer, is_dynamic) == 0x0C, d3dib_dyn);
DSF_LAYOUT_ASSERT(offsetof(D3DIndexBuffer, d3d_ib) == 0x10, d3dib_ib);
DSF_LAYOUT_ASSERT(offsetof(D3DIndexBuffer, locked_ptr) == 0x18, d3dib_ptr);
DSF_LAYOUT_ASSERT(offsetof(D3DIndexBuffer, is_locked) == 0x1C, d3dib_locked);

DSF_LAYOUT_ASSERT(offsetof(D3DVertexBuffer, is_dynamic) == 0x0C, d3dvb_dyn);
DSF_LAYOUT_ASSERT(offsetof(D3DVertexBuffer, d3d_vb) == 0x10, d3dvb_vb);
DSF_LAYOUT_ASSERT(offsetof(D3DVertexBuffer, locked_ptr) == 0x18, d3dvb_ptr);
DSF_LAYOUT_ASSERT(offsetof(D3DVertexBuffer, is_locked) == 0x1C, d3dvb_locked);
DSF_LAYOUT_ASSERT(offsetof(D3DVertexBuffer, vertex_stride) == 0x20, d3dvb_stride);

struct D3D9Device {
    uint8_t         m_pad_0000[0x2B70];
    CriticalSection m_presentLock; // +0x2B70

    void LockPresent();
};

DSF_LAYOUT_ASSERT(offsetof(D3D9Device, m_presentLock) == 0x2B70, d3d9dev_lock);

// =========================================================================
// 6. VirtualKeyboardBuffer & ReplayDirectorHUD (0x008359D0, 0x006D9D00)
// =========================================================================

class VirtualKeyboardBuffer {
public:
    char     m_ansiText[242]; // +0x00
    uint16_t m_wideText[242]; // +0xF2

    const char *ConvertWideToAscii();
};

DSF_LAYOUT_ASSERT(sizeof(VirtualKeyboardBuffer) == 0x2D6, vkb_size);
DSF_LAYOUT_ASSERT(offsetof(VirtualKeyboardBuffer, m_ansiText) == 0x00, vkb_ansi);
DSF_LAYOUT_ASSERT(offsetof(VirtualKeyboardBuffer, m_wideText) == 0xF2, vkb_wide);

class MenuController {
public:
    virtual void VSlot00() = 0;                                       // +0x00
    virtual void VSlot04() = 0;                                       // +0x04
    virtual void VSlot08() = 0;                                       // +0x08
    virtual void VSlot0C() = 0;                                       // +0x0C
    virtual void VSlot10() = 0;                                       // +0x10
    virtual void VSlot14() = 0;                                       // +0x14
    virtual void SetIntVar(const char *name, int32_t value) = 0;      // +0x18
    virtual void SetFloatVar(const char *name, float value) = 0;      // +0x1C

    uint8_t m_pad_04[0x2C]; // +0x04..+0x2F
};

DSF_LAYOUT_ASSERT(sizeof(MenuController) == 0x30, mc_size);

class ReplayDirectorHUD : public MenuController {
public:
    uint8_t m_pad_30[0x3E8]; // +0x30..+0x417

    void SetTimelineProgress(float progress);
};

DSF_LAYOUT_ASSERT(sizeof(ReplayDirectorHUD) == 0x418, rdhud_size);

// =========================================================================
// 7. LocalePackageManager (0x008478F0) & OnlinePassManager (0x004DBA60)
// =========================================================================

class LocalePackageManager {
public:
    uint8_t m_pad_00[0x5C];    // +0x00..+0x5B
    HANDLE  m_signalSemaphore; // +0x5C
    uint8_t m_pad_60[0x1C];    // +0x60..+0x7B
    bool8_t m_languageChanged; // +0x7C
    uint8_t m_pad_7D[0x1F];    // +0x7D..+0x9B

    void SignalLanguageChanged();
};

DSF_LAYOUT_ASSERT(sizeof(LocalePackageManager) == 0x9C, lpm_size);
DSF_LAYOUT_ASSERT(offsetof(LocalePackageManager, m_signalSemaphore) == 0x5C, lpm_sem);
DSF_LAYOUT_ASSERT(offsetof(LocalePackageManager, m_languageChanged) == 0x7C, lpm_flag);

class OnlinePassManager {
public:
    void InvokeCallbackActivated(void *callbackFn);
};

#endif // DSF_SPIKE_000F07D4_H
