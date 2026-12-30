# Pass 432 — Wave 6 Canonical Type-Registry ODR Fixes (`000F07B1`)

## Summary
Pass 432 lands Wave 6 ODR audit `build/spike/000F07B1` across 87 non-PV files (`82` modified headers/sources + `5` new standalone `/W3`-clean shared headers, zero `docs/REMATCH.md` Pointer review files touched, zero steering-marker changes), resolving **112** cross-TU ODR diagnostics (`odr.typedef`: `2 -> 0`, `odr.incomplete`: `1 -> 0`, `odr.interface`: `117 -> 40 [-77]`, `odr.layout`: `214 -> 182 [-32]`) and dropping `type_registry.py` errors below 1,000 (`1,106 -> 990`, **`-116`**).

During central integration, the 3 `ZapCallbackMgr` method-declaration hunks (`PlayerZapController.h`, `ZapCoreExtended.h`, `ZapState.h`) were held back because `ZapCoreExtended.h` typedefs `GameVehicleHandle` as `WeakHandle<GameVehicle>`, which would have added 2 `uncertain` `parameter-type` ABI findings; holding them yielded a strictly monotonic **`-7` `uncertain` ABI findings (`382 -> 375`, `0` added)** while keeping `ZapCallbackMgr` compatible with Batch 3 consolidation (`000F07B4`).

## Verification Results
- **Exact Matches (`tools/landing_gate.py --update --jobs 8`):** `3,507 / 3,507` tracked `EXACT MATCH` (`303,165` B).
- **Relocations (`tools/verify_relocs.py`):** Exact match with Pass 431 (`2,780` verified functions / `229,178` B, `330` dashboard unproven / `348` verifier unproven, `397` dashboard failed / `379` verifier failed, `555` failed relocation observations, `0` regressions).
- **CI (`tools/ci_compile_link_diag.py`):** `287/287` headers (`+5` shared), `105/105` TUs, `9` `/W3` warnings, `0` duplicates, `981` resolved, `2,564` unresolved external names, `Gate findings: 0`.
- **Type Registry (`tools/type_registry.py`):** `errors` **`1,106 -> 990` (`-116`)**, `warnings` `2,453 -> 2,447` (`-6`), `headers_without_checks` `1 -> 1` (`ZapVehiclePool.h`), total ODR **`334 -> 222` (`-112`)** (`odr.typedef 2 -> 0`, `odr.incomplete 1 -> 0`, `odr.interface 117 -> 40`, `odr.layout 214 -> 182`).
- **ABI (`tools/audit_abi_signatures.py`):** `45` confirmed, `0` safe, **`382 -> 375` uncertain (`-7`, `0` added)**, `1,745` stack checks.
- **UB / Quality:** UB `287` (`0` added, `0` removed); Quality `0` errors / `0` PV digest changes.
- **Dashboard & Offline Suite:** Zero regressions (`regressions == {'status': 'compared', 'unknown': [], 'changes': []}`), `tests/run_all.ps1` passes. Private evidence in `build/spike/integration432`.
