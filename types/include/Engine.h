#ifndef DSF_RE_ENGINE_H
#define DSF_RE_ENGINE_H

/*
 * Auto-generated from symbols/fields.jsonl (Engine @ 0x00FE7228).
 * Verified against Engine+0x778 (VehicleSpecManager) positive control.
 */

#include "dsf_types.h"

#define DSF_VA_ENGINE_GLOBAL   0x00FE7228u
#define DSF_VA_ENGINE_GETTER   0x0040A690u

typedef struct dsf_Engine {
    ptr32_t filesystem_io_service; /* +0x000 [confirmed-static] */
    uint8_t _pad_004[0x4];
    ptr32_t performance_manager; /* +0x008 [confirmed-static] */
    ptr32_t graphics_manager; /* +0x00C [confirmed-static] */
    uint8_t _pad_010[0x4];
    ptr32_t shift_render_owner; /* +0x014 [confirmed-static] */
    ptr32_t imposterManager; /* +0x018 [confirmed-runtime] */
    ptr32_t command_line_and_platform_host; /* +0x01C [confirmed-static] */
    ptr32_t async_spool_task_queue; /* +0x020 [confirmed-static] */
    ptr32_t debug_font_manager; /* +0x024 [confirmed-static] */
    ptr32_t win32_application; /* +0x028 [confirmed-static] */
    ptr32_t frame_scheduler; /* +0x02C [confirmed-static] */
    ptr32_t pause_menu_flow_manager; /* +0x030 [confirmed-static] */
    ptr32_t engine_slot_0x034; /* +0x034 [confirmed-static] */
    ptr32_t log_output_service; /* +0x038 [confirmed-static] */
    uint8_t _pad_03C[0x4];
    ptr32_t win32_display_host; /* +0x040 [confirmed-static] */
    ptr32_t anim_resource_bank_a; /* +0x044 [confirmed-static] */
    ptr32_t anim_resource_bank_b; /* +0x048 [confirmed-static] */
    ptr32_t engine_slot_0x04C; /* +0x04C [confirmed-static] */
    ptr32_t audio_manager; /* +0x050 [confirmed-static] */
    ptr32_t music_manager; /* +0x054 [confirmed-static] */
    uint8_t _pad_058[0x4];
    ptr32_t sound_bank_manager; /* +0x05C [confirmed-static] */
    ptr32_t bink_manager; /* +0x060 [confirmed-static] */
    ptr32_t wwise_motion_manager; /* +0x064 [confirmed-static] */
    ptr32_t inputMgr; /* +0x068 [confirmed-runtime] */
    ptr32_t engine_slot_0x06C; /* +0x06C [confirmed-static] */
    ptr32_t force_feedback_manager; /* +0x070 [confirmed-static] */
    ptr32_t engine_slot_0x074; /* +0x074 [confirmed-static] */
    ptr32_t engine_slot_0x078; /* +0x078 [confirmed-static] */
    ptr32_t sim_clock_120hz; /* +0x07C [confirmed-static] */
    ptr32_t engine_slot_0x080; /* +0x080 [confirmed-static] */
    uint8_t _pad_084[0x10];
    ptr32_t engine_slot_0x094; /* +0x094 [confirmed-static] */
    uint8_t _pad_098[0x8];
    ptr32_t engine_slot_0x0A0; /* +0x0A0 [confirmed-static] */
    uint8_t _pad_0A4[0xC];
    ptr32_t engine_slot_0x0B0; /* +0x0B0 [confirmed-static] */
    uint8_t _pad_0B4[0xC];
    ptr32_t engine_slot_0x0C0; /* +0x0C0 [confirmed-static] */
    uint8_t _pad_0C4[0x4];
    ptr32_t engine_slot_0x0C8; /* +0x0C8 [confirmed-static] */
    ptr32_t timeMgr; /* +0x0CC [confirmed-runtime] */
    uint8_t _pad_0D0[0x18];
    ptr32_t engine_slot_0x0E8; /* +0x0E8 [confirmed-static] */
    ptr32_t cutscene_override_camera_mgr; /* +0x0EC [confirmed-static] */
    ptr32_t world_map_3d_renderer; /* +0x0F0 [confirmed-static] */
    ptr32_t engine_slot_0x0F4; /* +0x0F4 [confirmed-static] */
    ptr32_t eboard_manager; /* +0x0F8 [confirmed-static] */
    uint8_t _pad_0FC[0x20];
    ptr32_t string_manager; /* +0x11C [confirmed-static] */
    ptr32_t script_loader_service; /* +0x120 [confirmed-static] */
    ptr32_t engine_slot_0x124; /* +0x124 [confirmed-static] */
    ptr32_t engine_slot_0x128; /* +0x128 [confirmed-static] */
    ptr32_t engine_slot_0x12C; /* +0x12C [confirmed-static] */
    uint8_t _pad_130[0x8];
    ptr32_t ai_manager; /* +0x138 [confirmed-static] */
    uint8_t _pad_13C[0x8];
    ptr32_t ai_road_network; /* +0x144 [confirmed-static] */
    ptr32_t orphanage_manager; /* +0x148 [confirmed-static] */
    ptr32_t vehicle_swap_manager; /* +0x14C [confirmed-static] */
    ptr32_t active_vehicles_manager; /* +0x150 [confirmed-static] */
    ptr32_t shift_asrd_atrd_owner; /* +0x154 [confirmed-static] */
    uint8_t _pad_158[0x4];
    ptr32_t providerTable; /* +0x15C [confirmed-runtime] */
    ptr32_t gepm_provider; /* +0x160 [confirmed-static] */
    ptr32_t jnr_provider; /* +0x164 [confirmed-static] */
    ptr32_t gebi_provider; /* +0x168 [confirmed-static] */
    ptr32_t grtd_provider; /* +0x16C [confirmed-static] */
    ptr32_t anod_provider; /* +0x170 [confirmed-static] */
    ptr32_t prop_provider; /* +0x174 [confirmed-static] */
    ptr32_t asrd_provider; /* +0x178 [confirmed-static] */
    ptr32_t atrd_provider; /* +0x17C [confirmed-static] */
    ptr32_t scnd_provider; /* +0x180 [confirmed-static] */
    ptr32_t scnd_provider_owner; /* +0x184 [confirmed-static] */
    ptr32_t prjt_provider; /* +0x188 [confirmed-static] */
    ptr32_t pvsr_provider; /* +0x18C [confirmed-static] */
    ptr32_t pvsr_provider_owner; /* +0x190 [confirmed-static] */
    ptr32_t modl_provider; /* +0x194 [confirmed-static] */
    ptr32_t uidlManager; /* +0x198 [confirmed-runtime] */
    ptr32_t advh_provider; /* +0x19C [confirmed-static] */
    ptr32_t engine_slot_0x1A0; /* +0x1A0 [confirmed-static] */
    ptr32_t vehicle_sound_bank_provider; /* +0x1A4 [confirmed-static] */
    ptr32_t commentary_speech_provider; /* +0x1A8 [confirmed-static] */
    ptr32_t ambience_bank_provider; /* +0x1AC [confirmed-static] */
    ptr32_t ambv_provider; /* +0x1B0 [confirmed-static] */
    ptr32_t world_audio_scrape_provider; /* +0x1B4 [confirmed-static] */
    ptr32_t surface_audio_provider; /* +0x1B8 [confirmed-static] */
    ptr32_t decal_composite_provider; /* +0x1BC [confirmed-static] */
    uint8_t _pad_1C0[0x4];
    ptr32_t scene_model_provider_slot_0x1C4; /* +0x1C4 [confirmed-static] */
    ptr32_t prop_lua_watch_manager; /* +0x1C8 [confirmed-static] */
    ptr32_t cutscene_chunk_provider; /* +0x1CC [confirmed-static] */
    ptr32_t city_lock_boundary_geometry_provider; /* +0x1D0 [confirmed-static] */
    ptr32_t city_lock_road_mask_provider; /* +0x1D4 [confirmed-static] */
    ptr32_t spol_provider; /* +0x1D8 [confirmed-static] */
    ptr32_t ambient_path_provider; /* +0x1DC [hypothesis] */
    ptr32_t localisation_spooler; /* +0x1E0 [confirmed-static] */
    ptr32_t bill_provider; /* +0x1E4 [confirmed-static] */
    ptr32_t subtitle_manager; /* +0x1E8 [confirmed-static] */
    ptr32_t default_spool_package_handler; /* +0x1EC [confirmed-static] */
    ptr32_t engine_slot_0x1F0; /* +0x1F0 [confirmed-static] */
    ptr32_t async_fchunk_loader; /* +0x1F4 [confirmed-static] */
    ptr32_t lightmap_volume_mgr; /* +0x1F8 [confirmed-static] */
    ptr32_t sky_clouds_renderer; /* +0x1FC [confirmed-static] */
    ptr32_t shift_terrain_manager; /* +0x200 [confirmed-static] */
    ptr32_t spoolsystem; /* +0x204 [confirmed-static] */
    ptr32_t shift_grid_resource_map; /* +0x208 [confirmed-static] */
    ptr32_t dngc_region_loader; /* +0x20C [confirmed-static] */
    ptr32_t spool_centre_manager; /* +0x210 [confirmed-static] */
    ptr32_t trafficSpooler; /* +0x214 [confirmed-runtime] */
    ptr32_t vehicle_lod_spooler; /* +0x218 [confirmed-static] */
    ptr32_t commentary_spooler; /* +0x21C [confirmed-static] */
    ptr32_t gui_spooler; /* +0x220 [confirmed-static] */
    ptr32_t spol_package_spooler; /* +0x224 [confirmed-static] */
    ptr32_t pause_map_spooler; /* +0x228 [confirmed-static] */
    ptr32_t replayMgr; /* +0x22C [confirmed-runtime] */
    ptr32_t replay_memory_manager; /* +0x230 [confirmed-static] */
    ptr32_t engine_slot_0x234; /* +0x234 [confirmed-static] */
    ptr32_t city_init_data; /* +0x238 [confirmed-static] */
    ptr32_t engine_slot_0x23C; /* +0x23C [confirmed-static] */
    ptr32_t world_sector_pool; /* +0x240 [confirmed-static] */
    ptr32_t prop_system_244; /* +0x244 [confirmed-static] */
    ptr32_t prop_fragment_manager; /* +0x248 [confirmed-static] */
    ptr32_t animated_prop_manager; /* +0x24C [confirmed-static] */
    ptr32_t shift_scene_tracking; /* +0x250 [confirmed-static] */
    ptr32_t hinf_height_grid; /* +0x254 [confirmed-static] */
    ptr32_t hinf_provider; /* +0x258 [confirmed-static] */
    ptr32_t game_sound_manager; /* +0x25C [confirmed-static] */
    ptr32_t game_music_manager; /* +0x260 [confirmed-static] */
    ptr32_t vehicle_audio_manager; /* +0x264 [confirmed-static] */
    ptr32_t world_audio_zone_service; /* +0x268 [confirmed-static] */
    ptr32_t sound_ambience_override_service; /* +0x26C [confirmed-static] */
    ptr32_t sound_environment_override_service; /* +0x270 [confirmed-static] */
    ptr32_t sound_replace_service; /* +0x274 [confirmed-static] */
    ptr32_t vehicleSirenAudioService; /* +0x278 [confirmed-static] */
    ptr32_t one_shot_sound_manager; /* +0x27C [confirmed-static] */
    ptr32_t modelAudioProvider; /* +0x280 [confirmed-runtime] */
    ptr32_t sound_transition_ambience_service; /* +0x284 [confirmed-static] */
    ptr32_t sound_ability_audio_service; /* +0x288 [confirmed-static] */
    ptr32_t world_audio_emitter_service; /* +0x28C [confirmed-static] */
    ptr32_t vehicle_passby_audio_service; /* +0x290 [confirmed-static] */
    ptr32_t sound_engine_rev_service; /* +0x294 [confirmed-static] */
    ptr32_t sound_preview_service; /* +0x298 [confirmed-static] */
    ptr32_t sound_audio_state_service; /* +0x29C [confirmed-static] */
    ptr32_t motion_rumble_service; /* +0x2A0 [confirmed-static] */
    ptr32_t character_update_scheduler; /* +0x2A4 [confirmed-static] */
    ptr32_t characterManager; /* +0x2A8 [confirmed-runtime] */
    ptr32_t pedestrian_prop_manager; /* +0x2AC [confirmed-static] */
    ptr32_t character_occupant_model_mgr; /* +0x2B0 [confirmed-static] */
    ptr32_t engine_slot_0x2B4; /* +0x2B4 [confirmed-static] */
    ptr32_t outdoor_atrd_spawner; /* +0x2B8 [confirmed-static] */
    ptr32_t controller; /* +0x2BC [confirmed-static] */
    ptr32_t camera_sub_controller_0x2C0; /* +0x2C0 [confirmed-static] */
    ptr32_t minimap_legend_ui_manager; /* +0x2C4 [hypothesis] */
    ptr32_t sky_dome_manager; /* +0x2C8 [confirmed-static] */
    ptr32_t ambient_path_object_manager; /* +0x2CC [confirmed-static] */
    uint8_t _pad_2D0[0x8];
    ptr32_t scoring_system_overtaking; /* +0x2D8 [confirmed-static] */
    ptr32_t scoring_system_stunts; /* +0x2DC [confirmed-static] */
    ptr32_t engine_slot_0x2E0; /* +0x2E0 [confirmed-static] */
    uint8_t _pad_2E4[0x4];
    ptr32_t rotating_world_object_pool; /* +0x2E8 [confirmed-static] */
    ptr32_t interactive_icons_manager; /* +0x2EC [confirmed-static] */
    ptr32_t vehicle_effects_render_manager; /* +0x2F0 [confirmed-static] */
    ptr32_t engine_slot_0x2F4; /* +0x2F4 [confirmed-static] */
    ptr32_t vehicle_sfx_skidmark_mgr; /* +0x2F8 [confirmed-static] */
    ptr32_t particle_system_manager; /* +0x2FC [confirmed-static] */
    ptr32_t particle_event_router; /* +0x300 [confirmed-static] */
    ptr32_t blastcloud_particle_mgr; /* +0x304 [confirmed-static] */
    ptr32_t vehicle_trail_manager; /* +0x308 [confirmed-static] */
    ptr32_t litter_manager; /* +0x30C [confirmed-static] */
    ptr32_t debris_manager; /* +0x310 [confirmed-static] */
    ptr32_t dynamic_light_pool_manager; /* +0x314 [confirmed-static] */
    uint8_t _pad_318[0x4];
    ptr32_t engine_slot_0x31C; /* +0x31C [confirmed-static] */
    ptr32_t vehicle_explosion_manager; /* +0x320 [confirmed-static] */
    ptr32_t terrain_marker_manager; /* +0x324 [confirmed-static] */
    ptr32_t vehicle_shadow_manager; /* +0x328 [confirmed-static] */
    uint8_t _pad_32C[0x4];
    ptr32_t overlay_render_layer; /* +0x330 [confirmed-static] */
    ptr32_t cityState; /* +0x334 [confirmed-runtime] */
    ptr32_t shift_render_owner_slot_0x338; /* +0x338 [confirmed-static] */
    ptr32_t shift_render_owner_slot_0x33C; /* +0x33C [confirmed-static] */
    uint8_t _pad_340[0x4];
    ptr32_t shift_render_owner_slot_0x344; /* +0x344 [confirmed-static] */
    ptr32_t camera_system; /* +0x348 [confirmed-static] */
    ptr32_t camera_controller; /* +0x34C [confirmed-static] */
    ptr32_t camera_scene_manager; /* +0x350 [confirmed-static] */
    ptr32_t transitions_manager; /* +0x354 [confirmed-static] */
    ptr32_t engine_slot_0x358; /* +0x358 [confirmed-static] */
    ptr32_t explosion_manager; /* +0x35C [confirmed-static] */
    ptr32_t engine_slot_0x360; /* +0x360 [confirmed-static] */
    ptr32_t engine_slot_0x364; /* +0x364 [confirmed-static] */
    ptr32_t loading_screen_manager; /* +0x368 [confirmed-static] */
    ptr32_t profileManager; /* +0x36C [confirmed-runtime] */
    ptr32_t platform_user_service; /* +0x370 [confirmed-static] */
    ptr32_t profile_task_manager; /* +0x374 [confirmed-static] */
    ptr32_t sfx_misc_chunk_service; /* +0x378 [confirmed-static] */
    ptr32_t engine_slot_0x37C; /* +0x37C [confirmed-static] */
    ptr32_t pause_dialog_prompt_manager; /* +0x380 [confirmed-static] */
    ptr32_t online_vehicle_small_img_spooler; /* +0x384 [confirmed-static] */
    ptr32_t online_vehicle_large_img_spooler; /* +0x388 [confirmed-static] */
    ptr32_t competitive_img_spooler; /* +0x38C [confirmed-static] */
    ptr32_t online_icon_spooler; /* +0x390 [confirmed-static] */
    ptr32_t engine_slot_0x394; /* +0x394 [confirmed-static] */
    ptr32_t engine_slot_0x398; /* +0x398 [confirmed-static] */
    ptr32_t engine_slot_0x39C; /* +0x39C [confirmed-static] */
    ptr32_t engine_slot_0x3A0; /* +0x3A0 [confirmed-static] */
    ptr32_t engine_slot_0x3A4; /* +0x3A4 [confirmed-static] */
    ptr32_t engine_slot_0x3A8; /* +0x3A8 [confirmed-static] */
    ptr32_t party_bus_manager; /* +0x3AC [confirmed-static] */
    ptr32_t split_screen_manager; /* +0x3B0 [confirmed-static] */
    ptr32_t game_world_coordinator; /* +0x3B4 [confirmed-static] */
    ptr32_t world_render_controller; /* +0x3B8 [confirmed-static] */
    ptr32_t city_glut_provider; /* +0x3BC [confirmed-static] */
    ptr32_t gadget_glut_provider; /* +0x3C0 [confirmed-static] */
    ptr32_t worm_provider; /* +0x3C4 [confirmed-static] */
    ptr32_t mood_manager; /* +0x3C8 [confirmed-static] */
    ptr32_t collision_system; /* +0x3CC [confirmed-static] */
    ptr32_t civilian_traffic_manager; /* +0x3D0 [confirmed-static] */
    ptr32_t lua_script_binding_manager; /* +0x3D4 [confirmed-static] */
    ptr32_t lua_reflection_manager; /* +0x3D8 [confirmed-static] */
    ptr32_t lua_spoolsystem_bindings; /* +0x3DC [confirmed-static] */
    ptr32_t engine_slot_0x3E0; /* +0x3E0 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x3E4; /* +0x3E4 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x3E8; /* +0x3E8 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x3EC; /* +0x3EC [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x3F0; /* +0x3F0 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x3F4; /* +0x3F4 [confirmed-static] */
    uint8_t _pad_3F8[0x4];
    ptr32_t lua_binding_module_slot_0x3FC; /* +0x3FC [confirmed-static] */
    ptr32_t traffic_spooler_lua_module; /* +0x400 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x404; /* +0x404 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x408; /* +0x408 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x40C; /* +0x40C [confirmed-static] */
    uint8_t _pad_410[0x4];
    ptr32_t lua_binding_module_slot_0x414; /* +0x414 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x418; /* +0x418 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x41C; /* +0x41C [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x420; /* +0x420 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x424; /* +0x424 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x428; /* +0x428 [confirmed-static] */
    uint8_t _pad_42C[0x8];
    ptr32_t lua_binding_module_slot_0x434; /* +0x434 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x438; /* +0x438 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x43C; /* +0x43C [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x440; /* +0x440 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x444; /* +0x444 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x448; /* +0x448 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x44C; /* +0x44C [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x450; /* +0x450 [confirmed-static] */
    uint8_t _pad_454[0x4];
    ptr32_t lua_binding_module_slot_0x458; /* +0x458 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x45C; /* +0x45C [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x460; /* +0x460 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x464; /* +0x464 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x468; /* +0x468 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x46C; /* +0x46C [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x470; /* +0x470 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x474; /* +0x474 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x478; /* +0x478 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x47C; /* +0x47C [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x480; /* +0x480 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x484; /* +0x484 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x488; /* +0x488 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x48C; /* +0x48C [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x490; /* +0x490 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x494; /* +0x494 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x498; /* +0x498 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x49C; /* +0x49C [confirmed-static] */
    uint8_t _pad_4A0[0x4];
    ptr32_t road_atlas_lua_binding_a; /* +0x4A4 [confirmed-static] */
    ptr32_t road_atlas_lua_binding_b; /* +0x4A8 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4AC; /* +0x4AC [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4B0; /* +0x4B0 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4B4; /* +0x4B4 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4B8; /* +0x4B8 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4BC; /* +0x4BC [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4C0; /* +0x4C0 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4C4; /* +0x4C4 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4C8; /* +0x4C8 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4CC; /* +0x4CC [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4D0; /* +0x4D0 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4D4; /* +0x4D4 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4D8; /* +0x4D8 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4DC; /* +0x4DC [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4E0; /* +0x4E0 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4E4; /* +0x4E4 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4E8; /* +0x4E8 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4EC; /* +0x4EC [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4F0; /* +0x4F0 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4F4; /* +0x4F4 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4F8; /* +0x4F8 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x4FC; /* +0x4FC [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x500; /* +0x500 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x504; /* +0x504 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x508; /* +0x508 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x50C; /* +0x50C [confirmed-static] */
    ptr32_t localisation_spooler_lua_bindings; /* +0x510 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x514; /* +0x514 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x518; /* +0x518 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x51C; /* +0x51C [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x520; /* +0x520 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x524; /* +0x524 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x528; /* +0x528 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x52C; /* +0x52C [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x530; /* +0x530 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x534; /* +0x534 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x538; /* +0x538 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x53C; /* +0x53C [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x540; /* +0x540 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x544; /* +0x544 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x548; /* +0x548 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x54C; /* +0x54C [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x550; /* +0x550 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x554; /* +0x554 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x558; /* +0x558 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x55C; /* +0x55C [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x560; /* +0x560 [confirmed-static] */
    ptr32_t lua_binding_module_slot_0x564; /* +0x564 [confirmed-static] */
    ptr32_t localPlayerMgr; /* +0x568 [confirmed-runtime] */
    ptr32_t vehicle_manager_core_reflection; /* +0x56C [confirmed-static] */
    ptr32_t preview_vehicle_manager_reflection; /* +0x570 [confirmed-static] */
    ptr32_t progression_system_reflection; /* +0x574 [confirmed-static] */
    ptr32_t gameStatus; /* +0x578 [confirmed-runtime] */
    ptr32_t netz_session_manager; /* +0x57C [confirmed-static] */
    ptr32_t quazal_session_browser; /* +0x580 [confirmed-static] */
    ptr32_t network_clock; /* +0x584 [confirmed-static] */
    ptr32_t netz_network_controller; /* +0x588 [confirmed-static] */
    ptr32_t quazal_network_service_slot_0x58C; /* +0x58C [confirmed-static] */
    ptr32_t quazal_network_service_slot_0x590; /* +0x590 [confirmed-static] */
    uint8_t _pad_594[0x4];
    ptr32_t net_messenger; /* +0x598 [confirmed-static] */
    ptr32_t quazal_call_context_mgr; /* +0x59C [confirmed-static] */
    uint8_t _pad_5A0[0x4];
    ptr32_t network_voice_chat; /* +0x5A4 [confirmed-static] */
    ptr32_t matchmaking_search_attempt_manager; /* +0x5A8 [hypothesis] */
    ptr32_t voice_chat_service; /* +0x5AC [confirmed-static] */
    ptr32_t engine_slot_0x5B0; /* +0x5B0 [confirmed-static] */
    ptr32_t online_account_service; /* +0x5B4 [confirmed-static] */
    ptr32_t online_friends_service; /* +0x5B8 [confirmed-static] */
    ptr32_t matchmaking_search_mgr; /* +0x5BC [confirmed-static] */
    ptr32_t presence_service; /* +0x5C0 [confirmed-static] */
    ptr32_t statistics_service; /* +0x5C4 [confirmed-static] */
    ptr32_t driver_unlock_service; /* +0x5C8 [confirmed-static] */
    ptr32_t party_session_service; /* +0x5CC [confirmed-static] */
    ptr32_t session_member_op_manager; /* +0x5D0 [confirmed-static] */
    ptr32_t online_locale_service; /* +0x5D4 [confirmed-static] */
    ptr32_t uplay_win_services; /* +0x5D8 [confirmed-static] */
    ptr32_t uplay_manager; /* +0x5DC [confirmed-static] */
    ptr32_t social_networks_manager; /* +0x5E0 [confirmed-static] */
    ptr32_t online_news_service; /* +0x5E4 [confirmed-static] */
    ptr32_t unique_keys_manager; /* +0x5E8 [confirmed-static] */
    ptr32_t engine_slot_0x5EC; /* +0x5EC [confirmed-static] */
    ptr32_t peer_connection_watchdog; /* +0x5F0 [confirmed-static] */
    ptr32_t peer_ping_receiver; /* +0x5F4 [confirmed-static] */
    ptr32_t achievements_manager; /* +0x5F8 [confirmed-static] */
    ptr32_t engine_slot_0x5FC; /* +0x5FC [confirmed-static] */
    ptr32_t replay_cloud_uploader; /* +0x600 [confirmed-static] */
    ptr32_t online_game_config; /* +0x604 [confirmed-static] */
    ptr32_t unique_session_id; /* +0x608 [confirmed-static] */
    ptr32_t online_sandbox_config; /* +0x60C [confirmed-static] */
    ptr32_t social_media_ui; /* +0x610 [confirmed-static] */
    ptr32_t challenge_stat_sync; /* +0x614 [confirmed-static] */
    ptr32_t engine_slot_0x618; /* +0x618 [confirmed-static] */
    ptr32_t online_store_manager; /* +0x61C [confirmed-static] */
    ptr32_t online_pass_manager; /* +0x620 [confirmed-static] */
    ptr32_t online_pass_flow_controller; /* +0x624 [confirmed-static] */
    ptr32_t online_friends_ui; /* +0x628 [confirmed-static] */
    ptr32_t engine_slot_0x62C; /* +0x62C [confirmed-static] */
    ptr32_t online_session_base_manager; /* +0x630 [confirmed-static] */
    ptr32_t game_tracking_manager; /* +0x634 [confirmed-static] */
    ptr32_t statistics_manager; /* +0x638 [confirmed-static] */
    ptr32_t leaderboard_row_list; /* +0x63C [confirmed-static] */
    ptr32_t engine_slot_0x640; /* +0x640 [confirmed-static] */
    ptr32_t player_game_play_manager_0x644; /* +0x644 [confirmed-static] */
    ptr32_t online_access_manager; /* +0x648 [confirmed-static] */
    ptr32_t online_error_manager; /* +0x64C [confirmed-static] */
    ptr32_t engine_slot_0x650; /* +0x650 [confirmed-static] */
    ptr32_t scripted_buffer_pool; /* +0x654 [confirmed-static] */
    ptr32_t snv_manager; /* +0x658 [confirmed-static] */
    ptr32_t sno_manager; /* +0x65C [confirmed-static] */
    ptr32_t player_vehicle_registry; /* +0x660 [confirmed-static] */
    ptr32_t network_event_mgr; /* +0x664 [confirmed-static] */
    uint8_t _pad_668[0x4];
    ptr32_t net_vehicle_history_mgr; /* +0x66C [confirmed-static] */
    ptr32_t game_mode_manager; /* +0x670 [confirmed-static] */
    ptr32_t traffic_promotion_arbiter; /* +0x674 [confirmed-static] */
    ptr32_t zapController; /* +0x678 [confirmed-runtime] */
    ptr32_t zap_autopilot; /* +0x67C [confirmed-static] */
    ptr32_t zap_aipresence; /* +0x680 [confirmed-static] */
    ptr32_t playerVehicleMgr; /* +0x684 [confirmed-runtime] */
    ptr32_t playerController; /* +0x688 [confirmed-runtime] */
    ptr32_t city_lock_manager; /* +0x68C [confirmed-static] */
    ptr32_t self_right_vehicle_list; /* +0x690 [confirmed-static] */
    ptr32_t damage_faker_vehicle_list; /* +0x694 [confirmed-static] */
    ptr32_t zap_shield_zone_manager; /* +0x698 [confirmed-static] */
    ptr32_t pause_menu_input_controller; /* +0x69C [confirmed-static] */
    uint8_t _pad_6A0[0x4];
    ptr32_t route_arrows_manager; /* +0x6A4 [confirmed-static] */
    ptr32_t race_manager; /* +0x6A8 [confirmed-static] */
    ptr32_t online_race_manager; /* +0x6AC [confirmed-static] */
    ptr32_t checkpoint_tracker; /* +0x6B0 [confirmed-static] */
    ptr32_t gameplay_tracking_manager; /* +0x6B4 [confirmed-static] */
    ptr32_t gameplay_tracking_manager_0x6B8; /* +0x6B8 [confirmed-static] */
    ptr32_t radius_callback_manager; /* +0x6BC [confirmed-static] */
    ptr32_t ghost_car_manager; /* +0x6C0 [confirmed-static] */
    ptr32_t follow_vehicle_controller; /* +0x6C4 [confirmed-static] */
    ptr32_t heli_cam_manager; /* +0x6C8 [confirmed-static] */
    ptr32_t vehicle_launcher; /* +0x6CC [confirmed-static] */
    ptr32_t vehicle_possessor; /* +0x6D0 [confirmed-static] */
    ptr32_t network_traffic_nomansland_manager; /* +0x6D4 [confirmed-static] */
    ptr32_t interestingVehicleManager; /* +0x6D8 [confirmed-runtime] */
    ptr32_t traffic_events_manager; /* +0x6DC [confirmed-static] */
    ptr32_t assist_manager; /* +0x6E0 [confirmed-static] */
    ptr32_t engine_slot_0x6E4; /* +0x6E4 [confirmed-static] */
    ptr32_t abandoned_vehicles_manager; /* +0x6E8 [confirmed-static] */
    ptr32_t player_analysis_manager; /* +0x6EC [confirmed-static] */
    ptr32_t garages_manager; /* +0x6F0 [confirmed-static] */
    ptr32_t engine_slot_0x6F4; /* +0x6F4 [confirmed-static] */
    ptr32_t road_spawn_search_manager; /* +0x6F8 [confirmed-static] */
    ptr32_t engine_slot_0x6FC; /* +0x6FC [confirmed-static] */
    ptr32_t getaway_manager; /* +0x700 [confirmed-static] */
    ptr32_t chase_manager; /* +0x704 [confirmed-static] */
    ptr32_t patrolling_vehicle_spawner; /* +0x708 [confirmed-static] */
    ptr32_t patrolling_vehicle_tracker; /* +0x70C [confirmed-static] */
    ptr32_t suspicious_vehicle_manager; /* +0x710 [confirmed-static] */
    ptr32_t felony_vehicle_spawn_manager; /* +0x714 [confirmed-static] */
    ptr32_t gamer_tag_manager; /* +0x718 [confirmed-static] */
    ptr32_t frontend_overlay_manager; /* +0x71C [confirmed-static] */
    ptr32_t challenge_leaderboard_controller; /* +0x720 [confirmed-static] */
    ptr32_t font_manager; /* +0x724 [confirmed-static] */
    ptr32_t oneShotSoundManager; /* +0x728 [confirmed-static] */
    ptr32_t speech_manager; /* +0x72C [confirmed-static] */
    ptr32_t commentary_manager; /* +0x730 [confirmed-static] */
    ptr32_t voice_audio_stream; /* +0x734 [confirmed-static] */
    ptr32_t network_controller; /* +0x738 [confirmed-static] */
    ptr32_t playerGamePlayManager; /* +0x73C [confirmed-static] */
    ptr32_t player_core_stats_manager; /* +0x740 [confirmed-static] */
    uint32_t localPlayerCount; /* +0x744 [confirmed-runtime] */
    ptr32_t movie_player; /* +0x748 [confirmed-static] */
    ptr32_t pip_manager; /* +0x74C [confirmed-static] */
    uint8_t _pad_750[0x4];
    ptr32_t cutscene_director; /* +0x754 [confirmed-static] */
    ptr32_t trafficManager; /* +0x758 [confirmed-runtime] */
    ptr32_t advt_provider; /* +0x75C [confirmed-static] */
    ptr32_t minimap_manager; /* +0x760 [confirmed-static] */
    ptr32_t minimap_marker_manager; /* +0x764 [confirmed-static] */
    ptr32_t world_marker_renderer; /* +0x768 [confirmed-static] */
    ptr32_t scoreprompt_manager; /* +0x76C [confirmed-static] */
    ptr32_t onlineNameplateManager; /* +0x770 [confirmed-static] */
    ptr32_t credits_manager; /* +0x774 [confirmed-static] */
    ptr32_t vehicle_spec_manager; /* +0x778 [confirmed-runtime] */
    ptr32_t scene_model_provider_slot_0x77C; /* +0x77C [confirmed-static] */
    ptr32_t vedit_manager; /* +0x780 [confirmed-static] */
    ptr32_t scene_model_provider_slot_0x784; /* +0x784 [confirmed-static] */
    ptr32_t vehicle_shader_override_mask_mgr; /* +0x788 [confirmed-static] */
    ptr32_t vehicle_manager; /* +0x78C [confirmed-static] */
    ptr32_t engine_slot_0x790; /* +0x790 [confirmed-static] */
    ptr32_t game_vehicle_manager; /* +0x794 [confirmed-static] */
    ptr32_t vehicle_actor_pool_mgr; /* +0x798 [confirmed-static] */
    ptr32_t vehicle_control_proxy_pool_mgr; /* +0x79C [confirmed-static] */
    ptr32_t vehicle_trajectory_pool_mgr; /* +0x7A0 [confirmed-static] */
    ptr32_t vehicle_component_mgr; /* +0x7A4 [confirmed-static] */
    ptr32_t lane_track_data_service; /* +0x7A8 [confirmed-static] */
    ptr32_t vehicle_carrier_callback_mgr; /* +0x7AC [confirmed-static] */
    ptr32_t vehicleCollisionConfigMgr; /* +0x7B0 [confirmed-static] */
    ptr32_t traffic_avoidance_mgr; /* +0x7B4 [confirmed-static] */
    ptr32_t trailer_path_pool_mgr; /* +0x7B8 [confirmed-static] */
    ptr32_t alley_chaser_manager; /* +0x7BC [confirmed-static] */
    ptr32_t shift_secondary_frame_slot_0x7C0; /* +0x7C0 [confirmed-static] */
    ptr32_t snv_physics_sync_component_mgr; /* +0x7C4 [confirmed-static] */
    ptr32_t snv_event_sync_component_mgr; /* +0x7C8 [confirmed-static] */
    ptr32_t engine_slot_0x7CC; /* +0x7CC [confirmed-static] */
    uint8_t _pad_7D0[0x8];
    ptr32_t billboard_manager; /* +0x7D8 [confirmed-static] */
    ptr32_t outdoor_audio_manager; /* +0x7DC [confirmed-static] */
    uint8_t _pad_7E0[0x20];
} dsf_Engine;

DSF_STATIC_ASSERT(sizeof(dsf_Engine) == 0x800, "dsf_Engine must be at least 0x800 bytes");
DSF_STATIC_ASSERT(offsetof(dsf_Engine, vehicle_spec_manager) == 0x778, "Positive control: Engine+0x778");

#endif /* DSF_RE_ENGINE_H */
