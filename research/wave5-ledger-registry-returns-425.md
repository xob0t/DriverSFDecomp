# Pass 425 — Tier 4 Return-Scan (`+2`), Tier-3 Stack Checks (`+26`), CI Unregistered Targets (`-45`), & Type Registry Fixes (`-412`)

Combined four strictly disjoint Wave 5 pure-ledger, canonical-registry, and pipeline upgrades against PC 1.04 `Driver.exe` (zero `decomp/` edits):

1. **`000F07A5` — `tools/check_abi_returns.py` Tier 4 Rule G (PE-Exported `__cdecl` + CFG Cross-Check):**
   - Verified all 157 MSVC non-member `__cdecl` Wwise `AK::*` exports (`148` unique executable VAs) via bounded x86 CFG `ret 0`-only cross-check (+ `test_pe_cdecl_export_name_and_cfg_verification` in `tests/test_abi_returns.py`, `18/18` OK), resolving `0x00848330` and `0x008497A0` -> **`agree` `3,429 -> 3,431` (`+2`), `incomplete` `76 -> 74` (`-2`)** (`2` mismatches unchanged; upper-bound oracle confirms remaining 52 `outside-span` + 17 `indirect` + 5 `unsupported` hit irreducible dynamic/IAT/trap hazards).
2. **`000F07A1` — Pass-422 Tier-3 Static Exit-Cleanup Stack Checks (`symbols/functions.jsonl`):**
   - Appended independently PC 1.04 CFG-traced static exit-cleanup evidence to **26** `confirmed-static` rows from Pass 422's `+45` Tier-3 return agreements (`19` already checked) -> documented ABI stack checks (`ret_checked`) rise **`1,717 -> 1,743` (`+26`)** with `0` new ABI findings.
3. **`000F07A6` — PC 1.04-Proven `unregistered_target_*` Ledger Rows (`symbols/{functions,globals,vtables}.jsonl`):**
   - Registered **54** independently PC 1.04-proven `confirmed-static` entries (`29` functions, `23` globals, `2` vtables; clean canonical names, valid C signatures, zero speculative aliases) -> CI **`unregistered_target_in_atlas` drops `29 -> 0` (`-100%`)** and **`unregistered_target_outside_atlas` drops `50 -> 34` (`-16`)**, upgrading `internal` ownership **`1,943 -> 1,988` (`+45` names / `+67` sites)** and dropping `unknown` **`387 -> 342` (`-45` names / `-67` sites)**.
4. **`000F07A7` — Canonical Type Registry & C11 Header Alignment (`tools/type_registry.py`, `types/include/`, `symbols/fields.jsonl`):**
   - Fixed 2 libclang parser bugs in `tools/type_registry.py` (explicit template specialization ODR collisions + nested `<...>` layout check parsing, `36/36` tests OK), synced 7 stale C11 headers in `types/include/` (`tests/test_headers.c` PASS), and applied 173 canonical type refinements + 3 Engine alias fixes in `symbols/fields.jsonl` -> `type_registry.py` **errors drop `1,515 -> 1,284` (`-231`, `-15.2%`) and warnings drop `3,394 -> 3,213` (`-181`, `-5.3%`, `-412` total)**.

## Verification

- `python tests/validate_db.py`, `python tests/test_abi_returns.py` (`18/18`), `python tests/test_type_registry.py` (`36/36`), and `tests/test_headers.c`: PASS.
- `python tools/verify_relocs.py --jobs 4`: `2,771` verified functions (`227,604` B), `338` unproven / `398` failed (`355` / `381` verifier), `736` failed observations (`0` regressions).
- `python tools/ci_compile_link_diag.py` (`ci` + `paired-ci`, `--baseline integration424/paired-ci/report.json`): **`Gate findings: 0`**, `268/268` headers, `105/105` TUs, `9` `/W3` warnings, `0` duplicates, `984` resolved, `2,574` unresolved.
- `python tools/audit_abi_signatures.py`: `45` confirmed, `0` safe, `382` uncertain (`0` added/removed), **`1,743` stack checks (`+26`)**.
- `python tools/audit_ub_false_positives.py`: `512` unchanged (`0` added/removed).
- `python tools/generate_dashboard.py --prev-dashboard` (`regressions.changes == []`) and `tests/run_all.ps1`: PASS.
