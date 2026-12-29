# Pass 411 — Verified Code-Side Vtable Identities

Audit `000F0776` examined all 345 unproven `.text` vtable relocation sites (`130` excluded shared ICF base tables `0x00EA5C30`/`0x00DD64C0`/`0x00DE45EC`; `215` sites across `137` unique `(base, symbol)` pairs) against PC 1.04 `Driver.exe`:

- **36 unique proven vtables recorded in `symbols/vtables.jsonl`** (`12` new `confirmed-static` rows + `24` existing confirmed rows upgraded with verified `slot_count`, `slots`, aliases, and static evidence):
  - **Tier 1 (zero failed slots on provider — 10 vtables, 14 sites):** `0x00DD98C4` (`OnlineOrphanage_IAIEvictionHandler`), `0x00DD99BC` (`Orphanage_IAIEvictionHandler`), `0x00DD9F9C` (`AmbvProvider_IResourceWrapper`), `0x00DD9FB4` (`CprtAudioProvider_IResourceWrapper`), `0x00E18508` (`SceneRenderCameraView_ICameraRenderListener`), `0x00E29670` (`CommentaryVehicleDeletionListener`), `0x00E2E204` (`ZapSpawnValidator`), `0x00E2E428` (`ZapEvent_OnLeaveLevel`), `0x00E2E7D4` (`ZapTransitionTask_EnterLevel0_IVehicleDeletionListener`), `0x00E36BEC` (`CAkFilePackageLowLevelIO_CAkFileLocationBase`).
  - **Tier 2 (pre-existing failed slots unchanged, matching Pass 253 precedent — 26 vtables, 49 sites):** 18 Lua module adapter vtables (`0x00E095F4`..`0x00E14C58`), 2 flow-state camera-listener MI vtables (`0x00E2C974`, `0x00E2CC24`), 4 Zap event/transition vtables (`0x00E2E420`, `0x00E2E630`, `0x00E2E694`, `0x00E2E73C`), and 2 cutscene track vtables (`0x00E30D08`, `0x00E33B80`).
- **Whole-function promotions:** `0x00E2E428` (`ZapEvent_OnLeaveLevel`) completes `0x007C40D0` (`34 B`) and `0x007C4100` (`11 B`) (+2 functions, +45 verified bytes).
- **Held (`101` pairs / `152` sites):** truncated/overextended providers, competing provider extents, hypothesis rows, no-provider extern vtables, shared ICF tables (`0x00DD64F0`, `0x00EA7058`), synthetic duplicate `*ForDerived` classes, and existing RTTI rows (`0x00E4441C`, `0x00E4442C`, `0x00E868E4`).

## Verification

- `python tests/validate_db.py`: PASS (`1,673` vtable rows, 0 errors).
- `python tools/verify_relocs.py`: `.text` vtable sites improve from `258 -> 321 verified` (+63) and `345 -> 282 unproven` (-63), with `32 failed` and all `1,530` `vtable_slot` observations unchanged; verified coverage rises by +2 functions (+45 bytes) to `2,693` verified functions and `220,000` verified bytes.
- `python tools/ci_compile_link_diag.py` (`ci` + `paired-ci`), `audit_abi_signatures.py`, `audit_ub_false_positives.py`, `generate_dashboard.py`, and `tests/run_all.ps1`: PASS with 0 regressions.
