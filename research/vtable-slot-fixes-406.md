# Pass 406: Non-ICF Failed VTable Slot Fixes (Zero-Regression Subset)

## Scope

Pass 406 lands the dashboard-regression-free subset (`B1`, `D`, `E`, `F`, `H`, `I`) of the non-ICF failed `source == 'vtable'` fixes audited in `build/spike/000F0765/` against checkpoint `d67f5e2` (`integration405`).

- **Candidate B1 (`OrphanageAssist.h`):** Swapped reversed `IAIEvictionHandler` virtual slots `+0x04`/`+0x08` (`EvictFarthestActiveEntry` `0x00486740` and `EvictOneDespawnableActiveEntry` `0x004866A0`) across `IAIEvictionHandler`, `OnlineOrphanage`, and `Orphanage` (`+2` `failed -> verified`).
- **Candidate D (`CutsceneTrackCore.h`):** Changed `CutsceneScene::GetStringTable()` (`+0x30`) from `= 0` to `{ return 0; }` (`-1` `__purecall` site).
- **Candidate E (`FrontendSingleplayerHud.h`):** Renamed `MenuController::VSlot03`/`VSlot04` to `OnMenuLoaded`/`OnEnterGameplay` and marked landed overrides `virtual` on `FrontEndMenuController` (`0x006CD060`, `0x006CDD80`) and `SingleplayerHUD` (`0x006CE5A0`).
- **Candidate F (`CameraSystem.h`, `CameraControllerScene.h`):** Marked landed `Camera::SnapshotPreviousState` (`0x005AB500`) `virtual` at `+0x1C` (`+1` cross-TU `failed -> verified`).
- **Candidate H (`CutsceneTrackCore.h`, `CutsceneTrackTypes.h`):** Moved `Deactivate` to `+0x0C` (marking `CutsceneMoodTrack::Deactivate` `virtual`), moved `SetPropertiesBulk` (`0x008222B0`) to virtual slot `+0x28`, and moved `HasValidPreloadCondition` (`+0x34`) onto `CutsceneCharacterPreloadTrack` (eliminating 14 over-extended failed slots including 6 non-`.text` slots, verifying 3 `Deactivate` and 9 `SetPropertiesBulk` slots).
- **Candidate I (`ZapEventsTasks.h`):** Removed unused over-extended `IZapTransitionTask::InitLeaveLevel0` at `+0x24` (`-3` failed slots, `-1` unresolved external name, `-3` unresolved sites).

Candidates `A`, `C`, and `G` remain held because moving `failed` functions/slots into `unproven` increases `reloc_unproven_funcs`/`unproven_fields` under `tools/generate_dashboard.py`'s strict monotonicity gate.

## Verification

- `python tools/landing_gate.py --update --jobs 8`: **3,507/3,507** `EXACT MATCH` (`303,165` bytes, 0 byte diffs).
- `python tools/audit_decomp_quality.py --check`: **0 errors, 0 hygiene warnings, 0 unreviewed**.
- `python tools/verify_relocs.py`: vtable slots `verified` **347 -> 364 (+17)**, `unproven` **581 -> 578 (-3)**, `failed` **619 -> 588 (-31)**, `review` **910 -> 890 (-20)**; total failed observations **905 -> 874 (-31)**; **0 code regressions**.
- `python tools/ci_compile_link_diag.py --check --baseline build/spike/integration405/paired-ci/report.json`: **261/261 headers, 105/105 TUs, 9 `/W3` warnings, 0 duplicates, 2,602 unresolved external names (`-1`), Gate findings: 0**.
- `python tools/audit_abi_signatures.py` & `tools/audit_ub_false_positives.py`: **0 regressions**.
