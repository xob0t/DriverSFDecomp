# Pass 428 — Wave 5 Remaining PC 1.04-Proven Compile-Time Layout Assertions (`-185` `LOW unchecked-layout`)

Combined both disjoint Wave 5 PC 1.04-proven layout-assertion audits (`000F07A2` and `000F07A3`) across 45 non-PV files (`43` headers + `2` `.cpp` files; `63` exact `sizeof` + `489` `offsetof` assertions), applying `offsetof`-only verification to standard-layout partial/prefix views while strictly holding truncated non-standard-layout classes and all PV files:

- **Batch 1 (`000F07A2`, 19/20 non-PV headers):** `38` proven `sizeof` + `366` proven `offsetof` assertions (`-129` `LOW unchecked-layout`, `23` held; caught PC 1.04 truncations on `GarageManager`, `CVehicleSpecification`, `MenuScreen`, `ParticleSystemBase*`, `RenderDrawJobBuffer`, `VehicleInfoRecord`, `TrafficSpawnCandidateList`).
- **Batch 2 (`000F07A3`, 26/44 non-PV files):** `25` proven `sizeof` + `123` proven `offsetof` assertions (`-56` `LOW unchecked-layout`, `38` held; caught PC 1.04 truncations on `AudioManager`, `CutsceneEventChannel`, `TitleScreenFlowState`, `FontChunkResource`, `ReplayTrafficSpoolerTracker`).

## Verification

- `python tools/landing_gate.py --update --jobs 8`: `3,507/3,507` `EXACT MATCH` (`303,165` B).
- `python tools/verify_relocs.py --jobs 4`: `2,773` verified functions (`227,854` B), `337` unproven / `397` failed (`355` / `379` verifier), `606` failed observations (`0` regressions).
- `python tools/ci_compile_link_diag.py` (`ci` + `paired-ci`, `--baseline integration427/paired-ci/report.json`): `282/282` headers `/W3` clean, `105/105` TUs, `9` `/W3` warnings, `0` duplicates, `985` resolved, `2,569` unresolved, **`Gate findings: 0`**.
- `python tools/audit_ub_false_positives.py`: **`LOW unchecked-layout` drops `295 -> 110` (`-185`, `-62.7%`, leaving only 61 non-PV truncated-NSL holds + 49 PV holds)**; total UB drops **`509 -> 324`** (`0 CRIT`, `0 HIGH`, `89 MEDIUM`, `235 LOW`, `0` added).
- `python tools/audit_abi_signatures.py`: `45` confirmed, `0` safe, `382` uncertain, `1,743` stack checks (`0` regressions).
- `python tools/audit_decomp_quality.py --check` (`0` errors, `0` steering/PV changes), `generate_dashboard.py --prev-dashboard` (`regressions.changes == []`), and `tests/run_all.ps1`: PASS.
