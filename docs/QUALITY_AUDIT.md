## Audit results

105 TUs, 368 files, 91,019 lines, 3,507 annotations, 3,507 progress records.
160/160 SIZE boundaries verified (snapshot + AOT). 102/102 marked TUs documented, 2,047 physical markers (3,055 counted across TUs).
18 pointer candidates, 14 review rows, 14 layout, 4 debt, 0 unreviewed, 0 hardcoded addresses, 0 hygiene warnings, 0 errors.

### Physical occurrences

| Marker | Count |
|---|---:|
| assume | 4 |
| dead | 0 |
| dtor | 322 |
| float_control | 2 |
| forceinline | 477 |
| helper | 72 |
| intrinsic | 13 |
| ipa | 177 |
| noinline | 444 |
| optimize | 4 |
| read | 2 |
| rw | 55 |
| size | 160 |
| stl | 25 |
| trap | 7 |
| union | 45 |
| variadic_ctor | 1 |
| volatile | 232 |
| write | 5 |

### Translation units

Counts include reachable project headers once per TU. Shared headers appear in multiple rows. Density counts all markers including SIZE per 100 annotated functions. Pointer counts include reviewed layout operations. A dash means no registry row is required.

| TU under `decomp/src` | Functions | Pointers | SIZE | Markers | Per 100 | REMATCH |
|---|---:|---:|---:|---:|---:|---|
| `ai/ai_path_manager_stuck.cpp` | 41 | 0 | 2 | 49 | 119.5 | yes |
| `ai/ai_vehicle_pathfinder.cpp` | 46 | 0 | 0 | 35 | 76.1 | yes |
| `audio/audio_manager.cpp` | 45 | 0 | 1 | 7 | 15.6 | yes |
| `audio/audio_subsystems.cpp` | 49 | 0 | 2 | 17 | 34.7 | yes |
| `audio/commentary_event_accessors.cpp` | 5 | 0 | 0 | 31 | 620.0 | yes |
| `audio/commentary_manager_core.cpp` | 42 | 0 | 3 | 40 | 95.2 | yes |
| `audio/dialogs_leaderboard_oneshot.cpp` | 45 | 0 | 5 | 20 | 44.4 | yes |
| `audio/sim120hz_audio_bridge.cpp` | 47 | 0 | 2 | 38 | 80.9 | yes |
| `audio/speech_particle_commentary.cpp` | 45 | 0 | 2 | 23 | 51.1 | yes |
| `camera/camera.cpp` | 14 | 0 | 0 | 10 | 71.4 | yes |
| `camera/camera_controller_scene.cpp` | 42 | 0 | 1 | 20 | 47.6 | yes |
| `camera/camera_scene_cross_tu.cpp` | 2 | 0 | 0 | 16 | 800.0 | yes |
| `camera/camera_system.cpp` | 19 | 0 | 0 | 11 | 57.9 | yes |
| `citylock/citylock_active_barrier.cpp` | 1 | 0 | 0 | 15 | 1500.0 | yes |
| `citylock/citylock_barrier_builder.cpp` | 1 | 0 | 0 | 15 | 1500.0 | yes |
| `citylock/citylock_barriers.cpp` | 43 | 0 | 0 | 15 | 34.9 | yes |
| `citylock/route_arrow_array.cpp` | 2 | 0 | 0 | 8 | 400.0 | yes |
| `citylock/route_arrows_tracking.cpp` | 45 | 0 | 3 | 14 | 31.1 | yes |
| `cockpit/cockpit_occupant.cpp` | 45 | 1 | 8 | 34 | 75.6 | yes |
| `cockpit/pedestrian_accessories.cpp` | 2 | 0 | 0 | 19 | 950.0 | yes |
| `core/calibration_core.cpp` | 4 | 0 | 0 | 0 | 0.0 | - |
| `core/gear_core.cpp` | 37 | 2 | 0 | 67 | 181.1 | yes |
| `core/vehicle_shadow_engine_slots.cpp` | 48 | 0 | 3 | 48 | 100.0 | yes |
| `cutscene/cutscene_director_audio.cpp` | 44 | 3 | 4 | 58 | 131.8 | yes |
| `cutscene/cutscene_track_core.cpp` | 44 | 0 | 2 | 27 | 61.4 | yes |
| `cutscene/cutscene_track_types.cpp` | 47 | 0 | 1 | 42 | 89.4 | yes |
| `fx/dynamic_light_pool.cpp` | 41 | 0 | 1 | 23 | 56.1 | yes |
| `fx/particle_explosions.cpp` | 46 | 0 | 0 | 29 | 63.0 | yes |
| `lua/lua_host.cpp` | 47 | 0 | 0 | 12 | 25.5 | yes |
| `lua/lua_markers_props.cpp` | 48 | 0 | 4 | 44 | 91.7 | yes |
| `lua/lua_modules_felony_shop.cpp` | 48 | 0 | 0 | 24 | 50.0 | yes |
| `lua/lua_race_atlas_modules.cpp` | 48 | 0 | 0 | 13 | 27.1 | yes |
| `lua/lua_spawn_routes_modules.cpp` | 48 | 0 | 0 | 38 | 79.2 | yes |
| `lua/lua_spool_props_modules.cpp` | 47 | 0 | 0 | 45 | 95.7 | yes |
| `minimap/minimap_mspace.cpp` | 45 | 0 | 1 | 22 | 48.9 | yes |
| `minimap/pip_civilian_traffic.cpp` | 48 | 0 | 5 | 43 | 89.6 | yes |
| `minimap/traffic_lane_movie.cpp` | 48 | 0 | 1 | 36 | 75.0 | yes |
| `minimap/traffic_road_selector.cpp` | 48 | 0 | 5 | 44 | 91.7 | yes |
| `network/mood_loading_online_error.cpp` | 48 | 1 | 6 | 60 | 125.0 | yes |
| `network/network_event_sno.cpp` | 42 | 0 | 3 | 42 | 100.0 | yes |
| `network/online_session_base.cpp` | 48 | 0 | 1 | 34 | 70.8 | yes |
| `network/orbit_string_online_access.cpp` | 48 | 2 | 13 | 78 | 162.5 | yes |
| `network/sno_snv_managers.cpp` | 50 | 0 | 2 | 34 | 68.0 | yes |
| `network/snv_vehicle.cpp` | 1 | 0 | 0 | 27 | 2700.0 | yes |
| `network/traffic_event_ids.cpp` | 3 | 0 | 0 | 33 | 1100.0 | yes |
| `profile/input_control_sets.cpp` | 33 | 0 | 13 | 14 | 42.4 | yes |
| `profile/profile_ext.cpp` | 42 | 0 | 0 | 21 | 50.0 | yes |
| `profile/profile_manager.cpp` | 24 | 0 | 0 | 2 | 8.3 | yes |
| `render/graphics_manager_core.cpp` | 48 | 0 | 4 | 28 | 58.3 | yes |
| `render/graphics_resource_mgr.cpp` | 41 | 0 | 5 | 79 | 192.7 | yes |
| `render/renderer_math_params.cpp` | 43 | 1 | 1 | 12 | 27.9 | yes |
| `render/scene_render_view.cpp` | 43 | 1 | 0 | 20 | 46.5 | yes |
| `replay/film_director_ui.cpp` | 42 | 0 | 1 | 10 | 23.8 | yes |
| `replay/replay_core.cpp` | 5 | 0 | 0 | 0 | 0.0 | - |
| `replay/replay_game_state.cpp` | 41 | 0 | 0 | 11 | 26.8 | yes |
| `replay/replay_spooler_snap.cpp` | 35 | 0 | 0 | 7 | 20.0 | yes |
| `replay/replay_stream.cpp` | 25 | 0 | 0 | 4 | 16.0 | yes |
| `replay/replay_system.cpp` | 19 | 0 | 0 | 1 | 5.3 | yes |
| `replay/replay_vehicle.cpp` | 23 | 0 | 1 | 6 | 26.1 | yes |
| `scoring/flow_states_scoring.cpp` | 45 | 0 | 0 | 26 | 57.8 | yes |
| `scoring/flow_states_tail.cpp` | 48 | 0 | 0 | 64 | 133.3 | yes |
| `scoring/player_gameplay.cpp` | 45 | 1 | 3 | 13 | 28.9 | yes |
| `ui/frontend_singleplayer_hud.cpp` | 48 | 0 | 2 | 20 | 41.7 | yes |
| `ui/garage_frontend.cpp` | 48 | 0 | 2 | 38 | 79.2 | yes |
| `ui/menu_controller_ops.cpp` | 48 | 0 | 2 | 27 | 56.2 | yes |
| `ui/mmdk_menu_controller.cpp` | 48 | 0 | 1 | 18 | 37.5 | yes |
| `ui/multiplayer_online_hud.cpp` | 48 | 0 | 1 | 38 | 79.2 | yes |
| `ui/singleplayer_hud_online.cpp` | 48 | 0 | 2 | 71 | 147.9 | yes |
| `ui/ui_font_dialog.cpp` | 48 | 0 | 1 | 31 | 64.6 | yes |
| `vehicle/felony_events_lists.cpp` | 27 | 0 | 1 | 8 | 29.6 | yes |
| `vehicle/felony_vehicle_core.cpp` | 5 | 0 | 0 | 0 | 0.0 | - |
| `vehicle/game_vehicle_core.cpp` | 34 | 0 | 0 | 7 | 20.6 | yes |
| `vehicle/game_vehicle_ext.cpp` | 42 | 0 | 1 | 18 | 42.9 | yes |
| `vehicle/game_vehicle_kinematics.cpp` | 48 | 0 | 0 | 20 | 41.7 | yes |
| `vehicle/lane_track_trajectory.cpp` | 43 | 0 | 2 | 29 | 67.4 | yes |
| `vehicle/lane_track_trajectory_entries.cpp` | 2 | 0 | 0 | 26 | 1300.0 | yes |
| `vehicle/player_analysis_felony.cpp` | 45 | 0 | 2 | 24 | 53.3 | yes |
| `vehicle/vehicle_sim_anchor_getters.cpp` | 3 | 0 | 0 | 108 | 3600.0 | yes |
| `vehicle/vehicle_sim_arbiter.cpp` | 41 | 0 | 6 | 198 | 482.9 | yes |
| `vehicle/vehicle_spec_vsct.cpp` | 41 | 0 | 7 | 20 | 48.8 | yes |
| `world/assist_manager_ctor.cpp` | 1 | 0 | 0 | 26 | 2600.0 | yes |
| `world/atrd_record.cpp` | 1 | 0 | 0 | 30 | 3000.0 | yes |
| `world/chunk_providers_async.cpp` | 47 | 0 | 4 | 44 | 93.6 | yes |
| `world/chunk_providers_audio.cpp` | 42 | 4 | 1 | 40 | 95.2 | yes |
| `world/chunk_providers_prop_bill.cpp` | 45 | 0 | 2 | 77 | 171.1 | yes |
| `world/hinf_prop_system.cpp` | 44 | 1 | 2 | 37 | 84.1 | yes |
| `world/orphanage_assist.cpp` | 42 | 0 | 2 | 31 | 73.8 | yes |
| `world/runtime_prop_fragments.cpp` | 48 | 1 | 2 | 69 | 143.8 | yes |
| `world/skydome_animated_prop.cpp` | 44 | 0 | 3 | 52 | 118.2 | yes |
| `world/speech_chunk_data.cpp` | 2 | 2 | 0 | 34 | 1700.0 | yes |
| `world/world_streaming.cpp` | 46 | 0 | 3 | 46 | 100.0 | yes |
| `zap/citylock_autopilot.cpp` | 25 | 0 | 0 | 11 | 44.0 | yes |
| `zap/player_zap_controller.cpp` | 30 | 0 | 0 | 8 | 26.7 | yes |
| `zap/zap_attack_shield.cpp` | 22 | 0 | 0 | 18 | 81.8 | yes |
| `zap/zap_camera_ctrls.cpp` | 20 | 0 | 0 | 16 | 80.0 | yes |
| `zap/zap_core.cpp` | 12 | 0 | 0 | 5 | 41.7 | yes |
| `zap/zap_core_extended.cpp` | 33 | 0 | 1 | 33 | 100.0 | yes |
| `zap/zap_events_tasks.cpp` | 25 | 0 | 0 | 22 | 88.0 | yes |
| `zap/zap_input_controller.cpp` | 20 | 0 | 0 | 3 | 15.0 | yes |
| `zap/zap_lists_settings.cpp` | 17 | 0 | 0 | 4 | 23.5 | yes |
| `zap/zap_selector_spawn.cpp` | 14 | 0 | 0 | 11 | 78.6 | yes |
| `zap/zap_state.cpp` | 10 | 0 | 1 | 7 | 70.0 | yes |
| `zap/zap_transition_enter_l0.cpp` | 25 | 0 | 0 | 27 | 108.0 | yes |
| `zap/zap_transition_tasks_l5.cpp` | 4 | 0 | 0 | 19 | 475.0 | yes |
| `zap/zap_visual_controller.cpp` | 12 | 0 | 0 | 6 | 50.0 | yes |

