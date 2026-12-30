# Pass 434 — Wave 7 Zero Unchecked Headers (`1 -> 0`), `odr.interface` Fixes, & Canonical Field Ledger Sync (`000F07C7`, `000F07C9`)

## Summary
Pass 434 combines two strictly disjoint Wave 7 hardening audits (`build/spike/000F07C7` and `build/spike/000F07C9`):
- **`000F07C7` (`tools/type_registry.py`, `tests/test_type_registry.py`, 16 non-PV `decomp/include/` headers):**
  - Fixed `CLASS_TEMPLATE_PARTIAL_SPECIALIZATION` layout-check attribution in `tools/type_registry.py` (with positive & negative unit test controls in `tests/test_type_registry.py`, `41/41` passing), eliminating the final `headers_without_checks` entry (`decomp/include/zap/ZapVehiclePool.h`: **`1 -> 0`**, **100% of all 325 `decomp/include/` headers now layout-checked**).
  - Resolved **8** zero-reloc-regression `odr.interface` diagnostics across 16 non-PV headers (`ObjectHandle`, `RenderListLinkBase`, `WeakHandle`, `FixedPoolListTU20`, `PauseMenuFlowManager`, `MenuScreenListProvider`, `IZapEvent`, `ZapEvent_OnLeaveLevel`), holding back 4 virtual-method headers (`CutsceneTrackCore.h`, `CutsceneTrackTypes.h`, `NetworkEventSNO.h`, `DynamicAtrdSpatialGrid.h`) that would have added `vtable_slot` regressions.
- **`000F07C9` (`symbols/fields.jsonl` + 8 `types/include/` portable C11 headers):**
  - Applied **42** canonical existing-row updates and **14** `EXACT MATCH` + PC 1.04 Capstone-proven new `confirmed-static` rows to `symbols/fields.jsonl` (`9,709 -> 9,723`), synchronized atomically with 8 portable C11 headers in `types/include/` (`dsf_types.h`, `FelonyAndSim.h`, `CameraAndScheduler.h`, `PhysicsAndInput.h`, `GameVehicle.h`, `ReplayAndProfile.h`, `UiAudioNetwork.h`, `ZapController.h`).

## Verification Results
- **DB Validation (`tests/validate_db.py`):** PASSED (`symbols/fields.jsonl`: `9,723`).
- **Exact Matches (`tools/landing_gate.py --update --jobs 8`):** `3,507 / 3,507` tracked `EXACT MATCH` (`303,165` B).
- **Relocations (`tools/verify_relocs.py`):** Exact match with Pass 433 (`2,780` verified functions / `229,178` B, `330` dashboard unproven / `348` verifier unproven, `397` dashboard failed / `379` verifier failed, `555` failed observations, `0` regressions).
- **CI (`tools/ci_compile_link_diag.py`):** `325/325` headers, `105/105` TUs, `9` `/W3` warnings, `0` duplicates, `981` resolved, `2,564` unresolved external names, `Gate findings: 0`.
- **Type Registry (`tools/type_registry.py`):** `headers_without_checks` **`1 -> 0` (`[]`)**, `errors` **`986 -> 931` (`-55`)**, `warnings` **`2,346 -> 1,935` (`-411`, `-466` total)** (`odr.interface 40 -> 32`, `assert.missing 811 -> 807`, `field.size 204 -> 189`, `field.type 524 -> 492`, `field.name 341 -> 230`, `field.unmapped 929 -> 633`).
- **ABI (`tools/audit_abi_signatures.py`):** `45` confirmed, `0` safe, **`375 -> 371` uncertain (`-4`, `0` added)**, `field_joins` **`4,440 -> 4,692` (`+252`)**, `1,745` stack checks.
- **UB (`tools/audit_ub_false_positives.py`):** **`287 -> 283` (`-4` `MEDIUM field-conflict`: `89 -> 85`, `0` added)** (`0` CRIT, `0` HIGH, `85` MEDIUM, `198` LOW).
- **Quality, Dashboard & Offline Suite:** `0` errors / `0` PV digest changes, `regressions == {'status': 'compared', 'unknown': [], 'changes': []}`, `tests/run_all.ps1` passes. Private evidence in `build/spike/integration434`.
