# Pass 433 — Wave 6 Batch 3 Non-PV Shared COMDAT & Duplicate Header Consolidation (`000F07B4`)

## Summary
Pass 433 lands Wave 6 Batch 3 consolidation (`build/spike/000F07B4`) rebased cleanly onto Pass 432 across 101 non-PV files (`38` new standalone `/W3`-clean global-namespace shared headers + `63` modified headers/sources, zero `docs/REMATCH.md` Pointer review edits, zero steering-marker changes):
- Consolidates **61** identical-layout types (**`-84`** duplicate definitions in `type_registry.py`: `3,388 -> 3,304`) into 38 new shared headers, preserving global-namespace VC9 COMDAT mangling (`struct`/`class` tags intact).
- Every one of the 38 new shared headers includes PC 1.04-proven `DSF_LAYOUT_ASSERT` checks (`headers_without_checks` holds at `1` [`ZapVehiclePool.h`]), driving `assert.missing` down by **98** (`909 -> 811`) and total `type_registry.py` diagnostics down by **105** (`errors 990 -> 986 [-4]`, `warnings 2,447 -> 2,346 [-101]`).
- During central rebase onto Pass 432, all 31 overlap blocks resolved cleanly to the new shared headers (preserving Pass 432's `ICameraRenderListener::OnCameraEvent()` alignment in `CameraRegistry.h` and `SceneRenderView.h`).

## Verification Results
- **Exact Matches (`tools/landing_gate.py --update --jobs 8`):** `3,507 / 3,507` tracked `EXACT MATCH` (`303,165` B).
- **Relocations (`tools/verify_relocs.py`):** Exact match with Pass 432 (`2,780` verified functions / `229,178` B, `330` dashboard unproven / `348` verifier unproven, `397` dashboard failed / `379` verifier failed, `555` failed relocation observations, `0` regressions).
- **CI (`tools/ci_compile_link_diag.py`):** `325/325` headers (`+38` shared), `105/105` TUs, `9` `/W3` warnings, `0` duplicates, `981` resolved, `2,564` unresolved external names, `Gate findings: 0`.
- **Type Registry (`tools/type_registry.py`):** `definitions` `3,388 -> 3,304` (**`-84`**), `errors` `990 -> 986` (`-4`), `warnings` `2,447 -> 2,346` (**`-101`**; `assert.missing 909 -> 811 [-98]`, `layout.prefix 123 -> 122 [-1]`), `headers_without_checks` `1 -> 1`.
- **ABI / UB / Quality:** ABI `45` confirmed, `0` safe, `375` uncertain, `1,745` stack checks (`0` added, `0` removed); UB `287` (`0` net change; 3 `LOW shift-range` lines moved verbatim with `BitFlags16` from `GameVehicleExt.h` into `BitFlags16.h`); Quality `0` errors / `0` PV digest changes / `2,043` physical markers unchanged.
- **Dashboard & Offline Suite:** Zero regressions (`regressions == {'status': 'compared', 'unknown': [], 'changes': []}`), `tests/run_all.ps1` passes. Private evidence in `build/spike/integration433`.
