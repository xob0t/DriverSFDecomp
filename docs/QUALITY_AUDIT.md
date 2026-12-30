## Audit results

176 TUs, 685 files, 135,772 lines, 5,425 annotations, 5,425 progress records.
293/293 SIZE boundaries verified (snapshot + AOT). 171/171 marked TUs documented, 2,606 physical markers (4,262 counted across TUs).
26 pointer candidates, 18 review rows, 22 layout, 4 debt, 0 unreviewed, 0 hardcoded addresses, 0 hygiene warnings, 0 errors.

### Physical occurrences

| Marker | Count |
|---|---:|
| assume | 4 |
| dead | 0 |
| dtor | 323 |
| float_control | 2 |
| forceinline | 733 |
| helper | 72 |
| intrinsic | 27 |
| ipa | 180 |
| noinline | 509 |
| optimize | 12 |
| read | 3 |
| rw | 68 |
| size | 293 |
| stl | 40 |
| trap | 9 |
| union | 51 |
| variadic_ctor | 3 |
| volatile | 272 |
| write | 5 |

### Translation units

Counts include reachable project headers once per TU. Shared headers appear in multiple rows. Density counts all markers including SIZE per 100 annotated functions. Pointer counts include reviewed layout operations. A dash means no registry row is required.

| TU under `decomp/src` | Functions | Pointers | SIZE | Markers | Per 100 | REMATCH |
|---|---:|---:|---:|---:|---:|---|
| `ai/ai_path_manager_stuck.cpp` | 45 | 0 | 2 | 52 | 115.6 | yes |
| `ai/ai_small_leaves.cpp` | 68 | 3 | 1 | 33 | 48.5 | yes |
| `ai/ai_vehicle_pathfinder.cpp` | 79 | 0 | 0 | 37 | 46.8 | yes |
| `ai/ai_vehicle_traffic_leaves.cpp` | 4 | 0 | 0 | 4 | 100.0 | yes |
| `audio/audio_manager.cpp` | 49 | 2 | 1 | 9 | 18.4 | yes |
| `audio/audio_small_leaves.cpp` | 39 | 0 | 0 | 4 | 10.3 | yes |
| `audio/audio_subsystems.cpp` | 53 | 0 | 4 | 19 | 35.8 | yes |
| `audio/commentary_event_accessors.cpp` | 5 | 0 | 0 | 34 | 680.0 | yes |
| `audio/commentary_liab_leaves.cpp` | 7 | 0 | 0 | 32 | 457.1 | yes |
| `audio/commentary_manager_core.cpp` | 44 | 0 | 5 | 47 | 106.8 | yes |
| `audio/dialogs_leaderboard_oneshot.cpp` | 45 | 0 | 5 | 20 | 44.4 | yes |
| `audio/particle_sound_median.cpp` | 1 | 3 | 0 | 18 | 1800.0 | yes |
| `audio/sim120hz_audio_bridge.cpp` | 47 | 0 | 2 | 38 | 80.9 | yes |
| `audio/speech_particle_commentary.cpp` | 47 | 3 | 2 | 24 | 51.1 | yes |
| `camera/camera.cpp` | 54 | 0 | 1 | 31 | 57.4 | yes |
| `camera/camera_controller_scene.cpp` | 42 | 0 | 1 | 23 | 54.8 | yes |
| `camera/camera_scene_cross_tu.cpp` | 2 | 0 | 0 | 19 | 950.0 | yes |
| `camera/camera_system.cpp` | 21 | 0 | 0 | 25 | 119.0 | yes |
| `citylock/citylock_active_barrier.cpp` | 1 | 0 | 0 | 20 | 2000.0 | yes |
| `citylock/citylock_barrier_builder.cpp` | 1 | 0 | 0 | 20 | 2000.0 | yes |
| `citylock/citylock_barriers.cpp` | 68 | 0 | 2 | 27 | 39.7 | yes |
| `citylock/route_arrow_array.cpp` | 2 | 0 | 0 | 11 | 550.0 | yes |
| `citylock/route_arrows_tracking.cpp` | 46 | 0 | 3 | 18 | 39.1 | yes |
| `cockpit/cockpit_occupant.cpp` | 49 | 1 | 8 | 40 | 81.6 | yes |
| `cockpit/pedestrian_accessories.cpp` | 9 | 0 | 0 | 23 | 255.6 | yes |
| `common/chunk_rng_str_leaves.cpp` | 15 | 0 | 1 | 8 | 53.3 | yes |
| `common/chunk_str_math_leaves.cpp` | 26 | 0 | 2 | 16 | 61.5 | yes |
| `common/core_flow_cutscene_leaves.cpp` | 39 | 0 | 8 | 20 | 51.3 | yes |
| `common/core_math_1hop.cpp` | 4 | 0 | 1 | 16 | 400.0 | yes |
| `common/core_math_band_leaves.cpp` | 36 | 0 | 0 | 8 | 22.2 | yes |
| `common/core_math_leaves.cpp` | 11 | 0 | 0 | 48 | 436.4 | yes |
| `common/core_utils_leaves.cpp` | 35 | 0 | 3 | 23 | 65.7 | yes |
| `common/lua_cb_race_infra_leaves.cpp` | 32 | 0 | 2 | 23 | 71.9 | yes |
| `common/mat4_identity_leaf.cpp` | 1 | 0 | 0 | 2 | 200.0 | yes |
| `common/misc_high_fanin_leaves.cpp` | 26 | 0 | 2 | 14 | 53.8 | yes |
| `common/non_icf_stubs_leaves.cpp` | 14 | 0 | 0 | 40 | 285.7 | yes |
| `common/vcall_two_hop_leaves.cpp` | 14 | 0 | 1 | 4 | 28.6 | yes |
| `common/zlib_core_leaves.cpp` | 18 | 0 | 1 | 20 | 111.1 | yes |
| `core/calibration_core.cpp` | 4 | 0 | 0 | 0 | 0.0 | - |
| `core/core_input_scheduler_leaves.cpp` | 36 | 0 | 0 | 11 | 30.6 | yes |
| `core/engine_service_trivial_dtors.cpp` | 13 | 0 | 0 | 49 | 376.9 | yes |
| `core/gear_core.cpp` | 64 | 2 | 0 | 77 | 120.3 | yes |
| `core/vehicle_shadow_engine_slots.cpp` | 61 | 0 | 4 | 54 | 88.5 | yes |
| `cutscene/cutscene_director_audio.cpp` | 44 | 3 | 4 | 60 | 136.4 | yes |
| `cutscene/cutscene_track_core.cpp` | 51 | 0 | 2 | 29 | 56.9 | yes |
| `cutscene/cutscene_track_types.cpp` | 50 | 0 | 2 | 43 | 86.0 | yes |
| `fx/dynamic_light_pool.cpp` | 42 | 0 | 2 | 24 | 57.1 | yes |
| `fx/particle_explosions.cpp` | 48 | 3 | 0 | 30 | 62.5 | yes |
| `fx/shift_input_particle_leaves.cpp` | 8 | 3 | 0 | 11 | 137.5 | yes |
| `lua/lua_host.cpp` | 47 | 0 | 0 | 12 | 25.5 | yes |
| `lua/lua_markers_props.cpp` | 48 | 0 | 4 | 44 | 91.7 | yes |
| `lua/lua_modules_felony_shop.cpp` | 48 | 0 | 0 | 24 | 50.0 | yes |
| `lua/lua_race_atlas_modules.cpp` | 59 | 0 | 0 | 17 | 28.8 | yes |
| `lua/lua_spawn_routes_modules.cpp` | 48 | 0 | 0 | 38 | 79.2 | yes |
| `lua/lua_spool_props_modules.cpp` | 47 | 0 | 0 | 44 | 93.6 | yes |
| `minimap/minimap_citylock_zap_small_leaves.cpp` | 19 | 0 | 0 | 5 | 26.3 | yes |
| `minimap/minimap_marker_manager.cpp` | 86 | 0 | 2 | 19 | 22.1 | yes |
| `minimap/minimap_mspace.cpp` | 69 | 0 | 25 | 51 | 73.9 | yes |
| `minimap/pip_civilian_traffic.cpp` | 51 | 0 | 5 | 45 | 88.2 | yes |
| `minimap/traffic_lane_movie.cpp` | 58 | 0 | 1 | 37 | 63.8 | yes |
| `minimap/traffic_lane_reset.cpp` | 13 | 0 | 0 | 25 | 192.3 | yes |
| `minimap/traffic_road_selector.cpp` | 50 | 0 | 5 | 48 | 96.0 | yes |
| `network/async_net_ui_replay_1hop.cpp` | 6 | 0 | 0 | 3 | 50.0 | yes |
| `network/mood_loading_online_error.cpp` | 48 | 1 | 6 | 60 | 125.0 | yes |
| `network/network_event_sno.cpp` | 59 | 0 | 3 | 45 | 76.3 | yes |
| `network/network_small_leaves.cpp` | 56 | 0 | 2 | 5 | 8.9 | yes |
| `network/online_session_base.cpp` | 63 | 0 | 1 | 34 | 54.0 | yes |
| `network/orbit_string_online_access.cpp` | 49 | 2 | 13 | 78 | 159.2 | yes |
| `network/party_bus_manager.cpp` | 28 | 0 | 5 | 7 | 25.0 | yes |
| `network/sno_snv_managers.cpp` | 50 | 0 | 2 | 33 | 66.0 | yes |
| `network/snv_mgr_leaves.cpp` | 5 | 0 | 2 | 14 | 280.0 | yes |
| `network/snv_vehicle.cpp` | 1 | 0 | 0 | 26 | 2600.0 | yes |
| `network/traffic_event_ids.cpp` | 3 | 0 | 0 | 33 | 1100.0 | yes |
| `profile/input_control_sets.cpp` | 37 | 0 | 13 | 16 | 43.2 | yes |
| `profile/profile_device_task.cpp` | 1 | 0 | 0 | 2 | 200.0 | yes |
| `profile/profile_ext.cpp` | 46 | 0 | 0 | 22 | 47.8 | yes |
| `profile/profile_manager.cpp` | 38 | 0 | 0 | 2 | 5.3 | yes |
| `profile/profile_task_leaves.cpp` | 6 | 0 | 0 | 11 | 183.3 | yes |
| `render/d3d9_primitive_type.cpp` | 1 | 0 | 1 | 11 | 1100.0 | yes |
| `render/d3d9_profiler.cpp` | 4 | 0 | 1 | 4 | 100.0 | yes |
| `render/d3d9_recycle_pool_ops.cpp` | 4 | 0 | 2 | 6 | 150.0 | yes |
| `render/d3d9_state_and_display_modes.cpp` | 17 | 0 | 0 | 35 | 205.9 | yes |
| `render/d3d9_texture_and_vertex_decl.cpp` | 5 | 0 | 0 | 4 | 80.0 | yes |
| `render/graphics_manager_core.cpp` | 70 | 0 | 5 | 35 | 50.0 | yes |
| `render/graphics_resource_mgr.cpp` | 49 | 1 | 5 | 81 | 165.3 | yes |
| `render/render_d3d_leaves.cpp` | 19 | 0 | 1 | 5 | 26.3 | yes |
| `render/render_small_leaves.cpp` | 38 | 0 | 5 | 14 | 36.8 | yes |
| `render/renderer_math_params.cpp` | 62 | 1 | 2 | 25 | 40.3 | yes |
| `render/scene_render_view.cpp` | 43 | 1 | 0 | 21 | 48.8 | yes |
| `replay/film_director_ui.cpp` | 42 | 0 | 1 | 12 | 28.6 | yes |
| `replay/replay_core.cpp` | 5 | 0 | 0 | 0 | 0.0 | - |
| `replay/replay_director_leaves.cpp` | 19 | 0 | 2 | 7 | 36.8 | yes |
| `replay/replay_game_state.cpp` | 61 | 0 | 1 | 17 | 27.9 | yes |
| `replay/replay_gameplay_leaves.cpp` | 35 | 0 | 2 | 12 | 34.3 | yes |
| `replay/replay_spooler_snap.cpp` | 35 | 0 | 0 | 7 | 20.0 | yes |
| `replay/replay_stream.cpp` | 27 | 2 | 0 | 4 | 14.8 | yes |
| `replay/replay_system.cpp` | 19 | 0 | 0 | 1 | 5.3 | yes |
| `replay/replay_system_leaves.cpp` | 6 | 0 | 1 | 4 | 66.7 | yes |
| `replay/replay_ui_player_leaves.cpp` | 7 | 0 | 3 | 7 | 100.0 | yes |
| `replay/replay_vehicle.cpp` | 24 | 0 | 1 | 6 | 25.0 | yes |
| `replay/replay_vehicle_leaves.cpp` | 5 | 0 | 0 | 3 | 60.0 | yes |
| `scoring/flow_states_scoring.cpp` | 102 | 0 | 6 | 55 | 53.9 | yes |
| `scoring/flow_states_tail.cpp` | 51 | 0 | 0 | 69 | 135.3 | yes |
| `scoring/player_gameplay.cpp` | 47 | 1 | 3 | 15 | 31.9 | yes |
| `scoring/scoring_profile_replay_small_leaves.cpp` | 2 | 0 | 0 | 7 | 350.0 | yes |
| `ui/frontend_singleplayer_hud.cpp` | 48 | 0 | 2 | 22 | 45.8 | yes |
| `ui/garage_frontend.cpp` | 56 | 0 | 2 | 39 | 69.6 | yes |
| `ui/menu_controller_ops.cpp` | 49 | 0 | 2 | 27 | 55.1 | yes |
| `ui/mmdk_math.cpp` | 42 | 0 | 0 | 11 | 26.2 | yes |
| `ui/mmdk_menu_controller.cpp` | 48 | 0 | 1 | 24 | 50.0 | yes |
| `ui/mmdk_ui_helpers.cpp` | 28 | 0 | 1 | 3 | 10.7 | yes |
| `ui/multiplayer_online_hud.cpp` | 53 | 0 | 1 | 38 | 71.7 | yes |
| `ui/singleplayer_hud_online.cpp` | 48 | 0 | 2 | 71 | 147.9 | yes |
| `ui/ui_font_dialog.cpp` | 56 | 0 | 1 | 31 | 55.4 | yes |
| `ui/ui_hud_leaves.cpp` | 19 | 0 | 1 | 7 | 36.8 | yes |
| `ui/ui_hud_leaves_w8b.cpp` | 7 | 0 | 0 | 0 | 0.0 | - |
| `ui/ui_screens_leaves.cpp` | 17 | 0 | 3 | 10 | 58.8 | yes |
| `ui/ui_text_and_atlas.cpp` | 19 | 0 | 0 | 12 | 63.2 | yes |
| `vehicle/dynamic_vehicle_actor_leaves_p2.cpp` | 22 | 0 | 0 | 5 | 22.7 | yes |
| `vehicle/felony_events_lists.cpp` | 35 | 0 | 6 | 18 | 51.4 | yes |
| `vehicle/felony_vehicle_core.cpp` | 6 | 0 | 0 | 0 | 0.0 | - |
| `vehicle/game_vehicle_core.cpp` | 54 | 0 | 0 | 15 | 27.8 | yes |
| `vehicle/game_vehicle_ext.cpp` | 58 | 0 | 2 | 25 | 43.1 | yes |
| `vehicle/game_vehicle_kinematics.cpp` | 64 | 0 | 1 | 26 | 40.6 | yes |
| `vehicle/game_vehicle_leaves.cpp` | 11 | 0 | 0 | 0 | 0.0 | - |
| `vehicle/game_vehicle_leaves_p2.cpp` | 41 | 0 | 0 | 7 | 17.1 | yes |
| `vehicle/lane_track_trajectory.cpp` | 44 | 0 | 2 | 32 | 72.7 | yes |
| `vehicle/lane_track_trajectory_entries.cpp` | 2 | 0 | 0 | 29 | 1450.0 | yes |
| `vehicle/player_analysis_felony.cpp` | 49 | 0 | 2 | 24 | 49.0 | yes |
| `vehicle/traffic_spooler_leaves.cpp` | 17 | 0 | 2 | 6 | 35.3 | yes |
| `vehicle/vehicle_1hop.cpp` | 16 | 0 | 1 | 15 | 93.8 | yes |
| `vehicle/vehicle_actors_leaves.cpp` | 27 | 0 | 1 | 21 | 77.8 | yes |
| `vehicle/vehicle_containers_leaves.cpp` | 22 | 0 | 4 | 12 | 54.5 | yes |
| `vehicle/vehicle_manager_leaves.cpp` | 10 | 0 | 1 | 17 | 170.0 | yes |
| `vehicle/vehicle_pool_route_leaves.cpp` | 11 | 0 | 1 | 11 | 100.0 | yes |
| `vehicle/vehicle_sim_anchor_getters.cpp` | 3 | 0 | 0 | 103 | 3433.3 | yes |
| `vehicle/vehicle_sim_arbiter.cpp` | 43 | 0 | 8 | 195 | 453.5 | yes |
| `vehicle/vehicle_small_leaves.cpp` | 84 | 0 | 0 | 40 | 47.6 | yes |
| `vehicle/vehicle_spatial_grid_leaves.cpp` | 33 | 0 | 5 | 16 | 48.5 | yes |
| `vehicle/vehicle_spec_vsct.cpp` | 53 | 0 | 9 | 29 | 54.7 | yes |
| `vehicle/vehicle_swap_leaves.cpp` | 18 | 0 | 1 | 12 | 66.7 | yes |
| `world/assist_manager_ctor.cpp` | 1 | 0 | 0 | 30 | 3000.0 | yes |
| `world/atrd_record.cpp` | 1 | 0 | 0 | 30 | 3000.0 | yes |
| `world/chunk_providers_async.cpp` | 47 | 0 | 4 | 45 | 95.7 | yes |
| `world/chunk_providers_audio.cpp` | 43 | 4 | 1 | 40 | 93.0 | yes |
| `world/chunk_providers_prop_bill.cpp` | 45 | 0 | 2 | 77 | 171.1 | yes |
| `world/hinf_prop_system.cpp` | 46 | 1 | 2 | 37 | 80.4 | yes |
| `world/orphanage_assist.cpp` | 43 | 0 | 3 | 36 | 83.7 | yes |
| `world/runtime_prop_fragments.cpp` | 48 | 1 | 2 | 70 | 145.8 | yes |
| `world/skydome_animated_prop.cpp` | 46 | 0 | 3 | 57 | 123.9 | yes |
| `world/speech_chunk_data.cpp` | 2 | 2 | 0 | 34 | 1700.0 | yes |
| `world/spool_package_capacity.cpp` | 7 | 0 | 0 | 7 | 100.0 | yes |
| `world/world_cutscene_fx_1hop.cpp` | 4 | 0 | 0 | 6 | 150.0 | yes |
| `world/world_small_leaves.cpp` | 20 | 0 | 0 | 21 | 105.0 | yes |
| `world/world_streaming.cpp` | 49 | 0 | 3 | 50 | 102.0 | yes |
| `zap/ability_leaves.cpp` | 10 | 0 | 0 | 4 | 40.0 | yes |
| `zap/citylock_autopilot.cpp` | 25 | 0 | 0 | 11 | 44.0 | yes |
| `zap/ghost_car_leaves.cpp` | 5 | 0 | 0 | 10 | 200.0 | yes |
| `zap/player_vehicle_mgr_leaves.cpp` | 8 | 0 | 0 | 2 | 25.0 | yes |
| `zap/player_zap_controller.cpp` | 30 | 0 | 0 | 8 | 26.7 | yes |
| `zap/zap_attack_shield.cpp` | 22 | 0 | 0 | 18 | 81.8 | yes |
| `zap/zap_camera_ctrls.cpp` | 23 | 0 | 0 | 16 | 69.6 | yes |
| `zap/zap_controller_band_leaves.cpp` | 25 | 0 | 0 | 6 | 24.0 | yes |
| `zap/zap_core.cpp` | 12 | 0 | 0 | 5 | 41.7 | yes |
| `zap/zap_core_extended.cpp` | 34 | 0 | 1 | 36 | 105.9 | yes |
| `zap/zap_events_tasks.cpp` | 25 | 0 | 0 | 22 | 88.0 | yes |
| `zap/zap_facade_leaves.cpp` | 10 | 0 | 0 | 2 | 20.0 | yes |
| `zap/zap_gameplay_1hop.cpp` | 7 | 0 | 1 | 14 | 200.0 | yes |
| `zap/zap_input_controller.cpp` | 27 | 0 | 2 | 5 | 18.5 | yes |
| `zap/zap_lists_settings.cpp` | 17 | 0 | 0 | 6 | 35.3 | yes |
| `zap/zap_math_settings_leaves.cpp` | 4 | 0 | 0 | 2 | 50.0 | yes |
| `zap/zap_selector_spawn.cpp` | 16 | 0 | 2 | 13 | 81.2 | yes |
| `zap/zap_state.cpp` | 11 | 0 | 2 | 8 | 72.7 | yes |
| `zap/zap_transition_enter_l0.cpp` | 25 | 0 | 0 | 29 | 116.0 | yes |
| `zap/zap_transition_tasks_l5.cpp` | 4 | 0 | 0 | 19 | 475.0 | yes |
| `zap/zap_visual_controller.cpp` | 12 | 0 | 0 | 8 | 66.7 | yes |

