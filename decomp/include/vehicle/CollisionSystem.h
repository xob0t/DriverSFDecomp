#ifndef DSF_COLLISION_SYSTEM_H
#define DSF_COLLISION_SYSTEM_H

#include "common/dsf_base.h"

class GameVehicle;

struct CollisionCallbackPayload {
    GameVehicle *game_vehicle;                  // +0x00
    GameVehicle *collided_game_vehicle;         // +0x04
    float min_force_sq;                         // +0x08
    int32_t lua_func_ref;                       // +0x0C
    uint32_t where_i_hit_mask;                  // +0x10
    uint32_t where_i_was_hit_mask;              // +0x14
    uint32_t collision_type_mask;               // +0x18
    int32_t required_model_id;                  // +0x1C
    bool require_siren_active;                  // +0x20
    bool require_other_flag_12ab;               // +0x21
    bool ignore_self_wrecked;                   // +0x22
    bool ignore_other_wrecked;                  // +0x23

    int32_t GetLuaFuncRef();
    GameVehicle **GetGameVehicle(GameVehicle **out);
    bool MatchesWhereIWasHitMask(int zone);
};

DSF_LAYOUT_ASSERT(offsetof(CollisionCallbackPayload, game_vehicle) == 0x00, CollisionCallbackPayload_game_vehicle);
DSF_LAYOUT_ASSERT(offsetof(CollisionCallbackPayload, collided_game_vehicle) == 0x04, CollisionCallbackPayload_collided_game_vehicle);
DSF_LAYOUT_ASSERT(offsetof(CollisionCallbackPayload, min_force_sq) == 0x08, CollisionCallbackPayload_min_force_sq);
DSF_LAYOUT_ASSERT(offsetof(CollisionCallbackPayload, lua_func_ref) == 0x0C, CollisionCallbackPayload_lua_func_ref);
DSF_LAYOUT_ASSERT(offsetof(CollisionCallbackPayload, where_i_hit_mask) == 0x10, CollisionCallbackPayload_where_i_hit_mask);
DSF_LAYOUT_ASSERT(offsetof(CollisionCallbackPayload, where_i_was_hit_mask) == 0x14, CollisionCallbackPayload_where_i_was_hit_mask);
DSF_LAYOUT_ASSERT(offsetof(CollisionCallbackPayload, collision_type_mask) == 0x18, CollisionCallbackPayload_collision_type_mask);
DSF_LAYOUT_ASSERT(offsetof(CollisionCallbackPayload, required_model_id) == 0x1C, CollisionCallbackPayload_required_model_id);
DSF_LAYOUT_ASSERT(offsetof(CollisionCallbackPayload, require_siren_active) == 0x20, CollisionCallbackPayload_require_siren_active);
DSF_LAYOUT_ASSERT(offsetof(CollisionCallbackPayload, require_other_flag_12ab) == 0x21, CollisionCallbackPayload_require_other_flag_12ab);
DSF_LAYOUT_ASSERT(offsetof(CollisionCallbackPayload, ignore_self_wrecked) == 0x22, CollisionCallbackPayload_ignore_self_wrecked);
DSF_LAYOUT_ASSERT(offsetof(CollisionCallbackPayload, ignore_other_wrecked) == 0x23, CollisionCallbackPayload_ignore_other_wrecked);
DSF_LAYOUT_ASSERT(sizeof(CollisionCallbackPayload) == 0x24, CollisionCallbackPayload_size);

struct CollisionSystem {
    void *vftable;                              // +0x00
    void *callback_list_pool_head;              // +0x04
    uint8_t opaque_08[0x428];                   // +0x08
    void *callback_list_sentinel[2];            // +0x430
    uint8_t hit_zone_map[0x88];                 // +0x438
    uint8_t collision_type_map[0x6C];           // +0x4C0
    uint8_t hit_zone_names[5][16];              // +0x52C
    uint32_t hit_zone_name_count;               // +0x57C
    uint8_t collision_type_names[6][16];        // +0x580
    uint32_t collision_type_name_count;         // +0x5E0

    void **GetCallbackList();
    void OnCallbackRegistered();
    void Shutdown();
};

DSF_LAYOUT_ASSERT(offsetof(CollisionSystem, vftable) == 0x00, CollisionSystem_vftable);
DSF_LAYOUT_ASSERT(offsetof(CollisionSystem, callback_list_pool_head) == 0x04, CollisionSystem_callback_list_pool_head);
DSF_LAYOUT_ASSERT(offsetof(CollisionSystem, callback_list_sentinel) == 0x430, CollisionSystem_callback_list_sentinel);
DSF_LAYOUT_ASSERT(offsetof(CollisionSystem, hit_zone_map) == 0x438, CollisionSystem_hit_zone_map);
DSF_LAYOUT_ASSERT(offsetof(CollisionSystem, collision_type_map) == 0x4C0, CollisionSystem_collision_type_map);
DSF_LAYOUT_ASSERT(offsetof(CollisionSystem, hit_zone_names) == 0x52C, CollisionSystem_hit_zone_names);
DSF_LAYOUT_ASSERT(offsetof(CollisionSystem, hit_zone_name_count) == 0x57C, CollisionSystem_hit_zone_name_count);
DSF_LAYOUT_ASSERT(offsetof(CollisionSystem, collision_type_names) == 0x580, CollisionSystem_collision_type_names);
DSF_LAYOUT_ASSERT(offsetof(CollisionSystem, collision_type_name_count) == 0x5E0, CollisionSystem_collision_type_name_count);
DSF_LAYOUT_ASSERT(sizeof(CollisionSystem) == 0x5E4, CollisionSystem_size);

#endif
