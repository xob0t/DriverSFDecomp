# Pass 409: Consolidate `UiText_FormatLocalized` & Align 4 Proven Field-Layout Headers

## Scope

Pass 409 clears the newly unlocked `safe` consolidation candidate (`UiText_FormatLocalized`) and four proven header `field-layout` disagreements audited in `000F0750` and surfaced by Pass 408 against checkpoint `a6e73c2` (`integration408`):

1. **`UiText_FormatLocalized` (`safe` consolidation `1 -> 0`):** Extracted `decomp/include/ui/UiTextFormat.h` and included it in `MenuControllerOps.h`, `MultiplayerOnlineHud.h`, and `UiFontDialog.h`.
2. **`SingleplayerHUD.m_menuVars` (`SingleplayerHudOnline.h`):** Moved `bool m_ssZapBlockedCache[2]` (+ 2-byte tail pad) inside `HudMenuVars` (`0x64 -> 0x68` = 104 B, matching `FrontendSingleplayerHud.h:632` and `symbols/fields.jsonl:7389`), shrinking `_pad_0096[0x066]` to `_pad_0098[0x064]`. Clears both `field-layout` and 1 `MEDIUM field-conflict` UB finding.
3. **`ErrorMessageManager.m_activePriorityQueue` (`UiFontDialog.h`):** Replaced `uint32_t m_activePriorityQueue[11]` + `m_activePriorityCount` with `FixedVector<uint32_t, 11> m_activePriorityQueue` (48 B, matching `FrontendMenuManager.h:219` and `symbols/fields.jsonl:2580`). Clears `field-layout` and 1 `MEDIUM field-conflict` UB finding.
4. **`dsf_TimeMgr.sim_task` (`types/include/CameraAndScheduler.h`):** Defined `dsf_SimTask120Hz` (48 B, embedding `dsf_ScheduledTask` + `speed_scale` + `base_rate_hz`, matching `Sim120HzAudioBridge.h:168` and `symbols/fields.jsonl:7877`) and updated static asserts. Clears `field-layout`.
5. **`CommentaryManager.m_liabDebugState` (`CommentaryManagerCore.h`):** Moved 2-byte alignment pad out of `CommentaryLIABDebugState` (20 -> 18 B, matching `symbols/fields.jsonl:1836`) into `CommentaryManager` before `m_liabDebugMode`. Clears `field-layout` and 1 `MEDIUM field-conflict` UB finding.

## Verification

- `python tools/landing_gate.py --jobs 8`: **3,507/3,507** `EXACT MATCH` (`303,165` bytes, 0 byte diffs).
- `python tools/audit_decomp_quality.py --check`: **0 errors, 0 hygiene warnings, 0 unreviewed**.
- `python tools/verify_relocs.py`: **Summary identical** (0 regressions).
- `python tools/ci_compile_link_diag.py --check --baseline build/spike/integration408/paired-ci/report.json`: **262/262 headers, 105/105 TUs, 9 `/W3` warnings, 0 duplicates, 968 resolved, 2,602 unresolved, Gate findings: 0**.
- `python tools/audit_abi_signatures.py`: `safe` **1 -> 0 (-1)**, `uncertain` **470 -> 466 (-4 `field-layout`)**, `confirmed` **45**.
- `python tools/audit_ub_false_positives.py`: **1,140 -> 1,137 (-3 `MEDIUM field-conflict` findings, 0 added)**.
