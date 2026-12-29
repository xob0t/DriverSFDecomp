#ifndef DSF_UI_HUD_UNLOCK_ITEMS_H
#define DSF_UI_HUD_UNLOCK_ITEMS_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

struct HudUnlockProgressItem {
    uint32_t m_f00;        // +0x00
    int32_t  m_field04;    // +0x04
    int32_t  m_field08;    // +0x08
    int32_t  m_currentVal; // +0x0C
    int32_t  m_targetVal;  // +0x10
    char     m_str1[16];   // +0x14
    char     m_str2[16];   // +0x24

    HudUnlockProgressItem(const HudUnlockProgressItem &rhs); // 0x006CE220
}; // size = 0x34 -> Node = 0x3C

struct HudUnlockItem {
    uint32_t m_f00;      // +0x00
    uint32_t m_f04;      // +0x04
    int32_t  m_priority; // +0x08
    uint32_t m_f0C;      // +0x0C
    uint32_t m_f10;      // +0x10
    char     m_str1[16]; // +0x14
    char     m_str2[16]; // +0x24
    uint32_t m_f34;      // +0x34

    HudUnlockItem(const HudUnlockItem &rhs); // 0x006CE270
}; // size = 0x38 -> Node = 0x40

struct HudUnlockBatchItem {
    uint32_t m_f00;      // +0x00
    int32_t  m_count;    // +0x04
    int32_t  m_priority; // +0x08
    uint32_t m_f0C;      // +0x0C
    int32_t  m_idsA[30]; // +0x10..+0x87
    int32_t  m_idsB[30]; // +0x88..+0xFF
    char     m_str1[16]; // +0x100
    char     m_str2[16]; // +0x110

    HudUnlockBatchItem(const HudUnlockBatchItem &rhs); // 0x006CE2D0
}; // size = 0x120 -> Node = 0x128

inline void * __cdecl operator new(size_t, void *p) {
    return p;
}
inline void __cdecl operator delete(void *, void *) {
}

template <typename T, uint32_t Capacity>
struct HudFixedPoolList {
    struct Node {
        Node *prev; // +0x00
        Node *next; // +0x04
        T     value;// +0x08
    };

    struct Sentinel {
        Node *prev; // +0x00
        Node *next; // +0x04
    };

    struct Iterator {
        Node *m_node;

        __forceinline Iterator() : m_node(0) {}
        __forceinline Iterator(Node *n) : m_node(n) {}
    };

    void     *m_freeHead;        // +0x00
    uint32_t  m_freeCount;       // +0x04
    uint32_t  m_activeCount;     // +0x08
    Node      m_nodes[Capacity]; // +0x0C
    Sentinel  m_sentinel;        // +0x0C + Capacity * sizeof(Node)

    __forceinline Node *EndNode() {
        return reinterpret_cast<Node *>(&m_sentinel);
    }

    __forceinline void InsertBefore(Node *pos, const T &val) {
        Node *node = static_cast<Node *>(m_freeHead);
        if (m_freeCount != 0) {
            void *nextFree = node->prev;
            new (&node->value) T(val);
            m_freeCount -= 1;
            m_freeHead = nextFree;
        } else {
            new (&node->value) T(val);
            m_freeHead = static_cast<uint8_t *>(m_freeHead) + sizeof(Node);
        }
        m_activeCount += 1;
        Node *prev = pos->prev;
        node->next = pos;
        node->prev = prev;
        pos->prev = node;
        prev->next = node;
    }

    __forceinline void EraseNodeInline(Node *node) {
        Node *prev = node->prev;
        Node *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->prev = static_cast<Node *>(m_freeHead);
        m_freeCount += 1;
        m_activeCount -= 1;
        m_freeHead = node;
    }

