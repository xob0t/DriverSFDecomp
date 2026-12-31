#ifndef DSF_TRAFFIC_EVENTS_MANAGER_H
#define DSF_TRAFFIC_EVENTS_MANAGER_H

#include "common/dsf_base.h"

struct TrafficEventCooldown {
    float duration;
    float elapsed;
};

class TrafficEventsManager {
public:
    uint8_t m_pad_000[0x520];
    TrafficEventCooldown cooldowns[8];
    uint8_t m_pad_560[0x4C];
    float m_defaultCooldown;

    bool IsEventTypeEnabled(int32_t eventType);
    int IsEventTypeOffCooldown(int32_t type) const;
};

DSF_LAYOUT_ASSERT(sizeof(TrafficEventCooldown) == 8, traffic_cooldown_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficEventCooldown, elapsed) == 4, traffic_cooldown_elapsed);
DSF_LAYOUT_ASSERT(offsetof(TrafficEventsManager, cooldowns) == 0x520, traffic_cooldowns);
DSF_LAYOUT_ASSERT(offsetof(TrafficEventsManager, m_defaultCooldown) == 0x5AC, traffic_default_cooldown);

#endif
