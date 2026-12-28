# Repeated COFF providers

The 93 archived objects contain 24,833 relocation fields including debug records. All 13,956 saved v4 observations agree on the owning file, section, field offset, type, symbol and signed addend. All 8,519 provider listings agree on object payload and slot offsets. The only section metadata drift is in 93 `.debug$S` sizes.

The first two groups reproduce the [original comparison](../research/link-provider-ambiguity.md). Complete target names expose 7 additional differences. The remaining 382 names agree on these measures. No test chooses a provider or proves an ABI.

**Reading the tables**

- In and out give observed fields / total non-debug fields, by exact name and provider section respectively. The two V/U/F columns count verified, unproven and failed observations. One field can have several observations.
- Listed counts distinct provider sections in v4. Bytes and targets count distinct raw section hashes and outgoing signatures. The latter use offset, type and symbol identity, regardless of external declaration visibility.
- The detail rows group identical section data and outgoing signatures. Coordinates are relative to `decomp/src/` with the one-based COFF section after #. Sizes and offsets are decimal, checksums hexadecimal. U counts CI undefined fields per section. Each target shows offset/type and exact name. The JSON also retains storage, target coordinates, addends, full SHA-256 and v4 indices.

## Different section metadata (18)

| Symbol | Listed / sections | Bytes | Targets | In | V/U/F | Out | V/U/F |
|---|---:|---:|---:|---:|---:|---:|---:|
| `??0CallbackTrackerList@@QAE@XZ` | 0/4 | 2 | 1 | 0/0 | 0/0/0 | 0/0 | 0/0/0 |
| `??0RuntimePropHandle@@QAE@XZ` | 0/2 | 2 | 1 | 0/0 | 0/0/0 | 0/0 | 0/0/0 |
| `??0VehicleHandle@@QAE@XZ` | 0/4 | 3 | 1 | 0/0 | 0/0/0 | 0/0 | 0/0/0 |
| `??0ZeroVec4@@QAE@XZ` | 0/2 | 2 | 1 | 0/0 | 0/0/0 | 0/0 | 0/0/0 |
| `??1CommonInterfaceBase@@UAE@XZ` | 0/2 | 2 | 2 | 0/0 | 0/0/0 | 0/1 | 0/0/0 |
| `??1CutsceneCameraTrackBase@@UAE@XZ` | 0/2 | 2 | 2 | 0/0 | 0/0/0 | 0/5 | 0/0/0 |
| `??1CutsceneTransformTrackBase@@UAE@XZ` | 0/2 | 2 | 2 | 0/0 | 0/0/0 | 0/5 | 0/0/0 |
| `??1FrameSchedulerTaskBase@@UAE@XZ` | 0/2 | 2 | 2 | 0/0 | 0/0/0 | 0/1 | 0/0/0 |
| `??_7IActiveLifeBehaviour@@6B@` | 22/22 | 4 | 5 | 58/166 | 0/58/0 | 48/48 | 0/21/27 |
| `??_7IOnlineErrorListener@@6B@` | 2/2 | 2 | 2 | 3/9 | 0/0/3 | 5/5 | 0/0/15 |
| `??_7IPlatformUserListener@@6B@` | 2/2 | 2 | 2 | 2/7 | 0/2/0 | 3/3 | 0/2/1 |
| `??_7IResourceProvider@@6B@` | 0/3 | 2 | 2 | 0/41 | 0/0/0 | 0/5 | 0/0/0 |
| `??_7IVehicleDeletionListener@@6B@` | 8/8 | 2 | 3 | 15/42 | 0/0/15 | 12/12 | 0/0/24 |
| `??_7NetReplicatedObject@@6B@` | 2/2 | 2 | 2 | 3/7 | 0/3/0 | 18/18 | 5/9/4 |
| `??_7PauseMenuFlowState@@6B@` | 2/2 | 2 | 2 | 3/6 | 0/3/0 | 27/27 | 0/2/25 |
| `??_7SNO@@6BNetReplicatedObject@@@` | 2/2 | 2 | 2 | 2/2 | 0/2/0 | 18/18 | 8/10/0 |
| `??_GDamageFakerVehicleList@@UAEPAXI@Z` | 0/3 | 2 | 2 | 0/0 | 0/0/0 | 0/10 | 0/0/0 |
| `??_GZapRoadTracker@@UAEPAXI@Z` | 0/2 | 2 | 2 | 0/0 | 0/0/0 | 0/5 | 0/0/0 |

## Different undefined references at equal metadata (14)