### Pointer review

| File and line | Classification | Reason |
|---|---|---|
| `decomp/include/cutscene/CutsceneDirectorAudio.h:420` | debt | GetKeyPayload uses the runtime byte stride and duplicates the +8 offset of CutsceneKeyframeEntry::m_values. The nominal 12-byte entry only fits one component. |
| `decomp/include/fx/ParticleSystemDesc.h:175` | layout | Each destination starts from the complete 0x490-byte descriptor. The checked offsetof values 0x190, 0x1D0 and 0x190 plus the respective 0x40, 0x20 and 0x110 byte copies end exactly at the density, gravity and render boundaries (0x1D0, 0x1F0 and 0x2A0). |
| `decomp/include/fx/ParticleSystemDesc.h:180` | layout | Each destination starts from the complete 0x490-byte descriptor. The checked offsetof values 0x190, 0x1D0 and 0x190 plus the respective 0x40, 0x20 and 0x110 byte copies end exactly at the density, gravity and render boundaries (0x1D0, 0x1F0 and 0x2A0). |
| `decomp/include/fx/ParticleSystemDesc.h:185` | layout | Each destination starts from the complete 0x490-byte descriptor. The checked offsetof values 0x190, 0x1D0 and 0x190 plus the respective 0x40, 0x20 and 0x110 byte copies end exactly at the density, gravity and render boundaries (0x1D0, 0x1F0 and 0x2A0). |
| `decomp/include/network/OrbitStringOnlineAccess.h:50` | layout | Allocate advances one checked four-byte OrbitStringHeader. Header subtracts one from the character pointer after callers exclude the empty sentinel. |
| `decomp/include/network/OrbitStringOnlineAccess.h:57` | layout | Allocate advances one checked four-byte OrbitStringHeader. Header subtracts one from the character pointer after callers exclude the empty sentinel. |
| `decomp/include/world/ChunkProvidersAudio.h:240` | layout | GetTypeBegin and GetTypeEnd add offsets t and t+1 to the same ATRD chunk base. Both index reads need t <= 18. |
| `decomp/include/world/ChunkProvidersAudio.h:251` | layout | GetTypeBegin and GetTypeEnd add offsets t and t+1 to the same ATRD chunk base. Both index reads need t <= 18. |
| `decomp/include/world/HinfPropSystem.h:512` | layout | RuntimePropPoolList::PushBack advances the current head one intrusive node after placement construction when free_count is zero. |
| `decomp/src/audio/audio_manager.cpp:554` | layout | CAkFilePackageLUT::Setup advances headerData past AkFilePackageHeader, m_languageMapSize, and m_soundBanksLutSize after validating headerSize against the sum of all header and LUT section sizes. |
| `decomp/src/audio/audio_manager.cpp:556` | layout | CAkFilePackageLUT::Setup advances headerData past AkFilePackageHeader, m_languageMapSize, and m_soundBanksLutSize after validating headerSize against the sum of all header and LUT section sizes. |
| `decomp/src/cockpit/cockpit_occupant.cpp:339` | layout | GetEntryPtr adds a signed byte offset to the animation table base and returns null for zero. |
| `decomp/src/core/gear_core.cpp:23` | debt | Unannotated GearHashDevice_DtorInternal passes two raw words to Gear_OpaqueExternal. The x86 model implies a vptr at +0 and declares no storage at +4. |
| `decomp/src/core/gear_core.cpp:24` | debt | Unannotated GearHashDevice_DtorInternal passes two raw words to Gear_OpaqueExternal. The x86 model implies a vptr at +0 and declares no storage at +4. |
| `decomp/src/cutscene/cutscene_director_audio.cpp:197` | layout | Skip the preloaded file's 32-bit count word to reach the first offset. |
| `decomp/src/cutscene/cutscene_director_audio.cpp:334` | layout | Add the selected byte offset to the preloaded file base. The following offset supplies the exclusive end. |
| `decomp/src/network/mood_loading_online_error.cpp:732` | debt | GetCapacity at 0x004A3420 returns zero for the sentinel and otherwise duplicates the four-byte prefix read outside the typed header. |
| `decomp/src/render/graphics_resource_mgr.cpp:745` | layout | ResolveInPlaceAny receives an eight-byte texture UID. The second copy writes the four-byte sentinel at offsetof(ResolvedHandle, sentinel), immediately after the x86 pointer. |
| `decomp/src/render/renderer_math_params.cpp:356` | layout | Advance one checked 0x24-byte ShaderParamBlock and align the value array to 16 bytes in the frame arena. |
| `decomp/src/render/scene_render_view.cpp:205` | layout | PatchOffsets adds the head offset to the list base and saves the next link before overwriting the current record. |
| `decomp/src/replay/replay_stream.cpp:358` | layout | ServiceWrite advances the flush address by one completed 0x8000-byte block. The 0x40000 and 0x80000 byte rings start at the base and require at most one subtraction before pointer conversion. |
| `decomp/src/replay/replay_stream.cpp:359` | layout | ServiceWrite advances the flush address by one completed 0x8000-byte block. The 0x40000 and 0x80000 byte rings start at the base and require at most one subtraction before pointer conversion. |
| `decomp/src/scoring/player_gameplay.cpp:206` | layout | Pack copies bytes 1 through 3 of the local high word into payload bytes 4 through 6 on little-endian x86. |
| `decomp/src/world/chunk_providers_audio.cpp:159` | layout | FindRangeByUid adds each ASRD offset to its own entry. The exclusive end requires a readable successor. |
| `decomp/src/world/chunk_providers_audio.cpp:161` | layout | FindRangeByUid adds each ASRD offset to its own entry. The exclusive end requires a readable successor. |
| `decomp/src/world/runtime_prop_fragments.cpp:165` | layout | AttachedPropList::PushBack advances the current head one intrusive node after placement construction when free_count is zero. |

