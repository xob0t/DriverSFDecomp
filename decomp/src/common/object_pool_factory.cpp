#include "common/InputFactoryLeaves.h"
#include "common/ObjectPool.h"
#include "common/SingletonRegistry.h"

ObjectPoolSpecTable g_ObjectPoolSpecTable_Storage;
ObjectPoolSpecTable *g_ObjectPoolSpecTable;
SingletonDestructorNode g_ObjectPoolSpecTableTeardownNode;
ClassCreatorTable g_ClassCreatorTable_Storage;
ClassCreatorTable *g_ClassCreatorTable;
SingletonDestructorNode g_ClassCreatorTableTeardownNode;
ServiceCreatorTable g_ServiceCreatorTable_Storage;
SingletonDestructorNode g_ServiceCreatorTableTeardownNode;

void __cdecl ObjectPoolSpecTable_Teardown();
void __cdecl ClassCreatorTable_Teardown();
void __cdecl ServiceCreatorTable_Teardown();
__declspec(noinline) ObjectPoolSpecTable *__cdecl ObjectPoolSpecTable_Create();
__declspec(noinline) ClassCreatorTable *__cdecl ClassCreatorTable_Create();
__declspec(noinline) ServiceCreatorTable *__cdecl ServiceCreatorTable_Create();

// FUNCTION: DRIVER 0x00869A10
ObjectPoolSpecTable *__cdecl ObjectPoolSpecTable_Create() {
    g_ObjectPoolSpecTable_Storage.m_count = 0;
    g_ObjectPoolSpecTableTeardownNode.m_fn = &ObjectPoolSpecTable_Teardown;
    g_ObjectPoolSpecTableTeardownNode.m_next = GetSingletonDestructorListHead();
    GetSingletonDestructorListHead() = &g_ObjectPoolSpecTableTeardownNode;
    return &g_ObjectPoolSpecTable_Storage;
}

// FUNCTION: DRIVER 0x00869B70 SIZE 20
void __cdecl ObjectPoolSpecTable_Teardown() {
    if (!g_ObjectPoolSpecTable) g_ObjectPoolSpecTable = ObjectPoolSpecTable_Create();
}

// FUNCTION: DRIVER 0x0086A340 SIZE 20
void __cdecl ClassCreatorTable_Teardown() {
    if (!g_ClassCreatorTable) g_ClassCreatorTable = ClassCreatorTable_Create();
}

// FUNCTION: DRIVER 0x0086A360
ClassFactoryHandle __cdecl ClassFactory_MakeObject(uint32_t id) {
    if (!g_ClassCreatorTable) g_ClassCreatorTable = ClassCreatorTable_Create();
    return CreatorTable_InvokeSlot(g_ClassCreatorTable->entries, id);
}

// FUNCTION: DRIVER 0x0086A390
void __cdecl ClassFactory_RegisterClassCreator(ClassCreator fn, uint32_t id) {
    if (!g_ClassCreatorTable) g_ClassCreatorTable = ClassCreatorTable_Create();
    CreatorTable_SetSlot(g_ClassCreatorTable->entries, fn, id);
}

// FUNCTION: DRIVER 0x0086A4A0 SIZE 20
void __cdecl ServiceCreatorTable_Teardown() {
    if (!g_ServiceCreatorTable) g_ServiceCreatorTable = ServiceCreatorTable_Create();
}

// FUNCTION: DRIVER 0x0086A4F0
void __cdecl ClassFactory_RegisterServiceCreator(ClassCreator fn, uint32_t id) {
    if (!g_ServiceCreatorTable) g_ServiceCreatorTable = ServiceCreatorTable_Create();
    CreatorTable_SetSlot(g_ServiceCreatorTable->entries, fn, id);
}
