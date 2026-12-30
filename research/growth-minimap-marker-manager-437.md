# Pass 437 — Workstream A Growth: `MinimapMarkerManager` Pure Leaves (`000F07C0` + `000F07C1` + `000F07D6`)

## Summary
Pass 437 lands the first major Workstream A growth translation unit (`decomp/include/minimap/MinimapMarkerManager.h` + `decomp/src/minimap/minimap_marker_manager.cpp`), combining three strictly disjoint `EXACT MATCH` spikes (`000F07C0` [18 funcs, 1,559 B], `000F07C1` [17 funcs, 1,277 B], and `000F07D6` [44 funcs, 4,263 B]):
- Adds **+79 NEW `EXACT MATCH` functions (+7,099 bytes)** across `0x00813EC0..0x00817F00` (`3,507 -> 3,586`, `303,165 -> 310,264` bytes, **`7.3634% -> 7.5358%`** of native `.text`!).
- Promotes **+79 verified functions (+7,099 verified bytes)** immediately (`2,782 -> 2,861`, `229,438 -> 236,537` bytes; `0` unproven added, `0` failed added).
- Directly resolves **+38 external link names** across landed callers (`resolved: 981 -> 1,019`, crossing 1,000; `unresolved: 2,493 -> 2,455`, `unmatched_native: 2,126 -> 2,088`, `matched_va_mismatch: 27 -> 27`) with zero new game/native unresolved externals (only standard MSVC CRT `__fltused` sentinel on the new floating-point TU) and zero `/W3` warnings.
- Preserves **zero new UB findings** (`283 -> 283`: `0 CRIT, 0 HIGH, 85 MEDIUM, 198 LOW`), **zero new confirmed ABI findings** (`45 -> 45`), **zero unchecked headers** (`headers_without_checks: 0` across 334 headers), and **zero quality/steering errors**.

## Verification Results
- **DB Validation (`tests/validate_db.py`):** PASSED.
- **Exact Matches (`tools/landing_gate.py --update --jobs 8`):** `3,586 / 3,586` tracked `EXACT MATCH` (`310,264` B, `7.5358%`).
- **Relocations (`tools/verify_relocs.py`):** Verified functions `2,782 -> 2,861` (**`+79` / `+7,099` B** -> `236,537` B; `float.verified 448 -> 450 [+2]`; `0` unproven added; `0` failed added; failed observations unchanged at `546`).
- **CI / Paired-CI (`tools/ci_compile_link_diag.py`):** `334/334` headers (`+1`), `106/106` TUs (`+1`), `9` `/W3` warnings (`+0`), `0` duplicates, **`1,019` resolved (`+38`)**, **`2,455` unresolved (`-38`: `unmatched_native` `2,126 -> 2,088`, `matched_va_mismatch` `27`, `synthetic` `56`)**; only expected CRT sentinel `__fltused` reported on the new TU against the 105-TU baseline.
- **Quality (`tools/audit_decomp_quality.py --check`):** `162/162` SIZE boundaries verified (`0x00815050=0x115`, `0x00815660=0x72` refreshed on `dsf-build`), `103/103` marked TUs documented in `docs/REMATCH.md`, `0` hygiene warnings, `0` errors, `0` PV digest changes.
- **UB (`tools/audit_ub_false_positives.py`):** `283` (`0 CRIT, 0 HIGH, 85 MEDIUM, 198 LOW`, `0` added).
- **Type Registry (`tools/type_registry.py`):** `headers_without_checks: 0` (334/334 headers checked), `layout.size: 0`, `layout.align: 0`, `909` errors / `1,916` warnings.
- **ABI (`tools/audit_abi_signatures.py`):** `45` confirmed (`+0`), `0` safe, `416` uncertain (`+44` expected C-ledger `symbol-signature` diffs on newly matched C++ methods, `+1` `symbol-placeholder`, `+1` `MinimapMarkerManager` real-vs-stub alignment), `1,753` stack checks (`+8`), `4,673` `field_joins` (`+34`).
- **Dashboard & Offline Suite:** Zero regressions (`regressions == {'status': 'compared', 'unknown': [], 'changes': []}`), `tests/run_all.ps1` passes. Private evidence in `build/spike/integration437`.
