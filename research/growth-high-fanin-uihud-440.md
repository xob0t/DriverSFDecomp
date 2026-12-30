# Pass 440 Growth Note: High-Fan-In Pure Leaves & `UI_HUD_p3` (`4,030` Exact Functions / `8.3546%`)

## Summary
Pass 440 crosses **4,000 matched functions** (`3,819 -> 4,030`, **`+211` new `EXACT MATCH` functions**, **`+11,127` B** -> `343,972` B = **`8.3546%`** of native `.text`) while burning **`-207` unresolved external names** (`2,398 -> 2,191`; `resolved: 1,087 -> 1,303`, `+216`; `unmatched_native: 2,031 -> 1,824`, `-207`) with **zero** new unproven/failed relocations, **zero** `LNK2005` duplicates, **zero** `/W3` warning increases, **zero** new `CRITICAL`/`HIGH`/`MEDIUM` UB findings, and **`0` `headers_without_checks` / `layout.size` / `layout.align`**.

## Landed Translation Units (`24` new TUs, `24` new headers)
- **High-fan-in core, AI, audio, replay, render, vehicle, network, minimap & infra leaves (`000F07C2`, `000F07C3`, `000F07C6`, `000F07CB`, `000F07CC`, `000F07CD`, `000F07D0`):**
  - `decomp/src/ai/ai_small_leaves.cpp`, `decomp/src/ai/ai_vehicle_traffic_leaves.cpp`
  - `decomp/src/audio/audio_small_leaves.cpp`
  - `decomp/src/common/chunk_rng_str_leaves.cpp`, `decomp/src/common/core_flow_cutscene_leaves.cpp`, `decomp/src/common/lua_cb_race_infra_leaves.cpp`, `decomp/src/common/misc_high_fanin_leaves.cpp`, `decomp/src/common/non_icf_stubs_leaves.cpp`
  - `decomp/src/core/core_input_scheduler_leaves.cpp`, `decomp/src/core/engine_service_trivial_dtors.cpp`
  - `decomp/src/fx/shift_input_particle_leaves.cpp`
  - `decomp/src/minimap/minimap_citylock_zap_small_leaves.cpp`
  - `decomp/src/network/network_small_leaves.cpp`
  - `decomp/src/render/render_d3d_leaves.cpp`, `decomp/src/render/render_small_leaves.cpp`
  - `decomp/src/replay/replay_gameplay_leaves.cpp`
  - `decomp/src/scoring/scoring_profile_replay_small_leaves.cpp`
  - `decomp/src/ui/ui_hud_leaves_w8b.cpp`
  - `decomp/src/vehicle/vehicle_pool_route_leaves.cpp`, `decomp/src/vehicle/vehicle_small_leaves.cpp`
  - `decomp/src/world/world_small_leaves.cpp`
- **`UI_HUD_p3` (`000F07E6`, `37` pure leaves after holding 2 unproven-vtable ctors):**
  - `decomp/src/ui/mmdk_math.cpp`, `decomp/src/ui/mmdk_ui_helpers.cpp`, `decomp/src/ui/ui_text_and_atlas.cpp`

## Hardening & Hold Hygiene
- **Eliminated `LNK2005` duplicate:** `decomp/include/lua/LuaSpoolPropsModules.h` now declares `SpoolCentreManager::GetPosition(int32_t)` out-of-line (matching `LuaSpawnRoutesModules.h`, `FlowStatesScoring.h`, and `VehicleSimArbiter.h`) while keeping `lua_spool_props_modules.cpp` at `47/47 EXACT MATCH`.
- **Zero `matched_va_mismatch` regression (`27 -> 27`):** Added ABI-identical `/alternatename:` pragmas across caller signature divergences (`ZapVehiclePreviewInfo`, `InputMgr::CheckControllerStatus`, `PlayerZapController::GetTargetedVehicle`, `AIVehicleController::SetIndicators`, `TrafficLaneTrack::UnlinkVehicleFromActiveList`, `ClassFactory_GetClassInfo`, `CallbackTrackerList::UnregisterHandle`, etc.).
- **Zero `layout.align` / `layout.size` / `headers_without_checks`:** Preserved 4-byte alignment on `InputMgr` and `PlayerZapController`, and added `DSF_LAYOUT_ASSERT` coverage on all new structs.
- **Cleanly held in scratch (`17` VAs):** Held 13 unproven-vtable / ICF / unconfirmed-global functions (`0x004601F0`, `0x00532BE0`, `0x005840F0`, `0x0067DA60`, `0x0068DC60`, `0x0071C3F0`, `0x00722CC0`, `0x00736A90`, `0x00736AA0`, `0x0073DC80`, `0x007AD310`, `0x007DC920`, `0x007DC940`, `0x00842ED0`, `0x00BBC290`), `0x00859640` (`ByteSwap_StructByFormat`, strict-aliasing `reinterpret_cast` UB), and `0x0052A4C0` (`EngineSlot2F4Service`, 1-byte wrapper rule).

## Verification
- `python tools/landing_gate.py --update --jobs 8`: `4,030 / 4,030 EXACT MATCH` (`343,972 / 4,117,174` B = `8.3546%`).
- `python tools/audit_decomp_quality.py --check`: `140/140` marked TUs documented, `189/189` SIZE boundaries verified, `0` unreviewed, `0` hygiene warnings, `0` errors.
- `python tools/verify_relocs.py --jobs 4 --json`: `0` new unproven/failed sites (`call unproven -15`, `call verified +37`).
- `python tools/ci_compile_link_diag.py --offline ... --reloc-audit ... --check`: `378/378` headers, `151/151` TUs, `9` `/W3` warnings, `0` duplicates, `1,303` resolved (`+216`), `2,191` unresolved (`-207`), `Gate findings: 0`.
- `python tools/type_registry.py --json`: `0` `headers_without_checks`, `0` `layout.size`, `0` `layout.align`.
- `python tools/audit_ub_false_positives.py --json`: `0` `CRITICAL`, `0` `HIGH`, `0` new `MEDIUM`, `0` new `unchecked-layout`.
