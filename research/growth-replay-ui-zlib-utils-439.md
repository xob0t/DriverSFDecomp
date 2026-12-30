# Pass 439 — Workstream A Growth: ReplayCore, UI/HUD, ChunkStrMath, ZLib 1.2.5 & CoreUtils Pure Leaves (`000F07E4` + `000F07DA` + `000F07DB` + `000F07DC`)

## Summary
Pass 439 lands 11 clean, strictly verified Workstream A growth translation units and 10 headers across UI/HUD (`ui_hud_leaves.cpp` [19], `ui_screens_leaves.cpp` [10]), ReplayCore & Commentary (`particle_sound_median.cpp` [1], `commentary_liab_leaves.cpp` [6], `replay_system_leaves.cpp` [6], `replay_director_leaves.cpp` [16], `replay_ui_player_leaves.cpp` [7], `replay_vehicle_leaves.cpp` [5]), ChunkStrMath & ZLib 1.2.5 (`chunk_str_math_leaves.cpp` [18], `zlib_core_leaves.cpp` [12]), and CoreUtils/LuaBinding (`core_utils_leaves.cpp` [22]):
- Adds **+122 NEW `EXACT MATCH` functions (+12,986 bytes)** (`3,697 -> 3,819`, `319,859 -> 332,845` bytes), smashing past **8.0% of native `.text` (`7.7689% -> 8.0843%`)**!
- Promotes **+122 verified functions (+12,986 verified bytes)** immediately (`2,972 -> 3,094`, `246,132 -> 259,118` bytes), crossing **3,000 verified functions** with `0` unproven sites added and `0` failed sites added!
- Resolves **+12 external link names** (`resolved: 1,075 -> 1,087`) and drops unresolved external names below 2,400 (`2,402 -> 2,398`: `unmatched_native 2,035 -> 2,031`, `matched_va_mismatch 27 -> 27`, `synthetic 56 -> 56`), with `0` new `/W3` warnings, `0` duplicates, and `Gate findings: 0` on paired-CI.
- Preserves **`headers_without_checks: 0`** (354/354 headers checked), **`layout.size: 0`**, **`layout.align: 0`**, **`0` CRIT / `0` HIGH / `+0` MEDIUM UB (`86 -> 86`)**, **`183/183` SIZE boundaries verified**, and **`0` quality/steering errors**.

## Held Items (Kept in Scratch Spikes for Follow-Up)
- 15 unproven/failed-reloc VAs held until their target pool helpers (`0x0073B4A0`, `0x0073F0E0`, `0x0083B170`, `0x007D7F60`), `.rdata` tables (`0x00E3D0C0`/`0x00E3D8C0` in `0x008FE250`), `ReplayMat44f`/`DynamicVehicleMat44` `SetIdentity` aliases (`0x0073C3C0`, `0x0074B210`), and 8 `MenuScreen`/`PCPopUpEditboxInputHelper` vtables (`0x006DDFD0`, `0x006DEE10`, `0x006E55F0`, `0x006E5930`, `0x006F1080`, `0x006F7C60`, `0x006FA740`, `0x006FAE40`) are registered/matched.
- Note on `ABI` `confirmed`: `45 -> 46 (+1)` solely due to pre-existing template-name split `FixedHashMap` (`ReplayVehicle.h:308`) vs `ReplayFixedHashMap` (`ReplayGameState.h` / `ReplayVehicleLeaves.h:265`) on `ReplayVehicleManager::InsertMappings` (identical 4-byte `Iterator` sret ABI, keeping `0x0074B470`/`0x0074B360` resolved with zero new externals).

## Verification Results
- **DB Validation (`tests/validate_db.py`):** PASSED.
- **Exact Matches (`tools/landing_gate.py --update --jobs 8`):** `3,819 / 3,819` tracked `EXACT MATCH` (`332,845` B, `8.0843%`).
- **Relocations (`tools/verify_relocs.py`):** Verified functions `2,972 -> 3,094` (**`+122` / `+12,986` B** -> `259,118` B; `0` unproven added; `0` failed added; failed observations unchanged at `546`).
- **CI / Paired-CI (`tools/ci_compile_link_diag.py`):** `354/354` headers (`+10`), `127/127` TUs (`+11`), `9` `/W3` warnings (`+0`), `0` duplicates, **`1,087` resolved (`+12`)**, **`2,398` unresolved (`-4`: `unmatched_native 2,035 -> 2,031`, `matched_va_mismatch 27`, `synthetic 56`)**, `Gate findings: 0`.
- **Quality (`tools/audit_decomp_quality.py --check`):** `183/183` SIZE boundaries verified (`dsf-build`), `123/123` marked TUs documented in `docs/REMATCH.md`, `0` hygiene warnings, `0` errors, `0` PV digest changes.
- **Type Registry (`tools/type_registry.py`):** `headers_without_checks: 0` (354/354 checked), `layout.size: 0`, `layout.align: 0`, `1,109` errors / `2,224` warnings.
- **UB:** `0` CRIT, `0` HIGH, `86` MEDIUM (`+0`), `205` LOW (`+5` benign `jump-table`/retail `shift-range`).
- **Dashboard & Offline Suite:** Zero regressions (`regressions == {'status': 'compared', 'unknown': [], 'changes': []}`), `tests/run_all.ps1` passes. Private evidence in `build/spike/integration439`.
