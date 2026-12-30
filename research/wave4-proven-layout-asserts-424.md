# Pass 424 — Wave 4 PC 1.04-Proven Compile-Time Layout Assertions (`-331` `LOW unchecked-layout`)

Combined all three strictly disjoint Wave 4 PC 1.04-proven layout-assertion audits (`000F0790`, `000F0791`, `000F0792`) across 68 non-PV files (66 headers + 2 `.cpp` files) and added `DSF_LAYOUT_ASSERT` recognition to `tools/audit_ub_false_positives.py`:

- **Batch 1 (`000F0790`, 11 untouched non-PV headers):** `104` proven `sizeof` + `281` proven `offsetof` assertions (`-151` `LOW unchecked-layout`, `32` held).
- **Batch 2 (`000F0791`, 35 untouched non-PV headers):** `62` proven `sizeof` + `306` proven `offsetof` assertions (`-119` `LOW unchecked-layout`, `9` held including 4 PC 1.04 `operator new` truncation discoveries: `SoundAmbienceOverrideService` `0x240` vs `0x248`, `VehicleCollisionConfigMgr` `0x8310` vs `0x8314`, `OneShotSoundManager` `0x1FC` vs `0x208`, `ReplayEventEnvelope` `0x14` vs `0x10`).
- **Batch 3 (`000F0792`, 20 partial non-419 headers + 2 non-PV `.cpp` files):** `60` proven `sizeof` + `77` proven `offsetof` assertions (`-60` `LOW unchecked-layout`, `62` held including `PropSystem`, `ZapCamera`, `WireParticleSystem`, `VehicleTrajectory*Buffer`).
- **`DSF_LAYOUT_ASSERT` recognition (`000F0792` tool):** added `DSF_LAYOUT_ASSERT` to `checked_layouts()` in `tools/audit_ub_false_positives.py` (+ `test_dsf_layout_assert_recognizes_sizeof_and_offsetof_only` in `tests/test_audit_ub_false_positives.py`, `52/52` OK), clearing the remaining `-1` to `-7` net findings (with zero overlap regressions).
- Strictly asserted ONLY `sizeof`/`offsetof` proven by `types/include/`, `symbols/fields.jsonl`, or PC 1.04 `Driver.exe` allocations/disassembly — zero fabricated or truncated stub `sizeof` assertions, zero PV file edits.

## Verification

- `python tools/landing_gate.py --update --jobs 8`: `3,507/3,507` `EXACT MATCH` (`303,165` B).
- `python tools/verify_relocs.py --jobs 4`: `2,771` verified functions (`227,604` B), `338` unproven / `398` failed (`355` / `381` verifier), `736` failed observations (`0` regressions).
- `python tools/ci_compile_link_diag.py` (`ci` + `paired-ci`, `--baseline integration423/paired-ci/report.json`): `268/268` headers `/W3` clean, `105/105` TUs, `9` `/W3` warnings, `0` duplicates, `984` resolved, `2,574` unresolved, **`Gate findings: 0`**.
- `python tools/audit_ub_false_positives.py`: **`LOW unchecked-layout` drops `626 -> 295` (`-331`, `-52.9%`)**, total UB drops **`843 -> 512` (`-331`, `0` added; `0 CRIT`, `0 HIGH`, `92 MEDIUM`, `420 LOW`)** (`52/52` + `7/7` UB unit tests OK).
- `python tools/audit_abi_signatures.py`: `45` confirmed, `0` safe, `382` uncertain, `1,717` stack checks (`0` regressions).
- `python tools/audit_decomp_quality.py --check`, `generate_dashboard.py --prev-dashboard` (`regressions.changes == []`), and `tests/run_all.ps1`: PASS with 0 regressions (`0` PV digest changes; 3 steering registry rows refreshed).
