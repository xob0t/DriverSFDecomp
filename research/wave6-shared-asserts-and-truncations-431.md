# Pass 431 — Wave 6 Shared-Header Layout Assertions & Exact PC 1.04 Truncation Fixes (`000F07B2`)

## Summary
Pass 431 lands Wave 6 audit `build/spike/000F07B2` across 70 non-PV files (`39` Part 1 shared headers previously lacking layout checks + `29` Part 2 `decomp/include/` headers + `2` Part 2 `types/include/` portable headers):
- **Part 1 (`39` shared headers):** Added PC 1.04-proven `DSF_LAYOUT_ASSERT` checks (`sizeof` for complete types/handles, `offsetof`-only at `+0x00` for pointer-only service views, never fabricated `sizeof == 4`), reducing `type_registry.py`'s `headers_without_checks` from `38` to `1` (`ZapVehiclePool.h` also receives proven `FixedPoolList<GameVehicle *, 15/16>` size checks; its remaining entry reflects partial-specialization name lookup in `type_registry.py:331`).
- **Part 2 (`40` exact PC 1.04 truncation fixes):** Extended 37 `LOW unchecked-layout` structs + 3 additional truncated structs to their exact PC 1.04 `Driver.exe` `operator new` / `types/include/` sizes with `DSF_LAYOUT_ASSERT(sizeof(...))` checks, plus synchronized tail padding on `dsf_AudioManager` (`0x954C -> 0x9550`, `types/include/UiAudioNetwork.h`) and `dsf_TimeMgr` (`0x198 -> 0x1A0`, `types/include/CameraAndScheduler.h`) to keep zero `layout.size` regressions. Zero Pointer review (`docs/REMATCH.md`) files were modified.

## Verification Results
- **Exact Matches (`tools/landing_gate.py --update --jobs 8`):** `3,507 / 3,507` tracked `EXACT MATCH` (`303,165` B).
- **Relocations (`tools/verify_relocs.py`):** Exact match with Pass 430 (`2,780` verified functions / `229,178` B, `330` dashboard unproven / `348` verifier unproven, `397` dashboard failed / `379` verifier failed, `555` failed relocation observations, `0` regressions).
- **CI (`tools/ci_compile_link_diag.py`):** `282/282` headers, `105/105` TUs, `9` `/W3` warnings, `0` duplicates, `981` resolved, `2,564` unresolved external names, `Gate findings: 0`.
- **UB (`tools/audit_ub_false_positives.py`):** `324 -> 287` (**`-37`**; `0` CRIT, `0` HIGH, `89` MEDIUM, `198` LOW; `LOW unchecked-layout` **`110 -> 73` [`-37`]**, `0` added).
- **Type Registry (`tools/type_registry.py`):** `headers_without_checks` **`38 -> 1` (`-37`)**, `errors` `1,107 -> 1,106` (`-1`), `warnings` `2,535 -> 2,453` (`-82`; `-83` total).
- **ABI / Quality:** ABI `45` confirmed, `0` safe, `382` uncertain, `1,745` stack checks, `field_joins` `4,438 -> 4,440` (`+2`, `0` added); Quality `0` errors / `0` PV digest changes.
- **Dashboard & Offline Suite:** Zero regressions (`regressions == {'status': 'compared', 'unknown': [], 'changes': []}`), C11 `test_headers`/`test_reconstructions` and `tests/run_all.ps1` pass. Private evidence in `build/spike/integration431`.
