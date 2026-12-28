# Link provider ambiguity in the v4 replay

CI accepted **421 repeated names with 1,391 definitions in 89 of 93 source files**. All are external `ANY` COMDATs. CI found zero duplicate-symbol errors. [CI's collision test](../tools/ci_compile_link_diag.py#L384) permits the linker to keep one definition without establishing which one, whether the bodies agree, or whether callers share an ABI. The probe still had [2,863 unresolved names](verification-v4.md#L32).

**Start with the scoring and cutscene virtual methods and the vehicle and online listeners.** They account for all 262 failed v4 observations whose exact target name is coalescible. The CI comparison flags 32 names. The [archived object comparison](../progress/provider-comparison.md) accounts for their outgoing fields and identifies seven more differences.

## What v4 can see

A provider is one decorated name, source path and section. All 1,391 are distinct file/name pairs. Of the 421 names, 273 have two providers, 89 have three and 59 have four to 44. The largest groups are `__real@3f800000` (44) and placement `new` (41).

| CI definition | Names | Providers | Files | Names targeted in v4 | Target observations | Providers listed in v4 | Owner only | Neither |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Code | 285 | 818 | 86 | 34 | 463 | 0 | 5 | 813 |
| Vtable | 27 | 92 | 45 | 23 | 161 | 80 | 0 | 12 |
| Other read-only data | 109 | 481 | 82 | 59 | 429 | 279 | 0 | 202 |
| Total | 421 | 1,391 | 89 | 116 | 1,053 | 359 | 5 | 1,027 |

The 590 data references list all CI candidates for 82 names. Deduplicating [v4 provider records](../tools/verify_relocs.py#L537) gives 359 definitions across 82 files. All 279 literal providers verified. Of 80 vtable providers, 48 were unproven and 32 failed. Their 280 slot observations cover 258 fields. The verified `ZapComponentBase` reference leads to five failed slots.

V4 [compares code bodies and relocation identities](../tools/verify_relocs.py#L623) separately. It serializes no function candidates in `sites[].providers`. Five code sections own 16 observations and are the only coalescible definitions with `landed_va`. Each has one peer with no observed fields. For 334 names (1,022 definitions), no provider appears in either role.

<details>
<summary>Provider counts by source file</summary>

Each triple gives total definitions, listed providers and additional owners. File stems are unique. The three largest contributors provide 299 definitions, of which 14 are listed.

| File | Counts | File | Counts | File | Counts |
|---|---:|---|---:|---|---:|
| `ai_path_manager_stuck` | 19 / 2 / 0 | `gear_core` | 0 / 0 / 0 | `replay_spooler_snap` | 2 / 1 / 0 |
| `ai_vehicle_pathfinder` | 20 / 5 / 0 | `graphics_manager_core` | 2 / 2 / 0 | `replay_stream` | 1 / 1 / 0 |
| `audio_manager` | 6 / 3 / 0 | `graphics_resource_mgr` | 6 / 1 / 0 | `replay_system` | 5 / 3 / 0 |
| `audio_subsystems` | 5 / 2 / 0 | `hinf_prop_system` | 16 / 9 / 0 | `replay_vehicle` | 4 / 0 / 0 |
| `calibration_core` | 2 / 1 / 0 | `input_control_sets` | 1 / 0 / 0 | `route_arrows_tracking` | 11 / 3 / 0 |
| `camera` | 0 / 0 / 0 | `lane_track_trajectory` | 111 / 7 / 0 | `runtime_prop_fragments` | 7 / 2 / 0 |
| `camera_controller_scene` | 13 / 5 / 0 | `lua_host` | 3 / 2 / 0 | `scene_render_view` | 17 / 9 / 0 |
| `camera_scene_cross_tu` | 3 / 0 / 0 | `lua_markers_props` | 27 / 6 / 0 | `sim120hz_audio_bridge` | 15 / 2 / 0 |
| `camera_system` | 5 / 4 / 0 | `lua_modules_felony_shop` | 20 / 6 / 0 | `singleplayer_hud_online` | 11 / 6 / 0 |
| `chunk_providers_async` | 20 / 3 / 0 | `lua_race_atlas_modules` | 14 / 4 / 0 | `skydome_animated_prop` | 12 / 8 / 0 |
| `chunk_providers_audio` | 18 / 2 / 0 | `lua_spawn_routes_modules` | 17 / 4 / 0 | `sno_snv_managers` | 24 / 4 / 0 |
| `chunk_providers_prop_bill` | 28 / 3 / 0 | `lua_spool_props_modules` | 21 / 6 / 0 | `speech_particle_commentary` | 5 / 0 / 0 |
| `citylock_autopilot` | 10 / 6 / 0 | `menu_controller_ops` | 4 / 2 / 0 | `traffic_lane_movie` | 13 / 4 / 0 |
| `citylock_barriers` | 7 / 3 / 0 | `minimap_mspace` | 20 / 7 / 0 | `traffic_road_selector` | 23 / 8 / 0 |
| `cockpit_occupant` | 15 / 5 / 0 | `mmdk_menu_controller` | 1 / 1 / 0 | `ui_font_dialog` | 4 / 2 / 0 |
| `commentary_manager_core` | 10 / 4 / 0 | `mood_loading_online_error` | 18 / 4 / 0 | `vehicle_shadow_engine_slots` | 6 / 0 / 0 |
| `cutscene_director_audio` | 17 / 4 / 0 | `multiplayer_online_hud` | 13 / 6 / 0 | `vehicle_sim_arbiter` | 12 / 4 / 0 |
| `cutscene_track_core` | 33 / 10 / 0 | `network_event_sno` | 27 / 6 / 0 | `vehicle_spec_vsct` | 5 / 2 / 0 |
| `cutscene_track_types` | 33 / 6 / 0 | `online_session_base` | 9 / 3 / 0 | `world_streaming` | 8 / 4 / 0 |
| `dialogs_leaderboard_oneshot` | 11 / 1 / 0 | `orbit_string_online_access` | 20 / 3 / 0 | `zap_attack_shield` | 12 / 5 / 0 |
| `dynamic_light_pool` | 4 / 2 / 0 | `orphanage_assist` | 21 / 8 / 0 | `zap_camera_ctrls` | 9 / 4 / 0 |
| `felony_events_lists` | 19 / 7 / 0 | `particle_explosions` | 10 / 5 / 0 | `zap_core` | 2 / 0 / 0 |
| `felony_vehicle_core` | 11 / 3 / 2 | `pip_civilian_traffic` | 17 / 3 / 0 | `zap_core_extended` | 34 / 14 / 0 |
| `film_director_ui` | 15 / 8 / 0 | `player_analysis_felony` | 26 / 10 / 0 | `zap_events_tasks` | 6 / 2 / 0 |
| `flow_states_scoring` | 26 / 4 / 1 | `player_gameplay` | 5 / 1 / 0 | `zap_input_controller` | 6 / 1 / 0 |
| `flow_states_tail` | 28 / 7 / 0 | `player_zap_controller` | 3 / 0 / 0 | `zap_lists_settings` | 10 / 4 / 0 |
| `frontend_singleplayer_hud` | 3 / 1 / 0 | `profile_ext` | 123 / 6 / 0 | `zap_selector_spawn` | 12 / 5 / 0 |
| `game_vehicle_core` | 4 / 3 / 0 | `profile_manager` | 65 / 1 / 0 | `zap_state` | 15 / 6 / 2 |
| `game_vehicle_ext` | 13 / 2 / 0 | `renderer_math_params` | 12 / 10 / 0 | `zap_transition_enter_l0` | 27 / 11 / 0 |
| `game_vehicle_kinematics` | 20 / 4 / 0 | `replay_core` | 0 / 0 / 0 | `zap_transition_tasks_l5` | 0 / 0 / 0 |
| `garage_frontend` | 17 / 8 / 0 | `replay_game_state` | 2 / 1 / 0 | `zap_visual_controller` | 4 / 2 / 0 |

</details>

## Resolved uses and address evidence

Only **30** coalescible names appear in `resolved`, with 141 providers across 60 files. Another 24 [weak aliases](../tools/ci_compile_link_diag.py#L435) map `??_E` to 24 of those same `??_G` deleting destructors. Of the 54 spellings across 51 referring files, 51 lack a provider address, 29 lack a joined use and 28 lack both.

| Resolved spelling | Names | File/name pairs | COFF fields | Fields joined | v4 observations | Verified | Unproven | Failed |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Direct, multiple providers | 30 | 101 | 327 | 189 | 189 | 2 | 187 | 0 |
| Weak, multiple providers | 24 | 81 | 83 | 69 | 80 | 2 | 58 | 20 |
| Multiple providers combined | 54 | 182 | 410 | 258 | 269 | 4 | 245 | 20 |
| All CI resolutions, including single providers | 802 | 1,081 | 2,203 | 1,208 | 1,224 | 539 | 466 | 219 |

- All 189 recovered REL32 targets with multiple providers agree with v4. The [Engine member](verification-v4.md#L24) accounts for 181, all unproven. Four placement `new` and two `CallbackTrackerList` destructor uses are also unproven. Only [`~PlayerZapState`](../decomp/src/zap/zap_state.cpp#L25) and [`~ZapTimeController`](../decomp/src/zap/zap_state.cpp#L88) agree with a recorded provider address. The other two verified observations are `TrafficEventSpawnerBase` slots supported by the function database.
- Of 69 joined DIR32 fields, seven occur at two bases and two at three. The 152 gaps comprise 81 `.debug$F` records (all direct uses of the 24 `??_G` names), 59 code fields and 12 slots. Excluding debug leaves 258 of 329 fields covered.
- Five groups have no joined use even through aliases. They are the [`DamageFakerVehicleList` destructor](../decomp/src/vehicle/felony_vehicle_core.cpp#L29) and the deleting destructors of `IResourceProvider`, `LuaReflectionModuleBase`, `stdext::exception` and `std::logic_error`.

### Unsupported single-provider addresses

Across **all 802** resolutions, 527 lack `landed_va`, 278 lack a joined field and 276 lack both. All 907 recovered CI targets agree with v4. Of 541 observations with an annotated provider, 538 agree with its address. The three exceptions each have a single provider.

| Use | Field | v4 base | Provider address |
|---|---|---|---|
| [TrafficRoad lanes](../decomp/include/minimap/TrafficRoadSelector.h#L735) | `0x00773DD3` | `0x0077D8B0` | [`TrafficLaneTrack` constructor](../decomp/src/minimap/traffic_lane_movie.cpp#L298) `0x00769DC0` |
| [OnlineRaceManagerLuaModule slot](../decomp/include/lua/LuaSpawnRoutesModules.h#L292) | `0x00E0D024` | `0x00C28B85` | [`InitMetadata`](../decomp/src/lua/lua_race_atlas_modules.cpp#L68) `0x006762B0` |
| [OnlineMenuController slot](../decomp/include/ui/SingleplayerHudOnline.h#L1067) | `0x00E1A5DC` | `0x006D3E20` | [`MenuController::UpdateImpl`](../decomp/src/ui/menu_controller_ops.cpp#L394) `0x006CC020` |

## Review families

Of 421 exact names, five appear both as direct CI resolutions and v4 targets, 25 only as resolutions, 111 only as targets and 280 as neither. Of those 280, only the [`PauseMenuFlowState`](../decomp/src/scoring/flow_states_scoring.cpp#L396) and [`SelfRightVehicleList`](../decomp/src/vehicle/felony_vehicle_core.cpp#L24) destructors own observed fields, leaving **278 names with 811 definitions** outside all three sets.

The 1,053 exact-name observations comprise 189 joined uses and 864 references to names defined in the owning file. V4 verified 448, left 343 unproven and failed 262. All failures involve [contradictory bindings](../tools/verify_relocs.py#L1124) for 23 names. Of those failures, 39 also fail the local target check. Counts below distinguish references **to** a table from slots **inside** it.

| Family | Evidence to review |
|---|---|
| `IActiveLifeBehaviour` and `PauseMenuFlowState` | Eleven inherited method names have 154 failed slot observations. The base table has 58 references to `0x00EA5C30` and 22 definitions. Nineteen have [one slot](../decomp/include/cockpit/CockpitOccupant.h#L479), one has [two](../decomp/include/world/HinfPropSystem.h#L317), and the [tail](../decomp/include/scoring/FlowStatesTail.h#L87) and [scoring](../decomp/include/scoring/FlowStatesScoring.h#L557) declarations have 12 and 15. The same 48/60-byte split reaches the pause table at `0x00E2C71C` three times. |
| `CutsceneTrackBase` | [Core](../decomp/include/cutscene/CutsceneTrackCore.h#L405) and [Types](../decomp/include/cutscene/CutsceneTrackTypes.h#L415) supply the same 12 placeholder names at `+0x04` through `+0x30`. Ten have conflicting destinations across nine tables each, giving 90 failures. `VSlot10` and `VSlot28` account for 18 unproven observations. Check derived overrides before sharing stubs. |
| `IVehicleDeletionListener` | All 15 table references fail across two bases. Four providers are four bytes and four are eight. Even the short forms disagree at slot zero, with a [virtual destructor](../decomp/include/minimap/MinimapMspace.h#L316) versus [a pure callback](../decomp/include/zap/ZapAttackShield.h#L152). The longer forms take [no argument](../decomp/include/audio/CommentaryManagerCore.h#L98) or [a vehicle pointer](../decomp/include/zap/ZapCoreExtended.h#L109). |
| `IOnlineErrorListener` | All three references fail across three bases. Compare [one slot](../decomp/include/network/OrbitStringOnlineAccess.h#L401) with [four](../decomp/include/network/MoodLoadingOnlineError.h#L710). Together the two listener families explain all 20 failed weak-alias observations, split between `0x00791990` and `0x00C28B85`. |

V4 flags competing definitions at **271 sites across ten names**. Besides the 181 Engine references, the [extent check](../tools/verify_relocs.py#L1091) flags 86 references to seven tables. The four tables above account for 79. The [three-slot](../decomp/include/network/NetworkEventSNO.h#L497) and [15-slot](../decomp/include/network/SnoSnvManagers.h#L381) `NetReplicatedObject` and primary `SNO` tables agree on their first three entries at each base (three and two references). [Orbit](../decomp/include/network/OrbitStringOnlineAccess.h#L396) and [Profile](../decomp/include/profile/ProfileExt.h#L303) supply one and two `IPlatformUserListener` slots (two references). Four more references flag [equal-sized wrapper tables with different targets](verification-v4.md#L26).

Equal extents can also conceal a shared error. All five [`ILuaReflectionModule`](../decomp/include/lua/LuaMarkersProps.h#L203) tables have seven slots. Fourteen references reach `0x00EA5C30`. All 30 `__purecall` slots at offsets `+0x04` through `+0x18` fail locally. Slot zero remains unproven in all five.

## Differences without a selected provider

**18 names** differ in section size, checksum or relocation count. Eight vtables and nine functions differ in size. The [`CallbackTrackerList`](../decomp/include/network/OrbitStringOnlineAccess.h#L215) constructor has two checksums across four 24-byte bodies with no relocations. [Different initialization order](../decomp/include/audio/DialogsLeaderboardOneShot.h#L75) alone need not change the resulting state.

- The eighth table, `IResourceProvider`, has no v4 observation. [Audio](../decomp/include/world/ChunkProvidersAudio.h#L216) puts two pure slots before the destructor. [Async](../decomp/include/world/ChunkProvidersAsync.h#L243) and [PropBill](../decomp/include/world/ChunkProvidersPropBill.h#L198) put the destructor first.
- `VehicleHandle` has [empty](../decomp/include/lua/LuaMarkersProps.h#L326), [one-field](../decomp/include/vehicle/GameVehicleCore.h#L10) and [two-field](../decomp/include/audio/CommentaryManagerCore.h#L111) constructors of 3, 9 and 16 bytes. `RuntimePropHandle` [leaves fields untouched](../decomp/include/vehicle/VehicleSimArbiter.h#L184) or [clears both](../decomp/include/lua/LuaMarkersProps.h#L434). Both constructor names lack mapped uses.

**14 more names** agree on all three measures and differ in outgoing undefined references. Only eight have all relocation fields represented in that inventory. Besides three Engine helpers, these are two `AsyncTaskGroupHolder` destructors ([`Destruct`](../decomp/include/render/GraphicsResourceMgr.h#L345) versus [`Destroy`](../decomp/include/ui/GarageFrontend.h#L566)), `InputActionMap` deletion and `ClassFactoryPtr<InputActionMap>::Release` ([allocator](../decomp/include/world/HinfPropSystem.h#L11) versus [ordinary delete](../decomp/include/replay/FilmDirectorUI.h#L72)), and `ZapLevel::operator=` ([static members](../decomp/include/zap/ZapState.h#L82) versus [globals](../decomp/include/zap/ZapTransitionEnterL0.h#L152)). Different spellings can alias. Missing undefined fields may bind locally. The remaining 389 names pass only these two comparisons.

## What the archived objects add

The [section inventory](../progress/provider-comparison.md#provider-sections) covers **144 definitions in 63 files** for the original 32 names. All 93 objects match the archive manifest. Their definitions, weak mappings, alternate names, section identities and undefined fields agree with CI. Each archived `.debug$S` section is four bytes larger. The section hashes describe the archived compilation only.

- **18 metadata differences.** All 18 also differ in raw section bytes. Four constructors have no outgoing relocations. The other 14 have distinct outgoing signatures. The [six destructor comparisons](provider-destructors.md) relate the audio, cutscene, vehicle and Zap differences to their declarations.
- **14 differences in undefined references alone.** Three agree on both bytes and full target names. These are the `NetReplicatedObject` copy constructor and the `PlayerZapState` and `ZapTimeController` tables. A target is defined in one referring object and undefined in the other. The remaining 11 still differ in outgoing names. Across the original 32, CI lists 278 of 379 outgoing fields as undefined. All 101 others reference external symbols defined in the same object.
- **Seven additional differences.** In 36 sections across 14 files, identical bytes within each name conceal different table references. The ordinary destructors differ at offset 2 and the deleting forms at offset 10. The cutscene transform interface references its own table or `CutsceneInterfaceBase`. Both Lua classes reference `ILuaReflectionModule` or `LuaModuleLifetime`. The vehicle deletion listener references itself or `IActiveLifeBehaviour`. None of the 53 outgoing fields has a v4 observation. The [weak references](../progress/provider-comparison.md#weak-references) to the vehicle deleting form include seven fields observed at two bases each. All 14 observations failed binding.

### Missing and contradictory records

For the original 32, **17 names** have no direct CI resolution, weak fallback to that name, exact v4 incoming observation, provider listing or owned observation. This leaves room for same-object references. For example, the archive contains **41** non-debug references to `IResourceProvider` and five outgoing fields in its tables. None has a v4 observation. The three deleting destructors with direct CI entries only in `.debug$F` have 26 separate weak references, all unproven.

Of 568 exact incoming non-debug fields, 277 have observations. Six are verified, 253 unproven and 18 failed binding across the two listener tables. Of the 379 outgoing fields, 161 have 183 observations. V4 verified 21, left 57 unproven and failed 105 on binding, including eight also failing local checks. A provider listing can recur for every incoming reference. The 1,442 listings cover 48 distinct sections. Unobserved fields contribute to none of these verdicts.

The archive establishes which symbols each object references. Determining the selected provider requires independent link or implementation evidence. An equal address, equal data hash or permissive COMDAT rule cannot settle that question.

### Offline replay

From the repository root run the [comparison tool](../tools/compare_link_providers.py) with the reviewed pair below and `build/relocs/archive_07eb825`. It checks pinned input hashes, rejects changes to the manifest or objects and creates output files exclusively. Use a fresh output name on the first run. The JSON records the section coordinates and zero-based v4 indices for each field.

```powershell
python -B tools/compare_link_providers.py --markdown --verify progress/provider-comparison.md
python -B tools/compare_link_providers.py --out build/provider-review.json
python -B tools/compare_link_providers.py --verify build/provider-review.json
```

## Reproduce the original CI comparison

1. Under `build/` use `ci_v4_integrity23/report.json` and `relocs/v4_local_slots_5.json`. Both SHA-256 values match the [recorded replay](verification-v4.md#L87). CI's `relocation_evidence.input_digest` matches v4's `input_digest`.
2. Join `coalescible[name]` to `units[].coff.sections` by path and section index. Classify `.text`, `??_7` and remaining `.rdata`. Compare `(size, checksum, relocations)`, then sorted multisets of `(section_offset, type, exact undefined name)` per section. Count listed and owning definitions by matching file, section and exact symbol to `sites[].providers[]` and `owner_file/owner_section/owner` respectively.
3. For each `resolved` spelling, [join](../tools/ci_reloc_evidence.py#L56) its `coff.undefined` fields to external v4 sites by owner file, section, `owner_offset + int(va, 16) - int(owner_va, 16)`, relocation type and original symbol. Check recorded callers and targets against `function` and `base`. Count fields for coverage and observations for [status](../tools/verify_relocs.py#L513). Split by provider count and presence of `aliases`. Independently filter `sites[].symbol` by membership in `coalescible` without alias substitution.
