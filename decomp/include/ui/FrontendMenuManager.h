#ifndef DSF_UI_FRONTEND_MENU_MANAGER_H
#define DSF_UI_FRONTEND_MENU_MANAGER_H

#include "common/dsf_base.h"
#include "common/PerformanceCounter.h"
#include <intrin.h>
#include <string.h>

class MenuController;
class MmDkDisplayDriver;
class MmDkInputDriver;
class MmDkFsAdapter;
class MmDkResourceBridge;
struct AsyncTaskGroupHolder;

#include "common/IActiveLifeBehaviour.h"

template <typename T, int Capacity>
struct FixedVector {
    T        m_data[Capacity];
    uint32_t m_count;

    FixedVector() : m_count(0) {}

    struct Iterator {
        T *m_ptr;
        Iterator() {}
        Iterator(T *p) : m_ptr(p) {}
    };

    T *Begin() { return m_data; }
    T *End() { return m_data + m_count; }

    void PushBack(const T &val) {
        T *slot = m_data + m_count;
        if (slot != 0) {
            *slot = val;
        }
        ++m_count;
    }

    Iterator EraseAt(Iterator pos);
    T *Insert(T **outIter, T *pos, const T &val);
};

// =========================================================================
// CallbackTrackerList & CallbackHandle
// =========================================================================

struct CallbackHandle;

struct CallbackTrackerList {
    IntrusiveNode<CallbackHandle *>        *pool_free_head; // +0x00
    uint32_t                                free_count;     // +0x04
    uint32_t                                active_count;   // +0x08
    IntrusiveNode<CallbackHandle *>         nodes[4];       // +0x0C..+0x3B
    IntrusiveListSentinel<CallbackHandle *> sentinel;       // +0x3C..+0x43

    CallbackTrackerList() {
        pool_free_head = &nodes[0];
        free_count = 0;
        active_count = 0;
        IntrusiveNode<CallbackHandle *> *end = reinterpret_cast<IntrusiveNode<CallbackHandle *> *>(&sentinel);
        sentinel.next = end;
        sentinel.prev = end;
    }

    void UnregisterHandle(CallbackHandle *handle);
    void ClearAndInvalidateAll();

    ~CallbackTrackerList() {
        ClearAndInvalidateAll();
    }
};

class SystemMessageDialog;
typedef void (__cdecl *SystemDialogCallbackFn)(void *targetObj, void *context, int32_t eventCode, SystemMessageDialog *dialog);

struct CallbackHandle {
    void                  *m_target;     // +0x00
    uint32_t               m_context[2]; // +0x04..+0x0B
    SystemDialogCallbackFn m_fn;         // +0x0C
    CallbackTrackerList   *m_tracker;    // +0x10

    CallbackHandle() {
        m_target = 0;
        m_fn = 0;
        m_tracker = 0;
        memset(m_context, 0, sizeof(m_context));
    }

    CallbackHandle(void *target, void *memberFn, CallbackTrackerList *tracker);

    ~CallbackHandle() {
        if (m_tracker != 0) {
            m_tracker->UnregisterHandle(this);
            m_tracker = 0;
        }
        m_fn = 0;
    }

    CallbackHandle &operator=(const CallbackHandle &other);
};

// =========================================================================
// SystemDialogClient
// =========================================================================

class SystemDialogClient {
public:
    CallbackTrackerList m_callbackTracker; // +0x00..+0x43
    int32_t             m_priority;        // +0x44
    uint32_t            m_dialogId;        // +0x48
    int32_t             m_response;        // +0x4C
    bool8_t             m_flag50;          // +0x50
    uint8_t             m_pad51[3];        // +0x51..+0x53

    SystemDialogClient();
    void Dismiss();

    ~SystemDialogClient() {
        Dismiss();
    }
};

// =========================================================================
// SystemMessageDialog, ErrorMessageDialog, ConnectingDialog, ErrorMessageSlot, ErrorMessageManager
// =========================================================================

class SystemMessageDialog {
public:
    CallbackHandle m_callback;      // +0x004..+0x017
    uint16_t       m_titleWide[256];// +0x018..+0x217
    uint16_t       m_bodyWide[1024];// +0x218..+0xA17
    int32_t        m_responseCode;  // +0xA18
    uint32_t       m_dialogId;      // +0xA1C
    uint32_t       m_textDirty;     // +0xA20
    uint32_t       m_cbDismissFlag; // +0xA24

    SystemMessageDialog();
    virtual int32_t SetConfirmButtonText(const uint16_t *text) { return 0; }