| Symbol | Listed / sections | Bytes | Targets | In | V/U/F | Out | V/U/F |
|---|---:|---:|---:|---:|---:|---:|---:|
| `??0NetReplicatedObject@@QAE@ABV0@@Z` | 0/2 | 1 | 1 | 0/0 | 0/0/0 | 0/4 | 0/0/0 |
| `??1AsyncTaskGroupHolder@@QAE@XZ` | 0/2 | 1 | 2 | 0/0 | 0/0/0 | 0/4 | 0/0/0 |
| `??4ZapLevel@@QAEAAV0@ABV0@@Z` | 0/4 | 1 | 2 | 0/0 | 0/0/0 | 0/16 | 0/0/0 |
| `??_7IResourceWrapper@@6B@` | 2/2 | 1 | 2 | 2/34 | 0/2/0 | 12/12 | 0/3/9 |
| `??_7PlayerZapState@@6B@` | 2/2 | 1 | 1 | 3/6 | 3/0/0 | 8/8 | 4/4/0 |
| `??_7ResourceWrapperBase@@6B@` | 2/2 | 1 | 2 | 2/6 | 0/2/0 | 2/2 | 0/2/0 |
| `??_7ZapTimeController@@6B@` | 2/2 | 1 | 1 | 3/6 | 3/0/0 | 8/8 | 4/4/0 |
| `??_GAsyncTaskGroupHolder@@QAEPAXI@Z` | 0/2 | 1 | 2 | 0/0 | 0/0/0 | 0/6 | 0/0/0 |
| `??_GIActiveLifeBehaviour@@UAEPAXI@Z` | 0/21 | 1 | 2 | 0/0 | 0/0/0 | 0/42 | 0/0/0 |
| `??_GInputActionMap@@QAEPAXI@Z` | 0/3 | 1 | 2 | 0/0 | 0/0/0 | 0/6 | 0/0/0 |
| `?Get@Engine@@SAPAV1@XZ` | 0/15 | 1 | 3 | 0/0 | 0/0/0 | 0/45 | 0/0/0 |
| `?GetEngineSingleton@@YAPAVEngine@@XZ` | 0/6 | 1 | 2 | 0/0 | 0/0/0 | 0/18 | 0/0/0 |
| `?GetSingleton@Engine@@SAPAV1@XZ` | 0/10 | 1 | 2 | 181/236 | 0/181/0 | 0/30 | 0/0/0 |
| `?Release@?$ClassFactoryPtr@VInputActionMap@@@@QAEXXZ` | 0/3 | 1 | 2 | 0/0 | 0/0/0 | 0/15 | 0/0/0 |

## Additional differences in archived objects (7)

| Symbol | Listed / sections | Bytes | Targets | In | V/U/F | Out | V/U/F |
|---|---:|---:|---:|---:|---:|---:|---:|
| `??1ICutsceneTransformProvider@@UAE@XZ` | 0/2 | 1 | 2 | 0/0 | 0/0/0 | 0/2 | 0/0/0 |
| `??1ILuaReflectionModule@@UAE@XZ` | 0/5 | 1 | 2 | 0/0 | 0/0/0 | 0/5 | 0/0/0 |
| `??1IVehicleDeletionListener@@UAE@XZ` | 0/7 | 1 | 2 | 0/0 | 0/0/0 | 0/7 | 0/0/0 |
| `??1LuaReflectionModuleBase@@UAE@XZ` | 0/5 | 1 | 2 | 0/0 | 0/0/0 | 0/5 | 0/0/0 |
| `??_GILuaReflectionModule@@UAEPAXI@Z` | 0/5 | 1 | 2 | 0/0 | 0/0/0 | 0/10 | 0/0/0 |
| `??_GIVehicleDeletionListener@@UAEPAXI@Z` | 0/7 | 1 | 2 | 0/0 | 0/0/0 | 0/14 | 0/0/0 |
| `??_GLuaReflectionModuleBase@@UAEPAXI@Z` | 0/5 | 1 | 2 | 0/0 | 0/0/0 | 0/10 | 0/0/0 |

## Weak references

Fallback spellings stay separate from exact incoming evidence. Counts at each base are observations.

| Original name | Fallback | Joined | V/U/F | Observed bases |
|---|---|---:|---:|---|
| `??_EDamageFakerVehicleList@@UAEPAXI@Z` | `??_GDamageFakerVehicleList@@UAEPAXI@Z` | 3/3 | 0/3/0 | `0x007F3AF0` (3) |
| `??_EIActiveLifeBehaviour@@UAEPAXI@Z` | `??_GIActiveLifeBehaviour@@UAEPAXI@Z` | 21/21 | 0/21/0 | `0x00C28B85` (21) |
| `??_EILuaReflectionModule@@UAEPAXI@Z` | `??_GILuaReflectionModule@@UAEPAXI@Z` | 5/5 | 0/5/0 | `0x00C28B85` (5) |
| `??_EIVehicleDeletionListener@@UAEPAXI@Z` | `??_GIVehicleDeletionListener@@UAEPAXI@Z` | 7/7 | 0/0/14 | `0x00791990` (7), `0x00C28B85` (7) |
| `??_ELuaReflectionModuleBase@@UAEPAXI@Z` | `??_GLuaReflectionModuleBase@@UAEPAXI@Z` | 0/5 | 0/0/0 | None |
| `??_EZapRoadTracker@@UAEPAXI@Z` | `??_GZapRoadTracker@@UAEPAXI@Z` | 2/2 | 0/2/0 | `0x007B81B0` (2) |

## ClassFactory

Grouped by [declared operation](../research/provider-factories.md) before comparing bases. Only observed fields contribute callers.

| Operation | Files | Names | Callers | Joined | V/U/F | Observed bases |
|---|---:|---:|---:|---:|---:|---|
| FreeObject | 24 | 3 | 85 | 89/159 | 89/0/0 | 0x00869DA0 |
| ClassOf | 24 | 3 | 84 | 87/157 | 87/0/0 | 0x00869E30 |
| MakeObject | 14 | 5 | 42 | 46/52 | 46/0/0 | 0x0086A360 |
| GetClassInfo | 14 | 4 | 42 | 43/49 | 43/0/0 | 0x0086A400 |

## Provider sections

### `??0CallbackTrackerList@@QAE@XZ`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `audio/dialogs_leaderboard_oneshot.cpp#3`, `scoring/flow_states_scoring.cpp#73`, `ui/frontend_singleplayer_hud.cpp#9` | 24 | `864A386C` | 0 | None |
| `network/orbit_string_online_access.cpp#32` | 24 | `9FCBC3EB` | 0 | None |

