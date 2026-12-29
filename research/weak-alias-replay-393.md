# Comparing weak destructor aliases offline

Run `python tools/check_weak_delta.py build/spike/integration373 build/spike/integration375` from the private checkout. Use this check only for a reviewed weak deleting-destructor alias at slot zero. The ordinary ledger and vtable checks are unchanged.

Each capture must include the paired source tree, raw relocation audit, compiler snapshot and paired CI report. The checker independently replays the compiler analysis and relocation join for each tree. It requires the saved baseline flag and no gate findings. The compiler records must agree across trees except for elapsed times and the function ledger fingerprint. The provider graph and whole-function verdicts must reproduce before comparing either. Only the selected slots, their exact providers and dependent callers can improve.

| Passes | Slots | Provider references | Functions |
| --- | ---: | ---: | ---: |
| 361 to 363 | 1 | 2 | 2 |
| 365 to 367 | 3 | 5 | 4 |
| 367 to 369 | 3 | 4 | 2 |
| 373 to 375 | 6 | 6 | 0 |

Each pair retained all 13,978 observations and 908 failures. The last pair preserves the failed IPropSmashCallback provider because its three other slots still fail. The checker rejected ordinary ledger edits at 183 to 184, 229 to 231 and 257 to 259, signature changes at 351 to 353 and 359 to 361, the mixed change at 359 to 363, the reversal at 363 to 361 and an empty 363 comparison. Ten fixture tests exercise the restrictions in the offline suite.

A weak fallback describes the supplied compiler objects. The snapshot lacks independent addend bytes. The saved relocation payload supplies those bytes. Independent review is still necessary for retail target selection, actual linker selection and the meaning of a new name. To identify a particular archive, compare the input hashes with the separately retained checkpoint. No source, ledger or verdict changed in pass 393.