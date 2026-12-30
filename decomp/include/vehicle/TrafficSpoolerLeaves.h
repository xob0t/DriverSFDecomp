#ifndef DSF_TRAFFICSPOOLERLEAVES_H
#define DSF_TRAFFICSPOOLERLEAVES_H
#include "common/PoolListBase.h"
#include <iterator>
#include <new>
template <typename T, int Capacity>
struct PoolNodeStorage {
    void     *m_freeHead;
    uint32_t  m_freeCount;
    uint32_t  m_count;
    uint32_t  m_nodesStorage[(Capacity * sizeof(PoolListNode<T>)) / sizeof(uint32_t)];
};

template <typename T>
struct PoolListIter {
    typedef std::bidirectional_iterator_tag iterator_category;
    typedef T value_type;
    typedef ptrdiff_t difference_type;
    typedef T *pointer;
    typedef T &reference;

    PoolListNode<T> *m_node;

    PoolListIter() : m_node(0) {}
    explicit PoolListIter(PoolListNode<T> *n) : m_node(n) {}

    T &operator*() const { return m_node->value; }
    T *operator->() const { return &m_node->value; }
    PoolListIter &operator++() {
        m_node = m_node->next;
        return *this;
    }
    bool operator==(const PoolListIter &rhs) const { return m_node == rhs.m_node; }
    bool operator!=(const PoolListIter &rhs) const { return m_node != rhs.m_node; }
};

template <typename T, int Capacity>
class FixedPoolContainer : public PoolNodeStorage<T, Capacity>,
                           public PoolListSentinelBase<T> {
public:
    typedef PoolListNode<T> Node;
    typedef PoolListIter<T> Iterator;

    Node *End() {
        return reinterpret_cast<Node *>(&this->prev);
    }

    Iterator begin() { return Iterator(this->next); }
    Iterator end() { return Iterator(End()); }

    void ClearPtrList() {
        this->m_freeHead = this->m_nodesStorage;
        Node *end = reinterpret_cast<Node *>(&this->prev);
        this->next = end;
        this->prev = end;
        this->m_freeCount = 0;
        this->m_count = 0;
    }

    void ClearValueList() {
        Node *end = reinterpret_cast<Node *>(&this->prev);
        for (Node *it = this->next; it != end; it = it->next) {
        }
        this->m_freeHead = this->m_nodesStorage;
        this->m_freeCount = 0;
        this->m_count = 0;
        this->next = end;
        this->prev = end;
    }
};

template <typename T, int Capacity>
struct FixedVector {
    T       m_data[Capacity];
    int32_t m_count;

    T *end() { return m_data + m_count; }

    void clear() { m_count = 0; }

    void push_back(const T &val) {
        T *dst = end();
        if (dst != 0) {
            new (dst) T(val);
        }
        ++m_count;
    }
};

struct TrafficOp {
    int32_t m_modelId;  // +0x00 (node +0x08)
    int32_t m_opType;   // +0x04 (node +0x0C)
    int32_t m_refCount; // +0x08 (node +0x10)

    bool operator==(int32_t modelId) const { return m_modelId == modelId; }
};

DSF_LAYOUT_ASSERT(sizeof(TrafficOp) == 0x0C, top_size);

class ReplayTrafficSpoolerProxy;
class TrafficSpooler {
public:
    FixedVector<uint32_t, 50>         m_queuedTrafficModels;  // +0x000..+0x0CB (count @ +0x0C8)
    FixedPoolContainer<uint16_t, 50>  m_activeTrafficList;    // +0x0CC..+0x337 (sentinel @ +0x330)
    FixedPoolContainer<uint16_t, 50>  m_unloadingTrafficList; // +0x338..+0x5A3 (sentinel @ +0x59C)
    FixedPoolContainer<TrafficOp, 50> m_retainedMissionList;  // +0x5A4..+0x99F (sentinel @ +0x998)
    FixedPoolContainer<TrafficOp, 50> m_pendingOpQueue;       // +0x9A0..+0xD9B (count @ +0x9A8, sentinel @ +0xD94)
    TrafficOp                         m_activeMissionOp;      // +0xD9C..+0xDA7
    void                             *m_spoolSystem;          // +0xDA8
    int32_t                           m_playerSwapState;      // +0xDAC
    int32_t                           m_playerVehicleModelId; // +0xDB0
    uint8_t                           m_pad_DB4[0xB4];        // +0xDB4..+0xE67
    ReplayTrafficSpoolerProxy        *m_replaySpoolerProxy;   // +0xE68

    int32_t CountNetPendingDelta();
    bool HasPendingWork() const;
    bool IsMissionVehicleLoaded(int32_t modelId);
    void RequestMissionVehicle(int32_t modelId);
    void ReleaseMissionVehicle(int32_t modelId);
    void ClearPending(); // 0x005A7490
    void SetAsPlayerVehicle(int32_t modelId);
    bool AllTrafficVehiclesLoaded();
    bool IsRequestedOrLoaded(int32_t modelId);
    void RequestTrafficVehicles(const uint32_t *modelIds, int32_t count);
};

DSF_LAYOUT_ASSERT(offsetof(TrafficSpooler, m_queuedTrafficModels) == 0x000, ts_queued);
DSF_LAYOUT_ASSERT(offsetof(TrafficSpooler, m_activeTrafficList) == 0x0CC, ts_active);
DSF_LAYOUT_ASSERT(offsetof(TrafficSpooler, m_unloadingTrafficList) == 0x338, ts_unloading);
DSF_LAYOUT_ASSERT(offsetof(TrafficSpooler, m_retainedMissionList) == 0x5A4, ts_retained);
DSF_LAYOUT_ASSERT(offsetof(TrafficSpooler, m_pendingOpQueue) == 0x9A0, ts_pending);
DSF_LAYOUT_ASSERT(offsetof(TrafficSpooler, m_activeMissionOp) == 0xD9C, ts_active_op);
DSF_LAYOUT_ASSERT(offsetof(TrafficSpooler, m_playerSwapState) == 0xDAC, ts_swap_state);
DSF_LAYOUT_ASSERT(offsetof(TrafficSpooler, m_playerVehicleModelId) == 0xDB0, ts_player_id);
DSF_LAYOUT_ASSERT(offsetof(TrafficSpooler, m_replaySpoolerProxy) == 0xE68, ts_replay_proxy);
DSF_LAYOUT_ASSERT(sizeof(TrafficSpooler) == 0xE6C, ts_size);


PoolListNode<TrafficOp> *__cdecl TrafficOpList_FindByModelId(PoolListNode<TrafficOp> *first, PoolListNode<TrafficOp> *last, const int32_t *id);
#endif
