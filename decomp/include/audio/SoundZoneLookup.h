#ifndef DSF_AUDIO_SOUNDZONELOOKUP_H
#define DSF_AUDIO_SOUNDZONELOOKUP_H

#include "common/dsf_base.h"

struct SoundEnvironmentZone {
    float minX, minZ, maxX, maxZ;
    uint32_t id;
    uint32_t reserved;
    uint8_t priority;
};

struct SoundZoneLink {
    SoundZoneLink *prev, *next;
    const SoundEnvironmentZone *zone;
};

struct SoundZoneLookup {
    uint8_t pad00[0x1C];
    int32_t count;
    uint8_t pad20[0x600];
    SoundZoneLink sentinel;

    uint32_t QueryZoneAtPosition(const float *pos) const;
};

DSF_LAYOUT_ASSERT(offsetof(SoundEnvironmentZone, minX) == 0x0, SoundEnvironmentZone_minX);
DSF_LAYOUT_ASSERT(offsetof(SoundEnvironmentZone, minZ) == 0x4, SoundEnvironmentZone_minZ);
DSF_LAYOUT_ASSERT(offsetof(SoundEnvironmentZone, maxX) == 0x8, SoundEnvironmentZone_maxX);
DSF_LAYOUT_ASSERT(offsetof(SoundEnvironmentZone, maxZ) == 0xC, SoundEnvironmentZone_maxZ);
DSF_LAYOUT_ASSERT(offsetof(SoundEnvironmentZone, id) == 0x10, SoundEnvironmentZone_id);
DSF_LAYOUT_ASSERT(offsetof(SoundEnvironmentZone, priority) == 0x18, SoundEnvironmentZone_priority);
DSF_LAYOUT_ASSERT(offsetof(SoundZoneLink, next) == 0x4, SoundZoneLink_next);
DSF_LAYOUT_ASSERT(offsetof(SoundZoneLink, zone) == 0x8, SoundZoneLink_zone);
DSF_LAYOUT_ASSERT(offsetof(SoundZoneLookup, count) == 0x1C, SoundZoneLookup_count);
DSF_LAYOUT_ASSERT(offsetof(SoundZoneLookup, sentinel) == 0x620, SoundZoneLookup_sentinel);

struct SoundReplaceEntry {
    int32_t source;
    uint32_t value, flags;

    SoundReplaceEntry() : source(-1), value(0), flags(0) {}
};

struct SoundReplaceService {
    SoundReplaceEntry entries[10];
    bool8_t active;

    SoundReplaceService();
    void Start();
    void Stop();
};

DSF_LAYOUT_ASSERT(sizeof(SoundReplaceEntry) == 12, sound_replace_entry);
DSF_LAYOUT_ASSERT(offsetof(SoundReplaceService, active) == 0x78, sound_replace_active);

#endif
