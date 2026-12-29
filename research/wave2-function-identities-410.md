# Pass 410 — Wave 2 Verified Function & Alias Identities

Six parallel PC 1.04 read-only binary audits (`000F0770`, `000F0771`, `000F0772`, `000F0773`, `000F0774`, `000F0778`) were merged into `symbols/functions.jsonl`:

- **49 new `confirmed-static` function rows** (`000F0770` missing single-blocker call VAs, `000F0771` unproven `function_pointer` callback targets, and `000F0778` multi-blocker call VAs; `0x00AB4FE0` and `0x00AB8450` deduplicated across `000F0770`/`000F0778`).
- **96 existing `confirmed-*` function rows updated with +101 aliases** (`000F0772`/`000F0773`/`000F0774` confirmed-DB call alias groups and `000F0778` multi-blocker call alias groups; overlapping aliases on `0x0059CFC0`, `0x008149C0`, `0x00814E80`, `0x00815050`, and `0x00850810` deduplicated cleanly).
- **Explicit coordinator consistency holds (7 VAs excluded):**
  - `0x00BCFC90` (`PhysicsBody_GetTransform`, held per `research/link-unconfirmed-imports.md` and `000F0770`).
  - TU-private synthetic `static __declspec(noinline)` LTCG stubs (`binding_scope` is a `.cpp` path, matching `000F0773`'s holds on `0x00405330` and `0x00729C70`): `0x004050F0`, `0x00407880`, `0x0072A000`, `0x00CEF4E0`, `0x00CF2900`, `0x00CF4E10`.
  - All `/OPT:ICF`-folded container/allocator helpers and ABI-conflicting targets identified by the six audits remain held.

## Verification

- `python tests/validate_db.py`: PASS (`19,264` function rows, 0 schema/provenance/RVA errors).
- `python tools/check_ledger_delta.py build/spike/integration409 build/spike/integration410`: PASS (`+251` verified `.text` operands, **`+140` newly verified functions**, **`+16,251` verified bytes**: `2,551 -> 2,691` functions, `203,704 -> 219,955` bytes; `failed_operands` unchanged at `874`).
- `python tools/ci_compile_link_diag.py` (`ci` + `paired-ci` against `integration409/paired-ci/report.json`): PASS (`Gate findings: 0`, `262/262` headers, `105/105` TUs, `9` `/W3` warnings, `0` duplicates, `968` resolved, `2,602` unresolved external names).
- `python tools/audit_abi_signatures.py` + `compare_abi_audits.py`: PASS (`511 -> 511` findings: `45` confirmed, `0` safe, `466` uncertain; `0` added, `0` removed; **`+20` documented stack checks**, `1,578 -> 1,598`).
- `python tools/audit_ub_false_positives.py` + `compare_ub_audits.py`: PASS (`1,137 -> 1,137`, `0` added, `0` removed).
