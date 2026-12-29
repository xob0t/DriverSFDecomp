# Pass 415 — Wave 3 Verified Relocation Identities & `check_ledger_delta` Sync

Seven disjoint PC 1.04 binary audits (`000F0780`, `000F0781`, `000F0782`, `000F0783`, `000F0784`, `000F0786`, `000F078B`) were merged into `symbols/functions.jsonl` and `symbols/globals.jsonl`, paired with the 2-line Pass-398 exact-symbol precedence sync in `tools/check_ledger_delta.py` (with unit test):

- **Wwise `AK::*` PE-export call identities (`000F0780`):** 25 exact decorated COFF aliases on 22 confirmed Wwise SDK export rows (`+57` `.text` call sites, `+50` promoted functions / `+3,678 B`, `+10` documented stack checks, `0` ABI regressions).
- **Special ctor/dtor/operator/template calls (`000F0782`):** 8 new `confirmed-static` rows and 14 alias updates (`+37` `.text` call sites, `+13` promoted functions / `+2,171 B`).
- **Remaining non-AK/non-special calls (`000F0783`):** 13 new `confirmed-static` rows and 11 alias updates (`+25` `.text` call sites, `+2` promoted functions / `+426 B` + 15 blocker-reduced multi-blocker functions).
- **Zero-code-blocker & remaining `vtable_slot` identities (`000F0781`, `000F0786`, `000F078B`):** 14 independently proven `??_E` weak deleting-destructor aliases (`5` from `000F0781` + `9` from `000F078B`), 22 `@@W` multiple-inheritance adjustor thunk `new_rows` (`000F078B`), and 2 Pass-406-unlocked non-dtor virtual slots (`0x0047FF40`, `0x00820220` from `000F0786`) (`+39` `vtable_slot` sites, `+4` promoted functions / `+389 B`).
- **Confirmed global alias (`000F0784`):** `g_UidTable` alias added to confirmed `g_UidTableEntries` (`0x00FEE178`, unlocked by Pass 405 clearing `global-size` and `alignment` blockers; `+7` global sites, `+1` promoted function `0x00768610` / `+89 B`).

## Verification

- `python tests/validate_db.py`: PASS (`19,309` function rows, `2,094` global rows, `0` errors).
- `python tools/verify_relocs.py`: **+70 newly verified functions** (`2,695 -> 2,765` verified, `428 -> 358` verifier unproven, `384` failed unchanged; `+119` call sites, `+7` global sites, `+39` `vtable_slot` sites, `-74` call review notes).
- `python tools/ci_compile_link_diag.py` (`ci` + `paired-ci`): PASS (`Gate findings: 0`, `263/263` headers, `105/105` TUs, `9` `/W3` warnings, `0` duplicates, `975` resolved, `2,595` unresolved).
- `python tools/audit_abi_signatures.py`: `472 -> 472` (`0` added, `0` removed), documented `stack_checks` rise from `1,623 -> 1,633` (**+10**).
- `python tools/audit_ub_false_positives.py`: `1,083 -> 1,083` (`0` regressions).
