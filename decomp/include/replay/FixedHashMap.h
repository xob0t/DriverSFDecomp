#ifndef DSF_REPLAY_FIXED_HASH_MAP_H
#define DSF_REPLAY_FIXED_HASH_MAP_H

#include "common/dsf_integer_types.h"
#include <stddef.h>
#include <string.h>

template <typename K, typename V>
struct FixedHashPair {
    K first;
    V second;

    FixedHashPair(const K &k, const V &v) : first(k), second(v) {}
};

template <typename K, typename V>
struct FixedHashNode {
    FixedHashNode<K, V> *m_bucketNext;
    FixedHashNode<K, V> *m_iterNext;
    FixedHashPair<K, V>  m_entry;
};

template <typename K, typename V, int Capacity, int NumBuckets>
struct FixedHashMap {
    typedef FixedHashNode<K, V> Node;
    typedef FixedHashPair<K, V> ValuePair;

    struct Iterator {
        Node *m_node;
        bool operator!=(const Iterator &rhs) const { return m_node != rhs.m_node; }
        bool operator==(const Iterator &rhs) const { return m_node == rhs.m_node; }
    };

    struct InsertResult {
        Node   *first;
        bool8_t second;
        uint8_t pad[3];
    };

    struct Index {
        Node *m_buckets[NumBuckets];
        Node *m_iterHead;
    };

    typedef char assert_index_head[offsetof(Index, m_iterHead) == NumBuckets * sizeof(Node *) ? 1 : -1];
    typedef char assert_index_size[sizeof(Index) == (NumBuckets + 1) * sizeof(Node *) ? 1 : -1];

    void    *m_poolFreeHead;
    uint32_t m_poolFreeCount;
    uint32_t m_activeCount;
    uint8_t  m_nodesStorage[Capacity * sizeof(Node)];
    Index    m_index;
    uint32_t m_reserved;

    void Init() {
        m_poolFreeHead = m_nodesStorage;
        m_poolFreeCount = 0;
        m_activeCount = 0;
        memset(&m_index, 0, sizeof(m_index));
    }

    static Iterator MakeIter(Node *n) {
        Iterator it;
        it.m_node = n;
        return it;
    }

    Iterator begin() const { return MakeIter(m_index.m_iterHead); }
    Iterator end() const { return MakeIter(0); }

    Iterator find_inline(const K &key) const {
        K k = key;
        Node *node = m_index.m_buckets[k % static_cast<uint32_t>(NumBuckets)];
        while (node != 0) {
            if (node->m_entry.first == k) {
                break;
            }
            node = node->m_bucketNext;
        }
        return MakeIter(node);
    }

    Iterator FindNode(const K &key) const;
    Iterator EraseNode(Iterator it);
    InsertResult Insert(const ValuePair &pair);
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_FHM_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(FixedHashPair<uint32_t, uint32_t>) == 8, fhm_pair_size);
DSF_LAYOUT_ASSERT(sizeof(FixedHashNode<uint32_t, uint32_t>) == 0x10, fhm_node_size);
#ifdef DSF_LOCAL_FHM_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_FHM_ASSERT
#endif

#endif // DSF_REPLAY_FIXED_HASH_MAP_H
