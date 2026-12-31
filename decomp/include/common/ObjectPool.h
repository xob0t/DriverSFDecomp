#ifndef DSF_COMMON_OBJECT_POOL_H
#define DSF_COMMON_OBJECT_POOL_H

#include "common/dsf_integer_types.h"
#include "common/ClassFactoryHandle.h"
#include <stddef.h>

struct ObjectPoolFreeNode {
    ObjectPoolFreeNode *m_next;
};

struct ObjectPoolSlot {
    void     *m_buffer;      // +0x00
    union {
        ObjectPoolFreeNode *m_freeHead;
        uint8_t            *m_bumpCursor;
    };                       // +0x04
    uint32_t  m_freeCount;   // +0x08
    uint32_t  m_elemSize;    // +0x0C
    uint32_t  m_capacity;    // +0x10
    uint32_t  m_activeCount; // +0x14

    __forceinline bool Contains(void *obj) const {
        return m_buffer != 0 && obj >= m_buffer &&
               static_cast<uint8_t *>(obj) < static_cast<uint8_t *>(m_buffer) + m_capacity * m_elemSize;
    }
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_OBJPOOL_ASSERT
#endif
DSF_LAYOUT_ASSERT(offsetof(ObjectPoolSlot, m_buffer) == 0x00, pool_slot_buffer);
DSF_LAYOUT_ASSERT(offsetof(ObjectPoolSlot, m_freeHead) == 0x04, pool_slot_free_head);
DSF_LAYOUT_ASSERT(offsetof(ObjectPoolSlot, m_freeCount) == 0x08, pool_slot_free_count);
DSF_LAYOUT_ASSERT(offsetof(ObjectPoolSlot, m_elemSize) == 0x0C, pool_slot_elem_size);
DSF_LAYOUT_ASSERT(offsetof(ObjectPoolSlot, m_capacity) == 0x10, pool_slot_capacity);
DSF_LAYOUT_ASSERT(offsetof(ObjectPoolSlot, m_activeCount) == 0x14, pool_slot_active_count);
DSF_LAYOUT_ASSERT(sizeof(ObjectPoolSlot) == 0x18, pool_slot_size);
#ifdef DSF_LOCAL_OBJPOOL_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_OBJPOOL_ASSERT
#endif

struct SingletonDestructorNode {
    void (*m_fn)();
    SingletonDestructorNode *m_next;
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_SDN_ASSERT
#endif
DSF_LAYOUT_ASSERT(offsetof(SingletonDestructorNode, m_fn) == 0x00, dtor_node_fn);
DSF_LAYOUT_ASSERT(offsetof(SingletonDestructorNode, m_next) == 0x04, dtor_node_next);
DSF_LAYOUT_ASSERT(sizeof(SingletonDestructorNode) == 0x08, dtor_node_size);
#ifdef DSF_LOCAL_SDN_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_SDN_ASSERT
#endif

extern SingletonDestructorNode g_ObjectPoolTableTeardownNode;
extern ObjectPoolSlot          g_ObjectPoolTable_Storage[91];
extern ObjectPoolSlot         *g_ObjectPoolTable;

extern void __cdecl SingletonRegistry_RunDestructors();
extern void __cdecl ObjectPoolTable_Teardown();

ObjectPoolSlot * __cdecl ObjectPoolTable_Create();
void * __cdecl ObjectPool_Alloc(int32_t poolId);
void __cdecl ClassFactory_FreeObject(uint32_t classId, void *obj);
void __cdecl ObjectPool_Destroy(int32_t poolId);
uint32_t __cdecl ClassFactory_ClassOf(void *obj);
ClassFactoryHandle __cdecl ClassFactory_CreateService(uint32_t classId);

#endif // DSF_COMMON_OBJECT_POOL_H