### `??0NetReplicatedObject@@QAE@ABV0@@Z`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `network/network_event_sno.cpp#194` | 75 | `62EA827C` | 0 | 9/6 `??_7NetReplicatedObject@@6B@`, 65/20 `??0?$FixedPoolListTU20@PAVNetComponent@@$01@@QAE@ABU0@@Z` |
| `network/sno_snv_managers.cpp#160` | 75 | `62EA827C` | 1 | 9/6 `??_7NetReplicatedObject@@6B@`, 65/20 `??0?$FixedPoolListTU20@PAVNetComponent@@$01@@QAE@ABU0@@Z` |

### `??0RuntimePropHandle@@QAE@XZ`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `lua/lua_markers_props.cpp#29` | 16 | `3132CEFF` | 0 | None |
| `vehicle/vehicle_sim_arbiter.cpp#23` | 3 | `3DEC8164` | 0 | None |

### `??0VehicleHandle@@QAE@XZ`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `audio/commentary_manager_core.cpp#21` | 16 | `3132CEFF` | 0 | None |
| `lua/lua_markers_props.cpp#27`, `lua/lua_modules_felony_shop.cpp#33` | 3 | `3DEC8164` | 0 | None |
| `vehicle/game_vehicle_core.cpp#3` | 9 | `59DBEB34` | 0 | None |

### `??0ZeroVec4@@QAE@XZ`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `ai/ai_path_manager_stuck.cpp#18` | 61 | `39858BB9` | 0 | None |
| `zap/zap_core_extended.cpp#29` | 16 | `442CE568` | 0 | None |

### `??1AsyncTaskGroupHolder@@QAE@XZ`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `render/graphics_resource_mgr.cpp#14` | 18 | `5AFB816A` | 2 | 6/20 `?Wait@AsyncTaskGroup@@QAEXXZ`, 14/20 `?Destruct@AsyncTaskGroup@@QAEXXZ` |
| `ui/garage_frontend.cpp#24` | 18 | `5AFB816A` | 2 | 6/20 `?Wait@AsyncTaskGroup@@QAEXXZ`, 14/20 `?Destroy@AsyncTaskGroup@@QAEXXZ` |

### `??1CommonInterfaceBase@@UAE@XZ`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `audio/audio_manager.cpp#7` | 7 | `C08BE1AA` | 0 | 2/6 `??_7CommonInterfaceBase@@6B@` |
| `audio/speech_particle_commentary.cpp#8` | 1 | `026D930A` | 0 | None |

### `??1CutsceneCameraTrackBase@@UAE@XZ`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `cutscene/cutscene_track_core.cpp#280` | 15 | `44166067` | 0 | 6/6 `??_7ICutsceneTransformProvider@@6B@`, 11/20 `??1CutsceneTrackBase@@UAE@XZ` |
| `cutscene/cutscene_track_types.cpp#157` | 21 | `8EC40D2B` | 1 | 2/6 `??_7CutsceneTransformTrackBase@@6BCutsceneTrackBase@@@`, 12/6 `??_7CutsceneInterfaceBase@@6B@`, 17/20 `??1CutsceneTrackBase@@UAE@XZ` |

### `??1CutsceneTransformTrackBase@@UAE@XZ`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `cutscene/cutscene_track_core.cpp#256` | 15 | `44166067` | 0 | 6/6 `??_7ICutsceneTransformProvider@@6B@`, 11/20 `??1CutsceneTrackBase@@UAE@XZ` |
| `cutscene/cutscene_track_types.cpp#141` | 21 | `8EC40D2B` | 1 | 2/6 `??_7CutsceneTransformTrackBase@@6BCutsceneTrackBase@@@`, 12/6 `??_7CutsceneInterfaceBase@@6B@`, 17/20 `??1CutsceneTrackBase@@UAE@XZ` |

### `??1FrameSchedulerTaskBase@@UAE@XZ`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `audio/audio_manager.cpp#101` | 32 | `B686BB5B` | 0 | 26/6 `??_7CommonInterfaceBase@@6B@` |
| `audio/speech_particle_commentary.cpp#22` | 1 | `026D930A` | 0 | None |

### `??1ICutsceneTransformProvider@@UAE@XZ`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `cutscene/cutscene_track_core.cpp#72` | 7 | `C08BE1AA` | 0 | 2/6 `??_7ICutsceneTransformProvider@@6B@` |
| `cutscene/cutscene_track_types.cpp#37` | 7 | `C08BE1AA` | 0 | 2/6 `??_7CutsceneInterfaceBase@@6B@` |

### `??1ILuaReflectionModule@@UAE@XZ`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `lua/lua_markers_props.cpp#40`, `lua/lua_modules_felony_shop.cpp#40`, `lua/lua_spool_props_modules.cpp#61` | 7 | `C08BE1AA` | 0 | 2/6 `??_7LuaModuleLifetime@@6B@` |
| `lua/lua_race_atlas_modules.cpp#21`, `lua/lua_spawn_routes_modules.cpp#35` | 7 | `C08BE1AA` | 0 | 2/6 `??_7ILuaReflectionModule@@6B@` |

### `??1IVehicleDeletionListener@@UAE@XZ`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `audio/commentary_manager_core.cpp#16`, `minimap/minimap_mspace.cpp#14`, `vehicle/player_analysis_felony.cpp#31`, `zap/zap_core_extended.cpp#24`, `zap/zap_lists_settings.cpp#8`, `zap/zap_transition_enter_l0.cpp#32` | 7 | `C08BE1AA` | 0 | 2/6 `??_7IVehicleDeletionListener@@6B@` |
| `world/orphanage_assist.cpp#71` | 7 | `C08BE1AA` | 0 | 2/6 `??_7IActiveLifeBehaviour@@6B@` |

