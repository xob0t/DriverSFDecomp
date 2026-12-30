#ifndef DSF_TRAFFIC_RESERVATION_MAP_H
#define DSF_TRAFFIC_RESERVATION_MAP_H
#include "minimap/TrafficTypes.h"
#include <stddef.h>
#ifndef DSF_STATIC_ASSERT
#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]
#endif
// 32-entry 37-bucket hash map (0x428 bytes)
struct TrafficReservationPair {
    uint32_t          m_key;
    TrafficSlotHandle m_value;

    TrafficReservationPair() {}
    TrafficReservationPair(uint32_t k, const TrafficSlotHandle &v) : m_key(k), m_value(v) {}
};

struct TrafficReservationNode {
    TrafficReservationNode *m_bucketNext; // +0x00
    TrafficReservationNode *m_listNext;   // +0x04
    TrafficReservationPair  m_pair;       // +0x08..+0x1B
};

DSF_STATIC_ASSERT(sizeof(TrafficReservationNode) == 0x1C, trn_size);

struct TrafficReservationIter {
    TrafficReservationNode *m_node;
    TrafficReservationIter() : m_node(0) {}
    TrafficReservationIter(TrafficReservationNode *n) : m_node(n) {}

    TrafficReservationIter &operator++() {
        m_node = m_node->m_listNext;
        return *this;
    }
};

class TrafficReservationMap {
public:
    TrafficReservationNode *m_poolFreeHead; // +0x000
    uint32_t                m_poolFreeCount;    // +0x004
    uint32_t                m_activeCount;  // +0x008
    TrafficReservationNode  m_nodes[32];    // +0x00C .. +0x38C
    TrafficReservationNode *m_buckets[37];  // +0x38C .. +0x420
    TrafficReservationNode *m_listHead;     // +0x420
    uint32_t                m_pad_424;      // +0x424

    bool IsFull() const {
        return m_poolFreeHead == &m_nodes[32];
    }

    __forceinline TrafficReservationNode *FindInline(uint32_t key) {
        uint32_t bucket = key - (key / 37u) * 37u;
        TrafficReservationNode *node = m_buckets[bucket];
        while (node != 0) {
            if (node->m_pair.m_key == key) {
                break;
            }
            node = node->m_bucketNext;
        }
        return node;
    }

    TrafficReservationNode *AllocAndCopy20(const TrafficReservationPair *pair);
    __declspec(noinline) TrafficReservationIter Erase(TrafficReservationIter it);
    __declspec(noinline) TrafficReservationIter Find(const uint32_t &key);
    __declspec(noinline) TrafficSlotHandle *FindOrInsert(const uint32_t *key);
};

DSF_STATIC_ASSERT(sizeof(TrafficReservationMap) == 0x428, trm_size);
DSF_STATIC_ASSERT(offsetof(TrafficReservationMap, m_buckets) == 0x38C, trm_b);
DSF_STATIC_ASSERT(offsetof(TrafficReservationMap, m_listHead) == 0x420, trm_lh);

DSF_STATIC_ASSERT(sizeof(TrafficReservationPair) == 0x14, trp_size);
DSF_STATIC_ASSERT(offsetof(TrafficReservationPair, m_value) == 0x04, trp_value);
DSF_STATIC_ASSERT(offsetof(TrafficReservationNode, m_pair) == 0x08, trn_pair);
DSF_STATIC_ASSERT(offsetof(TrafficReservationMap, m_nodes) == 0x0C, trm_nodes);

#endif