    __forceinline void PushBackImpl(const T &val) {
        Node *node = static_cast<Node *>(m_freeHead);
        if (m_freeCount != 0) {
            void *nextFree = node->prev;
            new (&node->value) T(val);
            m_freeCount -= 1;
            m_freeHead = nextFree;
        } else {
            new (&node->value) T(val);
            m_freeHead = static_cast<uint8_t *>(m_freeHead) + sizeof(Node);
        }
        m_activeCount += 1;
        node->prev = m_sentinel.prev;
        node->next = EndNode();
        m_sentinel.prev->next = node;
        m_sentinel.prev = node;
    }

    __forceinline Iterator EraseImpl(Iterator it) {
        Node *prev = it.m_node->prev;
        Node *next = it.m_node->next;
        prev->next = next;
        next->prev = prev;
        Node *node = it.m_node;
        node->prev = static_cast<Node *>(m_freeHead);
        m_freeCount += 1;
        m_activeCount -= 1;
        m_freeHead = node;
        return Iterator(next);
    }

    __declspec(noinline) void PushBack(const T &val);
    __declspec(noinline) Iterator Erase(Iterator it);
};

typedef HudFixedPoolList<HudUnlockItem, 5>                HudUnlockItemList;
typedef HudFixedPoolList<HudUnlockBatchItem, 5>           HudUnlockBatchList;
typedef HudFixedPoolList<HudUnlockProgressItem, 5>        HudUnlockProgressList;

#define DSF_HUD_UNLOCK_ITEMS_STATIC_ASSERT(cond, name) typedef char dsf_hud_unlock_items_sa_##name[(cond) ? 1 : -1]
DSF_HUD_UNLOCK_ITEMS_STATIC_ASSERT(sizeof(HudUnlockProgressItem) == 0x34, HudUnlockProgressItem_size);
DSF_HUD_UNLOCK_ITEMS_STATIC_ASSERT(offsetof(HudUnlockProgressItem, m_currentVal) == 12, HudUnlockProgressItem_m_currentVal);
DSF_HUD_UNLOCK_ITEMS_STATIC_ASSERT(offsetof(HudUnlockProgressItem, m_str1) == 0x14, HudUnlockProgressItem_m_str1);
DSF_HUD_UNLOCK_ITEMS_STATIC_ASSERT(offsetof(HudUnlockProgressItem, m_str2) == 0x24, HudUnlockProgressItem_m_str2);
DSF_HUD_UNLOCK_ITEMS_STATIC_ASSERT(sizeof(HudUnlockItem) == 0x38, HudUnlockItem_size);
DSF_HUD_UNLOCK_ITEMS_STATIC_ASSERT(offsetof(HudUnlockItem, m_priority) == 8, HudUnlockItem_m_priority);
DSF_HUD_UNLOCK_ITEMS_STATIC_ASSERT(offsetof(HudUnlockItem, m_str1) == 0x14, HudUnlockItem_m_str1);
DSF_HUD_UNLOCK_ITEMS_STATIC_ASSERT(offsetof(HudUnlockItem, m_f34) == 0x34, HudUnlockItem_m_f34);
DSF_HUD_UNLOCK_ITEMS_STATIC_ASSERT(sizeof(HudUnlockBatchItem) == 0x120, HudUnlockBatchItem_size);
DSF_HUD_UNLOCK_ITEMS_STATIC_ASSERT(offsetof(HudUnlockBatchItem, m_idsA) == 0x10, HudUnlockBatchItem_m_idsA);
DSF_HUD_UNLOCK_ITEMS_STATIC_ASSERT(offsetof(HudUnlockBatchItem, m_idsB) == 0x88, HudUnlockBatchItem_m_idsB);
DSF_HUD_UNLOCK_ITEMS_STATIC_ASSERT(offsetof(HudUnlockBatchItem, m_str1) == 0x100, HudUnlockBatchItem_m_str1);
DSF_HUD_UNLOCK_ITEMS_STATIC_ASSERT(offsetof(HudUnlockBatchItem, m_str2) == 0x110, HudUnlockBatchItem_m_str2);
#undef DSF_HUD_UNLOCK_ITEMS_STATIC_ASSERT

#endif
