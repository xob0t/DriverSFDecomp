# World and rendering ABI views at `2e99a55`

The saved MSVC 2008 SP1 x86 report (15.00.30729.01) shows one observed base per global and one destination for the mapped transform calls. The four `global-type` findings and one `return` finding confirm conflicting declarations. A shared address alone cannot establish a common C++ type or a safe linker alias.

## Emitted references

All ten names are unresolved in the saved link. **Joined** counts COFF references with v4 observations over all references to that spelling. **Verified** counts locally verified targets among those observations. The base excludes the relocation addend.

| Exact COFF name | Base VA | Joined | Verified |
|---|---|---:|---:|
| `?g_Graphics_ViewportLayerFlags@@3PAIA` | `0x017329C0` | 1/1 | 1 |
| `?g_InvalidPropHandle@@3UPropHandleRet@@A` | `0x01224064` | 2/2 | 2 |
| `?g_InvalidPropHandle@@3URuntimePropHandle@@A` | `0x01224064` | 2/2 | 2 |
| `?g_TrafficSettingsTable@@3PAURoadNetworkTable@@A` | `0x00FE7AC0` | 1/1 | 1 |
| `?g_TrafficSettingsTable@@3PAVRoadAtlas@@A` | `0x00FE7AC0` | 1/1 | 1 |
| `?g_TrafficSettingsTable@@3PAUTrafficSettingsTable@@A` | `0x00FE7AC0` | 8/8 | 8 |
| `?g_VehicleShadowManager_ListHead@@3URenderListSentinel@@A` | `0x00F0507C` | 8/28 | 0 |
| `?g_VehicleShadowManager_ListHead@@3UShiftRenderableListNode@@A` | `0x00F0507C` | 4/12 | 0 |
| `?GetTransformReturnOut@RuntimeProp@@QBE?AUMat44@@XZ` | `0x0058F780` | 1/1 | 1 |
| `?GetTransformReturnOut@RuntimeProp@@QBE?AUMat44f@@XZ` | `0x0058F780` | 2/3 | 2 |

## What the global accesses establish

