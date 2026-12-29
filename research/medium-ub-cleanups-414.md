# Pass 414 — Wave 2 `MEDIUM` UB Cleanups (`000F0779`)

Audit `000F0779` examined all remaining `MEDIUM` UB findings and verified 53 clean zero-regression fixes across 36 headers (including new `decomp/include/common/ServiceSlotRef.h`) and 8 `.cpp` files with zero pointer-review digest invalidations and zero new findings of any severity:

- **`wrapper` (-27):** extracted shared global-namespace `decomp/include/common/ServiceSlotRef.h` (preserving exact VC9 COMDAT return-type mangling for zero CI baseline findings) to consolidate 27 non-PV `ServiceSlotRef` duplicates, and deleted dead unused `MaterialPassSlotHolder` in `GraphicsResourceMgr.h`.
- **`assume` (-11):** removed 11 redundant `__assume`/`DSF_ASSERT` annotations (`CityLockAutoPilot.h` x2, `ZapCoreExtended.h` x8, `garage_frontend.cpp` x1); the remaining 11 were individually verified on `dsf-build` as required by VC9.
- **`null-contract` (-8):** replaced `(&other != 0)` in `minimap_mspace.cpp` and `traffic_lane_movie.cpp` with MI `PoolNodes` + `dsf::PoolListLink`, and replaced 6 `&overlay->m_errorMsgMgr != 0` checks (`online_session_base.cpp`, `orbit_string_online_access.cpp`, `film_director_ui.cpp` x4) with inline `GetErrorMessageManager()`.
- **`cast-view` (-4, 100% eliminated) & `alias` (-2):** specialized `PoolListNode`/`PoolListSentinelBase` for `KeyedMapPair` with a typed `KeyedMapLink` sentinel in `player_analysis_felony.cpp` (eliminating all 4 `cast-view` and 2 `alias` findings).
- **`field-conflict` (-1):** moved synthetic `m_pad_134` out of `ReplayClientKeyMap` into `ReplayStream::m_pad_8550` matching `types/include/ReplayAndProfile.h:164`.
- **Explicit integration hold:** `ui_font_dialog.cpp` (`VaListHelper` 2x `alias` on unannotated LTCG stubs) was held out because replacing `ConsumeThis()` shifted the unresolved `VaListHelper_ConsumeArgs` call offset inside `UiText_VFormatWide_Impl` / `UiText_VFormatAsciiToWide_Impl`, failing the CI `--baseline` per-COMDAT offset gate.

## Verification

- `python tools/landing_gate.py --update --jobs 8`: `3,507/3,507` `EXACT MATCH` (`303,165` B).
- `python tools/audit_decomp_quality.py --check`: PASS (`0` errors, `18/18` pointer candidates reviewed, `0` pointer-review digest changes, `0` hygiene warnings).
- `python tools/audit_ub_false_positives.py`: **`MEDIUM` UB drops from `184 -> 131` (`-53`, total `1,136 -> 1,083`)**, `0` CRITICAL, `0` HIGH, `952` LOW, `0` added.
- `python tools/verify_relocs.py`, `ci_compile_link_diag.py` (`ci` + `paired-ci`: `263/263` headers, `Gate findings: 0`), `audit_abi_signatures.py` (`0` added/removed), `generate_dashboard.py`, and `tests/run_all.ps1`: PASS with 0 regressions.
