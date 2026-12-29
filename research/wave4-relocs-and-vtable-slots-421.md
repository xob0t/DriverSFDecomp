# Pass 421 — Wave 4 Relocation Fixes (`000F079B-A1`) & Landed Synthetic Vtable Slot Bindings (`000F0797`)

Combined two strictly disjoint Wave 4 audits verified against PC 1.04 `Driver.exe`:

1. **`000F079B-A1` — `AsyncTaskGroup::Release` & MSVC9 Multiple-Inheritance Base Split (`0x00DE2390` / `0x00591AF0`):**
   - Disambiguated `0x00BC7D20` (`AsyncTaskSystem4Group_Release`, 4-group AI pool `+0x120`) from `0x00BC8850` (`AsyncTaskGroup_Destroy` += alias `AsyncTaskGroup_Release`, 32-group engine pool `+0x778`), resolving 3 failed `.text` `call` observations.
   - Separated the pure polymorphic base (`0x00DE2390` / scalar deleting dtor `0x00591AF0`) from the non-polymorphic intrusive list link base across `ParticleExplosions.h` (`IntrusiveTaskBase` / `CollisionDebrisManager` / `LitterManager`, `particle_explosions.cpp`), `VehicleShadowEngineSlots.h` (`RenderListNodeVBase`), and `CockpitOccupant.h` (`ShiftRenderableVBase`, leaving PV-protected `cockpit_occupant.cpp` untouched), promoting `0x00DE2390` (`g_IntrusiveRenderNode_BaseVtable`) to `confirmed-static`, adding `0x00591AF0` (`IntrusiveRenderNode_Base_ScalarDeletingDtor`), and adding `CollisionDebrisManager` alias on `0x00DE245C`.
2. **`000F0797` — Landed Non-ICF Synthetic Vtable Slot Bindings (`MenuControllerOps.h`, `MmDkMenuController.h`):**
   - Moved already-landed `MenuController::IsPageAnimationStopped` (`0x006CB6E0`) into its PC 1.04 vtable slot `+0x38` in `MenuControllerOps.h` (`-1` synthetic name).
   - Marked abstract `MmDkIResourceFactory` as `__declspec(novtable)` with `= 0` pure virtual slots matching the 13 already-landed `MmDkResourceFactory::CreateCRes*` methods (`0x006C93D0`..`0x006C9590`) marked `virtual` in `MmDkMenuController.h` (`-13` synthetic names, `-49` CI sites, `+13` verified `vtable_slot`s, `0` new function bodies, `0` synthetic aliases).

## Verification

- `python tools/landing_gate.py --update --jobs 8`: `3,507/3,507` `EXACT MATCH` (`303,165` B), refreshing the 14 `QAE -> UAE` symbols in `progress/matches.json`.
- `python tools/verify_relocs.py --jobs 4`: verified functions rise **`2,765 -> 2,770` (`+5` functions, `+439` B)**, failed observations drop **`739 -> 736` (`-3` `.text` calls)**, unproven fields drop **`1,828 -> 1,805` (`-23`)**, and verified fields rise **`11,328 -> 11,354` (`+26`)**.
- `python tools/ci_compile_link_diag.py` (`ci` + `paired-ci`, `--baseline integration420/paired-ci/report.json`): **`Gate findings: 0`**, `263/263` headers, `105/105` TUs, `9` `/W3` warnings, `0` duplicates; resolved external names rise **`982 -> 984` (`+2`)** and unresolved external names drop **`2,588 -> 2,574` (`-14` `synthetic`: `133 -> 119`, `-50` unresolved sites)**.
- `tests/validate_db.py`, `audit_decomp_quality.py --check`, `audit_abi_signatures.py` (`45` confirmed, `382` uncertain, `1,641` stack checks), `audit_ub_false_positives.py` (`908` unchanged), `generate_dashboard.py --prev-dashboard` (`regressions.changes == []`), and `tests/run_all.ps1`: PASS with 0 regressions.
