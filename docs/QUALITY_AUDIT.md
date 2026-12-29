# PC 1.04 source quality audit

[Current source review](#current-source-review) and [generated results](#audit-results) cover 18 pointer operations, four debts and zero hygiene warnings. In the historical `3bf3c76` audit on 26 December 2026 the read-only landing gate recompiled all 93 translation units on `dsf-build` and reported **3,485/3,485 exact matches** covering 299,951 bytes. The source audit and live boundary refresh both exited 0. All measurements use the repository's MSVC 2008 SP1 flags and the PC 1.04 executable identified in the [build manifest](../builds/pc-1.04.json).

## Historical changes from `df76730` to `3bf3c76`

| Measure | Before | After |
|---|---:|---:|
| Verified SIZE overrides | 128/160 | 160/160 |
| Errors from `--check` | 47 | 0 |
| Unreviewed pointer operations | 13 | 0 |
| Pointer candidates | 54 | 28 |
| Reviewed pointer debt | 21 | 4 |
| TUs with both a matching note and a current registry row | 85/85 | 85/85 |
| Hardcoded virtual address casts | 0 | 0 |
| Hygiene warnings | 24 | 24 |

The original 47 errors comprised 32 missing measurements, 13 unreviewed pointer operations and two unused shared headers. The probe found **no hidden truncations**. All 160 extents, covering 22,410 bytes in 55 TUs, agree with the annotations and both lengths in the progress records.

The historical pointer review classified 24 operations as layout and four as debt. The remaining debt was the keyframe payload offset in `CutsceneDirectorAudio.h`, two calling-convention stub words in `gear_core.cpp` and a separate OrbitString capacity read in `mood_loading_online_error.cpp`. Those files were outside this cleanup. The 24 advisories comprised 20 stale references among 49 `TODO(match)` comments, two repeated Level-5 destructors, a shared replay guard and one non-ASCII comment.

## Historical C++ changes

The 12 edited TUs contain **547 functions and 50,196 bytes**. Each passed `match.py` with zero byte differences, first as an isolated spike and again in its normal include path. See the [matching notes](REMATCH.md#matching-notes) for the affected VAs and failed alternatives.

| Translation unit | Change | Exact |
|---|---|---:|
| [Scene render view](../decomp/src/render/scene_render_view.cpp) | Deleted the unreachable branch at `0x006C1BB0` while keeping the switch order. | 43/43 |
| [Vehicle pathfinder](../decomp/include/ai/AIVehiclePathfinder.h) | Named the signed runner state at +4 and checked its offset and the 0x18-byte runner size. | 46/46 |
| [Particle explosions](../decomp/include/fx/ParticleExplosions.h) | Exposed the low and high words without volatile casts. Passing the UID member preserves the graphics API's existing `uint64_t *` parameter. | 45/45 |
| [Audio dialogs](../decomp/include/audio/DialogsLeaderboardOneShot.h) | Embedded the 0x117B0-byte error manager at +4. | 45/45 |
| [UI dialogs](../decomp/include/ui/UiFontDialog.h) | Completed the priority queue and host fields and checked the same manager size and overlay offset. | 48/48 |
| [OrbitString](../decomp/include/network/OrbitStringOnlineAccess.h) | One checked capacity header handles allocation, reads, writes and release. The empty sentinel has no prefix. | 48/48 |
| [Graphics manager](../decomp/src/render/graphics_manager_core.cpp) | Aligned the values, keys and optional auxiliary array after the 0x24-byte shader block in both pool allocators. | 48/48 |
| [Renderer math](../decomp/src/render/renderer_math_params.cpp) | Applied the same size check and 16-byte alignment rule in the frame arena. | 43/43 |
| [Singleplayer HUD](../decomp/include/ui/SingleplayerHudOnline.h) | Read the counter through the existing `LargeInteger` word layout and retained the low-word load order. | 48/48 |
| [Cutscene tracks](../decomp/src/cutscene/cutscene_track_types.cpp) | Read the first preload key's character ID from a checked field at +8. | 48/48 |
| [Graphics resources](../decomp/src/render/graphics_resource_mgr.cpp) | Copied the format-1 color using the size of the 16-byte pixel buffer. | 41/41 |
| [Audio chunks](../decomp/include/world/ChunkProvidersAudio.h) | Modeled both AMBV tables. Each holds 128 records with a 0x20-byte stride. The environment table starts at +0x1000. | 44/44 |

These edits resolved **17 previously reviewed debt sites** and replaced eight of the 13 new pointer operations. Of the five retained sites, two resolve ATRD chunk-relative boundaries, two resolve ASRD entry-relative boundaries and one advances the runtime prop pool by a complete node. The pool's existing implementation passed 48/48. Reusing the cached slot added a separate store.

The earlier barrier trial at [world_streaming.cpp](../decomp/src/world/world_streaming.cpp#L467), VA `0x00583F80`, moved the callback stack load from +0x34 to +0x32 and changed six bytes in a 69-byte body. The barrier remains.

### Relocations

`match.py` masks relocations. The independent `verify_relocs.py --json` results were identical before and after for every edited TU, including targets, addends, symbols, review flags and errors. There were **zero new relocation failures**. Seven edited TUs still return a nonzero relocation status. The full data for the 13 reviewed TUs also compared equal when checked together.

| Scope | Sites | Verified | Unproven | Failed |
|---|---:|---:|---:|---:|
| 12 edited TUs, individual checks | 2,252 | 1,389 | 715 | 148 |
| Including the unchanged runtime prop TU, combined check | 2,362 | 1,439 | 775 | 148 |

The existing failures comprise 129 vtable slots, six globals, six vtables, five calls and two constants. The [relocation audit](../research/reloc-verification-audit.md) explains the evidence categories. A passing byte comparison alone cannot establish linkage.

## Independent SIZE measurement

The [remote probe](../tools/audit_size_boundaries.py) receives only entry VAs. Capstone follows reachable x86 control flow, checks VC9 alignment instructions and includes bounded switch tables and byte remaps. The probe checks padding to the next 16-byte boundary. The local audit verifies the executable hash, probe digest, AOT map, next indexed entry, annotations and progress lengths. The [snapshot](../builds/size-boundaries.json) contains metadata only.

| Comparison with AOT | Count | Byte difference | Observation |
|---|---:|---:|---|
| Larger, switch | 48 | +2,497 | 2,416 bytes of tables and remaps plus 81 alignment bytes |
| Larger, internal gaps | 98 | +490 | Verified VC9 padding and short jumps over it |
| Larger, reachable debug break | 3 | +92 | One branch target and two fallthrough paths, including 17 internal gap bytes |
| Larger, constructor | 1 | +860 | The 29-byte AOT entry for `0x00732520` ends just before a call. Execution continues to the return at `0x00732898`, spanning 889 bytes. |
| Missing in AOT | 5 | +115 | Five VSCT entries of 6, 13, 33, 45 and 18 bytes |
| Smaller, external tail | 5 | -401 | Each difference equals the reachable instruction bytes at an aligned jump destination |

The 150 extensions add 3,939 bytes. The 155 existing AOT entries total 18,757 bytes. Including the missing bodies and excluding separate jump targets gives 18,757 + 3,939 + 115 - 401 = 22,410 bytes.

### Traps and padding

At `0x0076FFE0` a branch reaches the trap at `0x007700B0`. In both graphics routines the lookup tests its result and jumps over the error path on success. Failure falls through to a single `int3`. Both paths resume after the break with argument pushes, a cleanup call and a return. Their other branches extend farther.

| Entry | Trap | Error-path return | Last return | Body bytes | Trailing CC bytes |
|---|---|---|---|---:|---:|
| `0x00BAC3A0` | `0x00BAC3E2` | `0x00BAC3F8` | `0x00BAC47C` | 223 | 1 |
| `0x00BAC530` | `0x00BAC572` | `0x00BAC58B` | `0x00BAC60F` | 226 | 14 |

A reachable trap must be a single byte inside the body, with a successor in the probe window. The walker rejects a second `CC`, an undecodable successor and a trap immediately before a 16-byte boundary where a single padding byte could lead into the next function. A return ends traversal of its path before the padding check.

### External jump targets

| Caller | AOT | Caller bytes | Trailing CC | Jump target | Reachable target bytes |
|---|---:|---:|---:|---|---:|
| `0x00488F00` | 158 | 30 | 2 | `0x00488CB0` | 128 |
| `0x00488F90` | 171 | 30 | 2 | `0x00488D30` | 141 |
| `0x0048E440` | 160 | 30 | 2 | `0x0048E320` | 130 |
| `0x004A6C10` | 38 | 37 | 11 | `0x004F7B20` | 1 |
| `0x00BAB020` | 11 | 10 | 6 | `0x00BAFFB0` | 1 |

## Current source review

The current offline audit passes `--check`. **Strict mode exits 1 on four reviewed pointer operations.** The 24 hygiene warnings belong to the earlier `3bf3c76` report. The provider checkpoint retained the earlier boundary measurements. Two batches integrated 18 existing definitions, consolidated the replay lookup with its callers and placed the 10-node list copy with the three online error callers. No SIZE annotations changed.

| Measure | Earlier report | Current audit |
|---|---:|---:|
| Translation units | 93 | 93 |
| Files / lines | 188 / 89,026 | 204 / 89,298 |
| Marked units with current registry and note | 85/85 | 88/88 |
| Physical steering markers | 2,110 | 2,107 |
| Layout operations / debt operations | 24 / 4 | 14 / 4 |
| Hygiene warnings | 24 | 0 |
| Verified SIZE overrides | 160/160 | 160/160 |

The [TODO inventory](../research/quality-todos.md) traces all 20 stale references to unique owners. `8f4988c` removed 19 and `dc30903` removed the profile reference. Seven of the subsequent 29 TODOs now have landed definitions. The remaining 22 comments name distinct untracked VAs. The [hygiene review](../research/quality-hygiene.md) checks both Level-5 destructor definitions, the shared replay guard and the non-ASCII comment. All 111 guards are unique and all 204 audited files are ASCII.

The ten retired layout operations were two [relocation halfword writes](../decomp/include/render/SceneRenderView.h#L288-L296), six reads now handled by [QueuePendingUid](../decomp/src/render/graphics_manager_core.cpp#L90-L100) and two [menu UID reads](../decomp/src/ui/menu_controller_ops.cpp#L499-L507). The [current ledger](REMATCH.md#pointer-review) groups 18 operations into 14 rows. The notes below identify the prior digests at `d7d9741`. Every prior digest was checked before switching to the full-file review format.

| Evidence | Layout | Debt | Scope and limits |
|---|---:|---:|---|
| [Gear](../research/quality-gear.md) | 0 | 2 | The unannotated stub reads a likely dispatch word and a second word beyond the declared object. Its caller has an unresolved helper target and a failed delete binding. |
| [Cutscene](../research/quality-cutscene.md) | 2 | 1 | The payload at +8 follows a variable stride. Keep payload bounds separate from the preloaded scene offsets. |
| [OrbitString](../research/quality-orbit.md) | 2 | 1 | The separate getter duplicates a typed prefix read. Sentinel identity and signedness across translation units remain open. |
| [World](../research/quality-world.md) | 6 | 0 | Chunk and entry offsets use different bases. The final ASRD entry requires a readable successor. Both pool advances assume capacity. |
| [Cockpit, renderer and scoring](../research/quality-layouts.md) | 4 | 0 | Table offsets, aligned arrays, relocation links and local packing have identifiable representations. Runtime bounds remain unverified. |

A review digest now includes the decision, reason, ordered locations and complete containing file. This conservative rule reopens even unrelated edits in that file. Other files and semantic intent require manual review. Duplicate or overlapping claims receive no credit. A note must identify the annotated owners it lists and pass the marker and size checks. A matching note can still describe several functions. The scanner does not prove historical compiler intent.

The 2,107 physical markers comprise 848 in source and 1,259 in headers. Counting each reachable header once per consuming TU yields 2,213 occurrences. The [dashboard reconciliation](../progress/PROGRESS.md#L20-L29) adds 510 internal gap bytes, 932 additional reachable bytes, 81 alignment bytes, 2,416 switch bytes and 115 unindexed bytes to 298,902 indexed bytes, then excludes 401 external target bytes. That gives 302,555 matched bytes. The 932 additional bytes include 857 in the constructor and 75 in three trap cases. The constructor also contributes three gap bytes.

The saved evidence has five distinct external destinations and no direct SIZE row for any of them. The new cross-checks reject conflicting callers and incompatible direct measurements when present. Synthetic fixtures exercise those cases. Each probe window is limited to 4 KiB including its own padding. This offline run did not repeat the historical remote build, relocation check or boundary probe.

## Scope and reproduction

The scanner masks comments and literals, balances delimiters, tracks simple cast aliases and follows quoted includes. Direct `decomp/include/common/*.h` headers are opt-in. They remain subject to pointer and hygiene checks, and their steering sites enter every consuming TU's registry. Shared markers count once in physical totals and once per consuming TU in the registry. The scanner does not expand macros or infer every C++ type. Human review remains necessary for intent and historical notes.

Run from the repository root. The offline quality tests use synthetic instructions and require only Python's standard library. The live refresh needs the AOT index and SSH access to the existing Capstone and pefile environment on `dsf-build`. The 4 KiB window and supported VC9 dispatch shapes cover this snapshot. Unsupported control flow fails the refresh.

```powershell
python tests/test_audit_decomp_quality.py
.\tests\run_all.ps1
python tools/audit_decomp_quality.py --check
python tools/audit_decomp_quality.py --json
python tools/audit_decomp_quality.py --markdown
python tools/audit_decomp_quality.py --strict
```

The strict command intentionally returns 1 while reviewed debt remains. The default report uses the saved measurements and checks the local AOT size map when available. Use `--index <path>` to select another index. The refresh writes a snapshot only after all extents verify. For each edited source run `python tools/match.py <tu.cpp>` and compare `python tools/verify_relocs.py <tu.cpp> --json` with the same TU before the edit.

`--check` fails on unreviewed pointers, hardcoded addresses, stale or missing registry data, invalid annotations, missing headers or guards, warning suppression, inconsistent progress or unverified boundaries. `--strict` also fails on reviewed debt and hygiene warnings. The following tables come from `--markdown`.

## Audit results

105 TUs, 347 files, 90,252 lines, 3,507 annotations, 3,507 progress records.
160/160 SIZE boundaries verified (snapshot + AOT). 102/102 marked TUs documented, 2,054 physical markers (2,991 counted across TUs).
18 pointer candidates, 14 review rows, 14 layout, 4 debt, 0 unreviewed, 0 hardcoded addresses, 0 hygiene warnings, 0 errors.

### Physical occurrences

| Marker | Count |
|---|---:|
| assume | 5 |
| dead | 0 |
| dtor | 322 |
| float_control | 2 |
| forceinline | 480 |
| helper | 72 |
| intrinsic | 16 |
| ipa | 177 |
| noinline | 443 |
| optimize | 4 |
| read | 2 |
| rw | 58 |
| size | 160 |
| stl | 25 |
| trap | 7 |
| union | 45 |
| variadic_ctor | 1 |
| volatile | 230 |
| write | 5 |

### Translation units

Counts include reachable project headers once per TU. Shared headers appear in multiple rows. Density counts all markers including SIZE per 100 annotated functions. Pointer counts include reviewed layout operations. A dash means no registry row is required.

| TU under `decomp/src` | Functions | Pointers | SIZE | Markers | Per 100 | REMATCH |
|---|---:|---:|---:|---:|---:|---|
| `ai/ai_path_manager_stuck.cpp` | 41 | 0 | 2 | 47 | 114.6 | yes |
| `ai/ai_vehicle_pathfinder.cpp` | 46 | 0 | 0 | 24 | 52.2 | yes |
| `audio/audio_manager.cpp` | 45 | 0 | 1 | 7 | 15.6 | yes |
| `audio/audio_subsystems.cpp` | 49 | 0 | 2 | 17 | 34.7 | yes |
| `audio/commentary_event_accessors.cpp` | 5 | 0 | 0 | 31 | 620.0 | yes |
| `audio/commentary_manager_core.cpp` | 42 | 0 | 3 | 40 | 95.2 | yes |
| `audio/dialogs_leaderboard_oneshot.cpp` | 45 | 0 | 5 | 20 | 44.4 | yes |
| `audio/sim120hz_audio_bridge.cpp` | 47 | 0 | 2 | 38 | 80.9 | yes |
| `audio/speech_particle_commentary.cpp` | 45 | 0 | 2 | 21 | 46.7 | yes |
| `camera/camera.cpp` | 14 | 0 | 0 | 10 | 71.4 | yes |
| `camera/camera_controller_scene.cpp` | 42 | 0 | 1 | 20 | 47.6 | yes |
| `camera/camera_scene_cross_tu.cpp` | 2 | 0 | 0 | 16 | 800.0 | yes |
| `camera/camera_system.cpp` | 19 | 0 | 0 | 11 | 57.9 | yes |
| `citylock/citylock_active_barrier.cpp` | 1 | 0 | 0 | 15 | 1500.0 | yes |
| `citylock/citylock_barrier_builder.cpp` | 1 | 0 | 0 | 15 | 1500.0 | yes |
| `citylock/citylock_barriers.cpp` | 43 | 0 | 0 | 15 | 34.9 | yes |
| `citylock/route_arrow_array.cpp` | 2 | 0 | 0 | 7 | 350.0 | yes |
| `citylock/route_arrows_tracking.cpp` | 45 | 0 | 3 | 13 | 28.9 | yes |
| `cockpit/cockpit_occupant.cpp` | 45 | 1 | 8 | 34 | 75.6 | yes |
| `cockpit/pedestrian_accessories.cpp` | 2 | 0 | 0 | 19 | 950.0 | yes |
| `core/calibration_core.cpp` | 4 | 0 | 0 | 0 | 0.0 | - |
| `core/gear_core.cpp` | 37 | 2 | 0 | 67 | 181.1 | yes |
| `core/vehicle_shadow_engine_slots.cpp` | 48 | 0 | 3 | 48 | 100.0 | yes |
| `cutscene/cutscene_director_audio.cpp` | 44 | 3 | 4 | 58 | 131.8 | yes |
| `cutscene/cutscene_track_core.cpp` | 44 | 0 | 2 | 27 | 61.4 | yes |
| `cutscene/cutscene_track_types.cpp` | 47 | 0 | 1 | 40 | 85.1 | yes |
| `fx/dynamic_light_pool.cpp` | 41 | 0 | 1 | 23 | 56.1 | yes |
| `fx/particle_explosions.cpp` | 46 | 0 | 0 | 29 | 63.0 | yes |
| `lua/lua_host.cpp` | 47 | 0 | 0 | 10 | 21.3 | yes |
| `lua/lua_markers_props.cpp` | 48 | 0 | 4 | 42 | 87.5 | yes |
| `lua/lua_modules_felony_shop.cpp` | 48 | 0 | 0 | 22 | 45.8 | yes |
| `lua/lua_race_atlas_modules.cpp` | 48 | 0 | 0 | 11 | 22.9 | yes |
| `lua/lua_spawn_routes_modules.cpp` | 48 | 0 | 0 | 36 | 75.0 | yes |
| `lua/lua_spool_props_modules.cpp` | 47 | 0 | 0 | 43 | 91.5 | yes |
| `minimap/minimap_mspace.cpp` | 45 | 0 | 1 | 22 | 48.9 | yes |
| `minimap/pip_civilian_traffic.cpp` | 48 | 0 | 5 | 41 | 85.4 | yes |
| `minimap/traffic_lane_movie.cpp` | 48 | 0 | 1 | 34 | 70.8 | yes |
| `minimap/traffic_road_selector.cpp` | 48 | 0 | 5 | 44 | 91.7 | yes |
| `network/mood_loading_online_error.cpp` | 48 | 1 | 6 | 60 | 125.0 | yes |
| `network/network_event_sno.cpp` | 42 | 0 | 3 | 40 | 95.2 | yes |
| `network/online_session_base.cpp` | 48 | 0 | 1 | 32 | 66.7 | yes |
| `network/orbit_string_online_access.cpp` | 48 | 2 | 13 | 78 | 162.5 | yes |
| `network/sno_snv_managers.cpp` | 50 | 0 | 2 | 32 | 64.0 | yes |
| `network/snv_vehicle.cpp` | 1 | 0 | 0 | 26 | 2600.0 | yes |
| `network/traffic_event_ids.cpp` | 3 | 0 | 0 | 31 | 1033.3 | yes |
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
| `scoring/flow_states_tail.cpp` | 48 | 0 | 0 | 62 | 129.2 | yes |
| `scoring/player_gameplay.cpp` | 45 | 1 | 3 | 13 | 28.9 | yes |
| `ui/frontend_singleplayer_hud.cpp` | 48 | 0 | 2 | 20 | 41.7 | yes |
| `ui/garage_frontend.cpp` | 48 | 0 | 2 | 39 | 81.2 | yes |
| `ui/menu_controller_ops.cpp` | 48 | 0 | 2 | 25 | 52.1 | yes |
| `ui/mmdk_menu_controller.cpp` | 48 | 0 | 1 | 18 | 37.5 | yes |
| `ui/multiplayer_online_hud.cpp` | 48 | 0 | 1 | 36 | 75.0 | yes |
| `ui/singleplayer_hud_online.cpp` | 48 | 0 | 2 | 69 | 143.8 | yes |
| `ui/ui_font_dialog.cpp` | 48 | 0 | 1 | 31 | 64.6 | yes |
| `vehicle/felony_events_lists.cpp` | 27 | 0 | 1 | 8 | 29.6 | yes |
| `vehicle/felony_vehicle_core.cpp` | 5 | 0 | 0 | 0 | 0.0 | - |
| `vehicle/game_vehicle_core.cpp` | 34 | 0 | 0 | 7 | 20.6 | yes |
| `vehicle/game_vehicle_ext.cpp` | 42 | 0 | 1 | 18 | 42.9 | yes |
| `vehicle/game_vehicle_kinematics.cpp` | 48 | 0 | 0 | 20 | 41.7 | yes |
| `vehicle/lane_track_trajectory.cpp` | 43 | 0 | 2 | 29 | 67.4 | yes |
| `vehicle/lane_track_trajectory_entries.cpp` | 2 | 0 | 0 | 26 | 1300.0 | yes |
| `vehicle/player_analysis_felony.cpp` | 45 | 0 | 2 | 21 | 46.7 | yes |
| `vehicle/vehicle_sim_anchor_getters.cpp` | 3 | 0 | 0 | 109 | 3633.3 | yes |
| `vehicle/vehicle_sim_arbiter.cpp` | 41 | 0 | 6 | 196 | 478.0 | yes |
| `vehicle/vehicle_spec_vsct.cpp` | 41 | 0 | 7 | 20 | 48.8 | yes |
| `world/assist_manager_ctor.cpp` | 1 | 0 | 0 | 26 | 2600.0 | yes |
| `world/atrd_record.cpp` | 1 | 0 | 0 | 28 | 2800.0 | yes |
| `world/chunk_providers_async.cpp` | 47 | 0 | 4 | 42 | 89.4 | yes |
| `world/chunk_providers_audio.cpp` | 42 | 4 | 1 | 40 | 95.2 | yes |
| `world/chunk_providers_prop_bill.cpp` | 45 | 0 | 2 | 75 | 166.7 | yes |
| `world/hinf_prop_system.cpp` | 44 | 1 | 2 | 36 | 81.8 | yes |
| `world/orphanage_assist.cpp` | 42 | 0 | 2 | 31 | 73.8 | yes |
| `world/runtime_prop_fragments.cpp` | 48 | 1 | 2 | 68 | 141.7 | yes |
| `world/skydome_animated_prop.cpp` | 44 | 0 | 3 | 51 | 115.9 | yes |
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
| `decomp/include/cutscene/CutsceneDirectorAudio.h:426` | debt | GetKeyPayload uses the runtime byte stride and duplicates the +8 offset of CutsceneKeyframeEntry::m_values. The nominal 12-byte entry only fits one component. |
| `decomp/include/network/OrbitStringOnlineAccess.h:49` | layout | Allocate advances one checked four-byte OrbitStringHeader. Header subtracts one from the character pointer after callers exclude the empty sentinel. |
| `decomp/include/network/OrbitStringOnlineAccess.h:56` | layout | Allocate advances one checked four-byte OrbitStringHeader. Header subtracts one from the character pointer after callers exclude the empty sentinel. |
| `decomp/include/world/ChunkProvidersAudio.h:240` | layout | GetTypeBegin and GetTypeEnd add offsets t and t+1 to the same ATRD chunk base. Both index reads need t <= 18. |
| `decomp/include/world/ChunkProvidersAudio.h:251` | layout | GetTypeBegin and GetTypeEnd add offsets t and t+1 to the same ATRD chunk base. Both index reads need t <= 18. |
| `decomp/include/world/HinfPropSystem.h:510` | layout | RuntimePropPoolList::PushBack advances the current head one intrusive node after placement construction when free_count is zero. |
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