### `??1LuaReflectionModuleBase@@UAE@XZ`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `lua/lua_markers_props.cpp#102`, `lua/lua_modules_felony_shop.cpp#127`, `lua/lua_spool_props_modules.cpp#128` | 7 | `C08BE1AA` | 0 | 2/6 `??_7LuaModuleLifetime@@6B@` |
| `lua/lua_race_atlas_modules.cpp#45`, `lua/lua_spawn_routes_modules.cpp#53` | 7 | `C08BE1AA` | 0 | 2/6 `??_7ILuaReflectionModule@@6B@` |

### `??4ZapLevel@@QAEAAV0@ABV0@@Z`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `cutscene/cutscene_director_audio.cpp#15`, `scoring/player_gameplay.cpp#7`, `zap/zap_state.cpp#8` | 53 | `6FB817A1` | 4 | 18/6 `?Five@ZapLevel@@2V1@B`, 26/6 `?Six@ZapLevel@@2V1@B`, 34/6 `?Seven@ZapLevel@@2V1@B`, 42/6 `?Eight@ZapLevel@@2V1@B` |
| `zap/zap_transition_enter_l0.cpp#30` | 53 | `6FB817A1` | 4 | 18/6 `?g_ZapLevel_Five@@3VZapLevel@@A`, 26/6 `?g_ZapLevel_Six@@3VZapLevel@@A`, 34/6 `?g_ZapLevel_Seven@@3VZapLevel@@A`, 42/6 `?g_ZapLevel_Eight@@3VZapLevel@@A` |

### `??_7IActiveLifeBehaviour@@6B@`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `ai/ai_vehicle_pathfinder.cpp#33`, `audio/dialogs_leaderboard_oneshot.cpp#26`, `audio/sim120hz_audio_bridge.cpp#12`, `cockpit/cockpit_occupant.cpp#52`, `cutscene/cutscene_track_core.cpp#32`, `fx/particle_explosions.cpp#48`, `minimap/pip_civilian_traffic.cpp#24`, `minimap/traffic_lane_movie.cpp#15`, `minimap/traffic_road_selector.cpp#120`, `render/scene_render_view.cpp#14`, `ui/garage_frontend.cpp#16`, `vehicle/felony_events_lists.cpp#15`, `vehicle/felony_vehicle_core.cpp#4`, `vehicle/player_analysis_felony.cpp#27`, `vehicle/vehicle_spec_vsct.cpp#14`, `world/chunk_providers_audio.cpp#37`, `world/orphanage_assist.cpp#21`, `zap/zap_selector_spawn.cpp#14` | 4 | `00000000` | 1 | 0/6 `??_EIActiveLifeBehaviour@@UAEPAXI@Z` |
| `citylock/route_arrows_tracking.cpp#39` | 4 | `00000000` | 1 | 0/6 `__purecall` |
| `scoring/flow_states_scoring.cpp#34` | 60 | `00000000` | 1 | 0/6 `??_EIActiveLifeBehaviour@@UAEPAXI@Z`, 4/6 `?vslot04@IActiveLifeBehaviour@@UAEXXZ`, 8/6 `?vslot08@IActiveLifeBehaviour@@UAEXXZ`, 12/6 `?vslot0C@IActiveLifeBehaviour@@UAEXXZ`, 16/6 `?vslot10@IActiveLifeBehaviour@@UAEXXZ`, 20/6 `?vslot14@IActiveLifeBehaviour@@UAEXXZ`, 24/6 `?vslot18@IActiveLifeBehaviour@@UAEXXZ`, 28/6 `?vslot1C@IActiveLifeBehaviour@@UAEXXZ`, 32/6 `?vslot20@IActiveLifeBehaviour@@UAEXXZ`, 36/6 `?vslot24@IActiveLifeBehaviour@@UAEXXZ`, 40/6 `?vslot28@IActiveLifeBehaviour@@UAEXXZ`, 44/6 `?ChangeSubState@IActiveLifeBehaviour@@UAEXH@Z`, 48/6 `?vslot30@IActiveLifeBehaviour@@UAEXXZ`, 52/6 `?vslot34@IActiveLifeBehaviour@@UAEXXZ`, 56/6 `?UnregisterMenuEvent@IActiveLifeBehaviour@@UAEXH@Z` |
| `scoring/flow_states_tail.cpp#8` | 48 | `00000000` | 1 | 0/6 `??_EIActiveLifeBehaviour@@UAEPAXI@Z`, 4/6 `?vslot04@IActiveLifeBehaviour@@UAEXXZ`, 8/6 `?vslot08@IActiveLifeBehaviour@@UAEXXZ`, 12/6 `?vslot0C@IActiveLifeBehaviour@@UAEXXZ`, 16/6 `?vslot10@IActiveLifeBehaviour@@UAEXXZ`, 20/6 `?vslot14@IActiveLifeBehaviour@@UAEXXZ`, 24/6 `?vslot18@IActiveLifeBehaviour@@UAEXXZ`, 28/6 `?vslot1C@IActiveLifeBehaviour@@UAEXXZ`, 32/6 `?vslot20@IActiveLifeBehaviour@@UAEXXZ`, 36/6 `?vslot24@IActiveLifeBehaviour@@UAEXXZ`, 40/6 `?vslot28@IActiveLifeBehaviour@@UAEXXZ`, 44/6 `?ChangeSubState@IActiveLifeBehaviour@@UAEXH@Z` |
| `world/hinf_prop_system.cpp#38` | 8 | `00000000` | 2 | 0/6 `??_EIActiveLifeBehaviour@@UAEPAXI@Z`, 4/6 `__purecall` |