    uint32_t SetBody(const uint16_t *bodyWide);
    uint32_t SetTitle(const uint16_t *titleWide);
    void SetResponseAndDismiss(int32_t responseCode);
    void Init(const CallbackHandle *cbDesc, uint32_t dialogId, const uint16_t *titleWide, const uint16_t *bodyWide);
    uint32_t InvokeCallback(int32_t eventCode);

    inline uint32_t InvokeCallbackInline(int32_t eventCode) {
        m_cbDismissFlag = 0;
        _ReadWriteBarrier();
        if (m_callback.m_fn != 0) {
            m_callback.m_fn(m_callback.m_target, &m_callback.m_context, eventCode, this);
        }
        return m_cbDismissFlag;
    }
};

class ErrorMessageDialog : public SystemMessageDialog {
public:
    uint16_t m_confirmBtnWide[64];  // +0xA28..+0xAA7
    uint16_t m_cancelBtnWide[64];   // +0xAA8..+0xB27
    uint16_t m_opt2Wide[256];       // +0xB28..+0xD27
    uint16_t m_opt1Wide[256];       // +0xD28..+0xF27
    int32_t *m_mmdkResponseVar;     // +0xF28
    int32_t  m_defaultHighlight;    // +0xF2C
    int32_t  m_dialogType;          // +0xF30
    int32_t  m_state;               // +0xF34

    ErrorMessageDialog();
    virtual int32_t SetConfirmButtonText(const uint16_t *text) { return 0; }
    void ForceAbort();

    void InitSimple(const CallbackHandle *cbDesc, uint32_t dialogId, const uint16_t *title, const uint16_t *body, const uint16_t *confirmBtn, const uint16_t *cancelBtn);
    void InitSelection(const CallbackHandle *cbDesc, uint32_t dialogId, const uint16_t *title, const uint16_t *body, const uint16_t *opt1, const uint16_t *opt2, const uint16_t *confirmBtn, int32_t defaultHighlight, const uint16_t *cancelBtn);
    int32_t Tick(MenuController *menuCtrl, bool replaceTop);
    int32_t Close(MenuController *menuCtrl);

    inline bool IsActive() const {
        return m_dialogType != -1 && m_state != 5;
    }
};

class ConnectingDialog : public SystemMessageDialog {
public:
    int32_t m_state;       // +0xA28
    bool8_t m_allowCancel; // +0xA2C
    uint8_t m_padA2D[3];   // +0xA2D..+0xA2F

    ConnectingDialog();
    void ForceAbort();

    int32_t Tick(MenuController *menuCtrl, bool replaceTop);

    inline bool IsActive() const {
        return m_state != 5;
    }
    void PushOrJumpScreen(MenuController *menuHost, const char *screenName, bool8_t replaceTop);
};

class ErrorMessageSlot {
public:
    ErrorMessageDialog m_errorDialog;      // +0x0000..+0x0F37
    ConnectingDialog   m_connectingDialog; // +0x0F38..+0x1967

    uint32_t OpenSimple(const CallbackHandle &cbDesc, const uint16_t *title, const uint16_t *body, const uint16_t *confirmBtn);
    uint32_t OpenSelection(const CallbackHandle &cbDesc, const uint16_t *title, const uint16_t *body, const uint16_t *opt1, const uint16_t *opt2, const uint16_t *confirmBtn, const uint16_t *cancelBtn, int32_t defaultHighlight);
    uint32_t OpenConnecting(const CallbackHandle &cbDesc, const uint16_t *title, const uint16_t *body, bool8_t allowCancel);
    int32_t Tick(MenuController *menuCtrl, bool replaceTop);
    void ForceAbortAll();

    inline int32_t IsActive() const {
        return (m_errorDialog.IsActive() || m_connectingDialog.IsActive()) ? 1 : 0;
    }
    void RequestCloseById(uint32_t dialogId);
};

typedef FixedVector<uint32_t, 11> ErrorMessagePriorityQueue;

class ErrorMessageManager {
public:
    ErrorMessageSlot          m_prioritySlots[11];    // +0x00000..+0x11777
    ErrorMessagePriorityQueue m_activePriorityQueue;  // +0x11778..+0x117A7
    MenuController           *m_menuHost;             // +0x117A8
    uint32_t                  m_field117AC;           // +0x117AC

    ErrorMessageManager();
    ~ErrorMessageManager();

