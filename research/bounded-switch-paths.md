# Pass 299 ? Bounded switch paths

Use `python tools/check_abi_returns.py --relocations build/spike/integration299/reloc.json --check --json` with the paired full relocation report for this checkpoint. A later source or ledger change requires a fresh relocation report. Omitting the option retains the [direct-flow scan](reachable-return-operands.md).

## Evidence required

The checker verifies the report version, executable identity, input digest and address inventory. The supplied object must own the code and every switch relocation must be a verified function-relative entry with no binding or review issue. The remote decoder checks one indexed jump after an unsigned guard. It also accepts a dense byte remap. Both the guarded register and the immediate bound must be known. The table must fit exactly at the end of the matched span, before any remap. Each slot must point inside the code, and the instruction operands and table contents must agree with the relocation list including multiplicity.

The checker then walks the expanded paths. No extra edge may bypass the guard or remap. No previously observed exit may disappear. Any path outside the span keeps the whole function incomplete. The walk still assumes ordinary calls return and makes no claim about termination.

## Reproduction

The report contains 63 base operands and 481 table slots for 33 direct and 15 remapped switches. Expansion changed only those 48 functions. It found 229 more return sites in 41 of them. All previous returns remained. Forty-seven additional definitions agree with the model. Four paths at `007B5070` escape the matched span, so that entry stays incomplete.

With switch evidence, 3,290 definitions agree across 4,390 reachable return sites. The strict run still exits 1 with five model disagreements, two unknown predictions and 210 incomplete paths. The latter include 188 functions with escaping jumps, 17 with dynamic transfers and five with breakpoints. No match or relocation status changed.

The nine offline tests include duplicate, missing and altered relocation records, out-of-bounds targets, sparse remaps and escaping case edges. Focused matching covered 936 functions in 21 units. The original direct-flow report must also reproduce unchanged.