### `??_7IOnlineErrorListener@@6B@`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `network/mood_loading_online_error.cpp#48` | 16 | `00000000` | 1 | 0/6 `??_EIOnlineErrorListener@@UAEPAXI@Z`, 4/6 `?OnError@IOnlineErrorListener@@UAE_NH@Z`, 8/6 `?OnPreDialog@IOnlineErrorListener@@UAE_NH@Z`, 12/6 `?SuppressesError@IOnlineErrorListener@@UAE_NH@Z` |
| `network/orbit_string_online_access.cpp#48` | 4 | `00000000` | 1 | 0/6 `??_EIOnlineErrorListener@@UAEPAXI@Z` |

### `??_7IPlatformUserListener@@6B@`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `network/orbit_string_online_access.cpp#43` | 4 | `00000000` | 1 | 0/6 `??_EIPlatformUserListener@@UAEPAXI@Z` |
| `profile/profile_ext.cpp#135` | 8 | `00000000` | 2 | 0/6 `??_EIPlatformUserListener@@UAEPAXI@Z`, 4/6 `__purecall` |

### `??_7IResourceProvider@@6B@`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `world/chunk_providers_async.cpp#9`, `world/chunk_providers_prop_bill.cpp#20` | 4 | `00000000` | 1 | 0/6 `??_EIResourceProvider@@UAEPAXI@Z` |
| `world/chunk_providers_audio.cpp#18` | 12 | `00000000` | 3 | 0/6 `__purecall`, 4/6 `__purecall`, 8/6 `??_EIResourceProvider@@UAEPAXI@Z` |

### `??_7IResourceWrapper@@6B@`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `world/chunk_providers_audio.cpp#11` | 24 | `00000000` | 5 | 0/6 `__purecall`, 4/6 `?vslot04@IResourceWrapper@@UAEXXZ`, 8/6 `__purecall`, 12/6 `__purecall`, 16/6 `__purecall`, 20/6 `??_EIResourceWrapper@@UAEPAXI@Z` |
| `world/chunk_providers_prop_bill.cpp#15` | 24 | `00000000` | 6 | 0/6 `__purecall`, 4/6 `__purecall`, 8/6 `__purecall`, 12/6 `__purecall`, 16/6 `__purecall`, 20/6 `??_EIResourceWrapper@@UAEPAXI@Z` |

### `??_7IVehicleDeletionListener@@6B@`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `audio/commentary_manager_core.cpp#17`, `zap/zap_core_extended.cpp#25`, `zap/zap_lists_settings.cpp#9`, `zap/zap_transition_enter_l0.cpp#33` | 8 | `00000000` | 2 | 0/6 `??_EIVehicleDeletionListener@@UAEPAXI@Z`, 4/6 `__purecall` |
| `minimap/minimap_mspace.cpp#15`, `vehicle/player_analysis_felony.cpp#32`, `world/orphanage_assist.cpp#232` | 4 | `00000000` | 1 | 0/6 `??_EIVehicleDeletionListener@@UAEPAXI@Z` |
| `zap/zap_attack_shield.cpp#28` | 4 | `00000000` | 1 | 0/6 `__purecall` |

### `??_7NetReplicatedObject@@6B@`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `network/network_event_sno.cpp#190` | 12 | `00000000` | 1 | 0/6 `??_ENetReplicatedObject@@UAEPAXI@Z`, 4/6 `?SetIsLocal@NetReplicatedObject@@UAEXE@Z`, 8/6 `?SetNetId@NetReplicatedObject@@UAEXH@Z` |
| `network/sno_snv_managers.cpp#161` | 60 | `00000000` | 15 | 0/6 `??_ENetReplicatedObject@@UAEPAXI@Z`, 4/6 `?SetIsLocal@NetReplicatedObject@@UAEXE@Z`, 8/6 `?SetNetId@NetReplicatedObject@@UAEXH@Z`, 12/6 `?vslot0C@NetReplicatedObject@@UAEEPAXM@Z`, 16/6 `?vslot10@NetReplicatedObject@@UAEEPAXM@Z`, 20/6 `?SetMigrationType@NetReplicatedObject@@UAEXI@Z`, 24/6 `__purecall`, 28/6 `__purecall`, 32/6 `?vslot20@NetReplicatedObject@@UAEEHPAX@Z`, 36/6 `__purecall`, 40/6 `__purecall`, 44/6 `?AttachComponent@NetReplicatedObject@@UAEXU?$ObjPtrHandle@VNetComponent@@@@@Z`, 48/6 `?DetachComponent@NetReplicatedObject@@UAEXU?$ObjPtrHandle@VNetComponent@@@@@Z`, 52/6 `?vslot34@NetReplicatedObject@@UBE?AU?$ObjPtrHandle@VNetComponent@@@@H@Z`, 56/6 `?GetComponent@NetReplicatedObject@@UAE?AU?$ObjPtrHandle@VNetComponent@@@@H@Z` |

