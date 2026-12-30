#ifndef DSF_ZAP_EVENT_DISPATCHER_H
#define DSF_ZAP_EVENT_DISPATCHER_H

#include "dsf_decomp.h"
#include "vehicle/GameVehicleHandle.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class PlayerZapController;
__if_not_exists(ZapLevel) { struct ZapLevel; }

// Shared global-namespace Zap event dispatcher (size 0x28, vtable 0x00E2DA10).
class ZapEventDispatcher {
public:
    ZapEventDispatcher();
    ~ZapEventDispatcher();

    void               **m_vftable;            // +0x00, 0x00E2DA10
    PlayerZapController *m_owner;              // +0x04, set via slot +4 at 0x007CBAAC
    uint8_t              m_callbackCtx[0x20];  // +0x08, cleared by 0x007AD2E0

    void EmitTransitionCompleted();
    void EmitTransitionStarted();
    void OnLevelChanged(const ZapLevel &fromLevel, const ZapLevel &toLevel);
    void OnArriveLevel0(const ZapLevel &level, GameVehicleHandle veh, bool8_t a, bool8_t b, bool8_t c);
};

DSF_LAYOUT_ASSERT(sizeof(ZapEventDispatcher) == 0x28, ZapEventDispatcher_size);
DSF_LAYOUT_ASSERT(offsetof(ZapEventDispatcher, m_vftable) == 0x00, ZapEventDispatcher_m_vftable);
DSF_LAYOUT_ASSERT(offsetof(ZapEventDispatcher, m_owner) == 0x04, ZapEventDispatcher_m_owner);
DSF_LAYOUT_ASSERT(offsetof(ZapEventDispatcher, m_callbackCtx) == 0x08, ZapEventDispatcher_m_callbackCtx);

#endif // DSF_ZAP_EVENT_DISPATCHER_H
