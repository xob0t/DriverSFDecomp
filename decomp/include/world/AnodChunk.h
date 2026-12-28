#ifndef DSF_WORLD_ANOD_CHUNK_H
#define DSF_WORLD_ANOD_CHUNK_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

// ANOD v5. RelocatePointers (0x0048D950) replaces header-relative offsets
// with pointers in place. The lookup at 0x0048DA50 compares the UID.
struct AnodTrackKey {
    float m_a; // +0x00
    float m_b; // +0x04
    float m_c; // +0x08
    float m_d; // +0x0C (stride 0x10)
};

struct AnodEntry {
    uint64_t m_uid;              // +0x00
    uint32_t m_translationCount; // +0x08
    uint32_t m_offset0C;         // +0x0C translation keys, relocated in place
    uint32_t m_keyCount;         // +0x10 rotation
    union {
        uint32_t      m_keysOffset; // +0x14
        AnodTrackKey *m_keys;
    };
    uint8_t  m_tail[8]; // +0x18 high/low wrap nibbles in byte 0, remaining bytes unknown
};

struct AnodChunkHeader {
    uint32_t   m_field00;    // +0x00
    uint32_t   m_entryCount; // +0x04
    union {
        uint32_t   m_entriesOffset; // +0x08
        AnodEntry *m_entries;
    };
    uint32_t   m_field0C;    // +0x0C
    union {
        uint32_t   m_trackDataOffset; // +0x10
        void      *m_trackData;
    };

    void RelocatePointers();
};

#define ANOD_STATIC_ASSERT(cond, name) typedef char assert_anod_##name[(cond) ? 1 : -1]
ANOD_STATIC_ASSERT(sizeof(AnodTrackKey) == 0x10, key_stride);
ANOD_STATIC_ASSERT(sizeof(AnodEntry) == 0x20, entry_stride);
ANOD_STATIC_ASSERT(offsetof(AnodEntry, m_uid) == 0, uid);
ANOD_STATIC_ASSERT(offsetof(AnodEntry, m_translationCount) == 8, translation_count);
ANOD_STATIC_ASSERT(offsetof(AnodEntry, m_offset0C) == 0x0C, translation_keys);
ANOD_STATIC_ASSERT(offsetof(AnodEntry, m_keyCount) == 0x10, count);
ANOD_STATIC_ASSERT(offsetof(AnodEntry, m_keys) == 0x14, keys);
ANOD_STATIC_ASSERT(offsetof(AnodEntry, m_tail) == 0x18, wrap);
ANOD_STATIC_ASSERT(offsetof(AnodChunkHeader, m_entryCount) == 4, entry_count);
ANOD_STATIC_ASSERT(offsetof(AnodChunkHeader, m_entries) == 8, entries);
ANOD_STATIC_ASSERT(offsetof(AnodChunkHeader, m_trackData) == 0x10, track_data);
#undef ANOD_STATIC_ASSERT

#endif
