# ClassFactory declarations and result storage

**None of the 14 creation files requests the [registry's MakeObject signature](../symbols/functions.jsonl#L15943) `void *(void **, uint32_t)`.** Four read a returned handle (14/14 fields joined). Ten pass the address of a local pointer (32/38 joined). Six of those ten also declare a pointer return and ignore it. Relocations cannot establish whether the compiler passes hidden result storage for the handle or how that would correspond to an explicit output argument.

## Which declarations reach the calls

The 28 translation units split into 10 using both pairs, 14 using only ClassOf and FreeObject, and four using only MakeObject and GetClassInfo. File stems link to declarations. Counts are joined fields / all CI fields **within each row**, in column order.

Reconstruct each exact C++ name as `?ClassFactory_<operation>@@YA<code>@Z`. The code gives the return followed by the parameters. `H` and `I` are [signed and unsigned 32-bit integers](../decomp/include/common/dsf_integer_types.h#L8), `X` is void, `PAX` is `void *`, `PAPAX` is `void **`, `PBX` is `const void *` and `PBD` is `const char *`.

| MakeObject | GetClassInfo | Make · Info | Referring files |
|---|---|---|---|
| `?AUClassFactoryHandle@@I` | `PBDI` | 14/14 · 14/14 | [camera_system](../decomp/include/camera/CameraSystem.h#L37), [lane_track_trajectory](../decomp/include/vehicle/LaneTrackTrajectory.h#L126), [vehicle_sim_arbiter](../decomp/include/vehicle/VehicleSimArbiter.h#L136), [zap_input_controller](../decomp/include/zap/ZapInputController.h#L60) |
| `PAXPAPAXH` | `PBDH` | 15/19 · 12/16 | [cutscene_director_audio](../decomp/include/cutscene/CutsceneDirectorAudio.h#L128), [cutscene_track_types](../decomp/include/cutscene/CutsceneTrackTypes.h#L129) |
| `PAXPAPAXH` | `PAXH` | 1/1 · 1/1 | [zap_visual_controller](../decomp/include/zap/ZapVisualController.h#L28) |
| `PAXPAXI` | `PAXI` | 9/9 · 9/9 | [chunk_providers_async](../decomp/include/world/ChunkProvidersAsync.h#L37), [chunk_providers_audio](../decomp/include/world/ChunkProvidersAudio.h#L34), [chunk_providers_prop_bill](../decomp/include/world/ChunkProvidersPropBill.h#L47) |
| `XPAPAXI` | `PAXI` | 4/6 · 4/6 | [zap_events_tasks](../decomp/include/zap/ZapEventsTasks.h#L30), [zap_transition_enter_l0](../decomp/include/zap/ZapTransitionEnterL0.h#L194) |
| `XPAPAXI` | `PBDI` | 2/2 · 2/2 | [scene_render_view](../decomp/include/render/SceneRenderView.h#L439) |
| `XPAPAVVehicleShadowInstance@@I` | `PAXI` | 1/1 · 1/1 | [vehicle_shadow_engine_slots](../decomp/include/core/VehicleShadowEngineSlots.h#L30) |

At all **31 MakeObject expressions** the next line reads the object pointer, then the caller discards GetClassInfo's result for the same ID. Fourteen read [`h.m_ptr`](../decomp/src/camera/camera_system.cpp#L15). All four handle definitions have constructors and one pointer. Only [the arbiter](../decomp/include/vehicle/VehicleSimArbiter.h#L131) qualifies the pointer itself as `volatile`. It shares a decoration with [camera](../decomp/include/camera/CameraSystem.h#L19), [lane](../decomp/include/vehicle/LaneTrackTrajectory.h#L120) and [Zap](../decomp/include/zap/ZapInputController.h#L53).

Of the 17 explicit outputs, seven pass the address of a [`void *` local](../decomp/include/cutscene/CutsceneDirectorAudio.h#L134) as `void **`, nine pass the address of a [typed pointer local](../decomp/src/world/chunk_providers_async.cpp#L295) as `void *`, and one passes [`&inst`](../decomp/src/core/vehicle_shadow_engine_slots.cpp#L20) as `VehicleShadowInstance **`. Render [defines a handle](../decomp/include/render/SceneRenderView.h#L433) but [reuses an explicit output slot](../decomp/src/render/scene_render_view.cpp#L344).

| ClassOf | FreeObject | Class · Free | Referring files |
|---|---|---|---|
| `HPAX` | `XHPAX` | 16/34 · 16/34 | [ai_path_manager_stuck](../decomp/include/ai/AIPathManagerStuck.h#L35), [ai_vehicle_pathfinder](../decomp/include/ai/AIVehiclePathfinder.h#L755), [audio_manager](../decomp/include/audio/AudioManager.h#L66), [cutscene_track_core](../decomp/include/cutscene/CutsceneTrackCore.h#L16), [dynamic_light_pool](../decomp/include/fx/DynamicLightPool.h#L85), [lua_host](../decomp/include/lua/LuaHost.h#L165), [film_director_ui](../decomp/include/replay/FilmDirectorUI.h#L40), [felony_events_lists](../decomp/include/vehicle/FelonyEventsLists.h#L35), [hinf_prop_system](../decomp/include/world/HinfPropSystem.h#L27) |
| `HPAX` | `XHPAX` | 14/21 · 16/23 | [cutscene_director_audio](../decomp/include/cutscene/CutsceneDirectorAudio.h#L126), [lane_track_trajectory](../decomp/include/vehicle/LaneTrackTrajectory.h#L116), [vehicle_sim_arbiter](../decomp/include/vehicle/VehicleSimArbiter.h#L126), [zap_events_tasks](../decomp/include/zap/ZapEventsTasks.h#L28), [zap_input_controller](../decomp/include/zap/ZapInputController.h#L62), [zap_transition_enter_l0](../decomp/include/zap/ZapTransitionEnterL0.h#L196) |
| `HPBX` | `XHPAX` | 1/2 · 1/2 | [zap_core_extended](../decomp/include/zap/ZapCoreExtended.h#L765) |
| `IPAX` | `XIPAX` | 15/26 · 15/26 | [sim120hz_audio_bridge](../decomp/include/audio/Sim120HzAudioBridge.h#L48), [camera_controller_scene](../decomp/include/camera/CameraControllerScene.h#L56), [flow_states_scoring](../decomp/include/scoring/FlowStatesScoring.h#L40), [flow_states_tail](../decomp/include/scoring/FlowStatesTail.h#L45) |
| `IPAX` | `XIPAX` | 40/73 · 40/73 | [vehicle_shadow_engine_slots](../decomp/include/core/VehicleShadowEngineSlots.h#L25), [scene_render_view](../decomp/include/render/SceneRenderView.h#L441), [chunk_providers_async](../decomp/include/world/ChunkProvidersAsync.h#L39) |
| `IPAX` | `PAXIPAX` | 1/1 · 1/1 | [chunk_providers_prop_bill](../decomp/include/world/ChunkProvidersPropBill.h#L49) |

Repeated signature pairs separate teardown-only files from files also creating objects. ID signedness agrees within each pair. Of the ten files using both, five create with unsigned IDs and free with signed IDs, four use unsigned throughout and one uses signed throughout. The lone [pointer-returning free](../decomp/src/world/chunk_providers_prop_bill.cpp#L184) discards its result. The two extra frees are [literal pool choices](../decomp/src/vehicle/lane_track_trajectory.cpp#L407).

## Distinguishing absence from count differences

* **Declaration only.** Of 78 declarations in the first project header included by each file, 76 have a CI reference and at least one join. [ZapVisualController's ClassOf and FreeObject](../decomp/include/zap/ZapVisualController.h#L30) have no CI fields in that file.
* **CI only.** The 152 fields lacking caller and target occupy 76 `.text` COMDAT sections with selection `ANY` across 18 files. No v4 row owns any of those sections. Each contains one ClassOf/FreeObject pair (70 sections) or one MakeObject/GetClassInfo pair (six). Keep physical copies separate even though there are only 73 distinct section keys. The reports give no reason for the gaps.
* **Joined.** All 265 fields have one verified observation with a multiple-symbol review. In 42 creation callers, 40 have one Make/Info pair, [render](../decomp/src/render/scene_render_view.cpp#L345) has two and [the descriptor switch](../decomp/src/cutscene/cutscene_director_audio.cpp#L92) has four alternative Make fields (`0082365E`, `00823674`, `0082368A`, `008236A0`) followed by one Info field (`008236AE`). This accounts for the entire three-field difference. The [source helper](../decomp/include/cutscene/CutsceneDirectorAudio.h#L135) calls both operations on each path.

## Reproduction

Use the [paired hashes](verification-v4.md#L87) for `build/ci_v4_integrity23/report.json` and `build/relocs/v4_local_slots_5.json`. Select the 15 exact names above in `units[].coff.undefined`. Group by unit path and cross-check `unresolved[name].referrers`. Count source expressions once per line in each source and its first project header, excluding `extern` declarations.

Join [external v4 observations](../tools/ci_reloc_evidence.py#L125) by exact symbol, owner file, owner section, relocation type 20 and [section offset](../tools/ci_reloc_evidence.py#L56) `owner_offset + int(va,16) - int(owner_va,16)`. Check CI caller and target against v4 function and base. In table column order the bases are `0086A360`, `0086A400`, `00869E30` and `00869DA0`. Order joined fields by VA per caller. For the remainder group by file and section index, then test those pairs against **all** v4 owner sections.
