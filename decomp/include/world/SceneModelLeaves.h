#ifndef DSF_WORLD_SCENE_MODEL_LEAVES_H
#define DSF_WORLD_SCENE_MODEL_LEAVES_H

#include "common/dsf_base.h"
#include <stddef.h>
#include <new>

struct AlignedByteBuffer {
    void    *m_allocator; // +0x00
    uint8_t *m_data;      // +0x04
    uint32_t m_capacity;  // +0x08
    uint32_t m_size;      // +0x0C

    void Resize(uint32_t newSize);
    explicit AlignedByteBuffer(void *allocator);
};

DSF_LAYOUT_ASSERT(offsetof(AlignedByteBuffer, m_data) == 0x04, AlignedByteBuffer_data);
DSF_LAYOUT_ASSERT(offsetof(AlignedByteBuffer, m_capacity) == 0x08, AlignedByteBuffer_capacity);
DSF_LAYOUT_ASSERT(offsetof(AlignedByteBuffer, m_size) == 0x0C, AlignedByteBuffer_size);
DSF_LAYOUT_ASSERT(sizeof(AlignedByteBuffer) == 0x10, AlignedByteBuffer_size_total);

#endif // DSF_WORLD_SCENE_MODEL_LEAVES_H