**Viewport flags.** The [array declaration](../decomp/include/render/GraphicsManagerCore.h#L436) supplies the sole reference. The [getter](../decomp/src/render/graphics_manager_core.cpp#L495) at `0x00BAB620` indexes 32-bit words. The [resource header](../decomp/include/render/GraphicsResourceMgr.h#L308) models `items[128]` at +0 and `count` at +0x200 (516 bytes total). Its [extern](../decomp/include/render/GraphicsResourceMgr.h#L560) emits no reference under that type. The [resource code](../decomp/src/render/graphics_resource_mgr.cpp#L148) calls `SyncViewportLayerFlags` at `0x00BABCC0`. Neither the array bound nor the count field is confirmed by the getter.

**Invalid prop handle.** [Spawn failure](../decomp/src/world/runtime_prop_fragments.cpp#L15) and [failed ID lookup](../decomp/src/lua/lua_markers_props.cpp#L752) each copy two words at `0x01224064` and `0x01224068`. Both 8-byte views place `RuntimeProp *` at +0 and generation at +4. [PropHandleRet](../decomp/include/world/RuntimePropFragments.h#L202) uses signed generation and an empty default constructor. [RuntimePropHandle](../decomp/include/lua/LuaMarkersProps.h#L434) uses unsigned generation and zero-initializes both fields. The [watch manager](../decomp/src/world/chunk_providers_prop_bill.cpp#L348) references `?g_InvalidPropHandleLo@@3IA` and `?g_InvalidPropHandleHi@@3IA` at the same two addresses with only `address_only` support. The stored sentinel bits remain unknown.

**Traffic settings.** `0x00FE7AC0` holds a 4-byte pointer. Offsets below are relative to its pointee. [CityLock](../decomp/src/citylock/citylock_barriers.cpp#L303) walks [chunks](../decomp/include/citylock/CityLockBarriers.h#L394). [Lua](../decomp/src/lua/lua_race_atlas_modules.cpp#L471) caches the pointer and [indexes roads](../decomp/src/lua/lua_race_atlas_modules.cpp#L411). Both views use a count at +0 and an array pointer at +4 with [0x34-byte records](../decomp/include/lua/LuaRaceAtlasModules.h#L340). Three partial layouts share one `TrafficSettingsTable` decoration and leave the full object size and record identity open.

- [Road key encoding](../decomp/src/minimap/traffic_road_selector.cpp#L180) subtracts the [segment base](../decomp/include/minimap/TrafficRoadSelector.h#L158) at +4.
- [Overlay](../decomp/src/minimap/traffic_lane_movie.cpp#L376) and [lane](../decomp/src/minimap/traffic_lane_movie.cpp#L246) indices use [segment and curve pointers](../decomp/include/minimap/TrafficLaneMovie.h#L361) at +4 and +0x8C.
- [Civilian traffic](../decomp/src/minimap/pip_civilian_traffic.cpp#L400) calls `FindTrafficSet` and indexes [16-bit model IDs](../decomp/include/minimap/PipCivilianTraffic.h#L376) through +0x124.

**Render list head.** [Core](../decomp/include/core/VehicleShadowEngineSlots.h#L221), [fragments](../decomp/include/world/RuntimePropFragments.h#L371) and [cockpit](../decomp/include/cockpit/CockpitOccupant.h#L284) append before an 8-byte sentinel with next at +0 and previous at +4. Each mapped caller (`0x00536530`, `0x00591990`, `0x00564280` respectively) references the base once and `0x00F05080` three times. [SkyDome](../decomp/include/world/SkyDomeAnimatedProp.h#L269) adds a declaration but no emitted reference. All 12 mapped sites are `unproven`. The database calls the base `g_EngineRenderCallbackListHead`, and [task code](../decomp/include/fx/ParticleExplosions.h#L104) names the same addresses as separate head and tail globals. The other 28 constructor references lack mapped targets. The two links agree, but ownership and any callback storage at the sentinel remain unresolved.

## RuntimeProp::GetTransformReturnOut

The [definition](../decomp/src/world/runtime_prop_fragments.cpp#L397) at `0x0058F780` exports `?GetTransformReturnOut@RuntimeProp@@QAE?AUMat44fEx@@XZ` and forwards to `GetTransform` at `0x0058EFE0`. [Hinf](../decomp/include/world/HinfPropSystem.h#L677) also declares the non-const method. Both caller spellings are const (`QBE` versus `QAE`) and differ from the export in return type. The compiler report classifies both as `matched_va_mismatch` with reason `decoration`.

The [vehicle caller](../decomp/src/vehicle/vehicle_sim_arbiter.cpp#L238) at `0x008F6F30` returns [Mat44](../decomp/include/vehicle/VehicleSimArbiter.h#L44). The [Lua accessor](../decomp/src/lua/lua_markers_props.cpp#L765) at `0x00668260` and [Lua wrapper](../decomp/src/lua/lua_spool_props_modules.cpp#L27) at `0x006692F0` use [Mat44f](../decomp/include/dsf_decomp.h#L6). The extra Lua reference is in section 38 of the spool object, the [inline helper](../decomp/include/lua/LuaSpoolPropsModules.h#L394), with no mapped caller or target.

All three views describe four 16-byte rows. [Mat44fEx](../decomp/include/world/RuntimePropFragments.h#L48) adds methods only. The ABI audit flags the method qualifiers and the recorded `float *` result with one parameter versus a zero-argument value return as uncertain. A hidden result buffer could explain the discrepancy. The reports establish neither the original prototype nor return-buffer compatibility.

## Reproduce from the saved reports

Under `build/`, filter `abi_2e99a55.json` → `findings` by the five names, including `method-cv` and the VA-prefixed `symbol-signature`. Look up each exact spelling in `ci_v4_integrity23/report.json` → `unresolved` and `relocation_evidence.unresolved`. Read `bases`, `joined_sites`, `total_sites` and `target_support.locally_verified_sites`. Within each `units[].coff`, pair `undefined` entries with `definitions` by section to identify unmapped callers. Filter `relocs/v4_local_slots_5.json` → `sites` by exact `symbol` and inspect `function`, `base`, `addend`, `target`, `status` and `review`. Its SHA-256 matches `relocation_evidence.report_sha256`.
