# Pass 436 — Wave 7 Monotonic Vtable-Slot Fixes & `-71` Unresolved External Burn (`000F07CA`)

## Summary
Pass 436 lands Wave 7 hardening audit `build/spike/000F07CA` cleanly rebased onto Pass 435 across 23 non-PV headers (zero `.cpp` edits, zero `docs/REMATCH.md` Pointer review edits, zero steering-marker changes), 63 new PC 1.04-proven `confirmed-static` `symbols/functions.jsonl` rows, and 8 existing function alias/evidence updates (zero synthetic positional names/aliases, zero `/OPT:ICF` stubs):
- Promotes **+2 whole functions (`+260` B)** (`0x0072B570` `ErrorMessageDialog_Ctor` 138 B + `0x007A0050` `TrafficPromotionArbiter_Construct` 122 B) from `unproven -> verified` (`2,780 -> 2,782`, `229,438` B).
- Eliminates **71 unresolved external names** (`2,564 -> 2,493`, dropping below 2,500: `synthetic` `112 -> 56 [-56]`, `unmatched_native` `2,141 -> 2,126 [-15]`, `-83` unresolved sites).
- Verifies **+94** `vtable_slot` fields (`684 -> 778`), removes **-81** unproven `vtable_slot` fields (`479 -> 398`), and eliminates **-9** failed `vtable_slot` observations (`273 -> 264`; total failed `555 -> 546`).

## Verification Results
- **DB Validation (`tests/validate_db.py`):** PASSED (`symbols/functions.jsonl`: `19,468 -> 19,531`, `+63`).
- **Exact Matches (`tools/landing_gate.py --update --jobs 8`):** `3,507 / 3,507` tracked `EXACT MATCH` (`303,165` B).
- **Relocations (`tools/verify_relocs.py`):** Verified functions `2,780 -> 2,782` (**`+2` / `+260` B** -> `229,438` B; dashboard `328` unproven / `397` failed; verifier `346` unproven / `379` failed); failed observations `555 -> 546` (**`-9`**); `vtable_slot`: verified `684 -> 778 (+94)`, unproven `479 -> 398 (-81)`, failed `273 -> 264 (-9)`, review `761 -> 733 (-28)`.
- **CI (`tools/ci_compile_link_diag.py`):** `333/333` headers, `105/105` TUs, `9` `/W3` warnings, `0` duplicates, `981` resolved, **`2,493` unresolved (`-71`)**, `Gate findings: 0`.
- **ABI / UB / Type Registry / Quality:** ABI `45` confirmed, `0` safe, `370` uncertain, `1,745` stack checks (`0` added); UB `283` (`0` added); Type Registry `901` errors / `1,903` warnings / `0` `headers_without_checks` (`0` added); Quality `0` errors / `0` PV digest changes.
- **Dashboard & Offline Suite:** Zero regressions (`regressions == {'status': 'compared', 'unknown': [], 'changes': []}`), `tests/run_all.ps1` passes. Private evidence in `build/spike/integration436`.
