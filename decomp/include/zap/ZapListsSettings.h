#ifndef DSF_DECOMP_ZAP_LISTS_SETTINGS_H
#define DSF_DECOMP_ZAP_LISTS_SETTINGS_H

#include "common/PointerArgHandle.h"
#include "zap/ZapComponentBase.h"
#include "zap/ZapVehiclePool.h"
#include "zap/ZapSettings.h"

#include <stddef.h>

inline void *__cdecl operator new(unsigned int, void *where) {
    return where;
}

class GameVehicle;
class PlayerZapController;

#include "common/IActiveLifeBehaviour.h"

#include "zap/ZapVehicleDeletionListener.h"

struct DeletionListenerPtr;

class GameVehicle {
public:
    void *m_vftable; // +0x00
    void RegisterDeletionListener(PointerArgHandle listener, int32_t priority);
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);
};

#include "zap/ZapLevel.h"

#include "zap/PlayerZapState.h"

class PlayerZapController {
public:
    uint8_t        m_pad_00[0x39C];
    PlayerZapState m_zapState; // +0x39C
    uint8_t        m_pad_3CC[0xB18]; // +0x3CC..+0xEE3 (PC 1.04 sizeof == 0xEE4)
};

#include "zap/ZapVehicleListMgr.h"

#define DSF_ZAP_LISTS_SETTINGS_STATIC_ASSERT(cond, name) typedef char dsf_zap_lists_settings_sa_##name[(cond) ? 1 : -1]
DSF_ZAP_LISTS_SETTINGS_STATIC_ASSERT(sizeof(PlayerZapState) == 0x30, PlayerZapState_size);
DSF_ZAP_LISTS_SETTINGS_STATIC_ASSERT(sizeof(ZapVehicleListMgr) == 0x4E4, ZapVehicleListMgr_size);
DSF_ZAP_LISTS_SETTINGS_STATIC_ASSERT(sizeof(PlayerZapController) == 0xEE4, PlayerZapController_size);
#undef DSF_ZAP_LISTS_SETTINGS_STATIC_ASSERT

#endif // DSF_DECOMP_ZAP_LISTS_SETTINGS_H
