#ifndef DSF_VEHICLE_TRAFFIC_EVENT_SPAWNER_BASE_H
#define DSF_VEHICLE_TRAFFIC_EVENT_SPAWNER_BASE_H

#include "dsf_decomp.h"
#include <stddef.h>

class TrafficEvent;

struct TrafficEventHandle {
    TrafficEvent *m_ptr;
    TrafficEventHandle() : m_ptr(0) {}
    explicit TrafficEventHandle(TrafficEvent *p) : m_ptr(p) {}
};

struct SpawnerEntries {
    uint32_t values[5];
    uint32_t count;

    SpawnerEntries() : count(0) {}
};

// 0x00E2FF0C ends immediately before the TrafficEventSpawner table at 0x00E2FF24.
// Each event type selects a list of up to five words. Their meaning is unknown.
class TrafficEventSpawnerBase {
public:
    TrafficEventSpawnerBase() {
        m_spawnProbability = 0.0f;
        m_cooldownOrTimestamp = 5.0f;
        m_eventFlag28 = false;
    }

    virtual ~TrafficEventSpawnerBase() {}
    virtual float GetSpawnProbability();                              // +0x04
    virtual void AddEntry(int32_t key, uint32_t value);               // +0x08
    virtual uint32_t GetEntryCount(TrafficEvent *event);              // +0x0C
    virtual uint32_t GetEntry(int32_t i, TrafficEvent *event);        // +0x10
    virtual void Update(const Mat44f *playerMatrix) = 0;              // +0x14

    SpawnerEntries     m_entries;             // +0x04, count at +0x18
    TrafficEventHandle m_activeEvent;         // +0x1C
    float              m_spawnProbability;    // +0x20
    float              m_cooldownOrTimestamp; // +0x24
    bool               m_eventFlag28;         // +0x28
    uint8_t            m_pad_29[3];
};

typedef char SpawnerBaseSize[(sizeof(TrafficEventSpawnerBase) == 0x2C) ? 1 : -1];
typedef char SpawnerEntriesOffset[(offsetof(TrafficEventSpawnerBase, m_entries) == 0x04) ? 1 : -1];
typedef char SpawnerCountOffset[(offsetof(SpawnerEntries, count) == 0x14) ? 1 : -1];
typedef char SpawnerEventOffset[(offsetof(TrafficEventSpawnerBase, m_activeEvent) == 0x1C) ? 1 : -1];
typedef char SpawnerProbabilityOffset[(offsetof(TrafficEventSpawnerBase, m_spawnProbability) == 0x20) ? 1 : -1];
typedef char SpawnerCooldownOffset[(offsetof(TrafficEventSpawnerBase, m_cooldownOrTimestamp) == 0x24) ? 1 : -1];
typedef char SpawnerFlagOffset[(offsetof(TrafficEventSpawnerBase, m_eventFlag28) == 0x28) ? 1 : -1];

#define DSF_TRAFFIC_SPAWNER_BASE_STATIC_ASSERT(cond, name) typedef char dsf_traffic_spawner_base_sa_##name[(cond) ? 1 : -1]
DSF_TRAFFIC_SPAWNER_BASE_STATIC_ASSERT(sizeof(SpawnerEntries) == 0x18, SpawnerEntries_size);
DSF_TRAFFIC_SPAWNER_BASE_STATIC_ASSERT(offsetof(SpawnerEntries, values) == 0, SpawnerEntries_values);
DSF_TRAFFIC_SPAWNER_BASE_STATIC_ASSERT(offsetof(SpawnerEntries, count) == 0x14, SpawnerEntries_count);
DSF_TRAFFIC_SPAWNER_BASE_STATIC_ASSERT(sizeof(TrafficEventSpawnerBase) == 0x2C, TrafficEventSpawnerBase_size);
#undef DSF_TRAFFIC_SPAWNER_BASE_STATIC_ASSERT

#endif
