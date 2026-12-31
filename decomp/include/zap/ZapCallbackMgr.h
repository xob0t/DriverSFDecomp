#ifndef DSF_ZAP_CALLBACK_MGR_H
#define DSF_ZAP_CALLBACK_MGR_H

#include "dsf_decomp.h"
#include "vehicle/GameVehicleHandle.h"
#include "zap/ZapCameraHandle.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class PlayerZapController;
__if_not_exists(ZapLevel) { struct ZapLevel; }

// Shared global-namespace Zap callback manager (size 0x28, vtable 0x00E2DA10).
class ZapCallbackMgr {
public:
    void               **m_vftable;            // +0x00, 0x00E2DA10
    PlayerZapController *m_owner;              // +0x04, set via slot +4 at 0x007CBAAC
    uint8_t              m_callbackCtx[0x20];  // +0x08, cleared by 0x007AD2E0

    void OnExitZapCB(GameVehicleHandle vehicle, bool skipFlag);
    void OnLevelChanged(const ZapLevel &oldLevel, const ZapLevel &newLevel);
    void OnLeaveLevel(const ZapLevel &level);
    void OnArriveLevel0(const ZapLevel &level, WeakHandle<GameVehicle> veh, bool a, bool b, bool c);
};

DSF_LAYOUT_ASSERT(sizeof(ZapCallbackMgr) == 0x28, ZapCallbackMgr_size);
DSF_LAYOUT_ASSERT(offsetof(ZapCallbackMgr, m_vftable) == 0x00, ZapCallbackMgr_m_vftable);
DSF_LAYOUT_ASSERT(offsetof(ZapCallbackMgr, m_owner) == 0x04, ZapCallbackMgr_m_owner);
DSF_LAYOUT_ASSERT(offsetof(ZapCallbackMgr, m_callbackCtx) == 0x08, ZapCallbackMgr_m_callbackCtx);

#endif // DSF_ZAP_CALLBACK_MGR_H