### `??_7PauseMenuFlowState@@6B@`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `scoring/flow_states_scoring.cpp#186` | 60 | `00000000` | 1 | 0/6 `??_EPauseMenuFlowState@@UAEPAXI@Z`, 4/6 `?vslot04@IActiveLifeBehaviour@@UAEXXZ`, 8/6 `?vslot08@IActiveLifeBehaviour@@UAEXXZ`, 12/6 `?vslot0C@IActiveLifeBehaviour@@UAEXXZ`, 16/6 `?vslot10@IActiveLifeBehaviour@@UAEXXZ`, 20/6 `?vslot14@IActiveLifeBehaviour@@UAEXXZ`, 24/6 `?vslot18@IActiveLifeBehaviour@@UAEXXZ`, 28/6 `?vslot1C@IActiveLifeBehaviour@@UAEXXZ`, 32/6 `?vslot20@IActiveLifeBehaviour@@UAEXXZ`, 36/6 `?vslot24@IActiveLifeBehaviour@@UAEXXZ`, 40/6 `?vslot28@IActiveLifeBehaviour@@UAEXXZ`, 44/6 `?ChangeSubState@IActiveLifeBehaviour@@UAEXH@Z`, 48/6 `?vslot30@IActiveLifeBehaviour@@UAEXXZ`, 52/6 `?vslot34@IActiveLifeBehaviour@@UAEXXZ`, 56/6 `?UnregisterMenuEvent@IActiveLifeBehaviour@@UAEXH@Z` |
| `scoring/flow_states_tail.cpp#222` | 48 | `00000000` | 1 | 0/6 `??_EPauseMenuFlowState@@UAEPAXI@Z`, 4/6 `?vslot04@IActiveLifeBehaviour@@UAEXXZ`, 8/6 `?vslot08@IActiveLifeBehaviour@@UAEXXZ`, 12/6 `?vslot0C@IActiveLifeBehaviour@@UAEXXZ`, 16/6 `?vslot10@IActiveLifeBehaviour@@UAEXXZ`, 20/6 `?vslot14@IActiveLifeBehaviour@@UAEXXZ`, 24/6 `?vslot18@IActiveLifeBehaviour@@UAEXXZ`, 28/6 `?vslot1C@IActiveLifeBehaviour@@UAEXXZ`, 32/6 `?vslot20@IActiveLifeBehaviour@@UAEXXZ`, 36/6 `?vslot24@IActiveLifeBehaviour@@UAEXXZ`, 40/6 `?vslot28@IActiveLifeBehaviour@@UAEXXZ`, 44/6 `?ChangeSubState@IActiveLifeBehaviour@@UAEXH@Z` |

### `??_7PlayerZapState@@6B@`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `zap/zap_core_extended.cpp#67` | 16 | `00000000` | 4 | 0/6 `?Init@PlayerZapState@@UAEXPAVPlayerZapController@@@Z`, 4/6 `??_EPlayerZapState@@UAEPAXI@Z`, 8/6 `?SetEnabled@ZapComponentBase@@UAEX_N@Z`, 12/6 `?Update@PlayerZapState@@UAEXXZ` |
| `zap/zap_state.cpp#19` | 16 | `00000000` | 3 | 0/6 `?Init@PlayerZapState@@UAEXPAVPlayerZapController@@@Z`, 4/6 `??_EPlayerZapState@@UAEPAXI@Z`, 8/6 `?SetEnabled@ZapComponentBase@@UAEX_N@Z`, 12/6 `?Update@PlayerZapState@@UAEXXZ` |

### `??_7ResourceWrapperBase@@6B@`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `ui/ui_font_dialog.cpp#22` | 4 | `00000000` | 1 | 0/6 `??_EResourceWrapperBase@@UAEPAXI@Z` |
| `world/hinf_prop_system.cpp#26` | 4 | `00000000` | 0 | 0/6 `?VSlot00@ResourceWrapperBase@@UAEXXZ` |

### `??_7SNO@@6BNetReplicatedObject@@@`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `network/network_event_sno.cpp#227` | 12 | `00000000` | 1 | 0/6 `??_ESNO@@UAEPAXI@Z`, 4/6 `?SetIsLocal@SNO@@UAEXE@Z`, 8/6 `?SetNetId@NetReplicatedObject@@UAEXH@Z` |
| `network/sno_snv_managers.cpp#169` | 60 | `00000000` | 15 | 0/6 `??_ESNO@@UAEPAXI@Z`, 4/6 `?SetIsLocal@SNO@@UAEXE@Z`, 8/6 `?SetNetId@NetReplicatedObject@@UAEXH@Z`, 12/6 `?vslot0C@SNO@@UAEEPAXM@Z`, 16/6 `?vslot10@SNO@@UAEEPAXM@Z`, 20/6 `?SetMigrationType@NetReplicatedObject@@UAEXI@Z`, 24/6 `?PackUpdate@SNO@@UAEHPAXHPAVNetBitStream@@@Z`, 28/6 `?UnpackUpdate@SNO@@UAEXPAVNetBitStream@@@Z`, 32/6 `?vslot20@SNO@@UAEEHPAX@Z`, 36/6 `?vslot24@SNO@@UAEXPAXHPAVNetBitStream@@@Z`, 40/6 `?GetPosition@SNO@@UBE?AUVec4f@@XZ`, 44/6 `?AttachComponent@NetReplicatedObject@@UAEXU?$ObjPtrHandle@VNetComponent@@@@@Z`, 48/6 `?DetachComponent@NetReplicatedObject@@UAEXU?$ObjPtrHandle@VNetComponent@@@@@Z`, 52/6 `?vslot34@NetReplicatedObject@@UBE?AU?$ObjPtrHandle@VNetComponent@@@@H@Z`, 56/6 `?GetComponent@NetReplicatedObject@@UAE?AU?$ObjPtrHandle@VNetComponent@@@@H@Z` |

### `??_7ZapTimeController@@6B@`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `zap/zap_core_extended.cpp#72` | 16 | `00000000` | 3 | 0/6 `?Init@ZapTimeController@@UAEXPAVPlayerZapController@@@Z`, 4/6 `??_EZapTimeController@@UAEPAXI@Z`, 8/6 `?SetEnabled@ZapComponentBase@@UAEX_N@Z`, 12/6 `?Update@ZapTimeController@@UAEXXZ` |
| `zap/zap_state.cpp#36` | 16 | `00000000` | 4 | 0/6 `?Init@ZapTimeController@@UAEXPAVPlayerZapController@@@Z`, 4/6 `??_EZapTimeController@@UAEPAXI@Z`, 8/6 `?SetEnabled@ZapComponentBase@@UAEX_N@Z`, 12/6 `?Update@ZapTimeController@@UAEXXZ` |

