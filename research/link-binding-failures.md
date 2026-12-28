# Binding failures in the v4 replay

The [871 failed binding observations](verification-v4.md#L14) cover **841 COFF fields, 752 PE field addresses and 140 exact names**. Of these observations, 767 fail only the binding check and 104 also fail locally. The other 37 local failures bring the [overall count](../progress/PROGRESS.md#L51) to 908.

| Source and kind | Observations | Fields | PE addresses | Owner files | Names | Targets | Local verified / unproven / failed |
|---|---:|---:|---:|---:|---:|---:|---:|
| Code, call | 190 | 190 | 190 | 34 | 5 | 9 | 2 / 187 / 1 |
| Code, global | 52 | 52 | 52 | 3 | 26 | 51 | 2 / 48 / 2 |
| Code, vtable reference | 32 | 32 | 32 | 13 | 7 | 5 | 0 / 32 / 0 |
| Vtable slot | 597 | 567 | 478 | 39 | 103 | 277 | 63 / 433 / 101 |
| **Union** | **871** | **841** | **752** | **55** | **140** | **341** | **67 / 700 / 104** |

The 274 code and 597 slot observations record 303 distinct `function` addresses in 53 caller files. For 107 slots the [caller file and owner file](../tools/ci_reloc_evidence.py#L57) differ. The 38 code names and 103 slot names share only `?UpdateImpl@MenuController@@UAEXIE@Z`. The 341 target values include 36 with an empty PE section. Counting adjusted bases also gives 341 distinct values, with one substitution described below.

## Families by CI name status

`IActiveLifeBehaviour`, `CutsceneTrackBase` and `__purecall` account for **393 of 597 slot observations**. Group slot methods by the class in the referenced symbol after separating `??_E` deleting destructors, `__purecall` and `UpdateImpl`. Each exact name belongs to one family. Files count distinct `owner_file` paths. Files and targets can recur across rows.

| CI name | Referenced family | Names | Observations | Fields | Files | Targets | Local verified / unproven / failed |
|---|---|---:|---:|---:|---:|---:|---:|
| Resolved | `??3@YAXPAX@Z` delete | 1 | 142 | 142 | 29 | 2 | 0 / 142 / 0 |
| Resolved | `??2@YAPAXI@Z` new | 1 | 43 | 43 | 12 | 2 | 0 / 43 / 0 |
| Resolved | `??_E` slots via weak aliases | 7 | 30 | 14 | 13 | 2 | 0 / 30 / 0 |
| Resolved | `MenuController::UpdateImpl` | 1 | 3 | 3 | 3 | 2 | 2 / 0 / 1 |
| **Resolved** | **Subtotal** | **10** | **218** | **202** | **43** | **8** | **2 / 215 / 1** |
| Unresolved | `__purecall` | 1 | 105 | 99 | 27 | 11 | 62 / 0 / 43 |
| Unresolved | [GearSocket](../decomp/include/core/GearCore.h#L177) slots 01–17 | 17 | 51 | 51 | 1 | 51 | 0 / 51 / 0 |
| Unresolved | Lua [instance tables](../decomp/include/lua/LuaRaceAtlasModules.h#L234) | 24 | 48 | 48 | 2 | 48 | 0 / 48 / 0 |
| Unresolved | `MenuController` and `MenuScreen` | 8 | 22 | 22 | 4 | 20 | 0 / 22 / 0 |
| Unresolved | `IZapTransitionTask` | 6 | 18 | 18 | 2 | 16 | 0 / 15 / 3 |
| Unresolved | [LuaReflectionModuleBase::BindToLua](../decomp/include/lua/LuaRaceAtlasModules.h#L226) | 1 | 14 | 14 | 2 | 12 | 0 / 14 / 0 |
| Unresolved | `TrafficEvent` | 2 | 4 | 4 | 1 | 4 | 0 / 4 / 0 |
| Unresolved | AI route weight tables 1 and 2 | 2 | 4 | 4 | 1 | 3 | 2 / 0 / 2 |
| Unresolved | [`_lua_rawequal`](verification-v4.md#L63) and `UnregisterCollidedVehicleListener` | 2 | 4 | 4 | 3 | 4 | 1 / 2 / 1 |
| **Unresolved** | **Subtotal** | **63** | **270** | **264** | **35** | **167** | **65 / 156 / 49** |
| Neither | `IActiveLifeBehaviour` | 14 | 175 | 175 | 2 | 92 | 0 / 128 / 47 |
| Neither | `CutsceneTrackBase` | 18 | 113 | 113 | 2 | 52 | 0 / 106 / 7 |
| Neither | `??_7` vtable references in code | 7 | 32 | 32 | 13 | 5 | 0 / 32 / 0 |
| Neither | `CameraBase`, `ReplayStream`, `CutsceneChannelBase` | 12 | 25 | 25 | 3 | 19 | 0 / 25 / 0 |
| Neither | `IOrphanage` | 11 | 22 | 22 | 1 | 22 | 0 / 22 / 0 |
| Neither | `IOnlineErrorListener`, `ICameraEffectListener`, `ICreditsSecondaryBase` | 5 | 16 | 8 | 3 | 10 | 0 / 16 / 0 |
| **Neither** | **Subtotal** | **67** | **383** | **375** | **17** | **180** | **0 / 329 / 54** |

**One field changes category when joined by location.** CI’s undefined references cover 217 resolved observations on 201 fields and 270 unresolved on 264 fields. The remaining **384 observations on 376 fields** fall outside this inventory. Each has an external definition in its own unit. These include the 67 names absent from both dictionaries and the `UpdateImpl` slot at `0x00E19064` in the [defining unit](../decomp/src/ui/menu_controller_ops.cpp#L394). CI resolves that name for two other units.

Across the 73 names in CI, 465 of 983 undefined fields join. All 242 with CI targets agree with the adjusted bases (186 resolved and 56 unresolved). The other 223 joined fields and 518 unobserved fields lack CI targets. CI [resolution](../tools/ci_compile_link_diag.py#L1120) identifies a provider or fallback. It does not establish a unique PE destination.

## Concentration and overlap

- **Repeated fields.** The same seven `??_7` names referenced in code own all 25 repeated slot fields. Twenty appear twice and five three times, giving 55 observations. Deleting destructors account for 30 observations on 14 fields, `__purecall` for 12 on six and other methods for 13 on five. All five triples belong to `IOnlineErrorListener`, with [four slots](../decomp/include/network/MoodLoadingOnlineError.h#L710) in one unit and [one](../decomp/include/network/OrbitStringOnlineAccess.h#L401) in the other. Each repeated `__purecall` field has one verified and one failed local result. Eight of the 140 names span multiple bases on just one field each.
- **Allocation.** The two [operators](../decomp/include/world/HinfPropSystem.h#L15) account for 185 of 190 calls. Delete splits 141 at `0x00C2875A` and one at `0x00C296F2`. New splits 42 at `0x00C28780` and one at `0x00C27A03`. The single occurrences are in the `InputControlSetManager` [destructor](../decomp/src/profile/input_control_sets.cpp#L4) and [constructor](../decomp/src/profile/input_control_sets.cpp#L457). All 185 are locally unproven.
- **Lua globals.** Twelve `InitMetadata` functions, six each in [race](../decomp/src/lua/lua_race_atlas_modules.cpp#L69) and [spawn](../decomp/src/lua/lua_spawn_routes_modules.cpp#L63), each reference `s_instanceMethods` and `s_instanceProperties` twice. Each exact name has two bases within one function. The method pairs differ by `0x88` five times and `0x8C` seven times. Eleven property pairs differ by eight bytes and one by `0x88`.

## The 104 observations that also fail locally

Of the 140 names, 19 have a local failure. The other 121 have only unproven local results.

1. **57 slots** have an empty target section. Each fails both the [`.text` check](../tools/verify_relocs.py#L859) and the [absolute code pointer check](../tools/verify_relocs.py#L778). The 47 `IActiveLifeBehaviour` failures form consecutive runs starting at `+0x1C` in eight owner sections across [scoring](../decomp/include/scoring/FlowStatesScoring.h#L568) and [tail](../decomp/include/scoring/FlowStatesTail.h#L98). Seven `CutsceneTrackBase` failures span four sections at [`+0x34` or `+0x38`](../decomp/include/cutscene/CutsceneTrackTypes.h#L427) and [`+0x44` through `+0x4C`](../decomp/include/cutscene/CutsceneTrackCore.h#L421). Three [Zap slots](../decomp/include/zap/ZapEventsTasks.h#L82) are at `+0x24`.
2. **43 `__purecall` slots** reach ten values other than the expected `0x00C28B85`. Five `ILuaReflectionModule` providers account for 30 of these. Each contributes [six pure methods](../decomp/include/lua/LuaRaceAtlasModules.h#L203) at the same six field addresses from `0x00EA5C34` through `0x00EA5C48`.
3. **Four other address disagreements** involve three families. The two [AI weight lookups at index 1](../decomp/include/ai/AIVehiclePathfinder.h#L369) have the only nonzero addends. Target `0x00DD68E8` minus four gives `0x00DD68E4`, distinct from both [preset](../decomp/src/ai/ai_vehicle_pathfinder.cpp#L189) bases `0x00DD68A4` and `0x00DD6904`. The [tracking destructor](../decomp/src/citylock/route_arrows_tracking.cpp#L399) reaches `0x007D7430` while the [thunk](../decomp/src/citylock/route_arrows_tracking.cpp#L538) reaches the expected `0x007D8490`. The [online controller](../decomp/include/ui/SingleplayerHudOnline.h#L1067) slot at `0x00E1A5DC` reaches `0x006D3E20` while the base slot and [HUD call](../decomp/src/ui/multiplayer_online_hud.cpp#L469) reach `0x006CC020`.

## Reproduction from JSON

Use `build/relocs/v4_local_slots_5.json` and `build/ci_v4_integrity23/report.json` with the [reviewed hashes](verification-v4.md#L87). Select `sites[]` with nonempty `binding_error`. All have empty `binding_scope`. Group by [scope and exact symbol](../tools/verify_relocs.py#L954), then [count distinct bases](../tools/verify_relocs.py#L1130). Of 140 names, 85 have two bases and 55 have three to twelve. The groups reproduce all 430 name/base pairs in `binding_conflicts[].destinations`, including 352 with one observation each.

Count [COFF fields](../tools/verify_relocs.py#L505) by `(owner_file, owner_section, owner_offset + int(va,16) - int(owner_va,16))`. The [conflict summary](../tools/verify_relocs.py#L1168) also keys on `va` and `base`, retaining all 871 observations. Count `target_status` before deduplication. Look up each original `symbol` in CI’s `resolved` and `unresolved` dictionaries. For the field comparison, apply the [five-part join](../tools/ci_reloc_evidence.py#L42) to both groups by matching the field plus `(relocation, symbol)` against `units[].path` and `coff.undefined` section, section offset, type and exact name.
