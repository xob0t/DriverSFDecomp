# Pass 407: Calling-Convention Refactors for 15 Landed & Header ABI Disagreements

## Scope

Pass 407 lands the 15 verified calling-convention refactors (`000F0764`, Sub-buckets B and C from `000F0749`) against checkpoint `3fa319f` (`integration406`), keeping `0x004A27B0` (`OnlineErrorManager_OnErrorDialogEvent`) held on the per-TU CI baseline gate.

### 1. Sub-bucket B — Source-Side Convention Fixes (7 Items)
- Removed unused free `__fastcall` prototypes `Vec4_SetWFromSelectMask` (`0x00415430`) and `Vec4_SetYFromSelect` (`0x0040EF00`) from `ZapTransitionEnterL0.h:204-205` (preserving line numbers) and dropped the stale unused 2nd parameter in `symbols/functions.jsonl` for `0x00415430`.
- Refactored 4 landed free-function wrappers into `__thiscall` methods matching binary dispatch: `IcfVtableStub::RemoveNoOp` (`0x00488A40`), `ShiftRenderOwner::PushPrimaryCameraMatrix` (`0x0053AC90`), `FrontEndFlowState::NoOp` (`0x0078E2F0`, promoted to `confirmed-static` with caller `0x0079077B`), and `IcfBoolStub::ReturnFalse` (`0x008203B0`).
- Marked `CutsceneDirector::CanStartInCurrentFlowState` (`0x00826850`) `static` in `CutsceneDirector.h:242` (leaving `cutscene_director_audio.cpp` untouched).

### 2. Sub-bucket C — Paired Source & Ledger `__thiscall` Fixes (8 Items)
- Refactored 8 landed `__stdcall` helpers into their true `__thiscall` methods with paired `symbols/functions.jsonl` updates (`calling_conv: "__thiscall"` + binary `ret N` / `ecx`-caller evidence):
  - `0x00488A30` `IcfVtableStub::ReturnZero` (`ret 4`)
  - `0x00567840` `InCarArmsBatchRenderer::RenderBatchCallback` (`ret 0x14`, refreshing `docs/REMATCH.md:444` digest for `cockpit_occupant.cpp` with line 338 unshifted)
  - `0x006D48B0` `MultiplayerHUD::SyncParentTransform` (`ret 4`)
  - `0x0072A780` `ConnectingDialog::PushOrJumpScreen` (`ret 0x0C`)
  - `0x0076EEA0` `CivilianTrafficManager::GetRoadOverlayStateForDirection` (`ret 8`)
  - `0x00774030` `TrafficRoad::IsOneWayOrDivided` (`ret 4`)
  - `0x007F3B50` `RaceCheckpointList::GetRouteEndDistance` (`ret 4`)
  - `0x008D9D10` `VehicleSwapMgr::ShouldCancelSwapLua` (`ret 4`)

## Verification

- `python tools/landing_gate.py --update --jobs 8`: **3,507/3,507** `EXACT MATCH` (`303,165` bytes, 0 byte diffs).
- `python tools/audit_decomp_quality.py --check`: **0 errors, 0 hygiene warnings, 0 unreviewed**.
- `python tests/validate_db.py`: **PASSED**.
- `python tools/verify_relocs.py`: **0 regressions** across all 13,961 relocation sites.
- `python tools/ci_compile_link_diag.py --check --baseline build/spike/integration406/paired-ci/report.json`: **261/261 headers, 105/105 TUs, 9 `/W3` warnings, 0 duplicates, 2,602 unresolved external names, Gate findings: 0**.
- `python tools/audit_abi_signatures.py`: `symbol-convention` **33 -> 18 (-15)**, total uncertain **622 -> 601 (-21)**, confirmed **45**, safe **0**.
- `python tools/audit_ub_false_positives.py`: **1,155 -> 1,155 (`0` added, `0` removed)**.
