#ifndef DSF_COCKPIT_DROPPED_ACCESSORY_H
#define DSF_COCKPIT_DROPPED_ACCESSORY_H

#include "dsf_decomp.h"

struct RenderBoundsBlock;

struct DroppedAccessory {
    uint8_t  m_pad00[0x90];
    Vec4f    m_linearVelocity;     // +0x90
    Vec4f    m_position;           // +0xA0
    Vec4f    m_prevPosition;       // +0xB0
    uint32_t m_fieldC0;            // +0xC0
    float    m_anglePrevAndVel[3]; // +0xC4
    float    m_ageSeconds;         // +0xD0
    uint8_t  m_fieldD4;            // +0xD4
    bool8_t  m_isSettled;          // +0xD5
    uint8_t  m_padD6[2];           // +0xD6 -> total 0xD8

    ~DroppedAccessory();
    bool IsExpired() const;
    void TickPhysics();
    void BuildRenderBounds(RenderBoundsBlock *outBounds);
};

#include <stddef.h>
#define DSF_DROPPED_ACCESSORY_STATIC_ASSERT(cond, name) typedef char dsf_dropped_accessory_sa_##name[(cond) ? 1 : -1]
DSF_DROPPED_ACCESSORY_STATIC_ASSERT(sizeof(DroppedAccessory) == 0xD8, DroppedAccessory_size);
DSF_DROPPED_ACCESSORY_STATIC_ASSERT(offsetof(DroppedAccessory, m_linearVelocity) == 0x90, DroppedAccessory_m_linearVelocity);
DSF_DROPPED_ACCESSORY_STATIC_ASSERT(offsetof(DroppedAccessory, m_position) == 0xA0, DroppedAccessory_m_position);
DSF_DROPPED_ACCESSORY_STATIC_ASSERT(offsetof(DroppedAccessory, m_prevPosition) == 0xB0, DroppedAccessory_m_prevPosition);
DSF_DROPPED_ACCESSORY_STATIC_ASSERT(offsetof(DroppedAccessory, m_ageSeconds) == 0xD0, DroppedAccessory_m_ageSeconds);
DSF_DROPPED_ACCESSORY_STATIC_ASSERT(offsetof(DroppedAccessory, m_isSettled) == 0xD5, DroppedAccessory_m_isSettled);
#undef DSF_DROPPED_ACCESSORY_STATIC_ASSERT

#endif
