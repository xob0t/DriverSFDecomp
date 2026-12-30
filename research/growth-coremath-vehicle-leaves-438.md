# Pass 438 — Workstream A Growth: Core Math & VehicleCore Pure Leaves (`000F07C4` + `000F07C5` + `000F07D8` + `000F07D9`)

## Summary
Pass 438 lands 10 clean, strictly verified Workstream A growth translation units and headers across Core Math and `VehicleCore` (`decomp/src/common/core_math_leaves.cpp` [8 funcs, 1,416 B], `decomp/src/vehicle/game_vehicle_leaves.cpp` [10 funcs, 219 B], `vehicle_actors_leaves.cpp` [20 funcs, 555 B], `traffic_spooler_leaves.cpp` [4 funcs, 507 B], `vehicle_manager_leaves.cpp` [9 funcs, 566 B], `vehicle_containers_leaves.cpp` [11 funcs, 1,356 B], `vehicle_spatial_grid_leaves.cpp` [11 funcs, 1,143 B], `game_vehicle_leaves_p2.cpp` [23 funcs, 1,678 B], `vehicle_swap_leaves.cpp` [4 funcs, 454 B], and `dynamic_vehicle_actor_leaves_p2.cpp` [11 funcs, 1,692 B]), while extending `types/include/GameVehicle.h` (`dsf_DynamicVehicleActor` `0x2C0 -> 0x2C8`) with the binary-proven `+0x2C0 collision_blame_attacker` (`0x008DB100`) and `+0x2C4..+0x2C5` flags (`0x008DC840`):
- Adds **+111 NEW `EXACT MATCH` functions (+9,595 bytes)** (`3,586 -> 3,697`, `310,264 -> 319,859` bytes, **`7.5358% -> 7.7689%`** of native `.text`!).
- Promotes **+111 verified functions (+9,595 verified bytes)** immediately (`2,861 -> 2,972`, `236,537 -> 246,132` bytes; `0` unproven sites added, `0` failed sites added; failed observations unchanged at `546`).
- Resolves **+56 external link names** (`resolved: 1,019 -> 1,075`) and burns down **-53 unresolved external names** (`2,455 -> 2,402`: `unmatched_native 2,088 -> 2,035`, `matched_va_mismatch 27 -> 27`, `synthetic 56 -> 56`) with `0` new `/W3` warnings, `0` duplicates, and `Gate findings: 0` on paired-CI.
- Keeps **`headers_without_checks: 0`** (344/344 headers checked), **`layout.size: 0`**, **`layout.align: 0`**, **`0` new `CRITICAL`/`HIGH` UB**, **`0` new confirmed ABI findings (`45 -> 45`)**, **`167/167` SIZE boundaries verified**, and **`0` quality/steering errors**.

## Held Items (Kept in Scratch Spikes for Follow-Up)
- `0x005A79F0` (`TrafficSpooler::RequestTrafficVehicles`, 81 B): held until callee `TrafficSpooler::ClearPending` (`0x005A7490`) is matched so zero new unresolved externals enter CI.
- `0x0049CA20` (`Vec4fCtor::ApproxEquals`, 421 B): held for a cast-free union rematch so zero `HIGH`/`MEDIUM` alias UB is added.
- 7 unproven-reloc helper-calling functions (`0x008C6620`, `0x008CA140`, `0x008CA6C0`, `0x008CA7D0`, `0x008CAEC0`, `0x008CAF30`, `0x008CCC20`): held until their target pool/vtable helpers (`0x00599620`, `0x0073B4A0`, `0x008CCAA0`, `0x008CC0E0`, `0x008CAF10..`) are registered/matched so zero unproven relocations enter the dashboard.

## Verification Results
- **DB Validation (`tests/validate_db.py`):** PASSED.
- **Exact Matches (`tools/landing_gate.py --update --jobs 8`):** `3,697 / 3,697` tracked `EXACT MATCH` (`319,859` B, `7.7689%`).
- **Relocations (`tools/verify_relocs.py`):** Verified functions `2,861 -> 2,972` (**`+111` / `+9,595` B** -> `246,132` B; `0` unproven added; `0` failed added; failed observations `546`).
- **CI / Paired-CI (`tools/ci_compile_link_diag.py`):** `344/344` headers (`+10`), `116/116` TUs (`+10`), `9` `/W3` warnings (`+0`), `0` duplicates, **`1,075` resolved (`+56`)**, **`2,402` unresolved (`-53`: `unmatched_native 2,088 -> 2,035`, `matched_va_mismatch 27`, `synthetic 56`)**, `Gate findings: 0`.
- **Quality (`tools/audit_decomp_quality.py --check`):** `167/167` SIZE boundaries verified (`0x007F30F0=0x10C`, `0x008CA290=0x45`, `0x008CA880=0x49`, `0x008CA8D0=0x49`, `0x008CA920=0x49`), `112/112` marked TUs documented in `docs/REMATCH.md`, `0` hygiene warnings, `0` errors, `0` PV digest changes.
- **Type Registry (`tools/type_registry.py`):** `headers_without_checks: 0` (344/344 checked), `layout.size: 0`, `layout.align: 0`, `983` errors / `2,033` warnings.
- **UB / ABI:** `0` CRIT, `0` HIGH, `0` new `confirmed` ABI (`45 -> 45`).
- **Dashboard & Offline Suite:** Zero regressions (`regressions == {'status': 'compared', 'unknown': [], 'changes': []}`), `tests/run_all.ps1` passes. Private evidence in `build/spike/integration438`.
