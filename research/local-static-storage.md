# Local static storage in relocation verification

The function-local objects in this group have no external provider. A flattened name loses part of the signature and can coincide with a different local. Each confirmed global record therefore carries a `local_bss` object containing the exact source path, full VC9 spelling and byte size. These keys are never inserted as global aliases.

The verifier uses the new evidence only for a matching local definition in that translation unit. It requires storage class 3 at offset zero, a dedicated .bss section of the declared size, no stored payload or relocations, a DIR32 code operand and an in-bounds addend. It checks the whole object against the PE .data extent and any file-backed prefix against zero. A conflicting ordinary key, duplicate scoped key or incompatible definition fails verification. The existing relocation and binding checks still apply. The access width at each instruction was reviewed separately.

| Function | Objects and extent in bytes | Observations | Independent support |
| --- | --- | --- | --- |
| 004A0FE0 | 0118DAF0 (89), 0118DB49 (1) | 20 | Five initial words, the fill at 004A1017 and the final byte at 004A105F account for the descriptor up to its terminator. Only the separate flag is tested and set. Two callers consume the format. |
| 005AD500 | 01224F90 (80), 01224FE0 (4) | 9 | The in-range stride agrees with the fallback allocation. The last scalar ends at the guard. The bit test skips initialization but allows the per-use reset. |
| 007907E0 | 00FE7220 (4), 00FE7224 (4) | 7 | The walker at 004083BB and producer at 0040A706 agree on the head. The dword OR at 0040839D establishes the guard width. Both words are zero on disk. The adjacent engine cache is separate. |

Only the first two functions reach full verification. All 13,978 field identities are preserved against integration239. No existing alias, failed field, provider or conflicting binding changes. The six objects were independently reviewed in `build/spike/000F0281/pass238`, `000F0282/pass238` and `000F0283/pass238`. Run `python -B tests/test_local_bss.py` for the isolated positive and negative fixtures.