### `??_GAsyncTaskGroupHolder@@QAEPAXI@Z`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `render/graphics_resource_mgr.cpp#56` | 39 | `4B5933BE` | 3 | 6/20 `?Wait@AsyncTaskGroup@@QAEXXZ`, 13/20 `?Destruct@AsyncTaskGroup@@QAEXXZ`, 26/20 `_GameAllocator_Free` |
| `ui/garage_frontend.cpp#117` | 39 | `4B5933BE` | 3 | 6/20 `?Wait@AsyncTaskGroup@@QAEXXZ`, 13/20 `?Destroy@AsyncTaskGroup@@QAEXXZ`, 26/20 `??3@YAXPAX@Z` |

### `??_GDamageFakerVehicleList@@UAEPAXI@Z`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `vehicle/felony_events_lists.cpp#31`, `vehicle/felony_vehicle_core.cpp#22` | 42 | `8FD56AF2` | 2 | 5/6 `??_7DamageFakerVehicleList@@6B@`, 10/20 `?UnregisterAndClear@DamageFakerVehicleList@@QAEXXZ`, 21/6 `??_7IActiveLifeBehaviour@@6B@`, 29/20 `??3@YAXPAX@Z` |
| `vehicle/player_analysis_felony.cpp#212` | 30 | `9CAC294E` | 2 | 4/20 `??1DamageFakerVehicleList@@UAE@XZ`, 17/20 `??3@YAXPAX@Z` |

### `??_GIActiveLifeBehaviour@@UAEPAXI@Z`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `ai/ai_vehicle_pathfinder.cpp#35`, `audio/dialogs_leaderboard_oneshot.cpp#28`, `audio/sim120hz_audio_bridge.cpp#14`, `cockpit/cockpit_occupant.cpp#54`, `cutscene/cutscene_track_core.cpp#34`, `fx/particle_explosions.cpp#50`, `minimap/pip_civilian_traffic.cpp#26`, `minimap/traffic_lane_movie.cpp#17`, `minimap/traffic_road_selector.cpp#122`, `render/scene_render_view.cpp#16`, `scoring/flow_states_scoring.cpp#64`, `scoring/flow_states_tail.cpp#32`, `ui/garage_frontend.cpp#18`, `vehicle/felony_events_lists.cpp#17`, `vehicle/felony_vehicle_core.cpp#6`, `vehicle/player_analysis_felony.cpp#29`, `vehicle/vehicle_spec_vsct.cpp#16`, `world/chunk_providers_audio.cpp#39`, `world/orphanage_assist.cpp#23`, `zap/zap_selector_spawn.cpp#16` | 31 | `9AF348BB` | 1 | 10/6 `??_7IActiveLifeBehaviour@@6B@`, 18/20 `??3@YAXPAX@Z` |
| `world/hinf_prop_system.cpp#40` | 31 | `9AF348BB` | 1 | 10/6 `??_7IActiveLifeBehaviour@@6B@`, 18/20 `?GameAllocator_Free@@YAXPAX@Z` |

### `??_GILuaReflectionModule@@UAEPAXI@Z`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `lua/lua_markers_props.cpp#107`, `lua/lua_modules_felony_shop.cpp#132`, `lua/lua_spool_props_modules.cpp#133` | 31 | `9AF348BB` | 1 | 10/6 `??_7LuaModuleLifetime@@6B@`, 18/20 `??3@YAXPAX@Z` |
| `lua/lua_race_atlas_modules.cpp#24`, `lua/lua_spawn_routes_modules.cpp#38` | 31 | `9AF348BB` | 1 | 10/6 `??_7ILuaReflectionModule@@6B@`, 18/20 `??3@YAXPAX@Z` |

### `??_GIVehicleDeletionListener@@UAEPAXI@Z`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `audio/commentary_manager_core.cpp#19`, `minimap/minimap_mspace.cpp#17`, `vehicle/player_analysis_felony.cpp#34`, `zap/zap_core_extended.cpp#27`, `zap/zap_lists_settings.cpp#11`, `zap/zap_transition_enter_l0.cpp#35` | 31 | `9AF348BB` | 1 | 10/6 `??_7IVehicleDeletionListener@@6B@`, 18/20 `??3@YAXPAX@Z` |
| `world/orphanage_assist.cpp#234` | 31 | `9AF348BB` | 1 | 10/6 `??_7IActiveLifeBehaviour@@6B@`, 18/20 `??3@YAXPAX@Z` |

### `??_GInputActionMap@@QAEPAXI@Z`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `replay/film_director_ui.cpp#122`, `zap/zap_input_controller.cpp#48` | 30 | `9CAC294E` | 2 | 4/20 `??1InputActionMap@@QAE@XZ`, 17/20 `??3@YAXPAX@Z` |
| `world/hinf_prop_system.cpp#69` | 30 | `9CAC294E` | 2 | 4/20 `??1InputActionMap@@QAE@XZ`, 17/20 `?GameAllocator_Free@@YAXPAX@Z` |

### `??_GLuaReflectionModuleBase@@UAEPAXI@Z`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `lua/lua_markers_props.cpp#165`, `lua/lua_modules_felony_shop.cpp#170`, `lua/lua_spool_props_modules.cpp#163` | 31 | `9AF348BB` | 1 | 10/6 `??_7LuaModuleLifetime@@6B@`, 18/20 `??3@YAXPAX@Z` |
| `lua/lua_race_atlas_modules.cpp#147`, `lua/lua_spawn_routes_modules.cpp#159` | 31 | `9AF348BB` | 1 | 10/6 `??_7ILuaReflectionModule@@6B@`, 18/20 `??3@YAXPAX@Z` |

