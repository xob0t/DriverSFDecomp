#ifndef DSF_COMMON_RACE_CHECKPOINT_LIST_H
#define DSF_COMMON_RACE_CHECKPOINT_LIST_H
#include "common/dsf_base.h"
#include <stddef.h>

struct RaceCheckpointEntry {
    uint8_t  m_pad_00[0x28];
    uint32_t m_routeHint;  // +0x28
    float    m_routeSMin;  // +0x2C
    float    m_routeSMax;  // +0x30
    uint8_t  m_pad_34[0x28]; // total 0x5C

    // 0x007F3B50 is RaceCheckpointList::GetRouteEndDistance (__thiscall)
};

struct RaceCheckpointDebugDrawParams {
    RaceCheckpointEntry m_entry; // 0x5C
    Vec4f               m_color; // 0x10
    float               m_arg6C;
    float               m_arg70;
    float              *m_arg74;
    float              *m_arg78;
    int32_t             m_arg7C;
};

class RaceCheckpointList {
public:
    RaceCheckpointEntry m_entries[32];    // +0x000 (0xB80)
    int32_t             m_checkpointCount; // +0xB80
    void               *m_routePtr;        // +0xB84

    RaceCheckpointList();
    ~RaceCheckpointList();
    void DebugDrawCheckpoint(RaceCheckpointDebugDrawParams params);
    int32_t GetCount() const;
    RaceCheckpointEntry *GetEntry(int32_t index);
    void Clear();
    float GetRouteEndDistance(const RaceCheckpointEntry *entry);
};

DSF_LAYOUT_ASSERT(sizeof(RaceCheckpointEntry) == 0x5C, entry_size);
DSF_LAYOUT_ASSERT(offsetof(RaceCheckpointEntry, m_routeHint) == 0x28, entry_hint);
DSF_LAYOUT_ASSERT(offsetof(RaceCheckpointEntry, m_routeSMin) == 0x2C, entry_min);
DSF_LAYOUT_ASSERT(offsetof(RaceCheckpointEntry, m_routeSMax) == 0x30, entry_max);
DSF_LAYOUT_ASSERT(sizeof(RaceCheckpointList) == 0xB88, list_size);
DSF_LAYOUT_ASSERT(offsetof(RaceCheckpointList, m_entries) == 0, list_entries);
DSF_LAYOUT_ASSERT(offsetof(RaceCheckpointList, m_checkpointCount) == 0xB80, list_count);
DSF_LAYOUT_ASSERT(offsetof(RaceCheckpointList, m_routePtr) == 0xB84, list_route);
DSF_LAYOUT_ASSERT(sizeof(RaceCheckpointDebugDrawParams) == 0x80, checkpoint_debug_size);
DSF_LAYOUT_ASSERT(offsetof(RaceCheckpointDebugDrawParams, m_color) == 0x5C, checkpoint_debug_color);
#endif
