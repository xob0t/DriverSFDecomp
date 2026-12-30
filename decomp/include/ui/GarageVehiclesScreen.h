#ifndef DSF_GARAGE_VEHICLES_SCREEN_H
#define DSF_GARAGE_VEHICLES_SCREEN_H

#include "common/dsf_base.h"

struct GarageVehiclesScreen {
    uint8_t opaque_00[0x10];                    // +0x00
    void *list_item_price;                      // +0x10
    void *list_item_purchased;                  // +0x14
    void *list_item_locked;                     // +0x18
    void *list_item_new;                        // +0x1C
    void *list_manufacturer_num;                // +0x20
    void *list_manufacturer_new;                // +0x24
    int32_t owned_in_category_count;            // +0x28
    uint8_t opaque_2C[0x4];                     // +0x2C
    uint64_t card_texture_uids[20];             // +0x30
    int32_t vehicle_ids[20];                    // +0xD0
    void *header_sprites[20];                   // +0x120
    void *card_title_objs[20];                  // +0x170
    void *card_date_objs[20];                   // +0x1C0
    void *text_items_unlocked_number;           // +0x210
    void *text_items_unlocked_total;            // +0x214
    int32_t *card_state_vars[20];               // +0x218
    int32_t *var_category_selected;             // +0x268
    int32_t *var_item_browser_index;            // +0x26C
    bool8_t is_initialized;                     // +0x270
    bool8_t textures_pending;                   // +0x271
    uint8_t opaque_272[0x2];                    // +0x272
    int32_t visible_manufacturer_indices[40];   // +0x274
    uint8_t opaque_314[0x4];                    // +0x314

    int32_t GetVehicleIdAtIndex(int32_t index);
};

DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, list_item_price) == 0x10, GarageVehiclesScreen_list_item_price);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, list_item_purchased) == 0x14, GarageVehiclesScreen_list_item_purchased);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, list_item_locked) == 0x18, GarageVehiclesScreen_list_item_locked);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, list_item_new) == 0x1C, GarageVehiclesScreen_list_item_new);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, list_manufacturer_num) == 0x20, GarageVehiclesScreen_list_manufacturer_num);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, list_manufacturer_new) == 0x24, GarageVehiclesScreen_list_manufacturer_new);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, owned_in_category_count) == 0x28, GarageVehiclesScreen_owned_in_category_count);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, card_texture_uids) == 0x30, GarageVehiclesScreen_card_texture_uids);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, vehicle_ids) == 0xD0, GarageVehiclesScreen_vehicle_ids);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, header_sprites) == 0x120, GarageVehiclesScreen_header_sprites);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, card_title_objs) == 0x170, GarageVehiclesScreen_card_title_objs);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, card_date_objs) == 0x1C0, GarageVehiclesScreen_card_date_objs);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, text_items_unlocked_number) == 0x210, GarageVehiclesScreen_text_items_unlocked_number);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, text_items_unlocked_total) == 0x214, GarageVehiclesScreen_text_items_unlocked_total);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, card_state_vars) == 0x218, GarageVehiclesScreen_card_state_vars);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, var_category_selected) == 0x268, GarageVehiclesScreen_var_category_selected);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, var_item_browser_index) == 0x26C, GarageVehiclesScreen_var_item_browser_index);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, is_initialized) == 0x270, GarageVehiclesScreen_is_initialized);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, textures_pending) == 0x271, GarageVehiclesScreen_textures_pending);
DSF_LAYOUT_ASSERT(offsetof(GarageVehiclesScreen, visible_manufacturer_indices) == 0x274, GarageVehiclesScreen_visible_manufacturer_indices);
DSF_LAYOUT_ASSERT(sizeof(GarageVehiclesScreen) == 0x318, GarageVehiclesScreen_size);

#endif
