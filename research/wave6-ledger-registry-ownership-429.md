# Pass 429 — Wave 6 Field Ledger, Type Registry, Tier-4 Stack Checks, & Corroborated CI Ownership (`000F07B0`, `000F07B3`, `000F07B5`, `000F07B7`)

Combined four Wave 6 pure-ledger, canonical-registry, and pipeline upgrades against PC 1.04 `Driver.exe`:

1. **`000F07B0` & `000F07B3` — `symbols/fields.jsonl` & `types/include/` Canonical Alignment:**
   - Applied `151` canonical type/alias updates (`000F07B0`), `175` `field.name` alias updates (`000F07B3`), and `127` `EXACT MATCH` + PC 1.04 Capstone-proven new field rows (`000F07B3`, `9,582 -> 9,709` rows), plus synced 6 `types/include/` headers + `src/dsf_profile.c` + `tests/test_reconstructions.c`.
   - `audit_abi_signatures.py` `field_joins` rise **`4,234 -> 4,438` (`+204`)** with `0` new ABI or UB findings.
2. **`000F07B7` — `tools/type_registry.py` AST Assertion-Typedef & Parser Fixes:**
   - Replaced the 6-prefix assertion-typedef heuristic with AST-verified negative-branch conditional detection (`_is_assertion_typedef`), purging `2,080` fake assertion-typedef definitions (`types` `5,030 -> 2,961`), added `DSF_CHECK_SIZE` + balanced-paren `layout_checks()`, same-header canonical record typedef attribution (`headers_without_checks` `39 -> 38`), and `void *[N]` array refinement (`13/13` Section 7 suites / `170/170` tests OK).
   - Combined `type_registry.py` **errors drop `1,275 -> 1,107` (`-168`) and warnings drop `3,006 -> 2,535` (`-471`, `-639` total)**.
3. **`000F07B5` — Tier-4 Stack Checks (`+2`), Non-ICF Slot (`0x00782DE0`, `+1` func), Dead Base Vtables (`-2` CI), & Corroborated CI Ownership (`-85` `unknown`):**
   - Added static exit-cleanup evidence for `0x00848330` and `0x008497A0` (`ret_checked`: **`1,743 -> 1,745`**, `+2`).
   - Added single-xref non-ICF `confirmed-static` row `0x00782DE0` (`PlayerGamePlay_OnPlayerJoined`, holding the 3 `GearSocket*::IsOpen` rows to avoid shifting the dashboard `import` bucket `284 -> 287`), raising `vtable_slot` verified **`591 -> 592` (`+1`)** and promoting **`0x00782BA0` (`PlayerGamePlay::PlayerGamePlay`, `+195` B) `unproven -> verified` (`2,773 -> 2,774` verified functions, `227,854 -> 228,049` B)**.
   - Marked dead unreferenced base classes `ZapInputComponentBase` and `LuaReflectionModuleBase` as `__declspec(novtable)` (`-2` CI unresolved external names: **`2,569 -> 2,567`**, `-34` sites).
   - Added paired-CI corroborated relocation ownership refinement in `tools/ci_compile_link_diag.py` (+ positive/negative unit tests: `50/50` + `9/9` OK), dropping `unique_name_candidate` **`83 -> 3` (`-80`, `-96.4%`)**, `name_only` **`65 -> 60` (`-5`)**, and total `unknown` ownership **`337 -> 252` (`-85`, `-25.2%`)**.

## Verification

- `python tools/landing_gate.py --update --jobs 8`: `3,507/3,507` `EXACT MATCH` (`303,165` B).
- `python tools/verify_relocs.py --jobs 4`: `2,774` verified functions (`228,049` B, `+1` func / `+195` B), `336` unproven / `397` failed (`354` / `379` verifier), `606` failed observations, `+1` verified `vtable_slot` (`591 -> 592`), `0` regressions.
- `python tools/ci_compile_link_diag.py` (`ci` + `paired-ci`, `--baseline integration428/paired-ci/report.json`): **`Gate findings: 0`**, `282/282` headers, `105/105` TUs, `9` `/W3` warnings, `0` duplicates, `981` resolved, **`2,567` unresolved (`-2`)**.
- `tests/validate_db.py`, `audit_decomp_quality.py --check` (`0` errors), `audit_abi_signatures.py` (`45` confirmed, `382` uncertain, `1,745` stack checks), `audit_ub_false_positives.py` (`324` unchanged), `generate_dashboard.py --prev-dashboard` (`regressions.changes == []`), and `tests/run_all.ps1`: PASS.