### Pointer review

| File and line | Classification | Reason |
|---|---|---|
| `decomp/include/cutscene/CutsceneDirectorAudio.h:424` | debt | GetKeyPayload uses the runtime byte stride and duplicates the +8 offset of CutsceneKeyframeEntry::m_values. The nominal 12-byte entry only fits one component. |
| `decomp/include/network/OrbitStringOnlineAccess.h:49` | layout | Allocate advances one checked four-byte OrbitStringHeader. Header subtracts one from the character pointer after callers exclude the empty sentinel. |
| `decomp/include/network/OrbitStringOnlineAccess.h:56` | layout | Allocate advances one checked four-byte OrbitStringHeader. Header subtracts one from the character pointer after callers exclude the empty sentinel. |
| `decomp/include/world/ChunkProvidersAudio.h:240` | layout | GetTypeBegin and GetTypeEnd add offsets t and t+1 to the same ATRD chunk base. Both index reads need t <= 18. |
| `decomp/include/world/ChunkProvidersAudio.h:251` | layout | GetTypeBegin and GetTypeEnd add offsets t and t+1 to the same ATRD chunk base. Both index reads need t <= 18. |
| `decomp/include/world/HinfPropSystem.h:507` | layout | RuntimePropPoolList::PushBack advances the current head one intrusive node after placement construction when free_count is zero. |
| `decomp/src/cockpit/cockpit_occupant.cpp:338` | layout | GetEntryPtr adds a signed byte offset to the animation table base and returns null for zero. |
| `decomp/src/core/gear_core.cpp:23` | debt | Unannotated GearHashDevice_DtorInternal passes two raw words to Gear_OpaqueExternal. The x86 model implies a vptr at +0 and declares no storage at +4. |
| `decomp/src/core/gear_core.cpp:24` | debt | Unannotated GearHashDevice_DtorInternal passes two raw words to Gear_OpaqueExternal. The x86 model implies a vptr at +0 and declares no storage at +4. |
| `decomp/src/cutscene/cutscene_director_audio.cpp:197` | layout | Skip the preloaded file's 32-bit count word to reach the first offset. |
| `decomp/src/cutscene/cutscene_director_audio.cpp:334` | layout | Add the selected byte offset to the preloaded file base. The following offset supplies the exclusive end. |
| `decomp/src/network/mood_loading_online_error.cpp:732` | debt | GetCapacity at 0x004A3420 returns zero for the sentinel and otherwise duplicates the four-byte prefix read outside the typed header. |
| `decomp/src/render/renderer_math_params.cpp:354` | layout | Advance one checked 0x24-byte ShaderParamBlock and align the value array to 16 bytes in the frame arena. |
| `decomp/src/render/scene_render_view.cpp:205` | layout | PatchOffsets adds the head offset to the list base and saves the next link before overwriting the current record. |
| `decomp/src/scoring/player_gameplay.cpp:203` | layout | Pack copies bytes 1 through 3 of the local high word into payload bytes 4 through 6 on little-endian x86. |
| `decomp/src/world/chunk_providers_audio.cpp:158` | layout | FindRangeByUid adds each ASRD offset to its own entry. The exclusive end requires a readable successor. |
| `decomp/src/world/chunk_providers_audio.cpp:160` | layout | FindRangeByUid adds each ASRD offset to its own entry. The exclusive end requires a readable successor. |
| `decomp/src/world/runtime_prop_fragments.cpp:165` | layout | AttachedPropList::PushBack advances the current head one intrusive node after placement construction when free_count is zero. |

