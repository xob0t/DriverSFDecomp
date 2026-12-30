#ifndef DSF_COMMON_GEAR_ARRAY_H
#define DSF_COMMON_GEAR_ARRAY_H

#include "common/dsf_base.h"

extern "C" void __cdecl Gear_MemFree(uint32_t, void *, const char *, uint32_t);
extern "C" long __cdecl _InterlockedDecrement(long volatile *);
#pragma intrinsic(_InterlockedDecrement)

class GearAllocator;

struct GearRefStringHeader {
    volatile long refCount;
};

struct GearStringEntry {
    uint32_t             field0;   // +0x00
    GearRefStringHeader *buffer;   // +0x04

    __forceinline void Release() {
        if (buffer != 0) {
            if (_InterlockedDecrement(&buffer->refCount) == 0) {
                Gear_MemFree(4, buffer, 0, 0);
            }
            buffer = 0;
        }
    }
};

struct GearArray {
    GearAllocator *allocator;
    uint32_t capacity;
    uint32_t count;
    GearStringEntry *data;
    void Clear();
    ~GearArray() {
        Clear();
        Clear();
        Clear();
        Gear_MemFree(4, data, 0, 0);
        capacity = 0;
        data = 0;
        count = 0;
    }
};

DSF_LAYOUT_ASSERT(sizeof(GearStringEntry) == 0x08, GearStringEntry_size);
DSF_LAYOUT_ASSERT(offsetof(GearStringEntry, buffer) == 0x04, GearStringEntry_buffer);
DSF_LAYOUT_ASSERT(sizeof(GearArray) == 0x10, GearArray_size);
DSF_LAYOUT_ASSERT(offsetof(GearArray, count) == 0x08, GearArray_count);
DSF_LAYOUT_ASSERT(offsetof(GearArray, data) == 0x0C, GearArray_data);

#endif
