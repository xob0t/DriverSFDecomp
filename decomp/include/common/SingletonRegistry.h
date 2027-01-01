#ifndef DSF_COMMON_SINGLETON_REGISTRY_H
#define DSF_COMMON_SINGLETON_REGISTRY_H

#include "common/dsf_base.h"

#include <stdlib.h>

struct SingletonDestructorNode {
    void (__cdecl *m_fn)();
    SingletonDestructorNode *m_next;
};

void __cdecl SingletonRegistry_RunDestructors();

extern SingletonDestructorNode *g_SingletonDestructorListHead;
extern uint32_t g_SingletonDestructorInitGuard;

inline SingletonDestructorNode *&GetSingletonDestructorListHead() {
    if (!(g_SingletonDestructorInitGuard & 1)) {
        g_SingletonDestructorInitGuard |= 1;
        atexit(&SingletonRegistry_RunDestructors);
        g_SingletonDestructorListHead = 0;
    }
    return g_SingletonDestructorListHead;
}

DSF_LAYOUT_ASSERT(offsetof(SingletonDestructorNode, m_fn) == 0, singleton_callback);
DSF_LAYOUT_ASSERT(offsetof(SingletonDestructorNode, m_next) == 4, singleton_next);
DSF_LAYOUT_ASSERT(sizeof(SingletonDestructorNode) == 8, singleton_node_size);

#endif
