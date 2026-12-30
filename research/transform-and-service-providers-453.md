# Pass 453 | Transform, bounds and service providers

Four definitions added 1,686 bytes and resolved four external names. All 17 new relocation sites verified. The paired comparisons found no new unresolved sites. The remaining link inventory has 2,130 unresolved names across 2,913 source and symbol pairs.

## Binding checks

- The 1,345-byte quaternion transform at 0x00420490 uses the existing vector selector at 0x004085D0 for all ten selections. The translation has the same AIVec4 type in the callee and in the caller at 0x00489940. Relocation 0x004899B2 verified. The mask initializer uses byte copies. The selector still relies on VC9 union semantics. A separate copy-based rewrite in 000F083F did not preserve its bytes.
- Render bounds at 0x00562890 share the cockpit compilation unit with the caller at 0x00564110. This keeps floating-point support in a unit that already uses it. The owner field is checked at offset 0x44. Four identical OBB declarations now use one checked definition. Each original body was compared with the new definition. The 0x40-byte class still conflicts with the ledger's 0x60-byte type of the same name. All four remaining OBB messages match the prior field, diagnostic, offset and reference. Deduplication removed twelve repeated errors. No ledger records or audit tools changed.
- The separate service destructor unit now includes the canonical declarations. Its one-byte destructor at 0x0052A4C0 receives calls at 0x00539CE0 and 0x00539CF7. The garage failure in pass 452 arose because VC9 inlined the destructor into the slot release code. The two relocations at 0x00539380 and 0x00539397 now target the destructor at 0x007F66E0. Only its tail jump at 0x007F66E1 targets ResetTimers at 0x007F65D0. The existing failed site at 0x0053939D remains.

## Holds

The traffic search at 0x0077CCC0 matched 703 bytes but indexes two filter bytes by slot type. TU-18_p02.c lines 9699 to 9709 include a type 3 fallback during slot population. Recursive searches copy only 14 bytes including the two filter bytes at offsets 12 and 13. The candidate requires proof that active slots cannot select the fallback.

The physics update at 0x00562700 matched 395 bytes in isolation. Its first layout introduced five registry errors. The second layout relied on a new external spelling for the vector setter at 0x00415430. Both remain separate from the accepted source.

The registry reports 1,352 errors and 2,613 warnings. ABI counts remain 39 confirmed, nine safe and 983 uncertain. Medium UB findings remain at 83 with no high or critical findings. The one-byte destructor adds one low finding, bringing the total to 268. The full relocation audit still exits 1 with 546 failed sites. Private evidence is under `build/spike/integration453/trial03/` and `build/spike/integration453/`.
