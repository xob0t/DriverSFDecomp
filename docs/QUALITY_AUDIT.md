## Audit results

180 TUs, 769 files, 151,554 lines, 6,637 annotations, 6,637 progress records.
1012/1012 SIZE boundaries verified (snapshot + AOT). 179/179 marked TUs documented, 3,455 physical markers (5,836 counted across TUs).
31 pointer candidates, 22 review rows, 26 layout, 5 debt, 0 unreviewed, 0 hardcoded addresses, 0 hygiene warnings, 0 errors.

### Physical occurrences

| Marker | Count |
|---|---:|
| assume | 4 |
| dead | 0 |
| dtor | 338 |
| float_control | 2 |
| forceinline | 781 |
| helper | 72 |
| intrinsic | 32 |
| ipa | 189 |
| noinline | 546 |
| optimize | 16 |
| read | 3 |
| rw | 68 |
| size | 1012 |
| stl | 44 |
| trap | 9 |
| union | 56 |
| variadic_ctor | 3 |
| volatile | 275 |
| write | 5 |

### Translation units

Counts include reachable project headers once per TU. Shared headers appear in multiple rows. Density counts all markers including SIZE per 100 annotated functions. Pointer counts include reviewed layout operations. A dash means no registry row is required.

| TU under `decomp/src` | Functions | Pointers | SIZE | Markers | Per 100 | REMATCH |
|---|---:|---:|---:|---:|---:|---|
| `ai/ai_path_manager_stuck.cpp` | 48 | 0 | 2 | 53 | 110.4 | yes |
| `ai/ai_small_leaves.cpp` | 96 | 3 | 15 | 64 | 66.7 | yes |
| `ai/ai_vehicle_pathfinder.cpp` | 88 | 0 | 2 | 47 | 53.4 | yes |
| `ai/ai_vehicle_traffic_leaves.cpp` | 11 | 0 | 6 | 37 | 336.4 | yes |
| `audio/audio_manager.cpp` | 49 | 2 | 1 | 11 | 22.4 | yes |
| `audio/audio_small_leaves.cpp` | 170 | 0 | 115 | 122 | 71.8 | yes |
| `audio/audio_subsystems.cpp` | 53 | 0 | 4 | 23 | 43.4 | yes |
| `audio/commentary_event_accessors.cpp` | 15 | 0 | 10 | 44 | 293.3 | yes |
| `audio/commentary_liab_leaves.cpp` | 7 | 0 | 0 | 32 | 457.1 | yes |
| `audio/commentary_manager_core.cpp` | 50 | 0 | 11 | 53 | 106.0 | yes |
| `audio/dialogs_leaderboard_oneshot.cpp` | 45 | 0 | 5 | 20 | 44.4 | yes |
| `audio/particle_sound_median.cpp` | 1 | 3 | 0 | 18 | 1800.0 | yes |
| `audio/sim120hz_audio_bridge.cpp` | 47 | 0 | 2 | 38 | 80.9 | yes |
| `audio/speech_particle_commentary.cpp` | 48 | 3 | 3 | 25 | 52.1 | yes |
| `camera/camera.cpp` | 87 | 0 | 17 | 61 | 70.1 | yes |
| `camera/camera_controller_scene.cpp` | 45 | 0 | 4 | 26 | 57.8 | yes |
| `camera/camera_scene_cross_tu.cpp` | 2 | 0 | 0 | 19 | 950.0 | yes |
| `camera/camera_system.cpp` | 23 | 0 | 0 | 29 | 126.1 | yes |
| `citylock/citylock_active_barrier.cpp` | 2 | 1 | 0 | 22 | 1100.0 | yes |
| `citylock/citylock_barrier_builder.cpp` | 1 | 1 | 0 | 22 | 2200.0 | yes |
| `citylock/citylock_barriers.cpp` | 71 | 1 | 4 | 31 | 43.7 | yes |
| `citylock/route_arrow_array.cpp` | 2 | 0 | 0 | 15 | 750.0 | yes |
| `citylock/route_arrows_tracking.cpp` | 56 | 0 | 6 | 27 | 48.2 | yes |
| `cockpit/cockpit_occupant.cpp` | 63 | 1 | 17 | 50 | 79.4 | yes |
| `cockpit/pedestrian_accessories.cpp` | 15 | 0 | 1 | 25 | 166.7 | yes |
| `common/chunk_rng_str_leaves.cpp` | 18 | 0 | 1 | 11 | 61.1 | yes |
| `common/chunk_str_math_leaves.cpp` | 34 | 0 | 4 | 22 | 64.7 | yes |
| `common/core_flow_cutscene_leaves.cpp` | 43 | 0 | 8 | 22 | 51.2 | yes |
| `common/core_math_1hop.cpp` | 4 | 0 | 1 | 16 | 400.0 | yes |
| `common/core_math_band_leaves.cpp` | 36 | 0 | 0 | 8 | 22.2 | yes |
| `common/core_math_leaves.cpp` | 20 | 0 | 0 | 61 | 305.0 | yes |
| `common/core_utils_leaves.cpp` | 48 | 0 | 6 | 30 | 62.5 | yes |
| `common/input_factory_leaves.cpp` | 22 | 1 | 0 | 41 | 186.4 | yes |
| `common/lua_cb_race_infra_leaves.cpp` | 34 | 0 | 3 | 24 | 70.6 | yes |
| `common/mat4_identity_leaf.cpp` | 1 | 0 | 0 | 2 | 200.0 | yes |
| `common/misc_high_fanin_leaves.cpp` | 27 | 0 | 3 | 17 | 63.0 | yes |
| `common/non_icf_stubs_leaves.cpp` | 15 | 0 | 1 | 41 | 273.3 | yes |
| `common/vcall_two_hop_leaves.cpp` | 14 | 0 | 1 | 5 | 35.7 | yes |
| `common/zlib_core_leaves.cpp` | 19 | 0 | 1 | 21 | 110.5 | yes |
| `core/calibration_core.cpp` | 11 | 0 | 0 | 14 | 127.3 | yes |
| `core/core_input_scheduler_leaves.cpp` | 61 | 0 | 14 | 36 | 59.0 | yes |
| `core/engine_service_trivial_dtors.cpp` | 13 | 0 | 0 | 52 | 400.0 | yes |
| `core/file_layer_io.cpp` | 13 | 0 | 0 | 28 | 215.4 | yes |
| `core/gear_core.cpp` | 71 | 2 | 6 | 87 | 122.5 | yes |
| `core/vehicle_shadow_engine_slots.cpp` | 74 | 0 | 14 | 67 | 90.5 | yes |
| `cutscene/cutscene_director_audio.cpp` | 46 | 3 | 5 | 66 | 143.5 | yes |
| `cutscene/cutscene_track_core.cpp` | 58 | 1 | 2 | 35 | 60.3 | yes |
| `cutscene/cutscene_track_types.cpp` | 61 | 1 | 11 | 58 | 95.1 | yes |
| `fx/dynamic_light_pool.cpp` | 42 | 0 | 2 | 25 | 59.5 | yes |
| `fx/particle_explosions.cpp` | 180 | 3 | 128 | 172 | 95.6 | yes |
| `fx/shift_input_particle_leaves.cpp` | 10 | 3 | 2 | 13 | 130.0 | yes |
| `lua/lua_host.cpp` | 47 | 0 | 0 | 27 | 57.4 | yes |
| `lua/lua_markers_props.cpp` | 48 | 0 | 4 | 47 | 97.9 | yes |
| `lua/lua_modules_felony_shop.cpp` | 48 | 0 | 0 | 24 | 50.0 | yes |
| `lua/lua_race_atlas_modules.cpp` | 59 | 0 | 0 | 18 | 30.5 | yes |
| `lua/lua_spawn_routes_modules.cpp` | 48 | 0 | 0 | 39 | 81.2 | yes |
| `lua/lua_spool_props_modules.cpp` | 47 | 0 | 0 | 46 | 97.9 | yes |
| `minimap/minimap_citylock_zap_small_leaves.cpp` | 19 | 0 | 0 | 5 | 26.3 | yes |
| `minimap/minimap_marker_manager.cpp` | 100 | 0 | 12 | 29 | 29.0 | yes |
| `minimap/minimap_mspace.cpp` | 81 | 0 | 36 | 62 | 76.5 | yes |
| `minimap/pip_civilian_traffic.cpp` | 51 | 0 | 5 | 50 | 98.0 | yes |
| `minimap/traffic_lane_movie.cpp` | 67 | 0 | 9 | 46 | 68.7 | yes |
| `minimap/traffic_lane_reset.cpp` | 59 | 0 | 28 | 56 | 94.9 | yes |
| `minimap/traffic_road_selector.cpp` | 53 | 0 | 8 | 55 | 103.8 | yes |
| `network/async_net_ui_replay_1hop.cpp` | 6 | 0 | 0 | 3 | 50.0 | yes |
| `network/mood_loading_online_error.cpp` | 49 | 1 | 6 | 65 | 132.7 | yes |
| `network/network_event_sno.cpp` | 59 | 0 | 3 | 45 | 76.3 | yes |
| `network/network_small_leaves.cpp` | 66 | 0 | 2 | 6 | 9.1 | yes |
| `network/online_session_base.cpp` | 63 | 0 | 1 | 36 | 57.1 | yes |
| `network/orbit_string_online_access.cpp` | 49 | 2 | 13 | 78 | 159.2 | yes |
| `network/party_bus_manager.cpp` | 35 | 0 | 5 | 8 | 22.9 | yes |
| `network/sno_snv_managers.cpp` | 50 | 0 | 2 | 35 | 70.0 | yes |
| `network/snv_mgr_leaves.cpp` | 13 | 0 | 2 | 17 | 130.8 | yes |
| `network/snv_vehicle.cpp` | 1 | 0 | 0 | 28 | 2800.0 | yes |
| `network/traffic_event_ids.cpp` | 3 | 0 | 0 | 33 | 1100.0 | yes |
| `profile/input_control_sets.cpp` | 39 | 0 | 14 | 19 | 48.7 | yes |
| `profile/profile_device_task.cpp` | 1 | 0 | 0 | 2 | 200.0 | yes |
| `profile/profile_ext.cpp` | 68 | 0 | 1 | 27 | 39.7 | yes |
| `profile/profile_manager.cpp` | 48 | 0 | 1 | 5 | 10.4 | yes |
| `profile/profile_task_leaves.cpp` | 6 | 0 | 0 | 16 | 266.7 | yes |
| `render/d3d9_primitive_type.cpp` | 1 | 0 | 1 | 16 | 1600.0 | yes |
| `render/d3d9_profiler.cpp` | 4 | 0 | 1 | 4 | 100.0 | yes |
| `render/d3d9_recycle_pool_ops.cpp` | 20 | 0 | 2 | 50 | 250.0 | yes |
| `render/d3d9_state_and_display_modes.cpp` | 17 | 0 | 0 | 41 | 241.2 | yes |
| `render/d3d9_texture_and_vertex_decl.cpp` | 7 | 0 | 0 | 6 | 85.7 | yes |
| `render/graphics_manager_core.cpp` | 75 | 0 | 9 | 44 | 58.7 | yes |
| `render/graphics_resource_mgr.cpp` | 49 | 1 | 5 | 87 | 177.6 | yes |
| `render/render_d3d_leaves.cpp` | 20 | 0 | 2 | 6 | 30.0 | yes |
| `render/render_small_leaves.cpp` | 70 | 0 | 10 | 22 | 31.4 | yes |
| `render/renderer_math_params.cpp` | 64 | 1 | 2 | 32 | 50.0 | yes |
| `render/scene_render_view.cpp` | 44 | 1 | 0 | 21 | 47.7 | yes |
| `replay/film_director_ui.cpp` | 42 | 0 | 1 | 18 | 42.9 | yes |
| `replay/replay_core.cpp` | 5 | 0 | 0 | 3 | 60.0 | yes |
| `replay/replay_director_leaves.cpp` | 19 | 0 | 2 | 7 | 36.8 | yes |
| `replay/replay_game_state.cpp` | 64 | 0 | 3 | 27 | 42.2 | yes |
| `replay/replay_gameplay_leaves.cpp` | 40 | 0 | 5 | 22 | 55.0 | yes |
| `replay/replay_spooler_snap.cpp` | 35 | 0 | 0 | 9 | 25.7 | yes |
| `replay/replay_stream.cpp` | 28 | 2 | 1 | 5 | 17.9 | yes |
| `replay/replay_system.cpp` | 21 | 0 | 0 | 7 | 33.3 | yes |
| `replay/replay_system_leaves.cpp` | 6 | 0 | 1 | 8 | 133.3 | yes |
| `replay/replay_ui_player_leaves.cpp` | 7 | 0 | 3 | 7 | 100.0 | yes |
| `replay/replay_vehicle.cpp` | 24 | 0 | 1 | 8 | 33.3 | yes |
| `replay/replay_vehicle_leaves.cpp` | 6 | 0 | 0 | 7 | 116.7 | yes |
| `scoring/flow_states_scoring.cpp` | 113 | 0 | 12 | 62 | 54.9 | yes |
| `scoring/flow_states_tail.cpp` | 55 | 0 | 4 | 73 | 132.7 | yes |
| `scoring/player_gameplay.cpp` | 49 | 1 | 3 | 18 | 36.7 | yes |
| `scoring/scoring_profile_replay_small_leaves.cpp` | 2 | 0 | 0 | 13 | 650.0 | yes |
| `ui/frontend_singleplayer_hud.cpp` | 56 | 0 | 6 | 28 | 50.0 | yes |
| `ui/garage_frontend.cpp` | 98 | 0 | 43 | 83 | 84.7 | yes |
| `ui/menu_controller_ops.cpp` | 52 | 0 | 5 | 37 | 71.2 | yes |
| `ui/mmdk_math.cpp` | 42 | 0 | 0 | 26 | 61.9 | yes |
| `ui/mmdk_menu_controller.cpp` | 64 | 0 | 17 | 40 | 62.5 | yes |
| `ui/mmdk_ui_helpers.cpp` | 50 | 0 | 12 | 15 | 30.0 | yes |
| `ui/multiplayer_online_hud.cpp` | 54 | 0 | 1 | 40 | 74.1 | yes |
| `ui/singleplayer_hud_online.cpp` | 48 | 0 | 2 | 71 | 147.9 | yes |
| `ui/ui_font_dialog.cpp` | 56 | 0 | 1 | 36 | 64.3 | yes |
| `ui/ui_hud_leaves.cpp` | 20 | 0 | 1 | 7 | 35.0 | yes |
| `ui/ui_hud_leaves_w8b.cpp` | 7 | 0 | 0 | 1 | 14.3 | yes |
| `ui/ui_screens_leaves.cpp` | 20 | 0 | 3 | 14 | 70.0 | yes |
| `ui/ui_text_and_atlas.cpp` | 19 | 0 | 0 | 18 | 94.7 | yes |
| `vehicle/dynamic_vehicle_actor_leaves_p2.cpp` | 25 | 0 | 1 | 14 | 56.0 | yes |
| `vehicle/felony_events_lists.cpp` | 60 | 0 | 28 | 44 | 73.3 | yes |
| `vehicle/felony_vehicle_core.cpp` | 7 | 0 | 0 | 17 | 242.9 | yes |
| `vehicle/game_vehicle_core.cpp` | 63 | 0 | 0 | 18 | 28.6 | yes |
| `vehicle/game_vehicle_ext.cpp` | 73 | 0 | 6 | 35 | 47.9 | yes |
| `vehicle/game_vehicle_kinematics.cpp` | 81 | 0 | 18 | 49 | 60.5 | yes |
| `vehicle/game_vehicle_leaves.cpp` | 11 | 0 | 0 | 0 | 0.0 | - |
| `vehicle/game_vehicle_leaves_p2.cpp` | 41 | 0 | 0 | 7 | 17.1 | yes |
| `vehicle/lane_track_trajectory.cpp` | 44 | 0 | 2 | 32 | 72.7 | yes |
| `vehicle/lane_track_trajectory_entries.cpp` | 2 | 0 | 0 | 29 | 1450.0 | yes |
| `vehicle/player_analysis_felony.cpp` | 55 | 0 | 8 | 40 | 72.7 | yes |
| `vehicle/traffic_spooler_leaves.cpp` | 25 | 0 | 4 | 8 | 32.0 | yes |
| `vehicle/vehicle_1hop.cpp` | 18 | 0 | 3 | 20 | 111.1 | yes |
| `vehicle/vehicle_actors_leaves.cpp` | 27 | 0 | 1 | 23 | 85.2 | yes |
| `vehicle/vehicle_containers_leaves.cpp` | 26 | 0 | 7 | 18 | 69.2 | yes |
| `vehicle/vehicle_manager_batch3.cpp` | 21 | 0 | 0 | 12 | 57.1 | yes |
| `vehicle/vehicle_manager_leaves.cpp` | 23 | 0 | 1 | 28 | 121.7 | yes |
| `vehicle/vehicle_pool_route_leaves.cpp` | 11 | 0 | 1 | 11 | 100.0 | yes |
| `vehicle/vehicle_sim_anchor_getters.cpp` | 3 | 0 | 0 | 106 | 3533.3 | yes |
| `vehicle/vehicle_sim_arbiter.cpp` | 43 | 0 | 8 | 198 | 460.5 | yes |
| `vehicle/vehicle_small_leaves.cpp` | 118 | 0 | 27 | 67 | 56.8 | yes |
| `vehicle/vehicle_spatial_grid_leaves.cpp` | 35 | 0 | 6 | 17 | 48.6 | yes |
| `vehicle/vehicle_spec_vsct.cpp` | 53 | 0 | 9 | 31 | 58.5 | yes |
| `vehicle/vehicle_swap_leaves.cpp` | 20 | 0 | 3 | 16 | 80.0 | yes |
| `world/assist_manager_ctor.cpp` | 1 | 0 | 0 | 35 | 3500.0 | yes |
| `world/atrd_record.cpp` | 1 | 0 | 0 | 43 | 4300.0 | yes |
| `world/chunk_providers_async.cpp` | 49 | 0 | 4 | 58 | 118.4 | yes |
| `world/chunk_providers_audio.cpp` | 43 | 4 | 1 | 42 | 97.7 | yes |
| `world/chunk_providers_prop_bill.cpp` | 45 | 0 | 2 | 81 | 180.0 | yes |
| `world/chunk_spool_pool.cpp` | 22 | 3 | 0 | 18 | 81.8 | yes |
| `world/hinf_prop_system.cpp` | 48 | 1 | 3 | 41 | 85.4 | yes |
| `world/orphanage_assist.cpp` | 47 | 0 | 7 | 45 | 95.7 | yes |
| `world/runtime_prop_fragments.cpp` | 50 | 1 | 2 | 73 | 146.0 | yes |
| `world/skydome_animated_prop.cpp` | 46 | 0 | 3 | 57 | 123.9 | yes |
| `world/speech_chunk_data.cpp` | 2 | 2 | 0 | 36 | 1800.0 | yes |
| `world/spool_package_capacity.cpp` | 15 | 0 | 0 | 25 | 166.7 | yes |
| `world/world_cutscene_fx_1hop.cpp` | 5 | 0 | 0 | 6 | 120.0 | yes |
| `world/world_small_leaves.cpp` | 57 | 0 | 11 | 49 | 86.0 | yes |
| `world/world_streaming.cpp` | 95 | 0 | 44 | 110 | 115.8 | yes |
| `zap/ability_leaves.cpp` | 10 | 0 | 0 | 4 | 40.0 | yes |
| `zap/citylock_autopilot.cpp` | 39 | 0 | 14 | 25 | 64.1 | yes |
| `zap/ghost_car_leaves.cpp` | 5 | 0 | 0 | 10 | 200.0 | yes |
| `zap/player_vehicle_mgr_leaves.cpp` | 8 | 0 | 0 | 2 | 25.0 | yes |
| `zap/player_zap_controller.cpp` | 41 | 0 | 11 | 35 | 85.4 | yes |
| `zap/zap_attack_shield.cpp` | 23 | 0 | 0 | 18 | 78.3 | yes |
| `zap/zap_camera_ctrls.cpp` | 26 | 0 | 3 | 19 | 73.1 | yes |
| `zap/zap_controller_band_leaves.cpp` | 25 | 0 | 0 | 22 | 88.0 | yes |
| `zap/zap_core.cpp` | 12 | 0 | 0 | 20 | 166.7 | yes |
| `zap/zap_core_extended.cpp` | 37 | 0 | 4 | 52 | 140.5 | yes |
| `zap/zap_events_tasks.cpp` | 25 | 0 | 0 | 29 | 116.0 | yes |
| `zap/zap_facade_leaves.cpp` | 10 | 0 | 0 | 7 | 70.0 | yes |
| `zap/zap_gameplay_1hop.cpp` | 10 | 0 | 2 | 15 | 150.0 | yes |
| `zap/zap_input_controller.cpp` | 27 | 0 | 2 | 9 | 33.3 | yes |
| `zap/zap_lists_settings.cpp` | 19 | 0 | 2 | 18 | 94.7 | yes |
| `zap/zap_math_settings_leaves.cpp` | 4 | 0 | 0 | 2 | 50.0 | yes |
| `zap/zap_selector_spawn.cpp` | 24 | 0 | 10 | 27 | 112.5 | yes |
| `zap/zap_state.cpp` | 11 | 0 | 2 | 19 | 172.7 | yes |
| `zap/zap_transition_enter_l0.cpp` | 25 | 0 | 0 | 47 | 188.0 | yes |
| `zap/zap_transition_tasks_l5.cpp` | 4 | 0 | 0 | 26 | 650.0 | yes |
| `zap/zap_visual_controller.cpp` | 15 | 0 | 3 | 17 | 113.3 | yes |

