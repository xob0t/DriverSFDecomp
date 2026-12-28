# Unresolved targets inside the PC 1.04 atlas

**Ownership remains unknown for all 59 names.** The 57 unregistered destinations fall in 16 atlas bands. Every observed reference to one of them stays in its caller's band. The other two names share a registered empty return in TU-09. All three observed references to that return cross bands. The 68 observed fields comprise 55 function pointers and 13 transfers. All 55 pointers belong to the first group.

| `ownership_reason` | Names | File/name pairs | COFF sites | Observed | Missing | Distinct targets | Mapped callers |
|---|---:|---:|---:|---:|---:|---:|---:|
| `unregistered_target_in_atlas` | 57 | 57 | 73 | 65 | 8 | 57 | 51 |
| `shared_empty_return` | 2 | 3 | 20 | 3 | 17 | 1 | 3 |
| **Selected** | **59** | **60** | **93** | **68** | **25** | **58** | **54** |

## Scope and counting

Select exact decorated keys in the top-level `unresolved` whose `ownership_reason` equals either row above. The snapshot marks all 59 as `unmatched_native`, `relocation` and `unknown`. They are part of the [575 unknown names, 699 pairs and 1,248 sites](../progress/link-evidence.md#L11-L26). The [estimator](../tools/ci_compile_link_diag.py#L486-L516) singles out `0x00598590` before checking registration. For the other 57, the [lookup](../tools/ci_compile_link_diag.py#L520-L554) finds a half-open atlas interval but no exact function, global or vtable key. None of the 58 targets has a record in `progress/matches.json`.

The saved inputs are relative to the project root. **R** denotes `build/ci_v4_integrity23/report.json` (selection at R:749004, counts at R:428413-428417 and R:428459-428468). **V** denotes `build/relocs/v4_local_slots_5.json` (one line, `sites[]`). V's SHA-256 matches R:11253 and the [saved digest](../progress/link-evidence.md#L40-L45). The input digest in V agrees with R:10651. The five analysis files agree with R:2-8 after LF normalization. This review used saved JSON and tracked text only.

Count a pair once per exact name and referrer. Count each entry in `units[].coff.undefined[name]` (R:428478) once. Join external V rows by owner file, exact name, owner section, section offset (`owner_offset + va - owner_va`) and relocation type. Check the owner definition, caller, field offset and adjusted base against the [join rules](../tools/ci_reloc_evidence.py#L15-L106) and R's saved join (R:12648). All 68 observed fields have a single observation, zero addend and agreement with the CI target. Each mapped caller agrees with its `progress/matches.json` file and decorated symbol. All 68 fields have both local and overall status `unproven`. The other 25 have neither a CI caller/target nor a V observation.

The 60 pairs span 26 files. Fifty-two pairs are fully observed, seven partly observed and one entirely unobserved. Of the 59 names, 52 have full coverage with [support](../tools/ci_reloc_evidence.py#L152-L185) `address_only` (51 + 1), and seven have `partial` support (6 + 1). Every name has exactly one observed base. Only `0x00598590` is shared between names. No missing field inherits a target.

## The 57 unregistered targets by band

Band links point to `builds/tu-atlas.jsonl`. Each name here accounts for one pair and one distinct observed target. **P** counts V's `function_pointer` fields (type 6), **C** its `call` fields (type 20, including tail jumps). Sites include the missing fields. Caller counts use distinct mapped function starts.

| Band | Names | Sites | P | C | Missing | Callers | Caller evidence |
|---|---:|---:|---:|---:|---:|---:|---|
| [TU-02](../builds/tu-atlas.jsonl#L2) | 1 | 1 | 1 | 0 | 0 | 1 | The controller binds a member predicate to search tracked vehicles. |
| [TU-03](../builds/tu-atlas.jsonl#L3) | 5 | 5 | 2 | 3 | 0 | 5 | Three wrapper removals forward to provider owners. Speech load and unload pass separate callbacks to Wwise. |
| [TU-04](../builds/tu-atlas.jsonl#L4) | 14 | 14 | 13 | 1 | 0 | 6 | One network allocator constructor supplies eight pointers. Four online access callbacks, a dialog thunk and matchmaking cancellation account for the other six names. |
| [TU-05](../builds/tu-atlas.jsonl#L5) | 2 | 4 | 3 | 0 | 1 | 2 | The input manager supplies two constructor pointers for embedded arrays. The light manager passes an expiry comparator. |
| [TU-06](../builds/tu-atlas.jsonl#L6) | 1 | 1 | 1 | 0 | 0 | 1 | Litter task registration. The [render routine](../symbols/functions.jsonl#L4527) also names the callback as its caller. |
| [TU-07](../builds/tu-atlas.jsonl#L7) | 1 | 2 | 1 | 0 | 1 | 1 | The shadow factory constructs a render node with a callback. |
| [TU-08](../builds/tu-atlas.jsonl#L8) | 1 | 1 | 1 | 0 | 0 | 1 | The pedestrian prop constructor registers a render callback. |
| [TU-09](../builds/tu-atlas.jsonl#L9) | 1 | 1 | 1 | 0 | 0 | 1 | The fragment constructor supplies a render callback. The shared return is counted separately below. |
| [TU-11](../builds/tu-atlas.jsonl#L11) | 1 | 1 | 1 | 0 | 0 | 1 | The Lua host registers the global print closure. |
| [TU-16](../builds/tu-atlas.jsonl#L16) | 9 | 11 | 8 | 3 | 0 | 8 | Three dialogs reuse one default callback. Keyboard validation adds one, speech and streams add four, and a single commentary constructor accounts for the three transfers. |
| [TU-17](../builds/tu-atlas.jsonl#L17) | 5 | 8 | 8 | 0 | 0 | 8 | Five film UI callbacks serve eight dialog and save/upload sites. Overwrite, OK and confirm each occur twice. |
| [TU-18](../builds/tu-atlas.jsonl#L18) | 1 | 1 | 1 | 0 | 0 | 1 | The road copy constructor passes a lane copy routine to an array helper for five elements. |
| [TU-19](../builds/tu-atlas.jsonl#L19) | 5 | 9 | 5 | 0 | 4 | 4 | A teardown node, two lobby members and two network listener factories store callbacks. |
| [TU-25](../builds/tu-atlas.jsonl#L25) | 3 | 4 | 4 | 0 | 0 | 4 | Bank load, two paths to bank unload and an event thunk. The [member handler](../symbols/functions.jsonl#L15315) is separate from the thunk. |
| [TU-28](../builds/tu-atlas.jsonl#L28) | 4 | 5 | 5 | 0 | 0 | 5 | A lane worker entry and three sort predicates. Both eviction paths use the same anchor predicate. |
| [TU-35](../builds/tu-atlas.jsonl#L35) | 3 | 5 | 0 | 3 | 2 | 2 | A device mode-change transfer and two embedded constructor calls from MDXN acquisition. |
| **Total** | **57** | **73** | **55** | **10** | **8** | **51** | |

### What the text establishes

- **32 names** have an eight-digit target VA in the mapped caller's `notes` or `evidence.static` in `symbols/functions.jsonl`. The ledger marks these 36 individual fields with **F** and the line number. This test accepts labels such as `LAB_004123C0` and ignores address case. The [pause watcher](../symbols/functions.jsonl#L12330) remains a hypothesis. A second [road transition context](../symbols/functions.jsonl#L1518) also mentions the ascending score comparator address, so the signature needs independent evidence.
- **Ten further names** have explicit address references elsewhere. The [boundary audit](../docs/QUALITY_AUDIT.md#L82-L90) records five tail jumps, three removals in TU-03 and one transfer each in TU-04 and TU-35. It reports one reachable byte at each of the last two destinations. The [graphics correction](../docs/REMATCH.md#L19) separates the return at `0x00BAFFB0` from its caller. Neither address satisfies the shared-return selection rule. Two [background connection declarations](../decomp/include/network/OrbitStringOnlineAccess.h#L507-L508) name the observed VAs. Two [allocator globals](../symbols/globals.jsonl#L1787-L1788) record the slot-2 assignments. The [Lua binding](../bindings/lua.jsonl#L17) identifies `0x005E9180` as the `_G.print` wrapper and gives caller `0x005E9190`. Its registration VA `0x005E919D` differs from the pointer field `0x005E9198`. It lists no native VA.
- **The remaining 15 names** have caller context without an explicit target in those checks. They comprise six allocator hooks and the overlay member in TU-04, the TU-05 constructor, the keyboard callback and three commentary constructors in TU-16, the OK callback in TU-17 and both MDXN constructors in TU-35. The [allocator setup](../decomp/src/network/orbit_string_online_access.cpp#L224-L232) passes hooks to middleware. The recipients' names do not identify the hook providers. The [overlay member](../decomp/include/network/OrbitStringOnlineAccess.h#L612) also differs from the [free function](../decomp/include/network/OrbitStringOnlineAccess.h#L505). The [pool members](../decomp/include/audio/CommentaryManagerCore.h#L357-L358) and [debugger](../decomp/include/audio/CommentaryManagerCore.h#L409) explain implicit construction. The three-element array of `CommentaryBankPool<20>` accounts for one relocation field.

## The shared return in TU-09

[The registry](../symbols/functions.jsonl#L6191) attributes the one-byte empty return at `0x00598590` to identical code folding and reports 24 callers across the image. Only three callers appear in this selection. V flags the database label and multiple COFF names at each of the three observed fields.

- **Network, TU-04** contributes one of one. [The local declaration](../decomp/include/network/OnlineSessionBase.h#L23-L40) takes `const StdExtException &`. [The raise path](../decomp/src/network/online_session_base.cpp#L95-L101) calls `Std_Throw(*this)` after the handler check and virtual dispatch.
- **Profile, TU-05** contributes two of 13 for the different decoration `std::_Throw(const stdext::exception &)`. [Fixed-string](../decomp/src/profile/profile_ext.cpp#L148-L154) and [wide-string](../decomp/src/profile/profile_ext.cpp#L167-L173) allocations use `_THROW_NCEE` on overflow.
- **Lane tracking** contributes zero of six for the same standard-library decoration. The [profile](../decomp/include/profile/ProfileExt.h#L4-L13) and [lane](../decomp/include/vehicle/LaneTrackTrajectory.h#L4-L16) headers default `_HAS_EXCEPTIONS` to zero and include library headers. That explains the context for emitted helpers. The six lane fields supply no destination or mapped caller.

The [raise handler](../decomp/include/network/OnlineSessionBase.h#L28-L30) is a separate function pointer. Sharing a folded destination establishes neither type equivalence nor a unique provider. Resolving ownership would require independent evidence for the provider and its ABI. The snapshot cannot establish runtime behavior or original object boundaries. Keep both reasons and all owner estimates unchanged.

## File/name ledger

One row per pair. **Seen** is observed fields divided by recorded sites. **Caller + offset** is the caller VA plus the relocation field offset, both hexadecimal. The target applies only to the displayed observations. The file column is relative to `decomp/src/` and cites the use or enclosing construction. **R** gives the first line of the exact decoration in `relocation_evidence.unresolved`, including its section data and observations. **F** cites caller text as defined above. A dash in the lane row leaves both addresses unknown. Its source link identifies the include only.

### TU-02 to TU-04

| Band | Exact name | Target | Seen | Caller + offset | Referrer | R |
|---|---|---|---:|---|---|---:|
| TU-02 | `?MatchesVehicle@AITrackedTarget@@QBEEPBVGameVehicle@@@Z` | `0x004123C0` | 1/1 | P `00410970+13` [F421](../symbols/functions.jsonl#L421) | [ai/ai_vehicle_pathfinder.cpp:39](../decomp/src/ai/ai_vehicle_pathfinder.cpp#L39) | 152831 |
| TU-03 | `?RemoveAsrdWrapper@ShiftAsrdAtrdOwner@@QAEXPAU?$ObjectHandle@VAsrdResourceWrapper@@@@@Z` | `0x00488CB0` | 1/1 | C `00488F00+1A` | [world/chunk_providers_async.cpp:54](../decomp/src/world/chunk_providers_async.cpp#L54) | 182038 |
| TU-03 | `?RemoveAtrdWrapper@ShiftAsrdAtrdOwner@@QAEXPAU?$ObjectHandle@VAtrdResourceWrapper@@@@@Z` | `0x00488D30` | 1/1 | C `00488F90+1A` | [world/chunk_providers_async.cpp:70](../decomp/src/world/chunk_providers_async.cpp#L70) | 182094 |
| TU-03 | `?RemoveWrapper@ScndProviderOwner@@QAEXPAU?$ObjectHandle@VScndResourceWrapper@@@@@Z` | `0x0048E320` | 1/1 | C `0048E440+1A` | [world/chunk_providers_audio.cpp:206](../decomp/src/world/chunk_providers_audio.cpp#L206) | 184858 |
| TU-03 | `?SpeechChunkWrapper_LoadCallback@@YAXIHHPAX@Z` | `0x0048EFE0` | 1/1 | P `0048F310+A8` [F1814](../symbols/functions.jsonl#L1814) | [world/chunk_providers_audio.cpp:513](../decomp/src/world/chunk_providers_audio.cpp#L513) | 212698 |
| TU-03 | `?SpeechChunkWrapper_UnloadCallback@@YAXIHHPAX@Z` | `0x0048F010` | 1/1 | P `0048F050+C` [F1810](../symbols/functions.jsonl#L1810) | [world/chunk_providers_audio.cpp:452](../decomp/src/world/chunk_providers_audio.cpp#L452) | 212754 |
| TU-04 | `?NetAlloc_HermesAlloc@@YAPAXI@Z` | `0x004A3A40` | 1/1 | P `004A3B60+22` | [network/orbit_string_online_access.cpp:226](../decomp/src/network/orbit_string_online_access.cpp#L226) | 155122 |
| TU-04 | `?NetAlloc_HermesRealloc@@YAPAXPAXI@Z` | `0x004A3A60` | 1/1 | P `004A3B60+1D` | [network/orbit_string_online_access.cpp:226](../decomp/src/network/orbit_string_online_access.cpp#L226) | 155234 |
| TU-04 | `?NetAlloc_HermesFree@@YAXPAX@Z` | `0x004A3A80` | 1/1 | P `004A3B60+18` | [network/orbit_string_online_access.cpp:226](../decomp/src/network/orbit_string_online_access.cpp#L226) | 155178 |
| TU-04 | `?NetAlloc_QuazalAlloc@@YAPAXI@Z` | `0x004A3AA0` | 1/1 | P `004A3B60+4D` | [network/orbit_string_online_access.cpp:228](../decomp/src/network/orbit_string_online_access.cpp#L228) | 155290 |
| TU-04 | `?NetAlloc_QuazalRealloc@@YAPAXPAXI@Z` | `0x004A3AC0` | 1/1 | P `004A3B60+48` | [network/orbit_string_online_access.cpp:228](../decomp/src/network/orbit_string_online_access.cpp#L228) | 155402 |
| TU-04 | `?NetAlloc_QuazalFree@@YAXPAX@Z` | `0x004A3AE0` | 1/1 | P `004A3B60+43` | [network/orbit_string_online_access.cpp:228](../decomp/src/network/orbit_string_online_access.cpp#L228) | 155346 |
| TU-04 | `?OnConnectingOverlayCb@OnlineAccessManager@@QAEXH@Z` | `0x004A3CA0` | 1/1 | P `004A44B0+52` | [network/orbit_string_online_access.cpp:604](../decomp/src/network/orbit_string_online_access.cpp#L604) | 158101 |
| TU-04 | `?OnlineAccessManager_BackgroundConnectCb1@@YAXHH@Z` | `0x004A3E00` | 1/1 | P `004A58B0+57` | [network/orbit_string_online_access.cpp:714](../decomp/src/network/orbit_string_online_access.cpp#L714) | 161944 |
| TU-04 | `?OnlineAccessManager_BackgroundConnectCb2@@YAXHH@Z` | `0x004A3E10` | 1/1 | P `004A58B0+47` | [network/orbit_string_online_access.cpp:712](../decomp/src/network/orbit_string_online_access.cpp#L712) | 162000 |
| TU-04 | `?OnlineAccessManager_OnOnlinePassCheckCb@@YAXXZ` | `0x004A40D0` | 1/1 | P `004A4780+5A` [F2273](../symbols/functions.jsonl#L2273) | [network/orbit_string_online_access.cpp:642](../decomp/src/network/orbit_string_online_access.cpp#L642) | 162056 |
| TU-04 | `?OnlineDialogCallbackHandle_InvokeThunk@@YAXPAXH@Z` | `0x004A5A70` | 1/1 | P `004A5B40+55` [F2282](../symbols/functions.jsonl#L2282) | [network/online_session_base.cpp:24](../decomp/src/network/online_session_base.cpp#L24) | 162182 |
| TU-04 | `?QuazalSlot2_Alloc@@YAPAXI@Z` | `0x004EB510` | 1/1 | P `004A3B60+7D` | [network/orbit_string_online_access.cpp:230](../decomp/src/network/orbit_string_online_access.cpp#L230) | 171049 |
| TU-04 | `?QuazalSlot2_Free@@YAXPAX@Z` | `0x004EB530` | 1/1 | P `004A3B60+87` | [network/orbit_string_online_access.cpp:231](../decomp/src/network/orbit_string_online_access.cpp#L231) | 171105 |
| TU-04 | `?MarkCancelled@MatchmakingTelemetry@@QAEXXZ` | `0x004F7B20` | 1/1 | C `004A6C10+21` | [network/online_session_base.cpp:462](../decomp/src/network/online_session_base.cpp#L462) | 151940 |

### TU-05 to TU-16

| Band | Exact name | Target | Seen | Caller + offset | Referrer | R |
|---|---|---|---:|---|---|---:|
| TU-05 | `??0ControlSetActionRange@@QAE@XZ` | `0x00500D80` | 2/3 | P `00502A60+16`<br>P `00502A60+38` | [profile/input_control_sets.cpp:457](../decomp/src/profile/input_control_sets.cpp#L457) | 13892 |
| TU-05 | `?DynamicLightEntry_CompareRemainingTicks@@YA_NABUDynamicLightEntry@@0@Z` | `0x0050D080` | 1/1 | P `0050EDB0+35` [F4449](../symbols/functions.jsonl#L4449) | [fx/dynamic_light_pool.cpp:397](../decomp/src/fx/dynamic_light_pool.cpp#L397) | 66879 |
| TU-06 | `?LitterManager_TaskCallback@@YAXXZ` | `0x00519630` | 1/1 | P `005195B0+9` [F4529](../symbols/functions.jsonl#L4529) | [fx/particle_explosions.cpp:163](../decomp/src/fx/particle_explosions.cpp#L163) | 146542 |
| TU-07 | `?VehicleShadowManager_RenderCallback@@YAXXZ` | `0x00536470` | 1/2 | P `00536530+16` [F4761](../symbols/functions.jsonl#L4761) | [core/vehicle_shadow_engine_slots.cpp:154](../decomp/src/core/vehicle_shadow_engine_slots.cpp#L154) | 236820 |
| TU-08 | `?PedestrianPropManager_RenderCallback@@YAXXZ` | `0x00564260` | 1/1 | P `00564280+5` [F5541](../symbols/functions.jsonl#L5541) | [cockpit/cockpit_occupant.cpp:336](../decomp/src/cockpit/cockpit_occupant.cpp#L336) | 164379 |
| TU-09 | `?PropFragmentManager_RenderCallback@@YAXXZ` | `0x005925E0` | 1/1 | P `00591990+B` [F6069](../symbols/functions.jsonl#L6069) | [world/runtime_prop_fragments.cpp:483](../decomp/src/world/runtime_prop_fragments.cpp#L483) | 169928 |
| TU-11 | `?Lua_PrintCallback@@YAHPAUlua_State@@@Z` | `0x005E9180` | 1/1 | P `005E9190+8` | [lua/lua_host.cpp:524](../decomp/src/lua/lua_host.cpp#L524) | 150533 |
| TU-16 | `?SystemDialogClient_DefaultCallback@@YAXPAX0HPAVSystemMessageDialog@@@Z` | `0x0072A440` | 3/3 | P `0072A4F0+48` [F10855](../symbols/functions.jsonl#L10855)<br>P `0072A570+5C` [F10856](../symbols/functions.jsonl#L10856)<br>P `0072A610+48` [F10857](../symbols/functions.jsonl#L10857) | [ui/ui_font_dialog.cpp:492,510,528](../decomp/src/ui/ui_font_dialog.cpp#L492) | 218564 |
| TU-16 | `?VirtualKeyboardController_OnErrorDialogCb@@YAXXZ` | `0x0072BD60` | 1/1 | P `0072BE50+5B` | [audio/dialogs_leaderboard_oneshot.cpp:311](../decomp/src/audio/dialogs_leaderboard_oneshot.cpp#L311) | 237030 |
| TU-16 | `?SpeechChannel_WwiseCallback@@YAXHPAX@Z` | `0x0072EF70` | 1/1 | P `0072F360+10` [F10956](../symbols/functions.jsonl#L10956) | [audio/speech_particle_commentary.cpp:224](../decomp/src/audio/speech_particle_commentary.cpp#L224) | 212642 |
| TU-16 | `?AudioVoiceStream_FormatCallback@@YAXXZ` | `0x0072F6B0` | 1/1 | P `0072F770+C` [F10964](../symbols/functions.jsonl#L10964) | [audio/speech_particle_commentary.cpp:326](../decomp/src/audio/speech_particle_commentary.cpp#L326) | 41033 |
| TU-16 | `?AudioVoiceStream_ExecuteCallback@@YAXXZ` | `0x0072F6D0` | 1/1 | P `0072F770+11` [F10964](../symbols/functions.jsonl#L10964) | [audio/speech_particle_commentary.cpp:325](../decomp/src/audio/speech_particle_commentary.cpp#L325) | 40977 |
| TU-16 | `?ParticleSoundEmitter_StopCallback@@YAXHPAX@Z` | `0x0072F820` | 1/1 | P `0072FB80+96` [F10971](../symbols/functions.jsonl#L10971) | [audio/speech_particle_commentary.cpp:414](../decomp/src/audio/speech_particle_commentary.cpp#L414) | 164106 |
| TU-16 | `??0?$CommentaryBankPool@$0BE@@@QAE@XZ` | `0x00731630` | 1/1 | C `00732520+33` | [audio/commentary_manager_core.cpp:447](../decomp/src/audio/commentary_manager_core.cpp#L447) | 12649 |
| TU-16 | `??0?$CommentaryBankPool@$0DM@@@QAE@XZ` | `0x007316F0` | 1/1 | C `00732520+1E` | [audio/commentary_manager_core.cpp:447](../decomp/src/audio/commentary_manager_core.cpp#L447) | 12705 |
| TU-16 | `??0CommentaryLIABDebugger@@QAE@XZ` | `0x00736530` | 1/1 | C `00732520+B9` | [audio/commentary_manager_core.cpp:447](../decomp/src/audio/commentary_manager_core.cpp#L447) | 13836 |

### TU-17 to TU-35

| Band | Exact name | Target | Seen | Caller + offset | Referrer | R |
|---|---|---|---:|---|---|---:|
| TU-17 | `?FilmDirectorUI_OnSaveOverwriteConfirmed@@YAXXZ` | `0x00740E60` | 2/2 | P `00742E40+10` [F11297](../symbols/functions.jsonl#L11297)<br>P `00742E70+13` | [replay/film_director_ui.cpp:448,457](../decomp/src/replay/film_director_ui.cpp#L448) | 103794 |
| TU-17 | `?FilmDirectorUI_OnSaveRetryConfirmed@@YAXXZ` | `0x00740E90` | 1/1 | P `00742ED0+68` [F11299](../symbols/functions.jsonl#L11299) | [replay/film_director_ui.cpp:475](../decomp/src/replay/film_director_ui.cpp#L475) | 103883 |
| TU-17 | `?FilmDirectorUI_OnOkDialogClosed@@YAXXZ` | `0x00740F40` | 2/2 | P `00742950+4D`<br>P `00742AB0+3E` | [replay/film_director_ui.cpp:340,371](../decomp/src/replay/film_director_ui.cpp#L340) | 103705 |
| TU-17 | `?FilmDirectorUI_OnConfirmDialogClosed@@YAXXZ` | `0x00740FA0` | 2/2 | P `007429F0+76`<br>P `007435F0+68` [F11308](../symbols/functions.jsonl#L11308) | [replay/film_director_ui.cpp:355,556](../decomp/src/replay/film_director_ui.cpp#L355) | 103616 |
| TU-17 | `?FilmDirectorUI_OnCancelUploadConfirmed@@YAXXZ` | `0x007424A0` | 1/1 | P `007432E0+58` [F11304](../symbols/functions.jsonl#L11304) | [replay/film_director_ui.cpp:533](../decomp/src/replay/film_director_ui.cpp#L533) | 103560 |
| TU-18 | `?TrafficLaneTrack_CopyCtorAddr@@YAXXZ` | `0x00771300` | 1/1 | P `00771570+7` [F11922](../symbols/functions.jsonl#L11922) | [minimap/traffic_road_selector.cpp:138](../decomp/src/minimap/traffic_road_selector.cpp#L138) | 220116 |
| TU-19 | `?BootSyncFlag_Teardown@@YAXXZ` | `0x00791700` | 1/1 | P `007907E0+C` [F12316](../symbols/functions.jsonl#L12316) | [scoring/flow_states_scoring.cpp:301](../decomp/src/scoring/flow_states_scoring.cpp#L301) | 43658 |
| TU-19 | `?PauseFlowWatcher_OnNetworkError@@YAXXZ` | `0x007925F0` | 1/3 | P `00792640+1C` [F12330](../symbols/functions.jsonl#L12330) | [scoring/flow_states_scoring.cpp:379](../decomp/src/scoring/flow_states_scoring.cpp#L379) | 164220 |
| TU-19 | `?SplitScreenLobbyFlow_CallbackA@@YAXXZ` | `0x00798160` | 1/1 | P `00798570+C` [F12399](../symbols/functions.jsonl#L12399) | [scoring/flow_states_tail.cpp:478](../decomp/src/scoring/flow_states_tail.cpp#L478) | 212868 |
| TU-19 | `?SplitScreenLobbyFlow_CallbackB@@YAXXZ` | `0x007981F0` | 1/1 | P `00798570+13` [F12399](../symbols/functions.jsonl#L12399) | [scoring/flow_states_tail.cpp:479](../decomp/src/scoring/flow_states_tail.cpp#L479) | 212924 |
| TU-19 | `?OnlineConnectionFlowState_OnNetworkEvent@@YAXXZ` | `0x00799290` | 1/3 | P `007992B0+19` [F12403](../symbols/functions.jsonl#L12403) | [scoring/flow_states_tail.cpp:513](../decomp/src/scoring/flow_states_tail.cpp#L513) | 162112 |
| TU-25 | `?ChunkSoundBank_OnLoadCallback@@YAXIHHPAX@Z` | `0x0084BE70` | 1/1 | P `0084BEB0+10` [F15291](../symbols/functions.jsonl#L15291) | [audio/audio_subsystems.cpp:318](../decomp/src/audio/audio_subsystems.cpp#L318) | 46409 |
| TU-25 | `?ChunkSoundBank_OnUnloadCallback@@YAXIHHPAX@Z` | `0x0084BE80` | 2/2 | P `0084BF00+C` [F15292](../symbols/functions.jsonl#L15292)<br>P `0084BFF0+33` [F15294](../symbols/functions.jsonl#L15294) | [audio/audio_subsystems.cpp:330,361](../decomp/src/audio/audio_subsystems.cpp#L330) | 46465 |
| TU-25 | `?AudioEmitter_WwiseCallbackThunk@@YAXHPAX@Z` | `0x0084C9B0` | 1/1 | P `0084CC90+21` [F15317](../symbols/functions.jsonl#L15317) | [audio/audio_subsystems.cpp:557](../decomp/src/audio/audio_subsystems.cpp#L557) | 40921 |
| TU-28 | `?LaneTrackData_ThreadProc@@YAXPAX@Z` | `0x008F0AF0` | 1/1 | P `008F0D00+14` [F17527](../symbols/functions.jsonl#L17527) | [vehicle/lane_track_trajectory.cpp:72](../decomp/src/vehicle/lane_track_trajectory.cpp#L72) | 146120 |
| TU-28 | `?SimScorePair_CompareAsc@@YA_NABUSimScorePair@@0@Z` | `0x008F7040` | 1/1 | P `008F8440+59` [F17630](../symbols/functions.jsonl#L17630) | [vehicle/vehicle_sim_arbiter.cpp:554](../decomp/src/vehicle/vehicle_sim_arbiter.cpp#L554) | 208313 |
| TU-28 | `?SimScorePair_CompareDesc@@YA_NABUSimScorePair@@0@Z` | `0x008F7060` | 1/1 | P `008F84B0+5C` [F17631](../symbols/functions.jsonl#L17631) | [vehicle/vehicle_sim_arbiter.cpp:572](../decomp/src/vehicle/vehicle_sim_arbiter.cpp#L572) | 208369 |
| TU-28 | `?AnchorPtr_CompareForEviction@@YA_NPBVVehicleSimAnchor@@0@Z` | `0x008F8C30` | 2/2 | P `008F8530+18` [F17632](../symbols/functions.jsonl#L17632)<br>P `008F85B0+19` [F17633](../symbols/functions.jsonl#L17633) | [vehicle/vehicle_sim_arbiter.cpp:580,599](../decomp/src/vehicle/vehicle_sim_arbiter.cpp#L580) | 38109 |
| TU-35 | `?OnAppOrReplayModeChange@D3D9Device@@QAEXXZ` | `0x00BAFFB0` | 1/1 | C `00BAB020+6` | [render/graphics_manager_core.cpp:418](../decomp/src/render/graphics_manager_core.cpp#L418) | 157607 |
| TU-35 | `??0MdxnWrapperBase@@QAE@XZ` | `0x00BB9700` | 1/2 | C `00BABEB0+26` | [render/graphics_resource_mgr.cpp:157](../decomp/src/render/graphics_resource_mgr.cpp#L157) | 15846 |
| TU-35 | `??0MdxnInnerObj@@QAE@XZ` | `0x00BBC260` | 1/2 | C `00BABEB0+36` | [render/graphics_resource_mgr.cpp:157](../decomp/src/render/graphics_resource_mgr.cpp#L157) | 15783 |

### Shared empty return

| Band | Exact name | Target | Seen | Caller + offset | Referrer | R |
|---|---|---|---:|---|---|---:|
| TU-09 | `?Std_Throw@@YAXABVStdExtException@@@Z` | `0x00598590` | 1/1 | C `004A60B0+1D` [F2290](../symbols/functions.jsonl#L2290) | [network/online_session_base.cpp:101](../decomp/src/network/online_session_base.cpp#L101) | 214598 |
| TU-09 | `?_Throw@std@@YAXABVexception@stdext@@@Z` | `0x00598590` | 2/13 | C `00505F00+52`<br>C `00505FE0+61` | [profile/profile_ext.cpp:153,172](../decomp/src/profile/profile_ext.cpp#L153) | 240220 |
| — | `?_Throw@std@@YAXABVexception@stdext@@@Z` | — | 0/6 | — | [vehicle/lane_track_trajectory.cpp:1](../decomp/src/vehicle/lane_track_trajectory.cpp#L1) | 240220 |

## All 25 fields without observations

Each of these 24 COFF sections has a single function definition at offset zero. The names below identify section definitions. They give no mapped start or proven extent. Section numbers and offsets here are **decimal**, as stored in R. Type 6 covers five gaps and type 20 covers twenty. The section numbers are local to the referring file.

| Referrer and unresolved use | Section + offset | Type | Section definition or source context |
|---|---|---:|---|
| Input control sets, range constructor | 68+19 | 20 | `ControlSetGroupTable` constructor. [Four ranges](../decomp/include/profile/InputControlSets.h#L44-L55) per group and [two member arrays](../decomp/include/profile/InputControlSets.h#L125-L126) explain the separate mapped uses. |
| Vehicle shadow, render callback | 210+5 | 6 | [VehicleShadowManager constructor](../decomp/include/core/VehicleShadowEngineSlots.h#L267-L270) |
| Flow scoring, network error | 85+14, 92+14 | 6 | [PauseFlowWatcherBase and PauseFlowWatcher constructors](../decomp/include/scoring/FlowStatesScoring.h#L809-L826) |
| Flow tail, network event | 94+14, 101+11 | 6 | [OnlineConnectionFlowBase and OnlineConnectionFlowState constructors](../decomp/include/scoring/FlowStatesTail.h#L935-L953) |
| Graphics resource manager, base and inner constructors | 27+5, 27+21 | 20 | One [MdxnResource constructor](../decomp/include/render/GraphicsResourceMgr.h#L438-L454) contains both fields, in base then inner order. |

The other **17** fields all reference `std::_Throw` (R:240220). The profile and lane columns preserve each file's separate occurrences.

| Section definition | Profile | Lane |
|---|---|---|
| `stdext::exception::_Raise` | 59+29 | 75+29 |
| `stdext::bad_alloc::_Doraise` | 70+2 | 86+2 |
| `std::_Allocate<wchar_t>` | 265+97 | — |
| `std::_Allocate<FixedString68>` | 267+82 | — |
| `std::_Allocate<char>` | 269+94 | 202+94 |
| `std::logic_error::_Doraise` | 439+2 | 292+2 |
| `std::runtime_error::_Doraise` | 452+2 | — |
| `std::length_error::_Doraise` | 526+2 | — |
| `std::ios_base::failure::_Doraise` | 535+2 | — |
| `std::vector<FixedString68>::_Xlen` | 552+133 | — |
| `std::ios_base::clear` | 555+97 | — |
| `std::out_of_range::_Doraise` | — | 326+2 |
| `std::bitset<32>::_Xran` | — | 332+133 |
| **Missing fields** | **11** | **6** |
