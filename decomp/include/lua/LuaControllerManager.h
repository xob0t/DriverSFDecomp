#ifndef DSF_LUA_CONTROLLER_MANAGER_H
#define DSF_LUA_CONTROLLER_MANAGER_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

class InputActionMap;
struct LuaInputStateNode;

struct LuaInputStateMap {
    LuaInputStateNode *pool_next;
    uint32_t free_count;
    uint32_t active_count;
    uint8_t node_storage[8][0x3594];
    LuaInputStateNode *buckets[11];
    LuaInputStateNode *all_entries_head;
    uint8_t m_pad1ACDC[4];
};

struct LuaInputStateStack {
    void *pool_next;
    uint32_t free_count;
    uint32_t active_count;
    uint8_t nodes[8][12];
    void *sentinel[2];
};

struct LuaControllerManager {
    InputActionMap *gameplay_action_maps[2];
    InputActionMap *camera_action_maps[2];
    InputActionMap *menu_action_maps[2];
    LuaInputStateMap pad_state_maps[2];
    LuaInputStateStack active_state_stacks[2];

    __declspec(noinline) void ClearPadStateStack(int pad);
    void ClearAllPadStateStacks();
    void CreateGameplayActionMaps();
    void CreateCameraActionMaps();
    void CreateMenuActionMaps();
    void DestroyGameplayActionMaps();
    void DestroyCameraActionMaps();
    void DestroyMenuActionMaps();
    void DispatchPendingCallbacks();
    void Update();
    ~LuaControllerManager();
};

#define LUA_CONTROLLER_STATIC_ASSERT(cond, name) typedef char lua_controller_##name[(cond) ? 1 : -1]
LUA_CONTROLLER_STATIC_ASSERT(sizeof(LuaInputStateMap) == 0x1ACE0, map_size);
LUA_CONTROLLER_STATIC_ASSERT(offsetof(LuaInputStateMap, buckets) == 0x1ACAC, map_buckets);
LUA_CONTROLLER_STATIC_ASSERT(offsetof(LuaInputStateMap, all_entries_head) == 0x1ACD8, map_head);
LUA_CONTROLLER_STATIC_ASSERT(sizeof(LuaInputStateStack) == 0x74, stack_size);
LUA_CONTROLLER_STATIC_ASSERT(offsetof(LuaInputStateStack, nodes) == 0xC, stack_nodes);
LUA_CONTROLLER_STATIC_ASSERT(offsetof(LuaInputStateStack, sentinel) == 0x6C, stack_sentinel);
LUA_CONTROLLER_STATIC_ASSERT(offsetof(LuaControllerManager, camera_action_maps) == 8, camera_maps);
LUA_CONTROLLER_STATIC_ASSERT(offsetof(LuaControllerManager, menu_action_maps) == 0x10, menu_maps);
LUA_CONTROLLER_STATIC_ASSERT(offsetof(LuaControllerManager, pad_state_maps) == 0x18, state_maps);
LUA_CONTROLLER_STATIC_ASSERT(offsetof(LuaControllerManager, active_state_stacks) == 0x359D8, stacks);
LUA_CONTROLLER_STATIC_ASSERT(sizeof(LuaControllerManager) == 0x35AC0, size);
#undef LUA_CONTROLLER_STATIC_ASSERT

extern LuaControllerManager *g_LuaControllerManager;

#endif
