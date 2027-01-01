#include "lua/LuaControllerManager.h"
#include "common/ClassFactoryHandle.h"
#include "common/ClassFactoryPtr.h"
#include "common/InputActionMap.h"

extern ClassFactoryHandle __cdecl ClassFactory_MakeObject(uint32_t);
extern const char * __cdecl ClassFactory_GetClassInfo(uint32_t);

LuaControllerManager *g_LuaControllerManager;

// FUNCTION: DRIVER 0x0060E260
void LuaControllerManager::CreateGameplayActionMaps() {
    for (int i = 0; i < 2; ++i) {
        ClassFactoryHandle h = ClassFactory_MakeObject(0x0B);
        InputActionMap *map = static_cast<InputActionMap *>(h.m_ptr);
        ClassFactory_GetClassInfo(0x0B);
        gameplay_action_maps[i] = map;
        map->Init(i, 0xB6);
    }
}

// FUNCTION: DRIVER 0x0060E2A0
void LuaControllerManager::CreateCameraActionMaps() {
    for (int i = 0; i < 2; ++i) {
        ClassFactoryHandle h = ClassFactory_MakeObject(0x0B);
        InputActionMap *map = static_cast<InputActionMap *>(h.m_ptr);
        ClassFactory_GetClassInfo(0x0B);
        camera_action_maps[i] = map;
        map->Init(i, 0xB7);
    }
}

// FUNCTION: DRIVER 0x0060E2F0
void LuaControllerManager::CreateMenuActionMaps() {
    for (int i = 0; i < 2; ++i) {
        ClassFactoryHandle h = ClassFactory_MakeObject(0x0B);
        InputActionMap *map = static_cast<InputActionMap *>(h.m_ptr);
        ClassFactory_GetClassInfo(0x0B);
        menu_action_maps[i] = map;
        map->Init(i, 0xB8);
    }
}

// FUNCTION: DRIVER 0x0060E8B0
void LuaControllerManager::DestroyGameplayActionMaps() {
    for (int i = 0; i < 2; ++i) {
        if (gameplay_action_maps[i]) {
            ClassFactoryPtr<InputActionMap> owner;
            owner = gameplay_action_maps[i];
            owner.Release();
            gameplay_action_maps[i] = 0;
        }
    }
}

// FUNCTION: DRIVER 0x0060E910
void LuaControllerManager::DestroyCameraActionMaps() {
    for (int i = 0; i < 2; ++i) {
        if (camera_action_maps[i]) {
            ClassFactoryPtr<InputActionMap> owner;
            owner = camera_action_maps[i];
            owner.Release();
            camera_action_maps[i] = 0;
        }
    }
}

// FUNCTION: DRIVER 0x0060E970
void LuaControllerManager::DestroyMenuActionMaps() {
    for (int i = 0; i < 2; ++i) {
        if (menu_action_maps[i]) {
            ClassFactoryPtr<InputActionMap> owner;
            owner = menu_action_maps[i];
            owner.Release();
            menu_action_maps[i] = 0;
        }
    }
}

// FUNCTION: DRIVER 0x0060EC00
void LuaControllerManager::Update() {
    DispatchPendingCallbacks();
    for (int i = 0; i < 2; ++i) {
        if (gameplay_action_maps[i]) gameplay_action_maps[i]->Update();
        if (camera_action_maps[i]) camera_action_maps[i]->Update();
        if (menu_action_maps[i]) menu_action_maps[i]->Update();
    }
}

// FUNCTION: DRIVER 0x0060E1E0
void LuaControllerManager::ClearPadStateStack(int pad) {
    LuaInputStateStack &s = active_state_stacks[pad];
    s.pool_next = s.nodes;
    s.free_count = 0;
    s.active_count = 0;
    s.sentinel[1] = &s.sentinel;
    s.sentinel[0] = &s.sentinel;
}

// FUNCTION: DRIVER 0x0060E210
void LuaControllerManager::ClearAllPadStateStacks() {
    LuaInputStateStack &a = active_state_stacks[0];
    a.pool_next = a.nodes;
    a.free_count = 0;
    a.active_count = 0;
    a.sentinel[1] = &a.sentinel;
    a.sentinel[0] = &a.sentinel;
    LuaInputStateStack &b = active_state_stacks[1];
    b.pool_next = b.nodes;
    b.free_count = 0;
    b.active_count = 0;
    b.sentinel[1] = &b.sentinel;
    b.sentinel[0] = &b.sentinel;
}

// FUNCTION: DRIVER 0x0060DBC0
void __cdecl LuaController_Step() { g_LuaControllerManager->Update(); }

// FUNCTION: DRIVER 0x0060DBD0
void __cdecl LuaController_InitGameplayActionMaps() { g_LuaControllerManager->CreateGameplayActionMaps(); }

// FUNCTION: DRIVER 0x0060DBE0
void __cdecl LuaController_ShutdownGameplayActionMaps() { g_LuaControllerManager->DestroyGameplayActionMaps(); }

// FUNCTION: DRIVER 0x0060DBF0
void __cdecl LuaController_InitCameraActionMaps() { g_LuaControllerManager->CreateCameraActionMaps(); }

// FUNCTION: DRIVER 0x0060DC00
void __cdecl LuaController_ShutdownCameraActionMaps() { g_LuaControllerManager->DestroyCameraActionMaps(); }
