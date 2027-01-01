#include "core/EngineServiceDirectory.h"
#include "common/SingletonRegistry.h"

SingletonDestructorNode *g_SingletonDestructorListHead;
uint32_t g_SingletonDestructorInitGuard;

// FUNCTION: DRIVER 0x00408390 SIZE 66
void __cdecl SingletonRegistry_RunDestructors() {
    SingletonDestructorNode *node = GetSingletonDestructorListHead();
    while (node) {
        void (__cdecl *callback)() = node->m_fn;
        node = node->m_next;
        callback();
    }
}

Engine g_EngineInstance;
SingletonDestructorNode g_EngineDestructorNode;

__declspec(noinline) Engine *__cdecl Engine_GetSingleton();

// The exit callback only repopulates a missing cache on PC 1.04.
// FUNCTION: DRIVER 0x00409140 SIZE 20
void __cdecl Engine_Teardown() {
    if (!g_Engine)
        g_Engine = Engine_GetSingleton();
}

// FUNCTION: DRIVER 0x0040A690 SIZE 130
Engine *__cdecl Engine_GetSingleton() {
    void *volatile *slot = g_EngineInstance.m_serviceSlots;
    void *volatile *end = slot + Engine::ServiceCount;
    do {
        void *volatile *current = slot++;
        *current = 0;
    } while (slot != end);
    g_EngineDestructorNode.m_fn = &Engine_Teardown;
    g_EngineDestructorNode.m_next = GetSingletonDestructorListHead();
    GetSingletonDestructorListHead() = &g_EngineDestructorNode;
    return &g_EngineInstance;
}
