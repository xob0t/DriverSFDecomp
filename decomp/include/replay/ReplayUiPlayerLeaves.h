#ifndef DSF_REPLAYUIPLAYERLEAVES_H
#define DSF_REPLAYUIPLAYERLEAVES_H

#include "common/dsf_base.h"
#include "common/SafeString.h"
#include "dsf_decomp.h"
#include <stddef.h>
#include <string.h>

class SystemMessageDialog;
typedef void (__cdecl *SystemDialogCallbackFn)(void *targetObj, void *context, int32_t eventCode, SystemMessageDialog *dialog);

struct CallbackHandle;

struct CallbackTrackerList {
    IntrusiveNode<CallbackHandle *>        *pool_free_head; // +0x00
    uint32_t                                free_count;     // +0x04
    uint32_t                                active_count;   // +0x08
    IntrusiveNode<CallbackHandle *>         nodes[4];       // +0x0C..+0x3B
    IntrusiveListSentinel<CallbackHandle *> sentinel;       // +0x3C..+0x43

    void UnregisterHandle(CallbackHandle *handle);
};

struct CallbackHandle {
    void                  *m_target;     // +0x00
    uint32_t               m_context[2]; // +0x04..+0x0B
    SystemDialogCallbackFn m_fn;         // +0x0C
    CallbackTrackerList   *m_tracker;    // +0x10

    CallbackHandle(void *target, void *memberFn, CallbackTrackerList *tracker);

    ~CallbackHandle() {
        if (m_tracker != 0) {
            m_tracker->UnregisterHandle(this);
            m_tracker = 0;
        }
        m_fn = 0;
    }
};

class ErrorMessageManager {
public:
    uint8_t m_data[0x117B0];

    uint32_t OpenSimple(uint32_t priority, const CallbackHandle &cbDesc, const uint16_t *title, const uint16_t *body, const uint16_t *confirmBtn);
    uint32_t OpenConnecting(uint32_t priority, const CallbackHandle &cbDesc, const uint16_t *title, const uint16_t *body, bool8_t allowCancel);

    uint32_t OpenSimpleAscii(int32_t priority, void *trackerList, void *cbTarget, SystemDialogCallbackFn cbFn, const char *title, const char *body, const char *confirmBtn);
    uint32_t OpenConnectingAscii(int32_t priority, void *trackerList, void *cbTarget, SystemDialogCallbackFn cbFn, const char *title, const char *body, uint32_t allowCancel);
};

struct ReplayPlayerSlot {
    uint32_t m_vehicleId;      // +0x00
    Vec4f    m_color;          // +0x04..+0x13
    bool8_t  m_isActive;       // +0x14
    char     m_playerName[40]; // +0x15..+0x3C
    uint8_t  m_pad_3D[3];      // +0x3D..+0x3F
};

class ReplayPlayerTracker {
public:
    ReplayPlayerSlot m_slots[8]; // +0x000..+0x1FF

    ReplayPlayerTracker();
    void ActivateSlot(uint8_t slotIndex);
    void DeactivateSlot(uint8_t slotIndex);
    void ClearAll();
    void DeserializeSnapshot(const ReplayPlayerSlot *inSlots);
};

DSF_LAYOUT_ASSERT(sizeof(CallbackTrackerList) == 0x44, CallbackTrackerList_size);
DSF_LAYOUT_ASSERT(sizeof(CallbackHandle) == 0x14, CallbackHandle_size);
DSF_LAYOUT_ASSERT(sizeof(ErrorMessageManager) == 0x117B0, ErrorMessageManager_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayPlayerSlot) == 0x40, ReplayPlayerSlot_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayPlayerSlot, m_vehicleId) == 0x00, ReplayPlayerSlot_vehicleId);
DSF_LAYOUT_ASSERT(offsetof(ReplayPlayerSlot, m_color) == 0x04, ReplayPlayerSlot_color);
DSF_LAYOUT_ASSERT(offsetof(ReplayPlayerSlot, m_isActive) == 0x14, ReplayPlayerSlot_isActive);
DSF_LAYOUT_ASSERT(offsetof(ReplayPlayerSlot, m_playerName) == 0x15, ReplayPlayerSlot_playerName);
DSF_LAYOUT_ASSERT(sizeof(ReplayPlayerTracker) == 0x200, ReplayPlayerTracker_size);

#endif // DSF_REPLAYUIPLAYERLEAVES_H
