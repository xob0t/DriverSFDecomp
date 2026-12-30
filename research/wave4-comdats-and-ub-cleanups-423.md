# Pass 423 — Shared COMDAT Consolidation (`000F079A`), `MEDIUM` UB (`000F0799`), & `LOW shift/signed-range` UB (`000F0793`)

Combined three Wave 4 non-PV source and sound UB-detector cleanups:

1. **`000F079A` — Shared Global-Namespace COMDAT Consolidation:**
   - Extracted 5 shared non-PV global-namespace headers (`common/ServiceProxy.h`, `common/Vec4fInit.h`, `lua/ModuleNameBuf.h`, `common/FlowStatePtrArg.h`, `network/IsTrivialDtor.h`) consolidating 28 duplicate definitions across 24 non-PV headers (`263 -> 268` headers, all `/W3` clean, `0` CI gate findings).
2. **`000F0799` — `MEDIUM` UB Source & Detector FP Cleanups (`127 -> 92`, `-35`, `-27.6%`):**
   - **Source (`-9 MEDIUM`: `-8 wrapper`, `-1 alias`):** deleted 3 unused types (`GearString::UninitTag`, `NoInitTag`, non-POD `VehicleSimArbiter.h::ServiceSlotRef`), unified `GraphicsManagerCore.h::ResourceSlotNode` to the canonical 12-byte layout (`+ DSF_LAYOUT_ASSERT`), removed 2 artificial 1-byte wrappers (`TrivialServiceSlot`, `PodServiceSlot`), converted `NoInitTag`/`SNOInitTag` to tag enums, and eliminated `traffic_road_selector.cpp:98` (`0x007712B0`) `alias` via aligned `entryStorage` + placement `new`.
   - **Detector (`-26 MEDIUM`: `-25 field-conflict`, `-1 count-index`):** added `_covers_nested_parts()` for flat exact-matching subobjects and `K.DO_STMT` bounds-guard recognition for literal-initialized `do { ... } while (cond);` loops in `tools/audit_ub_false_positives.py` (+ 7 positive/negative test cases in `tests/test_ub_audit.py` registered in `tests/run_offline.py`).
3. **`000F0793` — `LOW shift-range` & `LOW signed-range` Cleanups (`67 -> 37`, `-30`, `-44.8%`):**
   - **Source (`-9 LOW`: `-5 shift-range`, `-4 signed-range`):** cleaned `BitFlags16` helpers in `GameVehicleExt`/`GameVehicleKinematics` and unsigned index/seed arithmetic in `traffic_road_selector.cpp` and `world_streaming.cpp`.
   - **Detector (`-21 LOW`: `-6 shift-range`, `-15 signed-range`):** added sound C++98/C++03 interval analysis (`RangeIntervalTests`, 3 positive/negative test suites in `tests/test_audit_ub_false_positives.py`) covering bounded `for` loops, masked `7 - (bitIdx & 7)` shifts, `step = (...) / 8` `2 * step`, and `uint8_t`-promoted time arithmetic.

## Verification

- `python tools/landing_gate.py --update --jobs 8`: `3,507/3,507` `EXACT MATCH` (`303,165` B).
- `python tools/verify_relocs.py --jobs 4`: `2,771` verified functions (`227,604` B), `338` unproven / `398` failed (`355` / `381` verifier), `736` failed observations (`0` regressions).
- `python tools/ci_compile_link_diag.py` (`ci` + `paired-ci`, `--baseline integration422/paired-ci/report.json`): **`268/268` headers**, `105/105` TUs, `9` `/W3` warnings, `0` duplicates, `984` resolved, `2,574` unresolved, **`Gate findings: 0`**.
- `python tools/audit_ub_false_positives.py`: total UB drops **`908 -> 843` (`-65`, `0` added)** — **`MEDIUM` `127 -> 92` (`-35`)**, **`LOW` `781 -> 751` (`-30`)** (`51/51` + `7/7` UB unit tests OK).
- `python tools/audit_abi_signatures.py`: `45` confirmed, `0` safe, `382` uncertain, `1,717` stack checks (`0` regressions).
- `python tools/audit_decomp_quality.py --check`, `generate_dashboard.py --prev-dashboard` (`regressions.changes == []`), and `tests/run_all.ps1`: PASS with 0 regressions (`0` PV digest changes; 4 steering registry rows refreshed in `docs/REMATCH.md`).