    bool HasPriority4Active();
    void RequestClosePrioritySlot(int32_t priority);
    uint32_t OpenConnecting(uint32_t priority, const CallbackHandle &cbDesc, const uint16_t *title, const uint16_t *body, bool8_t allowCancel);
    uint32_t OpenSimple(uint32_t priority, const CallbackHandle &cbDesc, const uint16_t *title, const uint16_t *body, const uint16_t *confirmBtn);
    uint32_t OpenSelection(uint32_t priority, const CallbackHandle &cbDesc, const uint16_t *title, const uint16_t *body, const uint16_t *opt1, const uint16_t *opt2, const uint16_t *confirmBtn, const uint16_t *cancelBtn, int32_t defaultHighlight);
    void AbortAll();
};

DSF_LAYOUT_ASSERT(sizeof(ErrorMessageManager) == 0x117B0, error_manager_size);

class VirtualKeyboardController {
public:
    int32_t             m_state;             // +0x000
    uint32_t            m_minLen;            // +0x004
    uint32_t            m_maxLen;            // +0x008
    uint32_t            m_titleId;           // +0x00C
    uint32_t            m_descId;            // +0x010
    const uint16_t     *m_defaultText;       // +0x014
    int32_t             m_filterMode;        // +0x018
    bool8_t             m_allowEmpty;        // +0x01C
    bool8_t             m_cancelled;         // +0x01D
    bool8_t             m_confirmed;         // +0x01E
    uint8_t             m_pad1F;             // +0x01F
    const uint16_t     *m_filterTable;       // +0x020
    uint16_t            m_inputWide[242];    // +0x024..+0x207
    uint8_t             m_resultBuf[0xF4];   // +0x208..+0x2FB
    CallbackTrackerList m_callbackTracker;   // +0x2FC..+0x33F
    uint16_t            m_titleKeyWide[34];  // +0x340..+0x383
    uint8_t             m_pad384[0x3C4];     // +0x384..+0x747
    SystemDialogClient  m_dialogClient;      // +0x748..+0x79B

    VirtualKeyboardController();
    ~VirtualKeyboardController();

    void ResetState();
    void OpenPlatformKeyboard();
    void BeginInput(uint32_t maxLen, uint32_t titleId, uint32_t descId, const uint16_t *defaultText, int32_t filterMode, uint32_t minLen, bool8_t allowEmpty);
    void ShowValidationError(int32_t errorCode);
};

struct MasterVarEntry {
    uint32_t m_key;
    uint32_t m_value;
};

class FrontendMenuManager : public IActiveLifeBehaviour {
public:
    ErrorMessageManager       m_errorMessageManager;          // +0x00004
    VirtualKeyboardController m_virtualKeyboard;              // +0x117B4
    MasterVarEntry            m_masterVarTable[256];          // +0x11F50
    int32_t                   m_masterVarCount;               // +0x12750
    MmDkDisplayDriver        *m_mmdkDisplayDriver;            // +0x12754
    MmDkInputDriver          *m_mmdkInputDriver;              // +0x12758
    MmDkFsAdapter            *m_mmdkFsAdapter;                // +0x1275C
    MmDkResourceBridge       *m_mmdkResourceBridge;           // +0x12760
    uint32_t                  m_pad_12764;                    // +0x12764
    LargeInteger              m_lastQpcCounter;               // +0x12768
    float                     m_pausableElapsedSec;           // +0x12770
    float                     m_realtimeElapsedSec;           // +0x12774
    int32_t                   m_loadedMenuCount;              // +0x12778
    uint32_t                  m_defaultMenuUserParam;         // +0x1277C
    uint32_t                  m_inputBlockLayerMask;          // +0x12780
    uint8_t                   m_inputBlockLayerRefcounts[14]; // +0x12784
    bool8_t                   m_isSuspended;                  // +0x12792
    bool8_t                   m_isTimerPaused;                // +0x12793
    bool8_t                   m_isUpdateDisabled;             // +0x12794
    uint8_t                   m_pad_12795[0x0010B];           // +0x12795
    uint32_t                  m_field128A0;                   // +0x128A0
    uint8_t                   m_pad_128A4[0x0000C];           // +0x128A4
    AsyncTaskGroupHolder     *m_asyncTaskGroup;               // +0x128B0

    ErrorMessageManager *GetErrorMessageManager() { return &m_errorMessageManager; }
    void UpdateTimers();
    uint32_t GetPausableTimeMs();
    uint32_t GetRealtimeMs();
    void DispatchCharInput(uint32_t ch, uint32_t flags);
    void DispatchKeyInput(uint32_t vk, uint32_t a3, uint32_t a4);
    void DispatchMouseWheelInput(int32_t delta);
    void ClearMasterVariables();
    void SetVarFloat(float **slot, float value);
    float GetVarFloat(float **slot);
    void SetVarInt(int32_t **slot, int32_t value);
    int32_t GetVarInt(int32_t **slot);
    bool8_t IsSuspended();
    void SetSuspended(bool8_t value);
    void PauseTimer();
    void ResumeTimer();
    bool8_t IsUpdateDisabled();
    MmDkResourceBridge *GetResourceBridge();
    MmDkInputDriver *GetInputDriver();
    void SetLayerInputBlocked(int32_t layer, bool8_t blocked);
    virtual ~FrontendMenuManager();
    void RenderPreOverlayPass(void *renderCtx);
    void RenderPostOverlayPass(void * volatile renderCtx);
    FrontendMenuManager *ScalarDeletingDtor(uint8_t flags);
};