### Pointer review

| File and line | Classification | Reason |
|---|---|---|
| `decomp/include/citylock/CityLockBarriers.h:75` | layout | CityLockRoadMask::GetBits adds the checked header m_bitsOffset byte offset (+0x04) to the mask base pointer to reach the trailing road-permission bitset words. |
| `decomp/include/common/ObjectPool.h:25` | layout | ObjectPoolSlot::Contains adds m_capacity * m_elemSize bytes to the checked pool base m_buffer to form the exclusive end boundary of the contiguous pool allocation. |
| `decomp/include/cutscene/CutsceneDirectorAudio.h:378` | debt | GetKeyPayload uses the runtime byte stride and duplicates the +8 offset of CutsceneKeyframeEntry::m_values. The nominal 12-byte entry only fits one component. |
| `decomp/include/cutscene/CutsceneKeyframeStream.h:26` | debt | GetKeyPayload uses the runtime byte stride and duplicates the +8 offset of CutsceneKeyframeEntry::m_values. The nominal 12-byte entry only fits one component. |
| `decomp/include/fx/ParticleSystemDesc.h:175` | layout | Each destination starts from the complete 0x490-byte descriptor. The checked offsetof values 0x190, 0x1D0 and 0x190 plus the respective 0x40, 0x20 and 0x110 byte copies end exactly at the density, gravity and render boundaries (0x1D0, 0x1F0 and 0x2A0). |
| `decomp/include/fx/ParticleSystemDesc.h:180` | layout | Each destination starts from the complete 0x490-byte descriptor. The checked offsetof values 0x190, 0x1D0 and 0x190 plus the respective 0x40, 0x20 and 0x110 byte copies end exactly at the density, gravity and render boundaries (0x1D0, 0x1F0 and 0x2A0). |
| `decomp/include/fx/ParticleSystemDesc.h:185` | layout | Each destination starts from the complete 0x490-byte descriptor. The checked offsetof values 0x190, 0x1D0 and 0x190 plus the respective 0x40, 0x20 and 0x110 byte copies end exactly at the density, gravity and render boundaries (0x1D0, 0x1F0 and 0x2A0). |
| `decomp/include/network/OrbitStringOnlineAccess.h:47` | layout | Allocate advances one checked four-byte OrbitStringHeader. Header subtracts one from the character pointer after callers exclude the empty sentinel. |
| `decomp/include/network/OrbitStringOnlineAccess.h:54` | layout | Allocate advances one checked four-byte OrbitStringHeader. Header subtracts one from the character pointer after callers exclude the empty sentinel. |
| `decomp/include/world/ChunkProvidersAudio.h:240` | layout | GetTypeBegin and GetTypeEnd add offsets t and t+1 to the same ATRD chunk base. Both index reads need t <= 18. |
| `decomp/include/world/ChunkProvidersAudio.h:251` | layout | GetTypeBegin and GetTypeEnd add offsets t and t+1 to the same ATRD chunk base. Both index reads need t <= 18. |
| `decomp/include/world/HinfPropSystem.h:516` | layout | RuntimePropPoolList::PushBack advances the current head one intrusive node after placement construction when free_count is zero. |
| `decomp/src/audio/audio_manager.cpp:554` | layout | CAkFilePackageLUT::Setup advances headerData past AkFilePackageHeader, m_languageMapSize, and m_soundBanksLutSize after validating headerSize against the sum of all header and LUT section sizes. |
| `decomp/src/audio/audio_manager.cpp:556` | layout | CAkFilePackageLUT::Setup advances headerData past AkFilePackageHeader, m_languageMapSize, and m_soundBanksLutSize after validating headerSize against the sum of all header and LUT section sizes. |
| `decomp/src/cockpit/cockpit_occupant.cpp:339` | layout | GetEntryPtr adds a signed byte offset to the animation table base and returns null for zero. |
| `decomp/src/core/gear_core.cpp:23` | debt | Unannotated GearHashDevice_DtorInternal passes two raw words to Gear_OpaqueExternal. The x86 model implies a vptr at +0 and declares no storage at +4. |
| `decomp/src/core/gear_core.cpp:24` | debt | Unannotated GearHashDevice_DtorInternal passes two raw words to Gear_OpaqueExternal. The x86 model implies a vptr at +0 and declares no storage at +4. |
| `decomp/src/cutscene/cutscene_director_audio.cpp:197` | layout | Skip the preloaded file's 32-bit count word to reach the first offset. |
| `decomp/src/cutscene/cutscene_director_audio.cpp:334` | layout | Add the selected byte offset to the preloaded file base. The following offset supplies the exclusive end. |
| `decomp/src/network/mood_loading_online_error.cpp:737` | debt | GetCapacity at 0x004A3420 returns zero for the sentinel and otherwise duplicates the four-byte prefix read outside the typed header. |
| `decomp/src/render/graphics_resource_mgr.cpp:747` | layout | ResolveInPlaceAny receives an eight-byte texture UID. The second copy writes the four-byte sentinel at offsetof(ResolvedHandle, sentinel), immediately after the x86 pointer. |
| `decomp/src/render/renderer_math_params.cpp:356` | layout | Advance one checked 0x24-byte ShaderParamBlock and align the value array to 16 bytes in the frame arena. |
| `decomp/src/render/scene_render_view.cpp:205` | layout | PatchOffsets adds the head offset to the list base and saves the next link before overwriting the current record. |
| `decomp/src/replay/replay_stream.cpp:358` | layout | ServiceWrite advances the flush address by one completed 0x8000-byte block. The 0x40000 and 0x80000 byte rings start at the base and require at most one subtraction before pointer conversion. |
| `decomp/src/replay/replay_stream.cpp:359` | layout | ServiceWrite advances the flush address by one completed 0x8000-byte block. The 0x40000 and 0x80000 byte rings start at the base and require at most one subtraction before pointer conversion. |
| `decomp/src/scoring/player_gameplay.cpp:206` | layout | Pack copies bytes 1 through 3 of the local high word into payload bytes 4 through 6 on little-endian x86. |
| `decomp/src/world/chunk_providers_audio.cpp:159` | layout | FindRangeByUid adds each ASRD offset to its own entry. The exclusive end requires a readable successor. |
| `decomp/src/world/chunk_providers_audio.cpp:161` | layout | FindRangeByUid adds each ASRD offset to its own entry. The exclusive end requires a readable successor. |
| `decomp/src/world/chunk_spool_pool.cpp:72` | layout | ChunkReader::GetName advances m_payloadPtrs[entryIndex] by the checked entry m_size to reach the trailing name bytes, and ChunkReader::LoadMem advances buf by sizeof(ChunkFileHeader) and each entry m_offset within the validated chunk archive. |
| `decomp/src/world/chunk_spool_pool.cpp:164` | layout | ChunkReader::GetName advances m_payloadPtrs[entryIndex] by the checked entry m_size to reach the trailing name bytes, and ChunkReader::LoadMem advances buf by sizeof(ChunkFileHeader) and each entry m_offset within the validated chunk archive. |
| `decomp/src/world/runtime_prop_fragments.cpp:168` | layout | AttachedPropList::PushBack advances the current head one intrusive node after placement construction when free_count is zero. |

