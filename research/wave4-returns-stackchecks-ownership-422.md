# Pass 422 — Tier 3 Return-Scan (`+45`), Static Exit-Cleanup Stack Checks (`+76`), & CI Import Ownership (`-27` `unconfirmed_import`)

Combined three Wave 4 pipeline & ledger verification upgrades against PC 1.04 `Driver.exe`:

1. **`000F0795` — `tools/check_abi_returns.py` Tier 3 (`walk_unlanded` abstract interpretation):**
   - Added bounded `(pc, esp_delta, ebp_frame)` CFG traversal across unlanded tail-jump callees (Rules A–F: exact ESP + recursive direct-call proof, self-recursion structural induction, standard EBP frame restore, verified VC9 `__SEH_prolog4`/`__SEH_epilog4` bytecode check, local unsigned-guarded switch tables, and PE-decorated `_name@N` stdcall imports from `IMAGE_DIRECTORY_ENTRY_IMPORT`), with 5 new positive/negative control unit test suites in `tests/test_abi_returns.py` (`17/17` OK).
   - `check_abi_returns.py` agreements rise **`3,384 -> 3,429` (`+45`)** and `incomplete` paths drop **`121 -> 76` (`-45`, `-37.2%`)** (`2` mismatches unchanged, `0` regressions).
2. **`000F0798` — Pass-416-Unlocked Static Exit-Cleanup Stack Checks (`symbols/functions.jsonl`):**
   - Appended independently PC 1.04 CFG-traced static exit-cleanup evidence to **76** `confirmed-static` rows from Pass 416's `+89` return agreements (`59` Tier 1 matched tail-jumps + `17` Tier 2 call-free unlanded leaves; `0` hypotheses or signatures modified).
   - Documented ABI stack checks (`ret_checked`) rise **`1,641 -> 1,717` (`+76`)** with `0` new ABI findings (`45` confirmed, `0` safe, `382` uncertain).
3. **`000F079A` — CI Import Ownership Upgrade (`tools/ci_compile_link_diag.py` + `TU-34:OrbitMg` / `TU-39:UbisoftGear` / `TU-37:CRT` rows):**
   - Added VC9 SP1 `libcmt.lib` full-section-verified CRT allocator VAs (`0x00C28780` `new`, `0x00C2875A` `delete`, `0x00C27A03` `new[]`, `0x00C296F2` `delete[]`) and confirmed `middleware`-band DB target checks in `tools/ci_compile_link_diag.py` (+ `test_proven_crt_operators_and_confirmed_middleware_targets` in `tests/test_ci_compile_link_diag.py`, `49/49` OK), paired with 12 `confirmed-static` rows (`TU-37:CRT`, `TU-34:OrbitMg`, `TU-39:UbisoftGear`; clean canonical names/C signatures without speculative caller aliases) and 3 `TU-34:OrbitMg` subsystem updates in `symbols/functions.jsonl`.
   - CI `unknown_reasons.unconfirmed_import` drops **`66 -> 39` (`-27` names, `-73` pairs, `-193` sites / 70.4% of sites)** as external ownership rises **`217 -> 244` (`+27` names, `1,304 -> 1,497` sites)** and `unknown` drops **`414 -> 387` (`982 -> 789` sites)**.

## Verification

- `python tests/validate_db.py`, `python tests/test_abi_returns.py` (`17/17`), `python tests/test_ci_compile_link_diag.py` (`49/49`): PASS.
- `python tools/verify_relocs.py --jobs 4`: verified functions rise **`2,770 -> 2,771` (`+1` function `0x004A3440` via `Orbit_ThrowOutOfRange` at `0x00B89C80`, `+2` verified `.text` call sites `6,351 -> 6,353`, `unproven` `338` dashboard / `355` verifier, `failed` `398` / `381`, `736` failed observations, `0` regressions)**.
- `python tools/ci_compile_link_diag.py` (`ci` + `paired-ci`, `--baseline integration421/paired-ci/report.json`): **`Gate findings: 0`**, `263/263` headers, `105/105` TUs, `9` `/W3` warnings, `0` duplicates, `984` resolved, `2,574` unresolved.
- `python tools/audit_abi_signatures.py`: `45` confirmed, `0` safe, `382` uncertain (`0` added/removed), **`1,717` stack checks (`+76`)**.
- `python tools/generate_dashboard.py --prev-dashboard` (`regressions.changes == []`) and `tests/run_all.ps1`: PASS.
