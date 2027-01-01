#ifndef DSF_REPLAY_FIXED_POOL_LIST_H
#define DSF_REPLAY_FIXED_POOL_LIST_H

#include "common/dsf_integer_types.h"
#include "common/PoolListBase.h"
#include <iterator>
#include <stddef.h>

template <typename T, int Capacity>
struct ReplayFixedPoolList {
    typedef PoolListNode<T> Node;

    struct Iterator {
        typedef std::bidirectional_iterator_tag iterator_category;
        typedef T value_type;
        typedef ptrdiff_t difference_type;
        typedef T *pointer;
        typedef T &reference;

        Node *m_node;

        Iterator() : m_node(0) {}
        Iterator(Node *n) : m_node(n) {}
        T &operator*() const { return m_node->value; }
        T *operator->() const { return &m_node->value; }
        Iterator &operator++() { m_node = m_node->next; return *this; }
        Iterator &operator--() { m_node = m_node->prev; return *this; }
        bool operator==(const Iterator &o) const { return m_node == o.m_node; }
        bool operator!=(const Iterator &o) const { return m_node != o.m_node; }
    };

    struct ConstIterator {
        typedef std::bidirectional_iterator_tag iterator_category;
        typedef const T value_type;
        typedef ptrdiff_t difference_type;
        typedef const T *pointer;
        typedef const T &reference;

        const Node *m_node;

        ConstIterator() : m_node(0) {}
        ConstIterator(const Node *n) : m_node(n) {}
        const T &operator*() const { return m_node->value; }
        const T *operator->() const { return &m_node->value; }
        ConstIterator &operator++() { m_node = m_node->next; return *this; }
        ConstIterator &operator--() { m_node = m_node->prev; return *this; }
        bool operator==(const ConstIterator &o) const { return m_node == o.m_node; }
        friend bool operator!=(ConstIterator lhs, ConstIterator rhs) { return lhs.m_node != rhs.m_node; }
    };

    void                   *m_freeHead;
    uint32_t                m_freeCount;
    uint32_t                m_count;
    Node                    m_nodes[Capacity];
    PoolListSentinelBase<T> m_sentinel;

    Iterator begin() { return Iterator(m_sentinel.next); }
    Iterator end() { return Iterator(reinterpret_cast<Node *>(&m_sentinel)); }
    ConstIterator begin() const { return ConstIterator(m_sentinel.next); }
    ConstIterator end() const { return ConstIterator(reinterpret_cast<const Node *>(&m_sentinel)); }

    void Clear() {
        m_freeHead = m_nodes;
        m_freeCount = 0;
        m_count = 0;
        Node *endNode = reinterpret_cast<Node *>(&m_sentinel);
        m_sentinel.next = endNode;
        m_sentinel.prev = endNode;
    }

    __forceinline void EraseRangeInline(Iterator first, Iterator last) {
        Node *lastNode = last.m_node;
        Node *prev = first.m_node->prev;
        prev->next = lastNode;
        lastNode->prev = prev;
        Node *cur = first.m_node;
        while (cur != lastNode) {
            Node *node = cur;
            cur = cur->next;
            node->prev = static_cast<Node *>(m_freeHead);
            ++m_freeCount;
            --m_count;
            m_freeHead = node;
        }
    }

    Node *AllocNode(const T &val);
    Iterator EraseRange(Iterator first, Iterator last);
    void PushBack(const T &val);
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_RFPL_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(ReplayFixedPoolList<uint32_t, 4>) == 0x44, rfpl_size);
#ifdef DSF_LOCAL_RFPL_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_RFPL_ASSERT
#endif

#endif // DSF_REPLAY_FIXED_POOL_LIST_H
