# Pass 417 — Non-ICF Failed Vtable Slot Fixes (`000F0787` Families G, J, K, L, M)

Five zero-regression vtable families from audit `000F0787` were landed across 9 headers, 4 `.cpp` files, 12 genuine non-ICF `symbols/functions.jsonl` entries + 2 scalar-deleting dtor aliases, and 8 exact-extent `symbols/vtables.jsonl` entries (explicitly excluding Families A & C and all synthetic `VSlotNN` / shared-ICF stub aliases):

- **Family G (`FlowStatesScoring.h`, `FlowStatesTail.h`, `flow_states_scoring.cpp`):** aligned `IActiveLifeBehaviour` / `FlowStateBase` to their true 7-slot PE extents, recorded 7 exact-extent FlowState vtables (`0x00E2C790`, `0x00E2C97C`, `0x00E2CB40`, `0x00E2CBC8`, `0x00E2CC2C`, `0x00E2C27C`, `0x00E2C71C`) and 7 genuine `FlowStateBase` forwarding thunks (`0x0078E7D0`, `0x0078E800..0x0078E850`).
- **Family J (`CutsceneTrackCore.h`, `CutsceneTrackTypes.h`, `cutscene_track_core.cpp`, `cutscene_track_types.cpp`):** aligned `CutsceneTrackBase` (`0x00E30EB0`) from 20 -> 13 true PE slots and wired `CutsceneTrackBase::Deactivate` (`0x008203A0`) and `CutsceneEffectTrack::Deactivate` (`0x0082BB20`).
- **Family K (`MenuControllerOps.h`, `MultiplayerOnlineHud.h`, `SingleplayerHudOnline.h`, `FrontendSingleplayerHud.h`, `menu_controller_ops.cpp`):** wired `MenuController::InitMenu` (`0x006CC230`), `MenuController::DestroyMenu` (`0x006CB460`), `??_EMenuController@@UAEPAXI@Z` (`0x006CC610`), and `??_EMultiplayerHUD@@UAEPAXI@Z` (`0x006D6D70`).
- **Family L (`ZapTransitionEnterL0.h`) & Family M (`SingleplayerHudOnline.h`, `FrontendSingleplayerHud.h`):** aligned `ZapTransitionTask_EnterLevel0Base` (`+10/+14`) and `LoadingHintScreenBase::Update` (`0x006D3040`).

## Verification

- `python tools/landing_gate.py --update --jobs 8`: `3,507/3,507` `EXACT MATCH` (`303,165` B).
- `python tools/verify_relocs.py`: failed `vtable_slot` observations drop from `588 -> 453` (**-135**; total failed `874 -> 739`), verified fields rise (`vtable` `321 -> 337`, `vtable_slot` `403 -> 460`), unproven fields drop (`-4` net), with `0` unproven function regressions.
- `python tools/ci_compile_link_diag.py` (`ci` + `paired-ci`): PASS (`Gate findings: 0`, `982` resolved `+7`, `2,588` unresolved `-7`).
- `python tools/audit_abi_signatures.py`, `audit_ub_false_positives.py`, `audit_decomp_quality.py --check`, `generate_dashboard.py`, and `tests/run_all.ps1`: PASS with 0 regressions.
