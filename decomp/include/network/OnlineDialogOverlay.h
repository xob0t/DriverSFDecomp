#ifndef DSF_NETWORK_ONLINE_DIALOG_OVERLAY_H
#define DSF_NETWORK_ONLINE_DIALOG_OVERLAY_H

#include "common/dsf_integer_types.h"

#include <stddef.h>

struct CallbackHandle;
class CallbackTrackerList;
struct OnlineDialogCallbackHandle;
class __multiple_inheritance OnlineAccessManager;
class SystemMessageDialog;

typedef void (OnlineAccessManager::*OnlineAccessOverlayCbFn)(int32_t);

// Network callers only use the address of the manager at overlay +0x04.
class ErrorMessageManager {
public:
    uint32_t m_firstPrioritySlotWord; // +0x00

    bool HasPriority4Active();

    uint32_t OpenConnecting(
        uint32_t priority,
        const CallbackHandle &cb,
        const uint16_t *title,
        const uint16_t *body,
        bool8_t allowCancel);

    uint32_t OpenConnectingAscii(
        uint32_t priority,
        CallbackTrackerList *tracker,
        OnlineAccessManager *owner,
        OnlineAccessOverlayCbFn callbackFn,
        const char *title,
        const char *body,
        bool8_t allowCancel);

    uint32_t OpenConnectingAscii(
        int32_t priority,
        void *trackerList,
        void *cbTarget,
        void (__cdecl *cbFn)(void *, void *, int32_t, SystemMessageDialog *),
        const char *title,
        const char *body,
        uint32_t allowCancel);

    uint32_t OpenSimple(
        uint32_t priority,
        const CallbackHandle &cbDesc,
        const uint16_t *title,
        const uint16_t *body,
        const uint16_t *confirmBtn);

    uint32_t OpenSimpleWithCallback(
        uint32_t priority,
        CallbackTrackerList *tracker,
        void *owner,
        void *callbackFn,
        const uint16_t *title,
        const uint16_t *body,
        const uint16_t *confirmBtn);

    // Orbit explicitly selects the template to preserve its decorated call target.
    template <typename T>
    uint32_t OpenConnectingAscii(
        uint32_t priority,
        CallbackTrackerList *tracker,
        T *owner,
        void (T::*callbackFn)(int32_t),
        const char *title,
        const char *body,
        bool8_t allowCancel);
};

class FrontendOverlayManager {
public:
    uint32_t            m_pad_00;      // +0x00
    ErrorMessageManager m_errorMsgMgr; // +0x04
    ErrorMessageManager *GetErrorMessageManager() { return &m_errorMsgMgr; }
};

#define DSF_ONLINE_DIALOG_OVL_STATIC_ASSERT(cond, name) typedef char dsf_online_dialog_ovl_sa_##name[(cond) ? 1 : -1]
DSF_ONLINE_DIALOG_OVL_STATIC_ASSERT(offsetof(FrontendOverlayManager, m_errorMsgMgr) == 0x04, FrontendOverlayManager_m_errorMsgMgr);
#undef DSF_ONLINE_DIALOG_OVL_STATIC_ASSERT

#endif
