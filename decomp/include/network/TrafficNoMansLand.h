#ifndef DSF_NETWORK_TRAFFIC_NO_MANS_LAND_H
#define DSF_NETWORK_TRAFFIC_NO_MANS_LAND_H

#include "common/dsf_base.h"
#include "common/PoolListLink.h"

struct TrafficNoMansLandBox {
    Vec4f center;
    Vec4f forwardAxis;
    Vec4f upAxis;
    float length;
    float width;
};

struct TrafficNoMansLandZone {
    TrafficNoMansLandBox box;
    int32_t id;
    uint8_t m_pad3C[8];
};

struct TrafficNoMansLandTrigger {
    TrafficNoMansLandBox box;
    int32_t id;
    bool8_t active;
    uint8_t m_pad3D[3];
};

struct TrafficNoMansLandExclusionZone {
    TrafficNoMansLandBox box;
    int32_t id;
};

DSF_LAYOUT_ASSERT(sizeof(TrafficNoMansLandBox) == 0x38, traffic_box_size);
DSF_LAYOUT_ASSERT(sizeof(TrafficNoMansLandZone) == 0x44, traffic_zone_size);
DSF_LAYOUT_ASSERT(sizeof(TrafficNoMansLandTrigger) == 0x40, traffic_trigger_size);
DSF_LAYOUT_ASSERT(sizeof(TrafficNoMansLandExclusionZone) == 0x3C, traffic_exclusion_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficNoMansLandZone, id) == 0x38, traffic_zone_id);
DSF_LAYOUT_ASSERT(offsetof(TrafficNoMansLandTrigger, id) == 0x38, traffic_trigger_id);
DSF_LAYOUT_ASSERT(offsetof(TrafficNoMansLandTrigger, active) == 0x3C, traffic_trigger_active);
DSF_LAYOUT_ASSERT(offsetof(TrafficNoMansLandExclusionZone, id) == 0x38, traffic_exclusion_id);

template <typename T>
struct TrafficAreaList {
    typedef dsf::PoolListNode<T> Node;
    typedef dsf::PoolListLink<T> Link;

    Node *freeHead;
    uint32_t freeCount;
    uint32_t count;
    Node nodes[10];
    Link sentinel;

    TrafficAreaList() : freeHead(nodes), freeCount(0), count(0) {
        sentinel.next = &sentinel;
        sentinel.prev = &sentinel;
    }

    void PushBack(const T *value);

    __forceinline void Append(const T *value) {
        Node *node = freeHead;
        if (freeCount) {
            Node *next = node->nextFree;
            if (&node->value) node->value = *value;
            --freeCount;
            freeHead = next;
        } else {
            if (&node->value) node->value = *value;
            ++freeHead;
        }
        ++count;
        node->prev = sentinel.prev;
        node->next = &sentinel;
        sentinel.prev->next = node;
        sentinel.prev = node;
    }

    __forceinline void Remove(int32_t id, int32_t &nextId) {
        for (Link *it = sentinel.next; it != &sentinel; it = it->next) {
            Node *node = static_cast<Node *>(it);
            if (node->value.id == id) {
                Link *prev = node->prev;
                Link *next = node->next;
                prev->next = next;
                next->prev = prev;
                node->nextFree = freeHead;
                ++freeCount;
                --count;
                freeHead = node;
                break;
            }
        }
        if (!count) nextId = 0;
    }
};

typedef TrafficAreaList<TrafficNoMansLandZone> FixedPoolList10_Zone;
typedef TrafficAreaList<TrafficNoMansLandTrigger> FixedPoolList10_Trigger;
typedef TrafficAreaList<TrafficNoMansLandExclusionZone> FixedPoolList10_Exclusion;

class NetworkTrafficNoMansLand {
public:
    FixedPoolList10_Zone m_noMansLandZones;
    FixedPoolList10_Trigger m_triggers;
    FixedPoolList10_Exclusion m_exclusionZones;
    int32_t m_nextZoneId;
    int32_t m_nextTriggerId;
    int32_t m_nextExclusionZoneId;

    bool8_t m_flag8B8;
    bool8_t m_flag8B9;

    NetworkTrafficNoMansLand();
    ~NetworkTrafficNoMansLand();
    void DeleteZone(int32_t id);
    void DeleteTrigger(int32_t id);
    void DeleteExclusionZone(int32_t id);
    void DeactivateTrigger(int32_t id);
};

DSF_LAYOUT_ASSERT(sizeof(FixedPoolList10_Zone) == 0x30C, traffic_zone_list);
DSF_LAYOUT_ASSERT(sizeof(FixedPoolList10_Trigger) == 0x2E4, traffic_trigger_list);
DSF_LAYOUT_ASSERT(sizeof(FixedPoolList10_Exclusion) == 0x2BC, traffic_exclusion_list);
DSF_LAYOUT_ASSERT(offsetof(NetworkTrafficNoMansLand, m_triggers) == 0x30C, traffic_triggers);
DSF_LAYOUT_ASSERT(offsetof(NetworkTrafficNoMansLand, m_exclusionZones) == 0x5F0, traffic_exclusions);
DSF_LAYOUT_ASSERT(offsetof(NetworkTrafficNoMansLand, m_nextZoneId) == 0x8AC, traffic_next_zone);
DSF_LAYOUT_ASSERT(offsetof(NetworkTrafficNoMansLand, m_nextTriggerId) == 0x8B0, traffic_next_trigger);
DSF_LAYOUT_ASSERT(offsetof(NetworkTrafficNoMansLand, m_nextExclusionZoneId) == 0x8B4, traffic_next_exclusion);
DSF_LAYOUT_ASSERT(offsetof(NetworkTrafficNoMansLand, m_flag8B8) == 0x8B8, NetworkTrafficNoMansLand_m_flag8B8);
DSF_LAYOUT_ASSERT(offsetof(NetworkTrafficNoMansLand, m_flag8B9) == 0x8B9, NetworkTrafficNoMansLand_m_flag8B9);
DSF_LAYOUT_ASSERT(sizeof(NetworkTrafficNoMansLand) == 0x8BC, traffic_area_manager);

#endif