### Boundary evidence

Verified spans across 97 files total 36,520 bytes. They contain 32,080 reachable bytes, 811 gap bytes, 106 switch alignment bytes and 3,523 switch data bytes. Trailing padding (2,040) and external target bytes (401) are excluded. The 246 indexed entries contribute 30,363 AOT bytes. Unindexed spans contribute 1,186 bytes.

All lengths are bytes. Code runs through the last reachable instruction, including internal gaps. Switch data excludes the gap to its four-byte alignment. Pad counts trailing `CC` bytes up to the next 16-byte boundary. A dash in AOT means the VA is absent.

| VA | AOT | SIZE | Code | Gap | Switch data | Pad | Result |
|---|---:|---:|---:|---:|---:|---:|---|
| `0x00403900` | 108 | 115 | 115 | 7 | 0 | 13 | pass |
| `0x00407000` | 79 | 82 | 82 | 3 | 0 | 14 | pass |
| `0x00415C70` | 213 | 216 | 216 | 3 | 0 | 8 | pass |
| `0x00416E20` | 57 | 84 | 57 | 0 | 24 | 12 | pass |
| `0x0043D5E0` | 133 | 152 | 133 | 0 | 16 | 8 | pass |
| `0x00484020` | - | 5 | 5 | 0 | 0 | 11 | pass |
| `0x00487540` | 196 | 206 | 206 | 10 | 0 | 2 | pass |
| `0x00488990` | 73 | 152 | 73 | 0 | 76 | 8 | pass |
| `0x00488F00` | 158 | 30 | 30 | 0 | 0 | 2 | pass (tail `0x00488CB0`) |
| `0x00488F90` | 171 | 30 | 30 | 0 | 0 | 2 | pass (tail `0x00488D30`) |
| `0x00489B00` | 133 | 212 | 133 | 0 | 76 | 12 | pass |
| `0x00489BE0` | 133 | 212 | 133 | 0 | 76 | 12 | pass |
| `0x0048C630` | 111 | 117 | 117 | 6 | 0 | 11 | pass |
| `0x0048D060` | 177 | 180 | 180 | 3 | 0 | 12 | pass |
| `0x0048E440` | 160 | 30 | 30 | 0 | 0 | 2 | pass (tail `0x0048E320`) |
| `0x00494390` | 185 | 189 | 189 | 4 | 0 | 3 | pass |
| `0x004A0AC0` | 206 | 209 | 209 | 3 | 0 | 15 | pass |
| `0x004A0D60` | 92 | 95 | 95 | 3 | 0 | 1 | pass |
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
| `0x0050D080` | - | 22 | 22 | 0 | 0 | 10 | pass |
| `0x0050F410` | 254 | 260 | 260 | 6 | 0 | 12 | pass |
| `0x00535ED0` | 83 | 92 | 92 | 9 | 0 | 4 | pass |
| `0x005361A0` | 55 | 63 | 63 | 8 | 0 | 1 | pass |
| `0x00536490` | 110 | 118 | 118 | 8 | 0 | 10 | pass |
| `0x0053A330` | 104 | 107 | 107 | 3 | 0 | 5 | pass |
| `0x0053C060` | 31 | 40 | 40 | 9 | 0 | 8 | pass |
| `0x00556F10` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x00563EC0` | 103 | 106 | 106 | 3 | 0 | 6 | pass |
| `0x00564330` | 161 | 171 | 171 | 10 | 0 | 5 | pass |
| `0x005668E0` | 161 | 171 | 171 | 10 | 0 | 5 | pass |
| `0x005669B0` | 174 | 177 | 177 | 3 | 0 | 15 | pass |
| `0x00566BE0` | 179 | 182 | 182 | 3 | 0 | 10 | pass |
| `0x00566CC0` | 161 | 171 | 171 | 10 | 0 | 5 | pass |
| `0x00566D90` | 174 | 177 | 177 | 3 | 0 | 15 | pass |
| `0x00567840` | 92 | 95 | 95 | 3 | 0 | 1 | pass |
| `0x005805F0` | 82 | 85 | 85 | 3 | 0 | 11 | pass |
| `0x00583E70` | 180 | 183 | 183 | 3 | 0 | 9 | pass |
| `0x00583F30` | 73 | 76 | 76 | 3 | 0 | 4 | pass |
| `0x00588550` | 97 | 116 | 97 | 0 | 16 | 12 | pass |
| `0x005892E0` | 90 | 97 | 97 | 7 | 0 | 15 | pass |
| `0x00592080` | 110 | 116 | 116 | 6 | 0 | 12 | pass |
| `0x00592100` | 91 | 97 | 97 | 6 | 0 | 15 | pass |
| `0x00592400` | 73 | 76 | 76 | 3 | 0 | 4 | pass |
| `0x00596060` | 77 | 80 | 80 | 3 | 0 | 0 | pass |
| `0x00596130` | 130 | 140 | 140 | 10 | 0 | 4 | pass |
| `0x0059C350` | - | 4 | 4 | 0 | 0 | 12 | pass |
| `0x005A8640` | 22 | 28 | 28 | 6 | 0 | 4 | pass |
| `0x005AC500` | 43 | 52 | 52 | 9 | 0 | 12 | pass |
| `0x005B5B20` | 85 | 88 | 88 | 3 | 0 | 8 | pass |
| `0x006628E0` | 237 | 256 | 237 | 0 | 16 | 0 | pass |
| `0x00663180` | 237 | 256 | 237 | 0 | 16 | 0 | pass |
| `0x00664420` | 252 | 268 | 252 | 0 | 16 | 4 | pass |
| `0x00668500` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x006C81D0` | 60 | 63 | 63 | 3 | 0 | 1 | pass |
| `0x006C8460` | 101 | 104 | 104 | 3 | 0 | 8 | pass |
| `0x006C9D40` | 88 | 94 | 94 | 6 | 0 | 2 | pass |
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
| `0x00720B20` | 76 | 79 | 79 | 3 | 0 | 1 | pass |
| `0x00729130` | 181 | 184 | 184 | 3 | 0 | 8 | pass |
| `0x0072B800` | 95 | 105 | 105 | 10 | 0 | 7 | pass |
| `0x0072BA20` | 130 | 133 | 133 | 3 | 0 | 11 | pass |
| `0x0072D9B0` | 118 | 121 | 121 | 3 | 0 | 7 | pass |
| `0x0072DC90` | 148 | 151 | 151 | 3 | 0 | 9 | pass |
| `0x0072DD80` | 98 | 101 | 101 | 3 | 0 | 11 | pass |
| `0x00730480` | 207 | 213 | 213 | 6 | 0 | 11 | pass |
| `0x00730970` | 226 | 237 | 237 | 11 | 0 | 3 | pass |
| `0x00731630` | - | 82 | 82 | 0 | 0 | 14 | pass |
| `0x00731690` | 84 | 92 | 92 | 8 | 0 | 4 | pass |
| `0x007316F0` | - | 82 | 82 | 0 | 0 | 14 | pass |
| `0x00731750` | 84 | 92 | 92 | 8 | 0 | 4 | pass |
| `0x00732520` | 29 | 889 | 889 | 3 | 0 | 7 | pass |
| `0x00737C20` | 32 | 35 | 35 | 3 | 0 | 13 | pass |
| `0x00737E00` | 93 | 99 | 99 | 6 | 0 | 13 | pass |
| `0x00737E70` | 107 | 110 | 110 | 3 | 0 | 2 | pass |
| `0x0073D520` | 365 | 374 | 374 | 9 | 0 | 10 | pass |
| `0x0073DC20` | 84 | 91 | 91 | 7 | 0 | 5 | pass |
| `0x0073F120` | 193 | 206 | 206 | 13 | 0 | 2 | pass |
| `0x00741B80` | 115 | 118 | 118 | 3 | 0 | 10 | pass |
| `0x00744E80` | 305 | 308 | 308 | 3 | 0 | 12 | pass |
| `0x00745A70` | 32 | 35 | 35 | 3 | 0 | 13 | pass |
| `0x00745B50` | 37 | 40 | 40 | 3 | 0 | 8 | pass |
| `0x0074A4F0` | 44 | 47 | 47 | 3 | 0 | 1 | pass |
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
| `0x0075A570` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A590` | - | 24 | 24 | 0 | 0 | 8 | pass |
| `0x0075A5B0` | - | 24 | 24 | 0 | 0 | 8 | pass |
| `0x0075A690` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A6B0` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A6D0` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A6F0` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A710` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A730` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A770` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A830` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A850` | - | 28 | 28 | 0 | 0 | 4 | pass |
| `0x0075A870` | - | 24 | 24 | 0 | 0 | 8 | pass |
| `0x0075A890` | - | 28 | 28 | 0 | 0 | 4 | pass |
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
| `0x00781CC0` | 75 | 92 | 75 | 0 | 16 | 4 | pass |
| `0x00781DA0` | 81 | 84 | 84 | 3 | 0 | 12 | pass |
| `0x00782540` | 58 | 64 | 64 | 6 | 0 | 0 | pass |
| `0x00787470` | 40 | 47 | 47 | 7 | 0 | 1 | pass |
| `0x007874A0` | 40 | 47 | 47 | 7 | 0 | 1 | pass |
| `0x007A1320` | 67 | 73 | 73 | 6 | 0 | 7 | pass |
| `0x007A15F0` | 81 | 84 | 84 | 3 | 0 | 12 | pass |
| `0x007A1760` | 101 | 104 | 104 | 3 | 0 | 8 | pass |
| `0x007A3940` | 93 | 96 | 96 | 3 | 0 | 0 | pass |
| `0x007A5360` | 266 | 269 | 269 | 3 | 0 | 3 | pass |
| `0x007A5630` | 87 | 90 | 90 | 3 | 0 | 6 | pass |
| `0x007A5BC0` | 170 | 173 | 173 | 3 | 0 | 3 | pass |
| `0x007B5070` | 227 | 252 | 227 | 0 | 24 | 4 | pass |
| `0x007BAAC0` | - | 10 | 10 | 0 | 0 | 6 | pass |
| `0x007BB1E0` | 131 | 136 | 136 | 5 | 0 | 8 | pass |
| `0x007C2C80` | - | 37 | 37 | 0 | 0 | 11 | pass |
| `0x007C3A70` | - | 40 | 40 | 0 | 0 | 8 | pass |
| `0x007D5360` | 77 | 86 | 86 | 9 | 0 | 10 | pass |
| `0x007D5A70` | 174 | 180 | 180 | 6 | 0 | 12 | pass |
| `0x007D7220` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x007D9B60` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x007DF510` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x007E8510` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x007EDFF0` | - | 6 | 6 | 0 | 0 | 10 | pass |
| `0x007EE000` | - | 11 | 11 | 0 | 0 | 5 | pass |
| `0x007EE0A0` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x007EF8E0` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x007EFEC0` | - | 32 | 32 | 0 | 0 | 0 | pass |
| `0x007F1DA0` | 158 | 166 | 166 | 8 | 0 | 10 | pass |
| `0x007F2F80` | 87 | 90 | 90 | 3 | 0 | 6 | pass |
| `0x007F30F0` | 265 | 268 | 268 | 3 | 0 | 4 | pass |
| `0x007F5330` | 88 | 91 | 91 | 3 | 0 | 5 | pass |
| `0x007F65D0` | 72 | 79 | 79 | 7 | 0 | 1 | pass |
| `0x007F93F0` | 146 | 155 | 155 | 9 | 0 | 5 | pass |
| `0x007FB5A0` | 116 | 123 | 123 | 7 | 0 | 5 | pass |
| `0x008027A0` | 180 | 183 | 183 | 3 | 0 | 9 | pass |
| `0x00809F30` | 82 | 85 | 85 | 3 | 0 | 11 | pass |
| `0x00815050` | 274 | 277 | 277 | 3 | 0 | 11 | pass |
| `0x00815660` | 111 | 114 | 114 | 3 | 0 | 14 | pass |
| `0x00821BF0` | 103 | 106 | 106 | 3 | 0 | 6 | pass |
| `0x008223A0` | 120 | 123 | 123 | 3 | 0 | 5 | pass |
| `0x00822990` | 39 | 56 | 39 | 0 | 16 | 8 | pass |
| `0x008229D0` | 40 | 64 | 40 | 0 | 24 | 0 | pass |
| `0x00823C10` | 178 | 204 | 178 | 0 | 24 | 4 | pass |
| `0x008267A0` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x00829A90` | 80 | 86 | 86 | 6 | 0 | 10 | pass |
| `0x0082E0C0` | 61 | 80 | 61 | 0 | 16 | 0 | pass |
| `0x008315A0` | 56 | 59 | 59 | 3 | 0 | 5 | pass |
| `0x00831990` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x008319B0` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x00831A30` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x00831FE0` | 82 | 88 | 88 | 6 | 0 | 8 | pass |
| `0x00845E10` | 61 | 69 | 69 | 8 | 0 | 11 | pass |
| `0x00845F20` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x00849D70` | 110 | 146 | 110 | 0 | 34 | 14 | pass |
| `0x0084BAD0` | 138 | 141 | 141 | 3 | 0 | 3 | pass |
| `0x0084BE70` | - | 12 | 12 | 0 | 0 | 4 | pass |
| `0x0084BE80` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0084C330` | 53 | 59 | 59 | 6 | 0 | 5 | pass |
| `0x00859640` | 315 | 373 | 318 | 3 | 53 | 11 | pass |
| `0x00861760` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x008617B0` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x008651A0` | 54 | 60 | 60 | 6 | 0 | 4 | pass |
| `0x00866370` | 265 | 271 | 271 | 6 | 0 | 1 | pass |
| `0x00869B90` | 76 | 79 | 79 | 3 | 0 | 1 | pass |
| `0x00869BE0` | 76 | 79 | 79 | 3 | 0 | 1 | pass |
| `0x0086BDC0` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x0086C500` | - | 6 | 6 | 0 | 0 | 10 | pass |
| `0x0086C540` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0086C600` | - | 33 | 33 | 0 | 0 | 15 | pass |
| `0x0086C670` | - | 45 | 45 | 0 | 0 | 3 | pass |
| `0x0086FBD0` | 94 | 100 | 100 | 6 | 0 | 12 | pass |
| `0x0087EA60` | 71 | 220 | 71 | 0 | 148 | 4 | pass |
| `0x00880520` | 384 | 423 | 384 | 0 | 39 | 9 | pass |
| `0x00887640` | 151 | 197 | 151 | 0 | 45 | 11 | pass |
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
| `0x008A1CA0` | 81 | 88 | 88 | 7 | 0 | 8 | pass |
| `0x008C4E30` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x008CA290` | 66 | 69 | 69 | 3 | 0 | 11 | pass |
| `0x008CA880` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x008CA8D0` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x008CA920` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x008D3700` | 49 | 57 | 57 | 8 | 0 | 7 | pass |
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
