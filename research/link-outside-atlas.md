# Unresolved data references outside the TU atlas

**158 decorated names, 160 file/name pairs, 246 COFF sites in 28 objects.** Start with the two Lua declaration macros. The 24 conflicting names declared there account for all 48 failed sites. Three other sites have no observation. None of the 158 names has a verified owner.

| Disjoint group | Names | Pairs | Sites | Observed | Bases |
|---|---:|---:|---:|---:|---:|
| Lua, two bases per name | 24 | 24 | 48 | 48 | 48 |
| Lua, one base and full coverage | 85 | 86 | 117 | 117 | 85 |
| Other, multiple selected names per base | 18 | 19 | 34 | 34 | 8 |
| Other, one name per base and full coverage | 29 | 29 | 40 | 40 | 29 |
| Other, partial coverage | 2 | 2 | 7 | 4 | 2 |
| **Total** | **158** | **160** | **246** | **243** | **172** |

The [ownership rule](../tools/ci_compile_link_diag.py#L509) needs only one target lacking both a registry kind and a band. Here **all** 182 name/base combinations have just a VA. The 24 mixed names each contribute a second base. Counting the 18 names that share eight bases only once per base gives `158 + 24 − 10 = 172`. The [lookup](../tools/ci_compile_link_diag.py#L525) tests exact registry starts and half-open bands. The lowest base, `00DDB730`, exceeds the [last band end](../builds/tu-atlas.jsonl#L41) of `00DC9000`. Every selected record has `category=unmatched_native`, `evidence=relocation` and `estimated_owner=unknown`. The category cannot determine internal or external ownership.

[CI coverage](../tools/ci_compile_link_diag.py#L470) gives 132 complete single-target names (134 pairs, 191 sites), 24 mixed and two partial. The corresponding v4 support states are `address_only`, `conflicting` and `partial`. The 160 pairs occur once each in the link log. Only `g_SpoolEntityTypeEnums` and `g_RenderQueueFacade` recur across files under the same decoration.

Each observed field has one v4 row from `.text` and agrees with the CI target after [subtracting the addend](../tools/ci_reloc_evidence.py#L251). All 243 local `target_status` values are `unproven`. Overall `status` is `failed` for 48 contradictory bindings and `unproven` for 195 sites. The target sections are `.data` (196) and `.rdata` (47), with 241 globals and two vtable references in total.

## Lua module metadata

Object numbers abbreviate `unitNNNN.obj`. File links point to representative uses. Declaration counts are distinct decorations within that file. All 165 sites joined across 109 names and 110 pairs.

| Object and referrer | Pairs | Sites | Selected declarations |
|---|---:|---:|---|
| 0134 [lua_markers_props](../decomp/src/lua/lua_markers_props.cpp#L618) | 19 | 25 | [5 aliases, 4 metatable arrays](../decomp/include/lua/LuaMarkersProps.h#L238), [5 enum objects and 5 entry arrays](../decomp/include/lua/LuaMarkersProps.h#L311) |
| 0135 [lua_modules_felony_shop](../decomp/src/lua/lua_modules_felony_shop.cpp#L43) | 13 | 13 | [7 methods arrays, 1 properties array, 4 metatable arrays](../decomp/include/lua/LuaModulesFelonyShop.h#L216), [1 enum](../decomp/include/lua/LuaModulesFelonyShop.h#L252) |
| 0136 [lua_race_atlas_modules](../decomp/src/lua/lua_race_atlas_modules.cpp#L75) | 33 | 50 | [12 mixed statics, 6 properties tables, 5 aliases, 5 metatable arrays](../decomp/include/lua/LuaRaceAtlasModules.h#L237), [5 enums](../decomp/include/lua/LuaRaceAtlasModules.h#L273) |
| 0137 [lua_spawn_routes_modules](../decomp/src/lua/lua_spawn_routes_modules.cpp#L69) | 31 | 51 | [12 mixed statics, 6 properties tables, 7 aliases, 4 metatable arrays](../decomp/include/lua/LuaSpawnRoutesModules.h#L280), [2 enums](../decomp/include/lua/LuaSpawnRoutesModules.h#L319) |
| 0138 [lua_spool_props_modules](../decomp/src/lua/lua_spool_props_modules.cpp#L274) | 14 | 26 | [7 aliases, 3 metatable arrays](../decomp/include/lua/LuaSpoolPropsModules.h#L270), [3 diagnostic counters](../decomp/include/lua/LuaSpoolPropsModules.h#L322), [1 enum](../decomp/include/lua/LuaSpoolPropsModules.h#L485) |

### Two references to each static disagree inside one caller

Each linked `InitMetadata` clears `.m_entries` and later uses the same static as a `Register` receiver. Both relocations have zero addend. Entries below give earlier/later base suffixes in site order, all prefixed by `0123`. M denotes `s_instanceMethods` and P denotes `s_instanceProperties`. Each caller also has a single `s_properties` reference at the later M base plus 8, four bytes beyond the later P base.

| 0136 caller | M | P | 0137 caller | M | P |
|---|---|---|---|---|---|
| [OnlineRaceManager](../decomp/src/lua/lua_race_atlas_modules.cpp#L69) | `CB48/CBD4` | `CBD0/CBD8` | [SpoolSystem](../decomp/src/lua/lua_spawn_routes_modules.cpp#L63) | `C2C4/C34C` | `C348/C350` |
| [RaceManager](../decomp/src/lua/lua_race_atlas_modules.cpp#L315) | `CC90/CD1C` | `CD18/CD20` | [TrafficSpooler](../decomp/src/lua/lua_spawn_routes_modules.cpp#L147) | `C35C/C3E4` | `C3E0/C3E8` |
| [AtlasLuaModuleBase](../decomp/src/lua/lua_race_atlas_modules.cpp#L450) | `CDF0/CE7C` | `CE78/CE80` | [VehicleLodSpooler](../decomp/src/lua/lua_spawn_routes_modules.cpp#L221) | `C498/C524` | `C520/C528` |
| [ProfileSettings](../decomp/src/lua/lua_race_atlas_modules.cpp#L558) | `CE8C/CF14` | `CF10/CF18` | [RouteArrowsManager](../decomp/src/lua/lua_spawn_routes_modules.cpp#L529) | `C784/C80C` | `C808/C810` |
| [Demo](../decomp/src/lua/lua_race_atlas_modules.cpp#L633) | `CF30/CFBC` | `CFB8/CFC0` | [IntelligentCamera](../decomp/src/lua/lua_spawn_routes_modules.cpp#L591) | `C8C8/C954` | `C950/C958` |
| [InterestingVehicleManager](../decomp/src/lua/lua_race_atlas_modules.cpp#L659) | `D070/D0F8` | `D074/D0FC` | [ChaseManager](../decomp/src/lua/lua_spawn_routes_modules.cpp#L665) | `CA08/CA94` | `CA90/CA98` |

For example, SpoolSystem has M at caller offsets `+4D/+68` and P at `+56/+8E`. The M bases differ by `0x88` in five callers and `0x8C` in seven. P differs by 8 except for InterestingVehicleManager (`0x88`). Test splitting the early entry pointers from the later table objects, following the [separate declarations](../decomp/include/lua/LuaMarkersProps.h#L239) and [GamerTag uses](../decomp/src/lua/lua_markers_props.cpp#L179). Check the [pointer member](../decomp/include/lua/LuaRaceAtlasModules.h#L175) against the [integer table reference](../decomp/include/lua/LuaMarkersProps.h#L166) before sharing a type. A single definition for either mixed decoration cannot satisfy both bases.

### Single-base Lua evidence

- The 24 `s_aliasName` pointers span `0123B64C–0123D06C`, each with a [constructor clear and unbind use](../decomp/src/lua/lua_spawn_routes_modules.cpp#L108). The 13 `LuaEnumTable` names have 21 sites. Eight reference `0123C2B8` across [0137](../decomp/src/lua/lua_spawn_routes_modules.cpp#L82) and [0138](../decomp/src/lua/lua_spool_props_modules.cpp#L637), split 2 and 6. The three PVS counters are `0123BD64`, `0123BD54` and `0123BD5C` in declaration order.
- The 20 `luaL_Reg` arrays (19 module, one instance) span `00F0DD84–00F100CC` in `.data`. The five marker enum arrays (`00E06B5C–00E06C90`) and eight [reflected entry arrays](../decomp/include/lua/LuaModulesFelonyShop.h#L34) (`00E13FA0–00E15488`) are in `.rdata`. Ranges give extrema only.
- Prioritize the eight reflected arrays in 0135. Joining `(base, function)` to the Lua catalog's `(table_va, registration_va)` gives 34 rows across all eight. [Shop](../bindings/lua.jsonl#L1980) adds two metamethod rows for `00F1008C` using nested `registration_sites[].caller_va`. Check roles separately. The [damageFactor row](../bindings/lua.jsonl#L378) says method while [the assignment](../decomp/src/lua/lua_modules_felony_shop.cpp#L44) and [field record](../symbols/fields.jsonl#L4196) put `00E13FA0` in the properties table. These records support investigating table contents and callers, leaving linkage open.

## Other referring objects

These 23 objects account for 49 names, 50 pairs and 78 of 81 sites observed. Declaration links omit the common `g_` prefix. Multipliers count observations in that file. Addresses are hexadecimal bases.

| Object and referrer | Pairs | Joined/sites | Declarations and observed bases |
|---|---:|---:|---|
| 0115 [dialogs_leaderboard_oneshot](../decomp/src/audio/dialogs_leaderboard_oneshot.cpp#L287) | 3 | 3/3 | [FormatIdWide](../decomp/include/audio/DialogsLeaderboardOneShot.h#L25) `00F2862C`, [OkButtonIdWide](../decomp/include/audio/DialogsLeaderboardOneShot.h#L26) `00E29174`, [EmptyLuaSig](../decomp/include/audio/DialogsLeaderboardOneShot.h#L27) `00DDB730` |
| 0122 [citylock_barriers](../decomp/src/citylock/citylock_barriers.cpp#L21) | 1 | 4/4 | [CityLockWorldOverlayParams](../decomp/include/citylock/CityLockBarriers.h#L174) `01438844` ×4 |
| 0132 [particle_explosions](../decomp/src/fx/particle_explosions.cpp#L168) | 1 | 1/1 | [AsyncTaskManager](../decomp/include/fx/ParticleExplosions.h#L102) `01224994` |
| 0139 [minimap_mspace](../decomp/src/minimap/minimap_mspace.cpp#L448) | 1 | 1/1 | [WorldMap3D_RoadParam](../decomp/include/minimap/MinimapMspace.h#L164) `00F40C30` |
| 0142 [traffic_road_selector](../decomp/src/minimap/traffic_road_selector.cpp#L748) | 2 | 2/2 | [LateralSwayMinSpeed](../decomp/include/minimap/TrafficRoadSelector.h#L910) `00F2A6DC`, [LateralSwayMaxSpeed](../decomp/include/minimap/TrafficRoadSelector.h#L911) `00F2A6D8` |
| 0143 [mood_loading_online_error](../decomp/src/network/mood_loading_online_error.cpp#L595) | 3 | 3/3 | [OnlineErrorButtonRetryId](../decomp/include/network/MoodLoadingOnlineError.h#L28) `00E29170`, [OnlineErrorButtonOkId](../decomp/include/network/MoodLoadingOnlineError.h#L29) `00E29174`, [InvalidPlatformUserId](../decomp/include/network/MoodLoadingOnlineError.h#L30) `00DE2240` |
| 0146 [orbit_string_online_access](../decomp/src/network/orbit_string_online_access.cpp#L678) | 5 | 6/6 | [InvalidPlatformUserId](../decomp/include/network/OrbitStringOnlineAccess.h#L28) `00DE2240` ×2, [SignInDialogCancelBtn](../decomp/include/network/OrbitStringOnlineAccess.h#L30) `00E29158`, [SignInDialogConfirmBtn](../decomp/include/network/OrbitStringOnlineAccess.h#L31) `00E29154`, [SignInDialogOpt2](../decomp/include/network/OrbitStringOnlineAccess.h#L32) `00E29168`, [SignInDialogOpt1](../decomp/include/network/OrbitStringOnlineAccess.h#L33) `00E29164` |
| 0151 [graphics_manager_core](../decomp/src/render/graphics_manager_core.cpp#L283) | 2 | 10/10 | [RenderQueueFacade](../decomp/include/render/GraphicsManagerCore.h#L430) `016ED798` ×8, [FrameSyncObj](../decomp/include/render/GraphicsManagerCore.h#L433) `016ED76C` ×2 |
| 0152 [graphics_resource_mgr](../decomp/src/render/graphics_resource_mgr.cpp#L108) | 4 | 6/6 | [RenderQueueFacade](../decomp/include/render/GraphicsResourceMgr.h#L544) `016ED798` ×2, [GpuQueryTracker](../decomp/include/render/GraphicsResourceMgr.h#L545) `019B6444`, [DrawListSyncObj1](../decomp/include/render/GraphicsResourceMgr.h#L546) `016ED740` ×2, [DrawListSyncObj2](../decomp/include/render/GraphicsResourceMgr.h#L547) `016ED76C` |
| 0153 [renderer_math_params](../decomp/src/render/renderer_math_params.cpp#L423) | 1 | 3/3 | [RenderViewTable](../decomp/include/render/RendererMathParams.h#L190) `016ED798` ×3 |
| 0154 [scene_render_view](../decomp/src/render/scene_render_view.cpp#L237) | 3 | 3/3 | [RenderPassLitSubPass1](../decomp/include/render/SceneRenderView.h#L419) `00F401CC`, [RenderPassLitSubPass2](../decomp/include/render/SceneRenderView.h#L420) `00F401D0`, [RenderPassLodFallbackOut](../decomp/include/render/SceneRenderView.h#L421) `00F401F4` |
| 0155 [film_director_ui](../decomp/src/replay/film_director_ui.cpp#L341) | 7 | 8/8 | [DialogStr_Ok](../decomp/include/replay/FilmDirectorUI.h#L531) `00E2915C`, [DialogStr_Cancel](../decomp/include/replay/FilmDirectorUI.h#L532) `00E29158` ×2, [DialogStr_FooterSelect](../decomp/include/replay/FilmDirectorUI.h#L533) `00E29160`, [DialogStr_FooterYesNo](../decomp/include/replay/FilmDirectorUI.h#L534) `00E29154`, [DialogStr_Yes](../decomp/include/replay/FilmDirectorUI.h#L535) `00E29164`, [DialogStr_No](../decomp/include/replay/FilmDirectorUI.h#L536) `00E29168`, [InvalidUserIndex](../decomp/include/replay/FilmDirectorUI.h#L537) `00DE2240` |
| 0157 [replay_game_state](../decomp/src/replay/replay_game_state.cpp#L285) | 1 | 3/5 | [EngineSlotRegistry](../decomp/include/replay/ReplayGameState.h#L177) `0144984C` ×3 |
| 0162 [flow_states_scoring](../decomp/src/scoring/flow_states_scoring.cpp#L208) | 1 | 3/3 | [InvalidUserId](../decomp/include/scoring/FlowStatesScoring.h#L29) `00DE2240` ×3 |
| 0163 [flow_states_tail](../decomp/src/scoring/flow_states_tail.cpp#L25) | 1 | 8/8 | [InvalidBoardIndex](../decomp/include/scoring/FlowStatesTail.h#L31) `00E366A0` ×8 |
| 0166 [garage_frontend](../decomp/src/ui/garage_frontend.cpp#L114) | 3 | 3/3 | [ShaderConstId_LowResMapUv](../decomp/include/ui/GarageFrontend.h#L54) `00F40588`, [ShaderConstId_HiResMapAUv](../decomp/include/ui/GarageFrontend.h#L55) `00F404C4`, [ShaderParam_HiResMapATexture](../decomp/include/ui/GarageFrontend.h#L56) `00F404C8` |
| 0168 [mmdk_menu_controller](../decomp/src/ui/mmdk_menu_controller.cpp#L273) | 4 | 4/4 | [MenuCallbackTable0](../decomp/include/ui/MmDkMenuController.h#L455) `00F117DC`, [MenuCallbackTable1](../decomp/include/ui/MmDkMenuController.h#L456) `00F117FC`, [MenuCallbackTable2](../decomp/include/ui/MmDkMenuController.h#L457) `00F11804`, [MenuCallbackTable3](../decomp/include/ui/MmDkMenuController.h#L458) `00F11834` |
| 0169 [multiplayer_online_hud](../decomp/src/ui/multiplayer_online_hud.cpp#L27) | 1 | 1/1 | [VoiceChatOutroPrefix](../decomp/include/ui/MultiplayerOnlineHud.h#L59) `00F11B7C` |
| 0170 [singleplayer_hud_online](../decomp/src/ui/singleplayer_hud_online.cpp#L524) | 1 | 1/1 | [VoiceChatVarPrefix](../decomp/include/ui/SingleplayerHudOnline.h#L66) `00F11B74` |
| 0183 [chunk_providers_prop_bill](../decomp/src/world/chunk_providers_prop_bill.cpp#L349) | 1 | 1/1 | [InvalidPropHandleHi](../decomp/include/world/ChunkProvidersPropBill.h#L43) `01224068` |
| 0184 [hinf_prop_system](../decomp/src/world/hinf_prop_system.cpp#L8) | 1 | 1/2 | [HinfResourceTypeDesc](../decomp/include/world/HinfPropSystem.h#L193) `00DE43D0` |
| 0188 [world_streaming](../decomp/src/world/world_streaming.cpp#L210) | 2 | 2/2 | [SceneResourcePhysicsBaseVftable](../decomp/include/world/WorldStreaming.h#L420) `00EA5CF8`, [ShiftSceneTrackingVftable](../decomp/include/world/WorldStreaming.h#L583) `00DE437C` |
| 0196 [zap_input_controller](../decomp/src/zap/zap_input_controller.cpp#L65) | 1 | 1/1 | [ZapInputPanDeadzoneX](../decomp/include/zap/ZapInputController.h#L91) `00EC8188` |

### Eight bases shared within the selection

- **Rendering, 16 sites.** At `016ED798`, the queue facade has 8 + 2 sites and the view table has 3. The [core](../decomp/include/render/GraphicsManagerCore.h#L273) and [resource](../decomp/include/render/GraphicsResourceMgr.h#L327) facade declarations list different methods. Compare their receiver layouts with [matrix lookup](../decomp/include/render/RendererMathParams.h#L162). At `016ED76C`, two [address arguments](../decomp/src/render/graphics_manager_core.cpp#L390) use a scalar and one [Release call](../decomp/src/render/graphics_resource_mgr.cpp#L330) uses a class. Check object boundaries before consolidating names.
- **User ID, 7 sites.** At `00DE2240`, the two `g_InvalidPlatformUserId` declarations differ in constness (`@@3HB` once, `@@3HA` twice). The remaining views are a replay index and a [one-field UserId](../decomp/include/scoring/FlowStatesScoring.h#L23). Check read-only storage and value semantics. The verifier flags six non-const uses here, eight board-index uses, one Hinf use and one pan threshold.
- **Dialog pointers, 11 sites.** The [sign-in arguments](../decomp/src/network/orbit_string_online_access.cpp#L678) Confirm, Cancel, Opt1 and Opt2 share `00E29154/58/64/68` with [replay](../decomp/include/replay/FilmDirectorUI.h#L532) FooterYesNo, Cancel, Yes and No respectively. Both headers annotate the same string IDs. Separately, `00E29174` has `const uint16_t *` and `const wchar_t *` views. Confirm pointer storage and character type before proposing aliases.

### Storage boundaries and missing evidence

- **Check aggregates first.** The [watch manager](../decomp/src/world/chunk_providers_prop_bill.cpp#L348) copies separate words. Its high word `01224068` falls inside a [registered 8-byte handle](../symbols/globals.jsonl#L1307) at `01224064`. Conversely, the [CityLock vector copy](../decomp/src/citylock/citylock_barriers.cpp#L21) has four raw targets `01438844/48/4C/50` with addends 0, 4, 8 and 12. Only the [trailing three floats](../symbols/globals.jsonl#L1601) have a registry entry. The three nonzero addends explain the difference between 175 distinct raw targets and 172 bases.
- **Separate slot evidence from references.** The two [physics](../symbols/fields.jsonl#L7034) and [tracking](../symbols/fields.jsonl#L7321) field records support the world-streaming uses. Both v4 rows lack a vtable provider for slot checks. For bases with one observation, [render-pass selection](../symbols/functions.jsonl#L9058), [shader bindings](../symbols/functions.jsonl#L9505) and [sway interpolation](../symbols/functions.jsonl#L11985) document consumers to compare with initialization and storage evidence.
- **Keep three COFF fields unassigned.** In 0157, section 5 offset `+9` and section 7 offset `+9` belong to emitted [ReplaySystemRef constructor](../decomp/include/replay/ReplayGameState.h#L182) and [ReplaySystemPodRef::Init](../decomp/include/replay/ReplayGameState.h#L192) sections. Only `0074D60F`, `0074DDA9` and `0074DDCB` observe `0144984C`. In 0184, section 142 offset `+5` is in the [HinfProvider constructor](../decomp/include/world/HinfPropSystem.h#L219). Only `0058615E` in `Create` observes `00DE43D0`. The raw file also places [the AmbvProvider virtual base table](reloc-wave2-fixes.md#L88) at that base under a decoration outside this selection. Check the constructor's address-taking use before inferring a descriptor. All three missing fields lack both a CI target and a v4 observation.

## Reproduction

The saved CI report's SHA-256 starts with `2e8c318c554b7d9b`. Its five analysis input hashes agree with the checkout after LF normalization. The following read-only selection checks the raw report digest and the exact multiset of observed fields. It prints `158 160 246 243 172`. For the first table, group by Lua referrer, [coverage status](../tools/ci_compile_link_diag.py#L470) and the number of distinct selected decorations per base. This is a static comparison of saved reports and source text. It cannot establish runtime values, storage ownership or ABI compatibility.

```python
from collections import Counter
from pathlib import Path
import hashlib, json

root = Path("build")
ci = json.loads((root / "ci_v4_integrity23/report.json").read_text(encoding="utf8"))
raw = (root / "relocs/v4_local_slots_5.json").read_bytes()
assert hashlib.sha256(raw).hexdigest() == ci["relocation_evidence"]["report_sha256"]
names = {k for k, v in ci["unresolved"].items()
         if v["ownership_reason"] == "unregistered_target_outside_atlas"}
fields = {(t["path"], k, a["section"], a["section_offset"], a["type"]): a.get("target")
          for t in ci["units"] for k, rows in t.get("coff", {}).get("undefined", {}).items()
          if k in names for a in rows}
sites = [v for v in json.loads(raw)["sites"] if v["symbol"] in names and v["binding_scope"] == ""]
def key(v):
    offset = v["owner_offset"] + int(v["va"], 16) - int(v["owner_va"], 16)
    return v["owner_file"], v["symbol"], v["owner_section"], offset, v["relocation"]
assert Counter((key(v), v["base"]) for v in sites) == Counter((k, a) for k, a in fields.items() if a)
assert sum(ci["unresolved"][k]["coverage"]["sites"] for k in names) == len(fields)
print(len(names), len({k[:2] for k in fields}), len(fields), len(sites), len({v["base"] for v in sites}))
```