DSF_LAYOUT_ASSERT(__alignof(FrontendMenuManager) == 8, frontend_menu_alignment);
DSF_LAYOUT_ASSERT(offsetof(FrontendMenuManager, m_errorMessageManager) == 4, overlay_error_manager);
DSF_LAYOUT_ASSERT(offsetof(FrontendMenuManager, m_virtualKeyboard) == 0x117B4, menu_keyboard);
DSF_LAYOUT_ASSERT(offsetof(FrontendMenuManager, m_lastQpcCounter) == 0x12768, menu_counter);
DSF_LAYOUT_ASSERT(offsetof(FrontendMenuManager, m_inputBlockLayerMask) == 0x12780, menu_block_mask);
DSF_LAYOUT_ASSERT(sizeof(FrontendMenuManager) == 0x128B8, menu_manager_size);

#define DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(cond, name) typedef char dsf_frontend_menu_mgr_sa_##name[(cond) ? 1 : -1]
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(sizeof(CallbackTrackerList) == 0x44, CallbackTrackerList_size);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(offsetof(CallbackTrackerList, nodes) == 12, CallbackTrackerList_nodes);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(offsetof(CallbackTrackerList, sentinel) == 0x3C, CallbackTrackerList_sentinel);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(sizeof(CallbackHandle) == 0x14, CallbackHandle_size);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(offsetof(CallbackHandle, m_fn) == 12, CallbackHandle_m_fn);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(offsetof(CallbackHandle, m_tracker) == 0x10, CallbackHandle_m_tracker);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(sizeof(SystemDialogClient) == 0x54, SystemDialogClient_size);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(offsetof(SystemDialogClient, m_priority) == 0x44, SystemDialogClient_m_priority);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(offsetof(SystemDialogClient, m_flag50) == 0x50, SystemDialogClient_m_flag50);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(sizeof(SystemMessageDialog) == 0xA28, SystemMessageDialog_size);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(sizeof(ErrorMessageDialog) == 0xF38, ErrorMessageDialog_size);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(sizeof(ConnectingDialog) == 0xA30, ConnectingDialog_size);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(sizeof(ErrorMessageSlot) == 0x1968, ErrorMessageSlot_size);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(sizeof(ErrorMessageManager) == 0x117B0, ErrorMessageManager_size);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(offsetof(ErrorMessageManager, m_activePriorityQueue) == 0x11778, ErrorMessageManager_m_activePriorityQueue);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(offsetof(ErrorMessageManager, m_menuHost) == 0x117A8, ErrorMessageManager_m_menuHost);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(sizeof(VirtualKeyboardController) == 0x79C, VirtualKeyboardController_size);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(offsetof(VirtualKeyboardController, m_callbackTracker) == 0x2FC, VirtualKeyboardController_m_callbackTracker);
DSF_FRONTEND_MENU_MGR_STATIC_ASSERT(offsetof(VirtualKeyboardController, m_dialogClient) == 0x748, VirtualKeyboardController_m_dialogClient);
#undef DSF_FRONTEND_MENU_MGR_STATIC_ASSERT

DSF_LAYOUT_ASSERT(offsetof(FrontendMenuManager, m_mmdkInputDriver) == 0x12758, FrontendMenuManager_m_mmdkInputDriver);
DSF_LAYOUT_ASSERT(offsetof(FrontendMenuManager, m_mmdkResourceBridge) == 0x12760, FrontendMenuManager_m_mmdkResourceBridge);
DSF_LAYOUT_ASSERT(offsetof(FrontendMenuManager, m_isSuspended) == 0x12792, FrontendMenuManager_m_isSuspended);
DSF_LAYOUT_ASSERT(offsetof(FrontendMenuManager, m_isTimerPaused) == 0x12793, FrontendMenuManager_m_isTimerPaused);
DSF_LAYOUT_ASSERT(offsetof(FrontendMenuManager, m_isUpdateDisabled) == 0x12794, FrontendMenuManager_m_isUpdateDisabled);

#endif
