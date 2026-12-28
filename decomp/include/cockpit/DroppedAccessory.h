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

#endif
