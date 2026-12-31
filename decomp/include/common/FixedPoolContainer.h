#ifndef DSF_COMMON_FIXED_POOL_CONTAINER_H
#define DSF_COMMON_FIXED_POOL_CONTAINER_H

#include "common/PoolListBase.h"
#include <iterator>
#include <new>
#include <stddef.h>

template <typename T, int Capacity>
struct PoolNodeStorage {
    void     *m_freeHead;
    uint32_t  m_freeCount;
    uint32_t  m_count;
    uint32_t  m_nodesStorage[(Capacity * sizeof(PoolListNode<T>)) / sizeof(uint32_t)];

    PoolNodeStorage()
        : m_freeHead(m_nodesStorage), m_freeCount(0), m_count(0) {}

    PoolListNode<T> *AllocNodeOutOfLine(const T &val);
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
    PoolListIter &operator++() { m_node = m_node->next; return *this; }
    PoolListIter operator++(int) { PoolListIter tmp = *this; m_node = m_node->next; return tmp; }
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
    const Node *End() const {
        return reinterpret_cast<const Node *>(&this->prev);
    }

    Iterator begin() { return Iterator(this->next); }
    Iterator end() { return Iterator(End()); }

    FixedPoolContainer() {
        Node *end = reinterpret_cast<Node *>(&this->prev);
        this->next = end;
        this->prev = end;
    }

    FixedPoolContainer(const FixedPoolContainer<T, Capacity> &rhs);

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
        this->next = end;
        this->prev = end;
        this->m_freeCount = 0;
        this->m_count = 0;
    }

    void ClearValueListCountsFirst() {
        Node *end = reinterpret_cast<Node *>(&this->prev);
        for (Node *it = this->next; it != end; it = it->next) {
        }
        this->m_freeHead = this->m_nodesStorage;
        this->m_freeCount = 0;
        this->m_count = 0;
        this->next = end;
        this->prev = end;
    }

    void ClearValueListResetLinksFirst() {
        Node *end = reinterpret_cast<Node *>(&this->prev);
        for (Node *it = this->next; it != end; it = it->next) {
        }
        this->next = end;
        this->prev = end;
        this->m_freeHead = this->m_nodesStorage;
        this->m_freeCount = 0;
        this->m_count = 0;
    }

    Node *Erase(Node *node) {
        Node *prevNode = node->prev;
        Node *nextNode = node->next;
        prevNode->next = nextNode;
        nextNode->prev = prevNode;
        node->prev = static_cast<Node *>(this->m_freeHead);
        this->m_freeHead = node;
        ++this->m_freeCount;
        --this->m_count;
        return nextNode;
    }

    void PushBackInline(const T &val) {
        Node *node = static_cast<Node *>(this->m_freeHead);
        if (this->m_freeCount != 0) {
            void *nextFree = node->prev;
            new (&node->value) T(val);
            --this->m_freeCount;
            this->m_freeHead = nextFree;
        } else {
            new (&node->value) T(val);
            this->m_freeHead = static_cast<uint8_t *>(this->m_freeHead) + sizeof(Node);
        }
        ++this->m_count;
        Node *end = reinterpret_cast<Node *>(&this->prev);
        node->prev = this->prev;
        node->next = end;
        this->prev->next = node;
        this->prev = node;
    }

    void PushBackOutOfLine(const T &val) {
        Node *node = this->AllocNodeOutOfLine(val);
        Node *end = reinterpret_cast<Node *>(&this->prev);
        node->prev = this->prev;
        node->next = end;
        this->prev->next = node;
        this->prev = node;
    }

    void PushBack(const T &val) {
        PushBackInline(val);
    }

    void RemoveValue(const T &val) {
        Node *end = End();
        Node *it = this->next;
        while (it != end) {
            if (it->value == val) {
                Node *prevNode = it->prev;
                Node *nextNode = it->next;
                prevNode->next = nextNode;
                nextNode->prev = prevNode;
                it->prev = static_cast<Node *>(this->m_freeHead);
                ++this->m_freeCount;
                --this->m_count;
                this->m_freeHead = it;
                it = nextNode;
            } else {
                it = it->next;
            }
        }
    }
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_FPC_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(PoolNodeStorage<uint32_t, 4>) == 0x3C, fpc_storage_size);
DSF_LAYOUT_ASSERT(sizeof(PoolListIter<uint32_t>) == 4, fpc_iter_size);
DSF_LAYOUT_ASSERT(sizeof(FixedPoolContainer<uint32_t, 4>) == 0x44, fpc_size);
#ifdef DSF_LOCAL_FPC_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_FPC_ASSERT
#endif

#endif // DSF_COMMON_FIXED_POOL_CONTAINER_H
