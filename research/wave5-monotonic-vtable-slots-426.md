# Pass 426 — Wave 5 Strictly Monotonic Non-ICF Vtable Slot Fixes (`000F07A0`, `-100` Failed Observations)

Rebased and landed the strictly monotonic 7-family subset from Wave 4/5 failed-`vtable_slot` audits (`000F0796` / `000F07A0`: `W4-1` Lua Race/Atlas, `W4-2_full` UI Controllers/Screens/Factory, `W4-3` Cutscene Tracks/Channels/Scene, `W4-4` FlowStates & `ICameraEffectListener`, `W4-5` `IZapTransitionTask` Level-5, `W4-6` `Orphanage`/`OnlineOrphanage`, and monotonic `W4-7_mono` `TrafficEvent::RemoveVehicle` + `DamageFakerVehicleList`) across 11 source/header files, 63 new genuine non-ICF `symbols/functions.jsonl` rows, 11 function updates, and 1 `symbols/vtables.jsonl` slot-name sync (`0x00E30D08`):

- Strictly excluded `0x00DD64C0`, `0x00DE45EC`, `0x00EA5C30`, `0x00E868E4`, `0x00DE446C`, `CutsceneTrackBase::Accept` (ICF across AI/Cutscene), `W4-7a` (`TrafficEvent::StartEvent`, `+2 unproven_funcs`), `MenuController::VSlot02`, and `CutsceneChannelInterpolated::Activate`. Zero synthetic positional aliases and zero shared `/OPT:ICF` stub aliases.

## Verification

- `python tools/landing_gate.py --update --jobs 8`: `3,507/3,507` `EXACT MATCH` (`303,165` B; 8 `QAE -> UAE` symbols refreshed in `progress/matches.json`).
- `python tools/verify_relocs.py --jobs 4`:
  - Failed relocation observations drop **`736 -> 636` (`-100`: `vtable_slot` `453 -> 354` [-99], `.text` `call` `199 -> 198` [-1])**.
  - Verified fields rise **`+115`** (`vtable_slot` `477 -> 591` [+114], `.text` `call` `6,353 -> 6,354` [+1]), unproven fields drop **`-15`** (`vtable_slot` `534 -> 519`), review notes drop **`-31`** (`vtable_slot` `824 -> 795`, `call` `2,639 -> 2,637`).
  - Verified functions rise **`2,771 -> 2,773` (`+2` functions, `+250` B: `0x006D6CC0` `failed -> verified`, `0x007F3900` `unproven -> verified`)**, unproven drops `338 -> 337` (verifier `355 -> 354`), failed drops `398 -> 397` (verifier `381 -> 380`).
- `python tools/ci_compile_link_diag.py` (`ci` + `paired-ci`, `--baseline integration425/paired-ci/report.json`): **`Gate findings: 0`**, `268/268` headers, `105/105` TUs, `9` `/W3` warnings, `0` duplicates, resolved names **`984 -> 985` (`+1`)**, unresolved names **`2,574 -> 2,569` (`-5`)**.
- `tests/validate_db.py`, `audit_decomp_quality.py --check` (`0` errors, `0` PV changes), `audit_abi_signatures.py` (`45` confirmed, `382` uncertain, `1,743` stack checks), `audit_ub_false_positives.py` (`512` unchanged), `generate_dashboard.py --prev-dashboard` (`regressions.changes == []`), and `tests/run_all.ps1`: PASS.
