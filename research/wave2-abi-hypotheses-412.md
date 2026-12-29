# Pass 412 — Wave 2 ABI Signature Updates & Hypothesis Promotions

Two disjoint PC 1.04 binary-verified ABI ledger audits (`000F0777` and `000F077A`) were applied to `symbols/functions.jsonl` (32 rows updated, zero overlap):

- **`000F0777` (12 confirmed-row signature updates):**
  - Pass 404/407/408 unblocked `symbol-signature` (8) and `symbol-placeholder` (4) items: `0x004A3B40`, `0x0072A780`, `0x0075A1E0`, `0x0076EEA0`, `0x00774030`, `0x00782800`, `0x007A2D30`, `0x007A5560`, `0x007CC2F0`, `0x00826850`, `0x008497D0`, `0x008D9D10`.
  - 11 remaining newly-surfaced delta items remain held (`bool32_t` vs `int`, ICF stubs, variadic `__cdecl`, prior holds).
- **`000F077A` (20 `hypothesis -> confirmed-static` promotions):**
  - Independently binary-verified from PC 1.04 `Driver.exe` callers, vtables, and callees: `0x004A62D0`, `0x00580810`, `0x00580850`, `0x00593310`, `0x00593330`, `0x00593370`, `0x00593390`, `0x005E4750`, `0x00662E20`, `0x006D3200`, `0x006D3230`, `0x006D48B0`, `0x007288E0`, `0x00729B10`, `0x00793B70`, `0x00820160`, `0x00820180`, `0x00820330`, `0x00822990`, `0x00827E50`.
  - All 54 remaining `symbol-incomplete` rows remain held (Gear/Orbit/Hermes/MmDk hypotheses, `returns.json` `incomplete`, ICF stubs, and 3 binary return-type contradictions at `0x006C91F0`, `0x006C9200`, `0x006CA660`).

## Verification

- `python tests/validate_db.py`: PASS (`19,264` function rows, `18,653` `confirmed-static`, `193` `hypothesis`, `418` `confirmed-runtime`).
- `python tools/audit_abi_signatures.py` + `compare_abi_audits.py`: uncertain findings drop from `466 -> 433` (**-33**: `-20 symbol-incomplete`, `-8 symbol-signature`, `-5 symbol-placeholder`), `45` confirmed and `0` safe unchanged, `0` new findings added, and documented `stack_checks` rise from `1,598 -> 1,621` (**+23**).
- `python tools/verify_relocs.py`, `ci_compile_link_diag.py` (`ci` + `paired-ci`), `audit_ub_false_positives.py`, `check_abi_returns.py`, `generate_dashboard.py`, and `tests/run_all.ps1`: PASS with 0 regressions.