### Boundary evidence

Verified spans across 55 files total 22,410 bytes. They contain 19,403 reachable bytes, 510 gap bytes, 81 switch alignment bytes and 2,416 switch data bytes. Trailing padding (1,126) and external target bytes (401) are excluded. The 155 indexed entries contribute 18,757 AOT bytes. Unindexed spans contribute 115 bytes.

All lengths are bytes. Code runs through the last reachable instruction, including internal gaps. Switch data excludes the gap to its four-byte alignment. Pad counts trailing `CC` bytes up to the next 16-byte boundary. A dash in AOT means the VA is absent.

| VA | AOT | SIZE | Code | Gap | Switch data | Pad | Result |
|---|---:|---:|---:|---:|---:|---:|---|
| `0x00415C70` | 213 | 216 | 216 | 3 | 0 | 8 | pass |
| `0x00416E20` | 57 | 84 | 57 | 0 | 24 | 12 | pass |
| `0x00487540` | 196 | 206 | 206 | 10 | 0 | 2 | pass |
| `0x00488990` | 73 | 152 | 73 | 0 | 76 | 8 | pass |
| `0x00488F00` | 158 | 30 | 30 | 0 | 0 | 2 | pass (tail `0x00488CB0`) |
| `0x00488F90` | 171 | 30 | 30 | 0 | 0 | 2 | pass (tail `0x00488D30`) |
| `0x00489B00` | 133 | 212 | 133 | 0 | 76 | 12 | pass |
| `0x00489BE0` | 133 | 212 | 133 | 0 | 76 | 12 | pass |
| `0x0048C630` | 111 | 117 | 117 | 6 | 0 | 11 | pass |
| `0x0048D060` | 177 | 180 | 180 | 3 | 0 | 12 | pass |
| `0x0048E440` | 160 | 30 | 30 | 0 | 0 | 2 | pass (tail `0x0048E320`) |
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
| `0x0050F410` | 254 | 260 | 260 | 6 | 0 | 12 | pass |
| `0x00535ED0` | 83 | 92 | 92 | 9 | 0 | 4 | pass |
| `0x005361A0` | 55 | 63 | 63 | 8 | 0 | 1 | pass |
| `0x00536490` | 110 | 118 | 118 | 8 | 0 | 10 | pass |
| `0x0053A330` | 104 | 107 | 107 | 3 | 0 | 5 | pass |
| `0x0053C060` | 31 | 40 | 40 | 9 | 0 | 8 | pass |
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
| `0x005AC500` | 43 | 52 | 52 | 9 | 0 | 12 | pass |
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
| `0x00729130` | 181 | 184 | 184 | 3 | 0 | 8 | pass |
| `0x0072B800` | 95 | 105 | 105 | 10 | 0 | 7 | pass |
| `0x0072BA20` | 130 | 133 | 133 | 3 | 0 | 11 | pass |
| `0x0072D9B0` | 118 | 121 | 121 | 3 | 0 | 7 | pass |
| `0x0072DC90` | 148 | 151 | 151 | 3 | 0 | 9 | pass |
| `0x0072DD80` | 98 | 101 | 101 | 3 | 0 | 11 | pass |
| `0x00730480` | 207 | 213 | 213 | 6 | 0 | 11 | pass |
| `0x00730970` | 226 | 237 | 237 | 11 | 0 | 3 | pass |
| `0x00731690` | 84 | 92 | 92 | 8 | 0 | 4 | pass |
| `0x00731750` | 84 | 92 | 92 | 8 | 0 | 4 | pass |
| `0x00732520` | 29 | 889 | 889 | 3 | 0 | 7 | pass |
| `0x00741B80` | 115 | 118 | 118 | 3 | 0 | 10 | pass |
| `0x0074A4F0` | 44 | 47 | 47 | 3 | 0 | 1 | pass |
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
| `0x007A1320` | 67 | 73 | 73 | 6 | 0 | 7 | pass |
| `0x007A15F0` | 81 | 84 | 84 | 3 | 0 | 12 | pass |
| `0x007A1760` | 101 | 104 | 104 | 3 | 0 | 8 | pass |
| `0x007A3940` | 93 | 96 | 96 | 3 | 0 | 0 | pass |
| `0x007A5630` | 87 | 90 | 90 | 3 | 0 | 6 | pass |
| `0x007B5070` | 227 | 252 | 227 | 0 | 24 | 4 | pass |
| `0x007BB1E0` | 131 | 136 | 136 | 5 | 0 | 8 | pass |
| `0x007D5360` | 77 | 86 | 86 | 9 | 0 | 10 | pass |
| `0x007D5A70` | 174 | 180 | 180 | 6 | 0 | 12 | pass |
| `0x007D7220` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x007F1DA0` | 158 | 166 | 166 | 8 | 0 | 10 | pass |
| `0x007F2F80` | 87 | 90 | 90 | 3 | 0 | 6 | pass |
| `0x007F5330` | 88 | 91 | 91 | 3 | 0 | 5 | pass |
| `0x00821BF0` | 103 | 106 | 106 | 3 | 0 | 6 | pass |
| `0x008223A0` | 120 | 123 | 123 | 3 | 0 | 5 | pass |
| `0x00822990` | 39 | 56 | 39 | 0 | 16 | 8 | pass |
| `0x008229D0` | 40 | 64 | 40 | 0 | 24 | 0 | pass |
| `0x00823C10` | 178 | 204 | 178 | 0 | 24 | 4 | pass |
| `0x008267A0` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x00829A90` | 80 | 86 | 86 | 6 | 0 | 10 | pass |
| `0x00849D70` | 110 | 146 | 110 | 0 | 34 | 14 | pass |
| `0x0084BAD0` | 138 | 141 | 141 | 3 | 0 | 3 | pass |
| `0x0084C330` | 53 | 59 | 59 | 6 | 0 | 5 | pass |
| `0x0086C500` | - | 6 | 6 | 0 | 0 | 10 | pass |
| `0x0086C540` | - | 13 | 13 | 0 | 0 | 3 | pass |
| `0x0086C600` | - | 33 | 33 | 0 | 0 | 15 | pass |
| `0x0086C670` | - | 45 | 45 | 0 | 0 | 3 | pass |
| `0x0088CFB0` | - | 18 | 18 | 0 | 0 | 14 | pass |
| `0x0088D3B0` | 128 | 131 | 131 | 3 | 0 | 13 | pass |
| `0x0088D930` | 88 | 98 | 98 | 10 | 0 | 14 | pass |
| `0x008D3700` | 49 | 57 | 57 | 8 | 0 | 7 | pass |
| `0x008F0870` | 57 | 60 | 60 | 3 | 0 | 4 | pass |
| `0x008F4420` | 88 | 97 | 97 | 9 | 0 | 15 | pass |
| `0x008F6A10` | 70 | 73 | 73 | 3 | 0 | 7 | pass |
| `0x008F7B50` | 115 | 118 | 118 | 3 | 0 | 10 | pass |
| `0x008F7BD0` | 192 | 195 | 195 | 3 | 0 | 13 | pass |
| `0x008F7CA0` | 132 | 135 | 135 | 3 | 0 | 9 | pass |
| `0x008F7D30` | 192 | 195 | 195 | 3 | 0 | 13 | pass |
| `0x008F7E90` | 192 | 195 | 195 | 3 | 0 | 13 | pass |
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
