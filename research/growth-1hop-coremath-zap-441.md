# Pass 441 Growth Note: 1-Hop / 2-Hop Callers, CoreMath & Zap Band Leaves (`4,161` Exact Functions / `8.6228%`)

## Summary
Pass 441 lands **15 new Workstream A growth translation units** (plus `LaggedFibRng::LaggedFibRng()` in existing `decomp/src/common/chunk_rng_str_leaves.cpp`) spanning `000F07D2`, `000F07D4`, `000F07D7`, `000F07DF`, and `000F07E0`, adding **`+131` new `EXACT MATCH` functions** (**`+11,043` B** -> `355,015` B = **`8.6228%`** of native `.text`, `4,161 / 18,242` functions) while resolving **`+69`** external names (`1,303 -> 1,372`) and burning **`-37`** unique unresolved external names (`2,191 -> 2,154`, `unmatched_native: 1,824 -> 1,785` [`-39`]), with **zero** new unproven/failed relocations, **zero** `LNK2005` duplicates, **zero** `/W3` warning increases, **zero** new `CRITICAL`/`HIGH`/`MEDIUM` UB findings, **zero** unreviewed pointer accesses, and **`0` `headers_without_checks` / `layout.size` / `layout.align`**.

## Landed Translation Units (`15` new TUs, `15` new headers + `1` existing TU addition)
- **1-hop callers unlocked by Wave 7/8 leaves (`000F07D2`):**
  - `decomp/src/common/core_math_1hop.cpp` (`CoreMath1Hop.h`)
  - `decomp/src/common/chunk_rng_str_leaves.cpp` (`+0x00866500` `LaggedFibRng::LaggedFibRng()`, merged alongside `LaggedFibRng::Seed` to prevent `LNK2005`)
  - `decomp/src/network/async_net_ui_replay_1hop.cpp` (`AsyncNetUiReplay1Hop.h`)
  - `decomp/src/vehicle/vehicle_1hop.cpp` (`Vehicle1Hop.h`)
  - `decomp/src/world/world_cutscene_fx_1hop.cpp` (`WorldCutsceneFx1Hop.h`)
  - `decomp/src/zap/zap_gameplay_1hop.cpp` (`ZapGameplay1Hop.h`)
- **Virtual-call & 2-hop leaves (`000F07D4`):**
  - `decomp/src/common/mat4_identity_leaf.cpp` (`Mat4IdentityLeaf.h`)
  - `decomp/src/common/vcall_two_hop_leaves.cpp` (`VcallTwoHopLeaves.h`)
- **CoreMath band pure leaves (`000F07D7`):**
  - `decomp/src/common/core_math_band_leaves.cpp` (`CoreMathBandLeaves.h`)
- **Zap band pure leaves (`000F07DF`, `000F07E0`):**
  - `decomp/src/network/snv_mgr_leaves.cpp` (`SnvMgrLeaves.h`)
  - `decomp/src/zap/ability_leaves.cpp` (`AbilityLeaves.h`)
  - `decomp/src/zap/ghost_car_leaves.cpp` (`GhostCarLeaves.h`)
  - `decomp/src/zap/player_vehicle_mgr_leaves.cpp` (`PlayerVehicleMgrLeaves.h`)
  - `decomp/src/zap/zap_controller_band_leaves.cpp` (`ZapControllerBandLeaves.h`)
  - `decomp/src/zap/zap_facade_leaves.cpp` (`ZapFacadeLeaves.h`)
  - `decomp/src/zap/zap_math_settings_leaves.cpp` (`ZapMathSettingsLeaves.h`)

## Hardening & Hold Hygiene
- **Zero `LNK2005` duplicates:** Merged `LaggedFibRng::LaggedFibRng()` (`0x00866500`) directly into `decomp/src/common/chunk_rng_str_leaves.cpp` (eliminating duplicate `LaggedFibRng::Seed`), and held `CutsceneTransformTrackBase` (`0x00822420`) to avoid duplicating `CutsceneTrackBase` ctor/dtor already landed in `cutscene_track_core.cpp`.
- **Zero new unproven/failed relocations (`NEW BAD RELOC SITES: 0`):** Cleanly held 17 functions with unproven vtables, unlanded thunks, renamed callee signatures, failed import, or `no-pad` `SIZE` (`0x0040AC20`, `0x0040B870`, `0x00701790`, `0x007379D0`, `0x00744E20`, `0x007A7120`, `0x007A9040`, `0x007AD2E0`, `0x007B8BC0`, `0x007CE5F0`, `0x007DF830`, `0x007EFE30`, `0x00822420`, `0x00835A90`, `0x00835AD0`, `0x0084EFB0`, `0x008671E0`).
- **Zero `layout.align` / `layout.size` / `headers_without_checks` / unreviewed pointer accesses:** Aligned `PhysicsVehicle` to 4 bytes in `Vehicle1Hop.h` (matching `types/include/PhysicsAndInput.h`), aligned `Gear_MemFree` in `CoreMath1Hop.h` with `GearCore.h`, added `DSF_LAYOUT_ASSERT` coverage on all new structs, removed unused `AtrdKdTreeIter` from `WorldCutsceneFx1Hop.h`, and rewrote `Array_CopyConstructRange` (`0x0071DBA0`) using typed byte pointers without raw cast-addition.

## Verification
- `python tools/landing_gate.py --update --jobs 8`: `4,161 / 4,161 EXACT MATCH` (`355,015 / 4,117,174` B = `8.6228%`).
- `python tools/audit_decomp_quality.py --check`: `155/155` marked TUs documented, `193/193` SIZE boundaries verified, `0` unreviewed, `0` hygiene warnings, `0` errors.
- `python tools/verify_relocs.py --jobs 4 --json`: `0` new unproven/failed sites (`call verified +84`, `float verified +55`, `import verified +3`, `simd verified +3`, `string verified +3`).
- `python tools/ci_compile_link_diag.py --offline ... --reloc-audit ... --check`: `393/393` headers, `166/166` TUs, `9` `/W3` warnings, `0` duplicates, `1,372` resolved (`+69`), `2,154` unresolved (`-37`), `Gate findings: 0`.
- `python tools/type_registry.py --json`: `0` `headers_without_checks`, `0` `layout.size`, `0` `layout.align`.
- `python tools/audit_ub_false_positives.py --json`: `0` `CRITICAL`, `0` `HIGH`, `86` `MEDIUM` (`+0`), `0` new `unchecked-layout`.
