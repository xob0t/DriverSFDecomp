# Pass 420 — Cross-TU Alignment Unification (`-29` ABI), `layout`-PV `MEDIUM` UB (`-4`), & `LOW wrapper` Elimination (`-3`)

Extracted the non-stub structural cleanups from Wave 3 audit `000F0788` across 56 headers and 2 `.cpp` files (strictly omitting blanket `DSF_LAYOUT_STATIC_ASSERT` assertions on partial/truncated stub views):

- **ABI `uncertain alignment` (`31 -> 2`, `-29`, `-93.5%`):** upgraded 23 `align=4` pointer-only stub records with their confirmed `+0x00` member from `symbols/fields.jsonl` and 6 `align=8` records (`DynamicLightPoolManager`, `GraphicsManager`, `MinimapManager`, `MoviePlayer`, `ProfileManager`, `PropSystem`) with `__declspec(align(8))` + confirmed `+0x00`, leaving only `FloatInVec` (VC9 `C2719` by-value ABI) and `ResourceManager` (`g_ResourceManager` `global-size`).
- **Remaining `layout`-PV `MEDIUM` UB (`131 -> 127`, `-4`):** eliminated `HinfPropSystem.h:511` (`alias` via direct `sentinel.prev`), `HinfPropSystem.h:66` (`wrapper` -> `common/ServiceSlotRef.h`), and paired `OrbitStringOnlineAccess.h:381` + `MoodLoadingOnlineError.h:353` (`wrapper` x2 -> `common/ServiceSlotRef.h`), keeping `renderer_math_params.cpp:352` held (preserves `research/pointer-verdicts.json` provenance) and all `debt` PV files untouched.
- **`LOW wrapper` UB (`3 -> 0`, `-3`, 100% eliminated):** deleted unused `Mat44IdentityTag` (`CockpitOccupant.h`) and moved `volatile` from `OrphanageService::m_impl` and `ClassFactoryHandle::m_ptr` to their read sites in `sno_snv_managers.cpp` and `vehicle_sim_arbiter.cpp`.

## Verification

- `python tools/landing_gate.py --update --jobs 8`: `3,507/3,507` `EXACT MATCH` (`303,165` B).
- `python tools/audit_abi_signatures.py`: uncertain ABI drops from `411 -> 382` (**-29 `alignment`**, `0` added; `45` confirmed, `0` safe, `1,641` stack checks).
- `python tools/audit_ub_false_positives.py`: **`MEDIUM` UB drops `131 -> 127` (`-4`), `LOW wrapper` drops `3 -> 0` (`-3`), total UB `915 -> 908` (`-7`)**, `0` added (with proven `offsetof(VoiceAudioStream, m_gameObjId) == 0x04` assert in `VehicleShadowEngineSlots.h`).
- `python tools/audit_decomp_quality.py --check`: PASS (`0` errors, `18/18` pointer candidates reviewed, `0` hygiene warnings; `docs/REMATCH.md` digests refreshed for `OrbitStringOnlineAccess.h` and `HinfPropSystem.h` with unchanged `layout` verdicts).
- `python tools/verify_relocs.py`, `ci_compile_link_diag.py` (`Gate findings: 0`), `generate_dashboard.py`, and `tests/run_all.ps1`: PASS with 0 regressions.
