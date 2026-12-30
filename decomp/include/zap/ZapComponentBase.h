#ifndef DSF_ZAP_COMPONENT_BASE_H
#define DSF_ZAP_COMPONENT_BASE_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

class PlayerZapController;

// The destructor at 0x007B6E40 installs 0x00E2DDD0. Slot +4 is __purecall.
// Keep the out-of-line body for derived destructors in the camera unit.
class ZapComponentBase {
public:
    ZapComponentBase() {
        m_owner = 0;
        m_enabled = 0;
        m_tickCountdown = 1;
        m_tickInterval = 1;
    }

    virtual void Init(PlayerZapController *owner);
    __declspec(noinline) virtual ~ZapComponentBase() = 0;
    virtual void SetEnabled(bool enabled);
    virtual void Update();

    PlayerZapController *ReadOwner() const {
        return *const_cast<PlayerZapController * const volatile *>(&m_owner);
    }

    void SetCountdown(uint32_t v) { m_tickCountdown = v; }

    __forceinline void Tick() {
        if (*const_cast<const volatile bool8_t *>(&m_enabled) != 0) {
            if (m_tickCountdown >= m_tickInterval) {
                Update();
                m_tickCountdown = 1;
            } else {
                ++m_tickCountdown;
            }
        }
    }

    PlayerZapController *m_owner;         // +0x04
    bool8_t              m_enabled;       // +0x08
    uint8_t              m_pad_09[3];
    uint32_t             m_tickCountdown; // +0x0C
    uint32_t             m_tickInterval;  // +0x10
};

typedef char ZapComponentSize[(sizeof(ZapComponentBase) == 0x14) ? 1 : -1];
typedef char ZapComponentOwnerOffset[(offsetof(ZapComponentBase, m_owner) == 0x04) ? 1 : -1];
typedef char ZapComponentEnabledOffset[(offsetof(ZapComponentBase, m_enabled) == 0x08) ? 1 : -1];
typedef char ZapComponentCountdownOffset[(offsetof(ZapComponentBase, m_tickCountdown) == 0x0C) ? 1 : -1];
typedef char ZapComponentIntervalOffset[(offsetof(ZapComponentBase, m_tickInterval) == 0x10) ? 1 : -1];

#define DSF_ZAP_COMPONENT_BASE_STATIC_ASSERT(cond, name) typedef char dsf_zap_component_base_sa_##name[(cond) ? 1 : -1]
DSF_ZAP_COMPONENT_BASE_STATIC_ASSERT(sizeof(ZapComponentBase) == 0x14, ZapComponentBase_size);
#undef DSF_ZAP_COMPONENT_BASE_STATIC_ASSERT

#endif
