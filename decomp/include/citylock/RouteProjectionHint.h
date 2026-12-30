#ifndef DSF_CITYLOCK_ROUTE_PROJECTION_HINT_H
#define DSF_CITYLOCK_ROUTE_PROJECTION_HINT_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

struct RouteProjectionHint {
    int32_t m_unk00; // +0x00
    int32_t m_unk04; // +0x04
    int32_t m_unk08; // +0x08
    int32_t m_unk0C; // +0x0C
    int32_t m_unk10; // +0x10

    RouteProjectionHint() {
        m_unk04 = 0;
        m_unk0C = 0;
        m_unk00 = 0;
        m_unk08 = 0;
        m_unk10 = -1;
    }
};

#define DSF_ROUTE_HINT_STATIC_ASSERT(cond, name) typedef char dsf_route_hint_##name[(cond) ? 1 : -1]
DSF_ROUTE_HINT_STATIC_ASSERT(sizeof(RouteProjectionHint) == 0x14, size);
DSF_ROUTE_HINT_STATIC_ASSERT(offsetof(RouteProjectionHint, m_unk10) == 0x10, last_word);
#undef DSF_ROUTE_HINT_STATIC_ASSERT

#endif
