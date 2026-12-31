# Pass 513 — Track B Relocation Hardening (`000F181D`) + 68 Reflections Engine Matches

## Summary

Pass 513 combines the Track B Wave 2 relocation-hardening suite (`000F181D`) with **68** newly matched PC v1.04 Reflections engine functions across 8 translation units (TU-05 Profile, TU-09 World/Spooler & TrafficSpooler, TU-14 SNV Sync & Shift/Render, TU-16 ReplaySystem, TU-24 PartyBusManager), raising total exact matches from **6,426 -> 6,494 / 18,242 (35.60%)** and native bytes from **500,041 -> 502,781 B (12.2118%)** with **zero regressions**.

## Track B Highlights (`000F181D`)

- **Failed relocation functions cut by 74.2% repo-wide:** `209 -> 54` (`-155` failed functions; **34 TUs cleared to 0 failed**, **0 regressed**).
- **Global `__purecall` poisoning eliminated:** Unified 5 listener/callback interfaces onto `common/IActiveLifeBehaviour.h` (`IPropSmashCallback`, `HinfPropSystem`'s `IActiveLifeBehaviour`, `IVehicleDeletionListener` across 5 headers, `IPlatformUserListener`, and `IVehicleListener`), removing the 4-byte `0x00EA5C30` vtable overrun into `0x00EA5C34`.
- **Lua module hierarchy & FlowState vtable hardening:** Cleared all 7 target TUs (`lua_spool_props_modules.cpp`, `lua_spawn_routes_modules.cpp`, `lua_modules_felony_shop.cpp`, `lua_markers_props.cpp`, `lua_race_atlas_modules.cpp`, `flow_states_scoring.cpp`, `flow_states_tail.cpp`) to **0 failed** and eliminated **4** COFF unresolved externals.

## Track A Highlights (+68 Exact Matches)

- `decomp/src/profile/profile_ext.cpp` (**+19**): `ProfileProgression::Count*WithFlagBit` (6), `ProfileStatistics` time/mission/vehicle/achievement/telemetry helpers (12), `ProfileSection6::ProfileSection6` (`0x0050B040`).
- `decomp/src/world/world_small_leaves.cpp` (**+16**): `ShiftTerrainManager::AddSpoolCentre`, `AmbientPathEntry_FillRange`, `SpolUidTable32::FindUidIndex`, `ShiftGridResourceMap::Find` / `AppendActivePollTask`, `GuiSpooler::IsInRequestQueue` / `IsInLoadedList` / `IsInReleaseQueue`, `PooledU16List32::PopFront` (`0x0059B5E0`), `PtrVec64::PushBack`, `SpoolCentreSlotArray_FillCopy`, `SpoolPackageFull::IsIdleOrReady` / `PopFreeSlot` / `FindEvictionSwapByVictim`, `WorldStreaming` leaves.
- `decomp/src/vehicle/traffic_spooler_leaves.cpp` (**+5**): `TrafficSpooler` / `VehicleLodSlot` helpers.
- `decomp/src/network/snv_mgr_leaves.cpp` (**+8**): `SNVDamageEventComponent` (3), `SNVEventSyncComponentMgr::FindByGameVehicle` & `~SNVEventSyncComponentMgr` (`0x0068DC60`, resolving external `??1SNVEventSyncComponentMgr@@QAE@XZ`), `SNVTransformSyncComponent` (2), `SNVQuantizedDelta_ExceedsDeadzone`.
- `decomp/src/render/render_small_leaves.cpp` (**+11**): `LightmapVolumeManager::SetDebugFlag`, `RenderQueueTextureParamRegistry::RegisterTextureParamSlot`, `RenderViewport` accessors, and Shift/Render leaves.
- `decomp/src/network/party_bus_manager.cpp` (**+7**): `PartyBusManager` menu selection & online vehicle small slot helpers.
- `decomp/src/replay/replay_system.cpp` (**+2**): `ReplaySystem::IsAnyClientSpooling` (`0x007379D0`, resolving external `?IsAnyClientSpooling@ReplaySystem@@QAE_NXZ`) and `IsAnyClientPending` (`0x00737A10`), unified with `ReplayTrafficSpoolerProxy` (`+0x438E4`, `0x270` bytes) via shared `decomp/include/replay/ReplayTrafficSpoolerProxy.h` and `/alternatename:` LTCG return-range alias in `replay_spooler_snap.cpp`.

## Shared Type & Ledger Hardening

- Extracted canonical shared headers: `decomp/include/replay/ReplayTrafficSpoolerProxy.h`, `decomp/include/network/SNVEventSyncComponentMgr.h`, `decomp/include/render/RenderViewport.h`, and `decomp/include/common/ColorRGBA.h`.
- Replaced manual placement `operator new`/`delete` in `decomp/include/world/WorldStreaming.h` with standard `<new>`.
- Corrected 4 verified layout/type ledger entries in `symbols/fields.jsonl` (`dsf_ShiftRequestManager.sector_render_states` `2823840 -> 2824160`, `dsf_ProfileStatistics.achievements` -> `dsf_ProfileAchievementTable`, `dsf_ShiftGridResourceMap.gril_pairs` -> `dsf_ShiftGridGrilPair *`, `dsf_ReplaySystem.traffic_spooler_tracker` `size 4 -> 624`) and synchronized `dsf_ReplayTrafficSpoolerTracker` (`0x270` bytes) in `types/include/ReplayAndProfile.h`.

## Verification Gates

- `python -B tools/landing_gate.py --update --jobs 12`: **6,494 / 6,494 EXACT MATCH PASSED** (`502,781 / 4,117,174` B = `12.2118%`).
- `tools/ci_compile_link_diag.py`: **550 / 550 headers**, **176 / 176 TUs**, **0 duplicate symbols**, **0 `matched_va_mismatch`**, unresolved externals **`1,689 -> 1,683` (-6, 0 new)**.
- `tools/verify_relocs.py`: verified `5,922 -> 5,989` (`+67`), failed **`209 -> 54` (-155)**.
- `tools/audit_abi_signatures.py`: confirmed ABI conflicts `5 -> 5` (0 new).
- `tools/type_registry.py`: errors `1,225 -> 1,225` (0 new), `headers_without_checks = 0`.
- `tools/audit_ub_false_positives.py`: `CRITICAL 0`, `HIGH 0`, `MEDIUM 83 -> 83` (0 new), `parse_errors = 0`.