### `??_GZapRoadTracker@@UAEPAXI@Z`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `zap/zap_camera_ctrls.cpp#46` | 36 | `02E0A852` | 1 | 5/6 `??_7ZapRoadTracker@@6B@`, 10/20 `??1ZapComponentBase@@UAE@XZ`, 23/20 `??3@YAXPAX@Z` |
| `zap/zap_core_extended.cpp#117` | 30 | `9CAC294E` | 2 | 4/20 `??1ZapRoadTracker@@UAE@XZ`, 17/20 `??3@YAXPAX@Z` |

### `?Get@Engine@@SAPAV1@XZ`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `minimap/minimap_mspace.cpp#7`, `minimap/pip_civilian_traffic.cpp#9`, `minimap/traffic_lane_movie.cpp#6`, `network/mood_loading_online_error.cpp#34`, `network/network_event_sno.cpp#20`, `network/online_session_base.cpp#22`, `network/orbit_string_online_access.cpp#59`, `network/sno_snv_managers.cpp#11`, `zap/zap_attack_shield.cpp#15` | 20 | `E65FE81C` | 3 | 1/6 `?s_instance@Engine@@2PAV1@A`, 10/20 `?GetSingleton@Engine@@SAPAV1@XZ`, 15/6 `?s_instance@Engine@@2PAV1@A` |
| `ui/frontend_singleplayer_hud.cpp#3`, `ui/garage_frontend.cpp#9`, `ui/menu_controller_ops.cpp#7`, `ui/multiplayer_online_hud.cpp#11`, `ui/singleplayer_hud_online.cpp#11` | 20 | `E65FE81C` | 3 | 1/6 `?g_Engine@@3PAVEngine@@A`, 10/20 `?Engine_GetSingleton@@YAPAVEngine@@XZ`, 15/6 `?g_Engine@@3PAVEngine@@A` |
| `zap/zap_core_extended.cpp#37` | 20 | `E65FE81C` | 3 | 1/6 `?s_instance@Engine@@2PAV1@A`, 10/20 `?GetSingletonSlow@Engine@@SAPAV1@XZ`, 15/6 `?s_instance@Engine@@2PAV1@A` |

### `?GetEngineSingleton@@YAPAVEngine@@XZ`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `replay/film_director_ui.cpp#17`, `replay/replay_system.cpp#3` | 20 | `E65FE81C` | 3 | 1/6 `?g_EngineSingleton@@3PAVEngine@@A`, 10/20 `?Engine_GetSingleton@@YAPAVEngine@@XZ`, 15/6 `?g_EngineSingleton@@3PAVEngine@@A` |
| `world/hinf_prop_system.cpp#15`, `world/runtime_prop_fragments.cpp#7`, `world/skydome_animated_prop.cpp#11`, `world/world_streaming.cpp#17` | 20 | `E65FE81C` | 3 | 1/6 `?g_EngineSingleton@@3PAVEngine@@A`, 10/20 `?GetSingleton@Engine@@SAPAV1@XZ`, 15/6 `?g_EngineSingleton@@3PAVEngine@@A` |

### `?GetSingleton@Engine@@SAPAV1@XZ`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `audio/sim120hz_audio_bridge.cpp#22`, `core/vehicle_shadow_engine_slots.cpp#31`, `profile/profile_ext.cpp#139`, `profile/profile_manager.cpp#61`, `scoring/flow_states_scoring.cpp#31`, `scoring/flow_states_tail.cpp#51`, `world/chunk_providers_async.cpp#29`, `world/chunk_providers_audio.cpp#41`, `world/chunk_providers_prop_bill.cpp#68` | 20 | `E65FE81C` | 3 | 1/6 `?g_Engine@@3PAVEngine@@A`, 10/20 `?Engine_GetSingleton@@YAPAVEngine@@XZ`, 15/6 `?g_Engine@@3PAVEngine@@A` |
| `zap/zap_visual_controller.cpp#5` | 20 | `E65FE81C` | 3 | 1/6 `?s_instance@Engine@@2PAV1@A`, 10/20 `?GetSingletonSlow@Engine@@SAPAV1@XZ`, 15/6 `?s_instance@Engine@@2PAV1@A` |

### `?Release@?$ClassFactoryPtr@VInputActionMap@@@@QAEXXZ`

| File and section | Size | Checksum | U | Outgoing fields |
|---|---:|---|---:|---|
| `replay/film_director_ui.cpp#126`, `zap/zap_input_controller.cpp#58` | 63 | `8D1E5D4E` | 5 | 6/20 `?ClassFactory_ClassOf@@YAHPAX@Z`, 23/20 `??1InputActionMap@@QAE@XZ`, 30/20 `?ClassFactory_FreeObject@@YAXHPAX@Z`, 47/20 `??1InputActionMap@@QAE@XZ`, 53/20 `??3@YAXPAX@Z` |
| `world/hinf_prop_system.cpp#138` | 63 | `8D1E5D4E` | 5 | 6/20 `?ClassFactory_ClassOf@@YAHPAX@Z`, 23/20 `??1InputActionMap@@QAE@XZ`, 30/20 `?ClassFactory_FreeObject@@YAXHPAX@Z`, 47/20 `??1InputActionMap@@QAE@XZ`, 53/20 `?GameAllocator_Free@@YAXPAX@Z` |

## Input SHA-256

- audit `3a1b365c54702f90b86717a6be1292dd6234864cd6c0281f8778ca16c60d9fd5`
- ci `2e8c318c554b7d9b1ecd04c7886d6e3968904cad84310bfb9f09e17ba8fa1b9a`
- manifest `619c2bc91bfd906c982a4578970b4d891dc1dc29d0e7e6e28937a15c1a3bd9ab`