### Boundary evidence

Verified spans across 120 files total 87,666 bytes. They contain 81,708 reachable bytes, 2,285 gap bytes, 106 switch alignment bytes and 3,567 switch data bytes. Trailing padding (7,982) and external target bytes (402) are excluded. The 482 indexed entries contribute 68,878 AOT bytes. Unindexed spans contribute 12,400 bytes.

All lengths are bytes. Code runs through the last reachable instruction, including internal gaps. Switch data excludes the gap to its four-byte alignment. Pad counts trailing `CC` bytes up to the next 16-byte boundary. A dash in AOT means the VA is absent.

| VA | AOT | SIZE | Code | Gap | Switch data | Pad | Result |
|---|---:|---:|---:|---:|---:|---:|---|
| `0x00403900` | 108 | 115 | 115 | 7 | 0 | 13 | pass |
| `0x00404E40` | - | 6 | 6 | 0 | 0 | 10 | pass |
| `0x00404E50` | - | 6 | 6 | 0 | 0 | 10 | pass |
| `0x00404F80` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x004050B0` | 59 | 62 | 62 | 3 | 0 | 2 | pass |
| `0x00407000` | 79 | 82 | 82 | 3 | 0 | 14 | pass |
| `0x00407B80` | - | 6 | 6 | 0 | 0 | 10 | pass |
| `0x00407B90` | - | 6 | 6 | 0 | 0 | 10 | pass |
| `0x004123C0` | - | 14 | 14 | 0 | 0 | 2 | pass |
| `0x00415C70` | 213 | 216 | 216 | 3 | 0 | 8 | pass |
| `0x00416E20` | 57 | 84 | 57 | 0 | 24 | 12 | pass |
| `0x004270C0` | 7 | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00428D50` | 15 | 15 | 15 | 0 | 0 | 1 | pass |
| `0x00428D60` | 6 | 6 | 6 | 0 | 0 | 10 | pass |
| `0x0043D5E0` | 133 | 152 | 133 | 0 | 16 | 8 | pass |
| `0x00455F70` | 29 | 29 | 29 | 0 | 0 | 3 | pass |
| `0x00462A10` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x00462A40` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x00462A50` | - | 3 | 3 | 0 | 0 | 13 | pass |
| `0x00462A60` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00462A70` | - | 3 | 3 | 0 | 0 | 13 | pass |
| `0x00462A80` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x00462AA0` | - | 3 | 3 | 0 | 0 | 13 | pass |
| `0x00462AB0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x00462AD0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00462AE0` | - | 3 | 3 | 0 | 0 | 13 | pass |
| `0x00462AF0` | - | 6 | 6 | 0 | 0 | 10 | pass |
| `0x00462B00` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x00462C90` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x00463130` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00484020` | - | 5 | 5 | 0 | 0 | 11 | pass |
| `0x00487540` | 196 | 206 | 206 | 10 | 0 | 2 | pass |
| `0x004876E0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00487710` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00487720` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00487770` | - | 27 | 27 | 0 | 0 | 5 | pass |
| `0x00488990` | 73 | 152 | 73 | 0 | 76 | 8 | pass |
| `0x00488F00` | 158 | 30 | 30 | 0 | 0 | 2 | pass (tail `0x00488CB0`) |
| `0x00488F90` | 171 | 30 | 30 | 0 | 0 | 2 | pass (tail `0x00488D30`) |
| `0x00489B00` | 133 | 212 | 133 | 0 | 76 | 12 | pass |
| `0x00489BE0` | 133 | 212 | 133 | 0 | 76 | 12 | pass |
| `0x00489D10` | - | 357 | 357 | 20 | 0 | 11 | pass |
| `0x00489E80` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0048C630` | 111 | 117 | 117 | 6 | 0 | 11 | pass |
| `0x0048D060` | 177 | 180 | 180 | 3 | 0 | 12 | pass |
| `0x0048E440` | 160 | 30 | 30 | 0 | 0 | 2 | pass (tail `0x0048E320`) |
| `0x00494390` | 185 | 189 | 189 | 4 | 0 | 3 | pass |
| `0x004A0AC0` | 206 | 209 | 209 | 3 | 0 | 15 | pass |
| `0x004A0D60` | 92 | 95 | 95 | 3 | 0 | 1 | pass |
| `0x004A1530` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x004A16A0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x004A2340` | 193 | 300 | 193 | 0 | 104 | 4 | pass |
| `0x004A2470` | 45 | 152 | 45 | 0 | 104 | 8 | pass |
| `0x004A2510` | 69 | 120 | 69 | 0 | 48 | 8 | pass |
| `0x004A2B00` | 168 | 192 | 168 | 0 | 24 | 0 | pass |
| `0x004A3CC0` | 27 | 80 | 27 | 0 | 52 | 0 | pass |
| `0x004A3D10` | 27 | 80 | 27 | 0 | 52 | 0 | pass |
| `0x004A3D60` | 27 | 80 | 27 | 0 | 52 | 0 | pass |
| `0x004A3DB0` | 27 | 80 | 27 | 0 | 52 | 0 | pass |
| `0x004A3E20` | 27 | 80 | 27 | 0 | 52 | 0 | pass |
| `0x004A3E70` | 27 | 80 | 27 | 0 | 52 | 0 | pass |
| `0x004A3EC0` | 27 | 80 | 27 | 0 | 52 | 0 | pass |
| `0x004A3F10` | 27 | 80 | 27 | 0 | 52 | 0 | pass |
| `0x004A3F60` | 27 | 80 | 27 | 0 | 52 | 0 | pass |
| `0x004A3FB0` | 102 | 156 | 102 | 0 | 52 | 4 | pass |
| `0x004A4060` | 60 | 112 | 60 | 0 | 52 | 0 | pass |
| `0x004A4180` | 30 | 84 | 30 | 0 | 52 | 12 | pass |
| `0x004A4420` | 104 | 131 | 104 | 0 | 27 | 13 | pass |
| `0x004A6C10` | 38 | 37 | 37 | 0 | 0 | 11 | pass (tail `0x004F7B20`) |
| `0x004CF140` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x004CF190` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x004FC730` | 63 | 63 | 63 | 0 | 0 | 1 | pass |
| `0x004FC7B0` | 63 | 63 | 63 | 0 | 0 | 1 | pass |
| `0x004FC7F0` | 67 | 67 | 67 | 0 | 0 | 13 | pass |
| `0x004FC840` | 74 | 74 | 74 | 0 | 0 | 6 | pass |
| `0x004FC930` | 72 | 72 | 72 | 0 | 0 | 8 | pass |
| `0x004FC980` | 173 | 173 | 173 | 0 | 0 | 3 | pass |
| `0x00500E00` | 214 | 322 | 214 | 0 | 106 | 14 | pass |
| `0x00500F50` | 138 | 222 | 138 | 0 | 82 | 2 | pass |
| `0x00501030` | 166 | 258 | 166 | 0 | 90 | 14 | pass |
| `0x00501140` | 126 | 206 | 126 | 0 | 78 | 2 | pass |
| `0x00501210` | 138 | 222 | 138 | 0 | 82 | 2 | pass |
| `0x005012F0` | 138 | 222 | 138 | 0 | 82 | 2 | pass |
| `0x005013D0` | 138 | 222 | 138 | 0 | 82 | 2 | pass |
| `0x005014B0` | 138 | 222 | 138 | 0 | 82 | 2 | pass |
| `0x00501590` | 126 | 206 | 126 | 0 | 78 | 2 | pass |
| `0x00501660` | 126 | 206 | 126 | 0 | 78 | 2 | pass |
| `0x00501D80` | 206 | 212 | 212 | 6 | 0 | 12 | pass |
| `0x00501EF0` | 181 | 184 | 184 | 3 | 0 | 8 | pass |
| `0x005028D0` | 260 | 308 | 260 | 0 | 48 | 12 | pass |
| `0x00508180` | - | 89 | 89 | 0 | 0 | 7 | pass |
| `0x0050A170` | - | 33 | 33 | 0 | 0 | 15 | pass |
| `0x0050D080` | - | 22 | 22 | 0 | 0 | 10 | pass |
| `0x0050F410` | 254 | 260 | 260 | 6 | 0 | 12 | pass |
| `0x005196E0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00519700` | - | 61 | 61 | 0 | 0 | 3 | pass |
| `0x00519740` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x00519750` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x00519760` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x00519790` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x005197A0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x005197B0` | - | 14 | 14 | 0 | 0 | 2 | pass |
| `0x005197C0` | - | 46 | 46 | 0 | 0 | 2 | pass |
| `0x005197F0` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x00519810` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x00519840` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x0051A840` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0051A850` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051A860` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051A870` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051A8A0` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051A900` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051A920` | - | 61 | 61 | 0 | 0 | 3 | pass |
| `0x0051A960` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x0051A970` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x0051A980` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051A9B0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0051A9C0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0051A9D0` | - | 14 | 14 | 0 | 0 | 2 | pass |
| `0x0051A9E0` | - | 46 | 46 | 0 | 0 | 2 | pass |
| `0x0051AA10` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x0051AA30` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051AA60` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x0051AD00` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0051AD10` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051AD20` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051AD30` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051AD60` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051ADF0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051AE10` | - | 61 | 61 | 0 | 0 | 3 | pass |
| `0x0051AE50` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x0051AE60` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x0051AE70` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051AEA0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0051AEB0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0051AEC0` | - | 14 | 14 | 0 | 0 | 2 | pass |
| `0x0051AED0` | - | 46 | 46 | 0 | 0 | 2 | pass |
| `0x0051AF00` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x0051AF20` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051AF50` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x0051B220` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0051B230` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051B240` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051B250` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051B280` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051B2E0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051B300` | - | 61 | 61 | 0 | 0 | 3 | pass |
| `0x0051B340` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x0051B350` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x0051B360` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051B390` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0051B3A0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0051B3B0` | - | 14 | 14 | 0 | 0 | 2 | pass |
| `0x0051B3C0` | - | 46 | 46 | 0 | 0 | 2 | pass |
| `0x0051B3F0` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x0051B410` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051B440` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x0051B660` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0051B670` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051B680` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051B690` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051B6C0` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051B720` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051B740` | - | 61 | 61 | 0 | 0 | 3 | pass |
| `0x0051B780` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x0051B790` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x0051B7A0` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051B7D0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0051B7E0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0051B7F0` | - | 14 | 14 | 0 | 0 | 2 | pass |
| `0x0051B800` | - | 46 | 46 | 0 | 0 | 2 | pass |
| `0x0051B830` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x0051B850` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051B880` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x0051BB40` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0051BB50` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051BB60` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051BB70` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051BBA0` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051BC00` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051BC20` | - | 61 | 61 | 0 | 0 | 3 | pass |
| `0x0051BC60` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x0051BC70` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x0051BC80` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051BCB0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0051BCC0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0051BCD0` | - | 14 | 14 | 0 | 0 | 2 | pass |
| `0x0051BCE0` | - | 46 | 46 | 0 | 0 | 2 | pass |
| `0x0051BD10` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x0051BD30` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051BD60` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x0051C020` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0051C030` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051C040` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051C050` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051C080` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051C0E0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051C100` | - | 61 | 61 | 0 | 0 | 3 | pass |
| `0x0051C140` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x0051C150` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x0051C160` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051C190` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0051C1A0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0051C1B0` | - | 14 | 14 | 0 | 0 | 2 | pass |
| `0x0051C1C0` | - | 46 | 46 | 0 | 0 | 2 | pass |
| `0x0051C1F0` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x0051C210` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051C240` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x0051C510` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0051C520` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051C530` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051C540` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051C570` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051C600` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051C6B0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0051C6C0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0051C770` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x0051CAC0` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0051CAD0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051CAE0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0051CAF0` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051CB20` | - | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0051E790` | - | 27 | 27 | 0 | 0 | 5 | pass |
| `0x00535ED0` | 83 | 92 | 92 | 9 | 0 | 4 | pass |
| `0x005361A0` | 55 | 63 | 63 | 8 | 0 | 1 | pass |
| `0x00536490` | 110 | 118 | 118 | 8 | 0 | 10 | pass |
| `0x005365B0` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x00536720` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0053A330` | 104 | 107 | 107 | 3 | 0 | 5 | pass |
| `0x0053AE40` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x0053AFB0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0053C060` | 31 | 40 | 40 | 9 | 0 | 8 | pass |
| `0x0053C0D0` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x0053C240` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x005401E0` | 5 | 5 | 5 | 0 | 0 | 11 | pass |
| `0x005401F0` | 5 | 5 | 5 | 0 | 0 | 11 | pass |
| `0x00542530` | 14 | 14 | 14 | 0 | 0 | 2 | pass |
| `0x00542720` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x00542890` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x00543C20` | 7 | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00543C80` | 8 | 8 | 8 | 0 | 0 | 8 | pass |
| `0x00543CC0` | - | 357 | 357 | 20 | 0 | 11 | pass |
| `0x00543E30` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x00546420` | 40 | 40 | 40 | 0 | 0 | 8 | pass |
| `0x00546650` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x005467C0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x005477B0` | 50 | 50 | 50 | 0 | 0 | 14 | pass |
| `0x00548220` | 45 | 45 | 45 | 0 | 0 | 3 | pass |
| `0x00548290` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x00548400` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0054B170` | 9 | 9 | 9 | 0 | 0 | 7 | pass |
| `0x0054B180` | 4 | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0054B1D0` | 15 | 15 | 15 | 0 | 0 | 1 | pass |
| `0x0054B1E0` | - | 357 | 357 | 20 | 0 | 11 | pass |
| `0x0054B350` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0054CE00` | 26 | 26 | 26 | 0 | 0 | 6 | pass |
| `0x0054CE50` | 15 | 15 | 15 | 0 | 0 | 1 | pass |
| `0x0054D710` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x0054D880` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0054DF90` | 61 | 61 | 61 | 0 | 0 | 3 | pass |
| `0x00550380` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x005504F0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x00554960` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x00554AD0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x005557C0` | 11 | 11 | 11 | 0 | 0 | 5 | pass |
| `0x00556F10` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x00559410` | - | 6 | 6 | 0 | 0 | 10 | pass |
| `0x00559450` | 68 | 71 | 71 | 3 | 0 | 9 | pass |
| `0x005594A0` | - | 78 | 78 | 0 | 0 | 2 | pass |
| `0x0055A120` | - | 6 | 6 | 0 | 0 | 10 | pass |
| `0x0055A200` | 7 | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0055A210` | 7 | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00563EC0` | 103 | 106 | 106 | 3 | 0 | 6 | pass |
| `0x00564330` | 161 | 171 | 171 | 10 | 0 | 5 | pass |
| `0x005668E0` | 161 | 171 | 171 | 10 | 0 | 5 | pass |
| `0x00566990` | - | 21 | 21 | 0 | 0 | 11 | pass |
| `0x005669B0` | 174 | 177 | 177 | 3 | 0 | 15 | pass |
| `0x00566A70` | - | 21 | 21 | 0 | 0 | 11 | pass |
| `0x00566BE0` | 179 | 182 | 182 | 3 | 0 | 10 | pass |
| `0x00566CA0` | - | 25 | 25 | 0 | 0 | 7 | pass |
| `0x00566CC0` | 161 | 171 | 171 | 10 | 0 | 5 | pass |
| `0x00566D70` | - | 21 | 21 | 0 | 0 | 11 | pass |
| `0x00566D90` | 174 | 177 | 177 | 3 | 0 | 15 | pass |
| `0x00566E50` | - | 21 | 21 | 0 | 0 | 11 | pass |
| `0x00567290` | - | 25 | 25 | 0 | 0 | 7 | pass |
| `0x00567840` | 92 | 95 | 95 | 3 | 0 | 1 | pass |
| `0x00567B30` | - | 15 | 15 | 0 | 0 | 1 | pass |
| `0x0056D180` | 18 | 18 | 18 | 0 | 0 | 14 | pass |
| `0x0056D270` | 47 | 47 | 47 | 0 | 0 | 1 | pass |
| `0x0056D3C0` | 49 | 49 | 49 | 0 | 0 | 15 | pass |
| `0x005731D0` | 12 | 11 | 11 | 0 | 0 | 5 | pass (tail `0x0085DF80`) |
| `0x00577A20` | 67 | 67 | 67 | 0 | 0 | 13 | pass |
| `0x005805F0` | 82 | 85 | 85 | 3 | 0 | 11 | pass |
| `0x00583000` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x00583E70` | 180 | 183 | 183 | 3 | 0 | 9 | pass |
| `0x00583F30` | 73 | 76 | 76 | 3 | 0 | 4 | pass |
| `0x00586FE0` | - | 76 | 76 | 0 | 0 | 4 | pass |
| `0x00588550` | 97 | 116 | 97 | 0 | 16 | 12 | pass |
| `0x005892E0` | 90 | 97 | 97 | 7 | 0 | 15 | pass |
| `0x00592080` | 110 | 116 | 116 | 6 | 0 | 12 | pass |
| `0x00592100` | 91 | 97 | 97 | 6 | 0 | 15 | pass |
| `0x00592400` | 73 | 76 | 76 | 3 | 0 | 4 | pass |
| `0x00596060` | 77 | 80 | 80 | 3 | 0 | 0 | pass |
| `0x00596130` | 130 | 140 | 140 | 10 | 0 | 4 | pass |
| `0x00597B30` | - | 151 | 151 | 0 | 0 | 9 | pass |
| `0x0059AA30` | 172 | 192 | 172 | 0 | 20 | 0 | pass |
| `0x0059AB70` | - | 63 | 63 | 0 | 0 | 1 | pass |
| `0x0059AC30` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0059ACA0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0059ACE0` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x0059ACF0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0059AD20` | - | 5 | 5 | 0 | 0 | 11 | pass |
| `0x0059AD70` | - | 5 | 5 | 0 | 0 | 11 | pass |
| `0x0059AD80` | - | 5 | 5 | 0 | 0 | 11 | pass |
| `0x0059AD90` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0059ADA0` | - | 5 | 5 | 0 | 0 | 11 | pass |
| `0x0059AE10` | - | 9 | 9 | 0 | 0 | 7 | pass |
| `0x0059AE20` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0059AE30` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0059AFD0` | - | 29 | 29 | 0 | 0 | 3 | pass |
| `0x0059AFF0` | - | 6 | 6 | 0 | 0 | 10 | pass |
| `0x0059B000` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0059C250` | - | 18 | 18 | 0 | 0 | 14 | pass |
| `0x0059C270` | - | 14 | 14 | 0 | 0 | 2 | pass |
| `0x0059C290` | - | 33 | 33 | 0 | 0 | 15 | pass |
| `0x0059C2C0` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0059C2E0` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x0059C2F0` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x0059C300` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0059C310` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0059C320` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x0059C330` | - | 5 | 5 | 0 | 0 | 11 | pass |
| `0x0059C340` | - | 14 | 14 | 0 | 0 | 2 | pass |
| `0x0059C350` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0059C360` | - | 8 | 8 | 0 | 0 | 8 | pass |
| `0x0059C370` | - | 8 | 8 | 0 | 0 | 8 | pass |
| `0x0059C380` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x0059C390` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0059C3C0` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x0059C3D0` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x0059C3E0` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x0059C3F0` | - | 27 | 27 | 0 | 0 | 5 | pass |
| `0x0059C410` | - | 49 | 49 | 0 | 0 | 15 | pass |
| `0x0059C450` | - | 9 | 9 | 0 | 0 | 7 | pass |
| `0x0059C460` | - | 9 | 9 | 0 | 0 | 7 | pass |
| `0x005A8540` | - | 45 | 45 | 0 | 0 | 3 | pass |
| `0x005A8570` | - | 45 | 45 | 0 | 0 | 3 | pass |
| `0x005A8640` | 22 | 28 | 28 | 6 | 0 | 4 | pass |
| `0x005AB5D0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x005AB5E0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x005AB5F0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x005AC500` | 43 | 52 | 52 | 9 | 0 | 12 | pass |
| `0x005ACB70` | - | 18 | 18 | 0 | 0 | 14 | pass |
| `0x005ACBE0` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x005ACC00` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x005ACC30` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x005ACDA0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x005AED60` | 82 | 82 | 82 | 0 | 0 | 14 | pass |
| `0x005AEDC0` | 89 | 89 | 89 | 0 | 0 | 7 | pass |
| `0x005B5A70` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x005B5A80` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x005B5B20` | 85 | 88 | 88 | 3 | 0 | 8 | pass |
| `0x005BB160` | - | 30 | 30 | 0 | 0 | 2 | pass |
| `0x005BB260` | - | 357 | 357 | 20 | 0 | 11 | pass |
| `0x005BB3D0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x005BEF70` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x005BEF80` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x005C6830` | 30 | 30 | 30 | 0 | 0 | 2 | pass |
| `0x005C6860` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x005CB020` | 26 | 26 | 26 | 0 | 0 | 6 | pass |
| `0x005CB6F0` | 42 | 42 | 42 | 0 | 0 | 6 | pass |
| `0x005CB790` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x005D3A80` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x005D3BF0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x005D47C0` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x005E1880` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x005E19F0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0062C270` | 219 | 219 | 219 | 0 | 0 | 5 | pass |
| `0x00639010` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x00639180` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0063A140` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x0063A2B0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0063AD10` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x0063AE80` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0063C090` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x0063C200` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0063DE10` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x0063DF80` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x006628E0` | 237 | 256 | 237 | 0 | 16 | 0 | pass |
| `0x00663180` | 237 | 256 | 237 | 0 | 16 | 0 | pass |
| `0x00664420` | 252 | 268 | 252 | 0 | 16 | 4 | pass |
| `0x00668500` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x00697CA0` | 12 | 12 | 12 | 0 | 0 | 4 | pass |
| `0x00697CB0` | 12 | 12 | 12 | 0 | 0 | 4 | pass |
| `0x00697CC0` | 12 | 12 | 12 | 0 | 0 | 4 | pass |
| `0x00697CD0` | 19 | 19 | 19 | 0 | 0 | 13 | pass |
| `0x00699960` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x00699970` | - | 15 | 15 | 0 | 0 | 1 | pass |
| `0x00699D30` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0069A350` | 256 | 280 | 256 | 0 | 24 | 8 | pass |
| `0x006B2960` | 8 | 8 | 8 | 0 | 0 | 8 | pass |
| `0x006B3DB0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x006B3DC0` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x006B3DD0` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x006BBBF0` | 227 | 227 | 227 | 0 | 0 | 13 | pass |
| `0x006C4330` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x006C4350` | - | 27 | 27 | 0 | 0 | 5 | pass |
| `0x006C4520` | - | 37 | 37 | 0 | 0 | 11 | pass |
| `0x006C45F0` | - | 27 | 27 | 0 | 0 | 5 | pass |
| `0x006C4F50` | - | 18 | 18 | 0 | 0 | 14 | pass |
| `0x006C4F70` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x006C5150` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x006C5160` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x006C52D0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x006C55A0` | - | 21 | 21 | 0 | 0 | 11 | pass |
| `0x006C55C0` | - | 32 | 32 | 0 | 0 | 0 | pass |
| `0x006C55E0` | - | 55 | 55 | 0 | 0 | 9 | pass |
| `0x006C5620` | - | 69 | 69 | 0 | 0 | 11 | pass |
| `0x006C5670` | - | 84 | 84 | 0 | 0 | 12 | pass |
| `0x006C7D00` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x006C7D10` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x006C7D40` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x006C81D0` | 60 | 63 | 63 | 3 | 0 | 1 | pass |
| `0x006C83E0` | - | 23 | 23 | 0 | 0 | 9 | pass |
| `0x006C8400` | - | 20 | 20 | 0 | 0 | 12 | pass |
| `0x006C8420` | - | 19 | 19 | 0 | 0 | 13 | pass |
| `0x006C8440` | - | 20 | 20 | 0 | 0 | 12 | pass |
| `0x006C8460` | 101 | 104 | 104 | 3 | 0 | 8 | pass |
| `0x006C90A0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x006C90B0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x006C90C0` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x006C90D0` | - | 8 | 8 | 0 | 0 | 8 | pass |
| `0x006C90E0` | - | 8 | 8 | 0 | 0 | 8 | pass |
| `0x006C90F0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x006C9100` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x006C95D0` | - | 15 | 15 | 0 | 0 | 1 | pass |
| `0x006C95E0` | - | 15 | 15 | 0 | 0 | 1 | pass |
| `0x006C9610` | - | 15 | 15 | 0 | 0 | 1 | pass |
| `0x006C9620` | - | 15 | 15 | 0 | 0 | 1 | pass |
| `0x006C9630` | - | 15 | 15 | 0 | 0 | 1 | pass |
| `0x006C9640` | - | 15 | 15 | 0 | 0 | 1 | pass |
| `0x006C9650` | - | 15 | 15 | 0 | 0 | 1 | pass |
| `0x006C9660` | - | 15 | 15 | 0 | 0 | 1 | pass |
| `0x006C9670` | - | 15 | 15 | 0 | 0 | 1 | pass |
| `0x006C9680` | - | 15 | 15 | 0 | 0 | 1 | pass |
| `0x006C9690` | - | 15 | 15 | 0 | 0 | 1 | pass |
| `0x006C96A0` | - | 18 | 18 | 0 | 0 | 14 | pass |
| `0x006C96C0` | - | 18 | 18 | 0 | 0 | 14 | pass |
| `0x006C9D40` | 88 | 94 | 94 | 6 | 0 | 2 | pass |
| `0x006CA0E0` | - | 31 | 31 | 0 | 0 | 1 | pass |
| `0x006CA100` | - | 31 | 31 | 0 | 0 | 1 | pass |
| `0x006CC4F0` | 207 | 210 | 210 | 3 | 0 | 14 | pass |
| `0x006CC7C0` | 126 | 156 | 126 | 0 | 28 | 4 | pass |
| `0x006CC860` | 113 | 140 | 113 | 0 | 24 | 4 | pass |
| `0x006CF070` | 66 | 69 | 69 | 3 | 0 | 11 | pass |
| `0x006D0450` | 219 | 228 | 228 | 9 | 0 | 12 | pass |
| `0x006D2890` | 169 | 172 | 172 | 3 | 0 | 4 | pass |
| `0x006D60F0` | 130 | 134 | 134 | 4 | 0 | 10 | pass |
| `0x006D71C0` | 241 | 247 | 247 | 6 | 0 | 9 | pass |
| `0x006DAFD0` | 55 | 58 | 58 | 3 | 0 | 6 | pass |
| `0x006EB450` | 217 | 236 | 217 | 0 | 16 | 4 | pass |
| `0x006EB540` | 217 | 236 | 217 | 0 | 16 | 4 | pass |
| `0x007058B0` | 38 | 38 | 38 | 0 | 0 | 10 | pass |
| `0x00708980` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x00708AF0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0070B8E0` | 9 | 9 | 9 | 0 | 0 | 7 | pass |
| `0x0070CF90` | 11 | 11 | 11 | 0 | 0 | 5 | pass |
| `0x007150F0` | 146 | 146 | 146 | 0 | 0 | 14 | pass |
| `0x0071A850` | - | 27 | 27 | 0 | 0 | 5 | pass |
| `0x0071AD20` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0071AD50` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0071AD80` | - | 9 | 9 | 0 | 0 | 7 | pass |
| `0x0071ADB0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0071ADE0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0071AE10` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0071AE40` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0071AE70` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0071AEA0` | - | 6 | 6 | 0 | 0 | 10 | pass |
| `0x0071B020` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00720B20` | 76 | 79 | 79 | 3 | 0 | 1 | pass |
| `0x00729130` | 181 | 184 | 184 | 3 | 0 | 8 | pass |
| `0x0072B800` | 95 | 105 | 105 | 10 | 0 | 7 | pass |
| `0x0072BA20` | 130 | 133 | 133 | 3 | 0 | 11 | pass |
| `0x0072D9B0` | 118 | 121 | 121 | 3 | 0 | 7 | pass |
| `0x0072DC90` | 148 | 151 | 151 | 3 | 0 | 9 | pass |
| `0x0072DD80` | 98 | 101 | 101 | 3 | 0 | 11 | pass |
| `0x0072F820` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x00730480` | 207 | 213 | 213 | 6 | 0 | 11 | pass |
| `0x00730970` | 226 | 237 | 237 | 11 | 0 | 3 | pass |
| `0x00730F60` | - | 6 | 6 | 0 | 0 | 10 | pass |
| `0x00730FD0` | - | 45 | 45 | 0 | 0 | 3 | pass |
| `0x00731030` | - | 19 | 19 | 0 | 0 | 13 | pass |
| `0x00731050` | - | 37 | 37 | 0 | 0 | 11 | pass |
| `0x00731080` | - | 9 | 9 | 0 | 0 | 7 | pass |
| `0x00731090` | - | 15 | 15 | 0 | 0 | 1 | pass |
| `0x007310C0` | - | 15 | 15 | 0 | 0 | 1 | pass |
| `0x007310D0` | - | 16 | 16 | 0 | 0 | 0 | pass |
| `0x00731190` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x00731250` | - | 9 | 9 | 0 | 0 | 7 | pass |
| `0x00731370` | - | 44 | 44 | 0 | 0 | 4 | pass |
| `0x00731470` | - | 27 | 27 | 0 | 0 | 5 | pass |
| `0x00731490` | - | 57 | 57 | 0 | 0 | 7 | pass |
| `0x007314D0` | - | 44 | 44 | 0 | 0 | 4 | pass |
| `0x007315D0` | - | 27 | 27 | 0 | 0 | 5 | pass |
| `0x007315F0` | - | 57 | 57 | 0 | 0 | 7 | pass |
| `0x00731630` | - | 82 | 82 | 0 | 0 | 14 | pass |
| `0x00731690` | 84 | 92 | 92 | 8 | 0 | 4 | pass |
| `0x007316F0` | - | 82 | 82 | 0 | 0 | 14 | pass |
| `0x00731750` | 84 | 92 | 92 | 8 | 0 | 4 | pass |
| `0x00732520` | 29 | 889 | 889 | 3 | 0 | 7 | pass |
| `0x007370B0` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x00737220` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x00737C20` | 32 | 35 | 35 | 3 | 0 | 13 | pass |
| `0x00737E00` | 93 | 99 | 99 | 6 | 0 | 13 | pass |
| `0x00737E70` | 107 | 110 | 110 | 3 | 0 | 2 | pass |
| `0x0073BB40` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x0073BCB0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0073D520` | 365 | 374 | 374 | 9 | 0 | 10 | pass |
| `0x0073DC20` | 84 | 91 | 91 | 7 | 0 | 5 | pass |
| `0x0073F120` | 193 | 206 | 206 | 13 | 0 | 2 | pass |
| `0x00741B80` | 115 | 118 | 118 | 3 | 0 | 10 | pass |
| `0x00744E80` | 305 | 308 | 308 | 3 | 0 | 12 | pass |
| `0x00745530` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00745A70` | 32 | 35 | 35 | 3 | 0 | 13 | pass |
| `0x00745B50` | 37 | 40 | 40 | 3 | 0 | 8 | pass |
| `0x0074A4F0` | 44 | 47 | 47 | 3 | 0 | 1 | pass |
| `0x00757BA0` | 65 | 65 | 65 | 0 | 0 | 15 | pass |
| `0x0075A340` | - | 24 | 24 | 0 | 0 | 8 | pass |
| `0x0075A360` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A380` | - | 24 | 24 | 0 | 0 | 8 | pass |
| `0x0075A3C0` | - | 24 | 24 | 0 | 0 | 8 | pass |
| `0x0075A3E0` | - | 24 | 24 | 0 | 0 | 8 | pass |
| `0x0075A400` | - | 20 | 20 | 0 | 0 | 12 | pass |
| `0x0075A420` | - | 24 | 24 | 0 | 0 | 8 | pass |
| `0x0075A440` | - | 20 | 20 | 0 | 0 | 12 | pass |
| `0x0075A460` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A480` | - | 24 | 24 | 0 | 0 | 8 | pass |
| `0x0075A530` | - | 20 | 20 | 0 | 0 | 12 | pass |
| `0x0075A570` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A590` | - | 24 | 24 | 0 | 0 | 8 | pass |
| `0x0075A5B0` | - | 24 | 24 | 0 | 0 | 8 | pass |
| `0x0075A5D0` | - | 26 | 26 | 0 | 0 | 6 | pass |
| `0x0075A5F0` | - | 26 | 26 | 0 | 0 | 6 | pass |
| `0x0075A610` | - | 24 | 24 | 0 | 0 | 8 | pass |
| `0x0075A630` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x0075A650` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x0075A690` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A6B0` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A6D0` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A6F0` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A710` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A730` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A750` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A770` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A830` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A850` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A870` | - | 24 | 24 | 0 | 0 | 8 | pass |
| `0x0075A890` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A9A0` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A9C0` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075AB00` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075B0B0` | - | 24 | 24 | 0 | 0 | 8 | pass |
| `0x0075C9F0` | 77 | 83 | 83 | 6 | 0 | 13 | pass |
| `0x00768670` | 106 | 118 | 118 | 12 | 0 | 10 | pass |
| `0x0076FDF0` | 191 | 198 | 198 | 7 | 0 | 10 | pass |
| `0x0076FFE0` | 209 | 233 | 233 | 0 | 0 | 7 | pass |
| `0x00770FD0` | 66 | 69 | 69 | 3 | 0 | 11 | pass |
| `0x00771020` | 207 | 213 | 213 | 6 | 0 | 11 | pass |
| `0x00771100` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x00772B80` | 159 | 167 | 167 | 8 | 0 | 9 | pass |
| `0x00772DA0` | 206 | 209 | 209 | 3 | 0 | 15 | pass |
| `0x00772F30` | 73 | 75 | 75 | 2 | 0 | 5 | pass |
| `0x00773EC0` | 66 | 72 | 72 | 6 | 0 | 8 | pass |
| `0x00773FC0` | 102 | 109 | 109 | 7 | 0 | 3 | pass |
| `0x007750F0` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x00775260` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0077B730` | 42 | 42 | 42 | 0 | 0 | 6 | pass |
| `0x0077B760` | 36 | 36 | 36 | 0 | 0 | 12 | pass |
| `0x0077BA80` | 9 | 9 | 9 | 0 | 0 | 7 | pass |
| `0x0077BE70` | 7 | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0077BE80` | 7 | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0077BE90` | 15 | 15 | 15 | 0 | 0 | 1 | pass |
| `0x00781CC0` | 75 | 92 | 75 | 0 | 16 | 4 | pass |
| `0x00781DA0` | 81 | 84 | 84 | 3 | 0 | 12 | pass |
| `0x00782540` | 58 | 64 | 64 | 6 | 0 | 0 | pass |
| `0x00787470` | 40 | 47 | 47 | 7 | 0 | 1 | pass |
| `0x007874A0` | 40 | 47 | 47 | 7 | 0 | 1 | pass |
| `0x00789D10` | 18 | 18 | 18 | 0 | 0 | 14 | pass |
| `0x00789D30` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x00789EA0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0078B610` | 7 | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0078B620` | 17 | 17 | 17 | 0 | 0 | 15 | pass |
| `0x0078B640` | 7 | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0078B650` | 17 | 17 | 17 | 0 | 0 | 15 | pass |
| `0x0078EB10` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x0078EC80` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0078F860` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x0078F9D0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x00790850` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x007909C0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x00791A90` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x00791C00` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x00793C10` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x00793D80` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x00795640` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x007957B0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x007966A0` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x00796810` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0079A590` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x0079A700` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0079C860` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x0079C9D0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0079DB70` | - | 357 | 357 | 20 | 0 | 11 | pass |
| `0x0079DCE0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0079EA70` | 18 | 18 | 18 | 0 | 0 | 14 | pass |
| `0x0079FC20` | - | 5 | 5 | 0 | 0 | 11 | pass |
| `0x0079FC30` | 4 | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0079FC40` | 10 | 10 | 10 | 0 | 0 | 6 | pass |
| `0x007A1320` | 67 | 73 | 73 | 6 | 0 | 7 | pass |
| `0x007A15F0` | 81 | 84 | 84 | 3 | 0 | 12 | pass |
| `0x007A1760` | 101 | 104 | 104 | 3 | 0 | 8 | pass |
| `0x007A3940` | 93 | 96 | 96 | 3 | 0 | 0 | pass |
| `0x007A5360` | 266 | 269 | 269 | 3 | 0 | 3 | pass |
| `0x007A5630` | 87 | 90 | 90 | 3 | 0 | 6 | pass |
| `0x007A5BC0` | 170 | 173 | 173 | 3 | 0 | 3 | pass |
| `0x007AE4C0` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x007AE630` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x007B1860` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007B5070` | 227 | 252 | 227 | 0 | 24 | 4 | pass |
| `0x007B6650` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x007B6BB0` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x007B7BA0` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x007B8340` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x007B84B0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x007B8E60` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x007BAAC0` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x007BB1E0` | 131 | 136 | 136 | 5 | 0 | 8 | pass |
| `0x007BB900` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x007BB9C0` | - | 158 | 158 | 0 | 0 | 2 | pass |
| `0x007BBB40` | - | 57 | 57 | 0 | 0 | 7 | pass |
| `0x007C2C80` | - | 37 | 37 | 0 | 0 | 11 | pass |
| `0x007C3A70` | - | 40 | 40 | 0 | 0 | 8 | pass |
| `0x007CBFC0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007CBFD0` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007CBFF0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007CC000` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007CC020` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007CC030` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007CC050` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007CC060` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007CC080` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007CC090` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007CC0B0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007CC0C0` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007CC0E0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007CC0F0` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007CC110` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x007CC210` | - | 8 | 8 | 0 | 0 | 8 | pass |
| `0x007CC310` | - | 26 | 26 | 0 | 0 | 6 | pass |
| `0x007CC330` | - | 26 | 26 | 0 | 0 | 6 | pass |
| `0x007CC350` | - | 26 | 26 | 0 | 0 | 6 | pass |
| `0x007CC370` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007CC3A0` | - | 8 | 8 | 0 | 0 | 8 | pass |
| `0x007CC3B0` | - | 15 | 15 | 0 | 0 | 1 | pass |
| `0x007CD770` | - | 43 | 43 | 0 | 0 | 5 | pass |
| `0x007CE950` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007CE9B0` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007CE9D0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007CE9E0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007CE9F0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007CEA00` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007CEA20` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007CEA40` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007CEA60` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007CEA70` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x007CEAC0` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007CEAE0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007CEAF0` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007D5360` | 77 | 86 | 86 | 9 | 0 | 10 | pass |
| `0x007D5990` | - | 221 | 221 | 0 | 0 | 3 | pass |
| `0x007D5A70` | 174 | 180 | 180 | 6 | 0 | 12 | pass |
| `0x007D5BA0` | - | 177 | 177 | 0 | 0 | 15 | pass |
| `0x007D7220` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x007D7CC0` | 52 | 52 | 52 | 0 | 0 | 12 | pass |
| `0x007D8020` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007D9B60` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x007DE910` | 69 | 69 | 69 | 0 | 0 | 11 | pass |
| `0x007DF510` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x007E19C0` | 35 | 35 | 35 | 0 | 0 | 13 | pass |
| `0x007E27D0` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x007E2940` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x007E4690` | - | 8 | 8 | 0 | 0 | 8 | pass |
| `0x007E46A0` | - | 8 | 8 | 0 | 0 | 8 | pass |
| `0x007E46B0` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007E46D0` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007E46F0` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007E4710` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007E48D0` | - | 27 | 27 | 0 | 0 | 5 | pass |
| `0x007E48F0` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x007E6BC0` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x007E8510` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x007EB390` | 7 | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007EB3A0` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007EB3C0` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007EB3E0` | - | 23 | 23 | 0 | 0 | 9 | pass |
| `0x007EB400` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007EDFF0` | - | 6 | 6 | 0 | 0 | 10 | pass |
| `0x007EE000` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x007EE0A0` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x007EF8E0` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x007EFD60` | 203 | 203 | 203 | 0 | 0 | 5 | pass |
| `0x007EFEC0` | - | 32 | 32 | 0 | 0 | 0 | pass |
| `0x007F1DA0` | 158 | 166 | 166 | 8 | 0 | 10 | pass |
| `0x007F2E60` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007F2E80` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007F2F80` | 87 | 90 | 90 | 3 | 0 | 6 | pass |
| `0x007F30F0` | 265 | 268 | 268 | 3 | 0 | 4 | pass |
| `0x007F4FC0` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007F4FE0` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007F5000` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x007F5330` | 88 | 91 | 91 | 3 | 0 | 5 | pass |
| `0x007F54C0` | - | 9 | 9 | 0 | 0 | 7 | pass |
| `0x007F65D0` | 72 | 79 | 79 | 7 | 0 | 1 | pass |
| `0x007F93F0` | 146 | 155 | 155 | 9 | 0 | 5 | pass |
| `0x007FB5A0` | 116 | 123 | 123 | 7 | 0 | 5 | pass |
| `0x007FD840` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x007FD860` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00801870` | - | 57 | 57 | 0 | 0 | 7 | pass |
| `0x008019A0` | - | 22 | 22 | 0 | 0 | 10 | pass |
| `0x008027A0` | 180 | 183 | 183 | 3 | 0 | 9 | pass |
| `0x00802930` | 4 | 4 | 4 | 0 | 0 | 12 | pass |
| `0x00802940` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00802950` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00802960` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x008029B0` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x008065D0` | 4 | 4 | 4 | 0 | 0 | 12 | pass |
| `0x008065E0` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x008065F0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00806600` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x00806DA0` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x00806DB0` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x00807AB0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x00807AC0` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x00807AD0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x00807AE0` | - | 14 | 14 | 0 | 0 | 2 | pass |
| `0x00807AF0` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x00807B00` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x00809F30` | 82 | 85 | 85 | 3 | 0 | 11 | pass |
| `0x0080CB80` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0080CB90` | - | 14 | 14 | 0 | 0 | 2 | pass |
| `0x0080CBA0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0080CBB0` | - | 14 | 14 | 0 | 0 | 2 | pass |
| `0x0080CBC0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0080CBD0` | - | 14 | 14 | 0 | 0 | 2 | pass |
| `0x0080CBE0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0080CBF0` | - | 14 | 14 | 0 | 0 | 2 | pass |
| `0x0080CC00` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0080CC10` | - | 14 | 14 | 0 | 0 | 2 | pass |
| `0x0080CC50` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0080CC60` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x0080CC90` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0080CCA0` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x0080CCB0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0080CCC0` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x0080CD10` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x00814510` | - | 73 | 73 | 0 | 0 | 7 | pass |
| `0x00814680` | - | 57 | 57 | 0 | 0 | 7 | pass |
| `0x00815050` | 274 | 277 | 277 | 3 | 0 | 11 | pass |
| `0x00815200` | - | 57 | 57 | 0 | 0 | 7 | pass |
| `0x00815660` | 111 | 114 | 114 | 3 | 0 | 14 | pass |
| `0x00815890` | - | 77 | 77 | 0 | 0 | 3 | pass |
| `0x00815A50` | - | 69 | 69 | 0 | 0 | 11 | pass |
| `0x00815B50` | - | 87 | 87 | 0 | 0 | 9 | pass |
| `0x00815C00` | - | 87 | 87 | 0 | 0 | 9 | pass |
| `0x00815CB0` | - | 87 | 87 | 0 | 0 | 9 | pass |
| `0x008161F0` | - | 62 | 62 | 0 | 0 | 2 | pass |
| `0x00816350` | - | 57 | 57 | 0 | 0 | 7 | pass |
| `0x0081A050` | - | 29 | 29 | 0 | 0 | 3 | pass |
| `0x0081D710` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x0081DA30` | 15 | 15 | 15 | 0 | 0 | 1 | pass |
| `0x00821BF0` | 103 | 106 | 106 | 3 | 0 | 6 | pass |
| `0x008223A0` | 120 | 123 | 123 | 3 | 0 | 5 | pass |
| `0x00822990` | 39 | 56 | 39 | 0 | 16 | 8 | pass |
| `0x008229D0` | 40 | 64 | 40 | 0 | 24 | 0 | pass |
| `0x00823C10` | 178 | 204 | 178 | 0 | 24 | 4 | pass |
| `0x008267A0` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x00826D30` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x00826EA0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x00829170` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00829180` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x00829190` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x008291A0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x008291B0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x008291C0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00829A90` | 80 | 86 | 86 | 6 | 0 | 10 | pass |
| `0x0082CBF0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0082CC00` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x0082E0C0` | 61 | 80 | 61 | 0 | 16 | 0 | pass |
| `0x008315A0` | 56 | 59 | 59 | 3 | 0 | 5 | pass |
| `0x00831990` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x008319B0` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x00831A30` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x00831FE0` | 82 | 88 | 88 | 6 | 0 | 8 | pass |
| `0x00842ED0` | 22 | 22 | 22 | 0 | 0 | 10 | pass |
| `0x00844DF0` | - | 37 | 37 | 0 | 0 | 11 | pass |
| `0x00845E10` | 61 | 69 | 69 | 8 | 0 | 11 | pass |
| `0x00845F20` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x00848460` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x008485D0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x00849D70` | 110 | 146 | 110 | 0 | 34 | 14 | pass |
| `0x0084BAD0` | 138 | 141 | 141 | 3 | 0 | 3 | pass |
| `0x0084BE70` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x0084BE80` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0084C330` | 53 | 59 | 59 | 6 | 0 | 5 | pass |
| `0x0084E9F0` | 13 | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0084EA10` | 4 | 4 | 4 | 0 | 0 | 12 | pass |
| `0x0084EA20` | 4 | 4 | 4 | 0 | 0 | 12 | pass |
| `0x008508E0` | 74 | 84 | 84 | 10 | 0 | 12 | pass |
| `0x00850940` | 74 | 84 | 84 | 10 | 0 | 12 | pass |
| `0x00857850` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x00857A20` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x00859330` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00859340` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x00859640` | 315 | 373 | 318 | 3 | 53 | 11 | pass |
| `0x0085A930` | 15 | 15 | 15 | 0 | 0 | 1 | pass |
| `0x0085A940` | 13 | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0085A950` | 12 | 12 | 12 | 0 | 0 | 4 | pass |
| `0x0085DD60` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0085DF80` | - | 1 | 1 | 0 | 0 | 15 | pass |
| `0x00861760` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x008617B0` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x00862790` | 11 | 11 | 11 | 0 | 0 | 5 | pass |
| `0x00863000` | 23 | 23 | 23 | 0 | 0 | 9 | pass |
| `0x00863890` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x00863A00` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x008651A0` | 54 | 60 | 60 | 6 | 0 | 4 | pass |
| `0x00866370` | 265 | 271 | 271 | 6 | 0 | 1 | pass |
| `0x00867A80` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x00867BA0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x00867BB0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x00867BC0` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x00867C00` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x00867C10` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00867C20` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x00867C30` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x00867C50` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x00868640` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00868650` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x00868660` | 4 | 4 | 4 | 0 | 0 | 12 | pass |
| `0x00869B90` | 76 | 79 | 79 | 3 | 0 | 1 | pass |
| `0x00869BE0` | 76 | 79 | 79 | 3 | 0 | 1 | pass |
| `0x0086BDC0` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x0086C500` | - | 6 | 6 | 0 | 0 | 10 | pass |
| `0x0086C540` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0086C600` | - | 33 | 33 | 0 | 0 | 15 | pass |
| `0x0086C670` | - | 45 | 45 | 0 | 0 | 3 | pass |
| `0x0086EE80` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x0086EFF0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0086FBD0` | 94 | 100 | 100 | 6 | 0 | 12 | pass |
| `0x008700F0` | 27 | 27 | 27 | 0 | 0 | 5 | pass |
| `0x00870230` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x008703A0` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x00872F40` | 13 | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0087E900` | 40 | 40 | 40 | 0 | 0 | 8 | pass |
| `0x0087EA60` | 71 | 220 | 71 | 0 | 148 | 4 | pass |
| `0x0087ECB0` | 7 | 7 | 7 | 0 | 0 | 9 | pass |
| `0x0087ECC0` | 17 | 17 | 17 | 0 | 0 | 15 | pass |
| `0x0087EE10` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x0087EF80` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x00880520` | 384 | 423 | 384 | 0 | 39 | 9 | pass |
| `0x00887640` | 151 | 197 | 151 | 0 | 45 | 11 | pass |
| `0x00887D90` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x00887F00` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x0088C150` | 72 | 75 | 75 | 3 | 0 | 5 | pass |
| `0x0088C770` | 41 | 172 | 41 | 0 | 128 | 4 | pass |
| `0x0088CFB0` | - | 18 | 18 | 0 | 0 | 14 | pass |
| `0x0088D3B0` | 128 | 131 | 131 | 3 | 0 | 13 | pass |
| `0x0088D930` | 88 | 98 | 98 | 10 | 0 | 14 | pass |
| `0x00899420` | 199 | 202 | 202 | 3 | 0 | 6 | pass |
| `0x0089A8E0` | 412 | 498 | 412 | 0 | 86 | 14 | pass |
| `0x0089AAE0` | 384 | 525 | 384 | 0 | 141 | 3 | pass |
| `0x0089AD20` | 48 | 188 | 48 | 0 | 140 | 4 | pass |
| `0x0089B980` | 198 | 206 | 206 | 8 | 0 | 2 | pass |
| `0x008A1B80` | - | 21 | 21 | 0 | 0 | 11 | pass |
| `0x008A1C40` | - | 29 | 29 | 0 | 0 | 3 | pass |
| `0x008A1CA0` | 81 | 88 | 88 | 7 | 0 | 8 | pass |
| `0x008ABC70` | 13 | 13 | 13 | 0 | 0 | 3 | pass |
| `0x008AD730` | 139 | 147 | 147 | 8 | 0 | 13 | pass |
| `0x008AD7F0` | 7 | 7 | 7 | 0 | 0 | 9 | pass |
| `0x008BBD50` | 13 | 13 | 13 | 0 | 0 | 3 | pass |
| `0x008BBDC0` | 12 | 12 | 12 | 0 | 0 | 4 | pass |
| `0x008C2800` | 7 | 7 | 7 | 0 | 0 | 9 | pass |
| `0x008C2960` | 27 | 27 | 27 | 0 | 0 | 5 | pass |
| `0x008C4E30` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x008CA290` | 66 | 69 | 69 | 3 | 0 | 11 | pass |
| `0x008CA880` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x008CA8D0` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x008CA920` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x008CBE00` | 12 | 12 | 12 | 0 | 0 | 4 | pass |
| `0x008CBE10` | 4 | 4 | 4 | 0 | 0 | 12 | pass |
| `0x008CC0C0` | 8 | 8 | 8 | 0 | 0 | 8 | pass |
| `0x008CCD80` | 8 | 8 | 8 | 0 | 0 | 8 | pass |
| `0x008CD210` | 7 | 7 | 7 | 0 | 0 | 9 | pass |
| `0x008CD2A0` | 14 | 14 | 14 | 0 | 0 | 2 | pass |
| `0x008CD310` | 15 | 15 | 15 | 0 | 0 | 1 | pass |
| `0x008CD320` | 15 | 15 | 15 | 0 | 0 | 1 | pass |
| `0x008CD330` | 15 | 15 | 15 | 0 | 0 | 1 | pass |
| `0x008CD490` | 15 | 15 | 15 | 0 | 0 | 1 | pass |
| `0x008CD4A0` | 15 | 15 | 15 | 0 | 0 | 1 | pass |
| `0x008CD4B0` | 13 | 13 | 13 | 0 | 0 | 3 | pass |
| `0x008CD520` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x008CD560` | 14 | 14 | 14 | 0 | 0 | 2 | pass |
| `0x008CD610` | 337 | 357 | 357 | 20 | 0 | 11 | pass |
| `0x008CD780` | 410 | 420 | 420 | 10 | 0 | 12 | pass |
| `0x008D3700` | 49 | 57 | 57 | 8 | 0 | 7 | pass |
| `0x008E5E50` | 7 | 7 | 7 | 0 | 0 | 9 | pass |
| `0x008E60F0` | 30 | 30 | 30 | 0 | 0 | 2 | pass |
| `0x008E6110` | 14 | 14 | 14 | 0 | 0 | 2 | pass |
| `0x008EC2E0` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x008EC300` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x008EC320` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x008EC340` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x008EC350` | - | 37 | 37 | 0 | 0 | 11 | pass |
| `0x008EC380` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x008EC390` | - | 6 | 6 | 0 | 0 | 10 | pass |
| `0x008EC3B0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x008EC3C0` | - | 14 | 14 | 0 | 0 | 2 | pass |
| `0x008EC3D0` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x008EC3E0` | - | 20 | 20 | 0 | 0 | 12 | pass |
| `0x008ECAE0` | - | 38 | 38 | 0 | 0 | 10 | pass |
| `0x008ECD40` | - | 17 | 17 | 0 | 0 | 15 | pass |
| `0x008ECD60` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x008ECD70` | - | 37 | 37 | 0 | 0 | 11 | pass |
| `0x008ECDA0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x008ECDB0` | - | 7 | 7 | 0 | 0 | 9 | pass |
| `0x008ECDC0` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x008ECDD0` | - | 20 | 20 | 0 | 0 | 12 | pass |
| `0x008ED0D0` | - | 38 | 38 | 0 | 0 | 10 | pass |
| `0x008F0870` | 57 | 60 | 60 | 3 | 0 | 4 | pass |
| `0x008F4420` | 88 | 97 | 97 | 9 | 0 | 15 | pass |
| `0x008F6A10` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x008F7040` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x008F7060` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x008F7B50` | 115 | 118 | 118 | 3 | 0 | 10 | pass |
| `0x008F7BD0` | 192 | 195 | 195 | 3 | 0 | 13 | pass |
| `0x008F7CA0` | 132 | 135 | 135 | 3 | 0 | 9 | pass |
| `0x008F7D30` | 192 | 195 | 195 | 3 | 0 | 13 | pass |
| `0x008F7E90` | 192 | 195 | 195 | 3 | 0 | 13 | pass |
| `0x008FAD10` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x008FAE80` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x008FEDF0` | 528 | 531 | 531 | 3 | 0 | 13 | pass |
| `0x00905BB0` | 30 | 30 | 30 | 0 | 0 | 2 | pass |
| `0x00906DF0` | 17 | 17 | 17 | 0 | 0 | 15 | pass |
| `0x00906E90` | 21 | 21 | 21 | 0 | 0 | 11 | pass |
| `0x00906EB0` | 21 | 21 | 21 | 0 | 0 | 11 | pass |
| `0x00906ED0` | 28 | 28 | 28 | 0 | 0 | 4 | pass |
| `0x00906F20` | 21 | 21 | 21 | 0 | 0 | 11 | pass |
| `0x00906F40` | 21 | 21 | 21 | 0 | 0 | 11 | pass |
| `0x00906F60` | 28 | 28 | 28 | 0 | 0 | 4 | pass |
| `0x00907010` | 24 | 24 | 24 | 0 | 0 | 8 | pass |
| `0x00907030` | 30 | 30 | 30 | 0 | 0 | 2 | pass |
| `0x00907050` | 23 | 23 | 23 | 0 | 0 | 9 | pass |
| `0x00907070` | 31 | 31 | 31 | 0 | 0 | 1 | pass |
| `0x00907230` | 26 | 26 | 26 | 0 | 0 | 6 | pass |
| `0x00907250` | 20 | 20 | 20 | 0 | 0 | 12 | pass |
| `0x00907270` | 5 | 5 | 5 | 0 | 0 | 11 | pass |
| `0x009072F0` | - | 5 | 5 | 0 | 0 | 11 | pass |
| `0x00909BC0` | 12 | 12 | 12 | 0 | 0 | 4 | pass |
| `0x00909BD0` | 23 | 23 | 23 | 0 | 0 | 9 | pass |
| `0x00909EA0` | 12 | 12 | 12 | 0 | 0 | 4 | pass |
| `0x0090B560` | 12 | 12 | 12 | 0 | 0 | 4 | pass |
| `0x0090B570` | 19 | 19 | 19 | 0 | 0 | 13 | pass |
| `0x0090D900` | 21 | 21 | 21 | 0 | 0 | 11 | pass |
| `0x0090D940` | 14 | 14 | 14 | 0 | 0 | 2 | pass |
| `0x0090D950` | 23 | 23 | 23 | 0 | 0 | 9 | pass |
| `0x0090D970` | 17 | 17 | 17 | 0 | 0 | 15 | pass |
| `0x0090E350` | 17 | 17 | 17 | 0 | 0 | 15 | pass |
| `0x0090EF90` | 27 | 27 | 27 | 0 | 0 | 5 | pass |
| `0x0090F030` | 11 | 11 | 11 | 0 | 0 | 5 | pass |
| `0x0090F040` | 21 | 21 | 21 | 0 | 0 | 11 | pass |
| `0x0090F080` | 38 | 38 | 38 | 0 | 0 | 10 | pass |
| `0x0090F0B0` | 38 | 38 | 38 | 0 | 0 | 10 | pass |
| `0x0090F190` | 12 | 12 | 12 | 0 | 0 | 4 | pass |
| `0x0090F1C0` | 27 | 27 | 27 | 0 | 0 | 5 | pass |
| `0x0090F1F0` | 28 | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0090FEF0` | 12 | 12 | 12 | 0 | 0 | 4 | pass |
| `0x00910000` | 23 | 23 | 23 | 0 | 0 | 9 | pass |
| `0x00916860` | 10 | 10 | 10 | 0 | 0 | 6 | pass |
| `0x00BA9720` | - | 55 | 55 | 0 | 0 | 9 | pass |
| `0x00BA9A90` | 204 | 207 | 207 | 3 | 0 | 1 | pass |
| `0x00BA9D90` | 239 | 242 | 242 | 3 | 0 | 14 | pass |
| `0x00BA9EC0` | 234 | 259 | 234 | 0 | 23 | 13 | pass |
| `0x00BAACB0` | 208 | 232 | 208 | 0 | 24 | 8 | pass |
| `0x00BAB020` | 11 | 10 | 10 | 0 | 0 | 6 | pass (tail `0x00BAFFB0`) |
| `0x00BAC3A0` | 189 | 223 | 223 | 10 | 0 | 1 | pass |
| `0x00BAC530` | 192 | 226 | 226 | 7 | 0 | 14 | pass |
| `0x00BAD410` | 219 | 248 | 219 | 0 | 28 | 8 | pass |
| `0x00BAD8A0` | 169 | 188 | 169 | 0 | 16 | 4 | pass |
| `0x00BAE930` | 122 | 125 | 125 | 3 | 0 | 3 | pass |
| `0x00BAFF90` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x00BAFFF0` | 187 | 224 | 187 | 0 | 36 | 0 | pass |
| `0x00BB3110` | 64 | 72 | 72 | 8 | 0 | 8 | pass |
| `0x00BB4750` | 113 | 114 | 114 | 1 | 0 | 14 | pass |
| `0x00BB89E0` | 50 | 53 | 53 | 3 | 0 | 11 | pass |
| `0x00BB8AF0` | 96 | 148 | 96 | 0 | 52 | 12 | pass |
| `0x00BB8C70` | 51 | 168 | 51 | 0 | 116 | 8 | pass |
| `0x00BB9A60` | 222 | 228 | 228 | 6 | 0 | 12 | pass |
| `0x00BB9DB0` | 295 | 331 | 295 | 0 | 35 | 5 | pass |
| `0x00BBC9D0` | 49 | 76 | 49 | 0 | 24 | 4 | pass |
| `0x00BBDE50` | 219 | 225 | 225 | 6 | 0 | 15 | pass |
| `0x00BBE080` | 219 | 225 | 225 | 6 | 0 | 15 | pass |
| `0x00BC5160` | 66 | 69 | 69 | 3 | 0 | 11 | pass |
