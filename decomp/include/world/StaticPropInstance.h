#ifndef DSF_STATIC_PROP_INSTANCE_H
#define DSF_STATIC_PROP_INSTANCE_H

#include "common/dsf_base.h"

struct Vec4fVal;

struct StaticPropInstance {
    uint32_t m_packedPos;   // +0x00
    uint32_t m_flagsAndRot; // +0x04
    uint32_t m_heightAndModel; // +0x08 low 16 bits store Y, high 16 bits store the model index
    uint32_t m_field0C;     // +0x0C
    uint32_t m_field10;     // +0x10

    Vec4fVal UnpackPosition() const;
    Mat44f DecodeYawMatrix() const;
    Mat44f GetWorldMatrix() const;
};

DSF_LAYOUT_ASSERT(sizeof(StaticPropInstance) == 0x14, static_prop_size);
DSF_LAYOUT_ASSERT(offsetof(StaticPropInstance, m_flagsAndRot) == 4, static_prop_x);
DSF_LAYOUT_ASSERT(offsetof(StaticPropInstance, m_heightAndModel) == 8, static_prop_y);
DSF_LAYOUT_ASSERT(offsetof(StaticPropInstance, m_heightAndModel) + sizeof(uint16_t) == 0xA, static_prop_model);
DSF_LAYOUT_ASSERT(offsetof(StaticPropInstance, m_field0C) == 0xC, static_prop_z);

#endif
