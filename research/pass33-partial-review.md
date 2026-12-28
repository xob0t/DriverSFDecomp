# Pass 33 partial match review

**None of the 106 partials qualifies for shared checks.** Each address has a saved matcher result and a diagnostic with nonzero byte differences. No address appears in the 3,503-function ledger at `b4bd42f`. The partial classifications stand. This review adds zero exact functions and zero verified bytes.

The [evidence table](pass33-partial-evidence.csv) covers only the last section of `build/spike/integration33/disposition.md`. The [37 isolated matches awaiting providers](pass33-provider-triage.md) are a separate set. No candidate here is blocked solely by a missing log. All 106 lack a successful zero-difference comparison, and five also need independent boundary evidence.

## Scores that hide differences

The matcher compares normalized instructions for fuzzy similarity. Register changes can disappear from this score. The four baseline results below all say `MISMATCH` and have equal lengths. Counts are differing bytes after relocation masking.

| Address | Scratch function | Fuzzy | Bytes per side | Differences | Saved diagnostic categories |
|---|---|---:|---:|---:|---|
| `00415EE0` | FindRequestById | 100% | 72 | 7 | Prologue, epilogue and registers |
| `0058A560` | CollectAttachedPropsForVehicle | 100% | 133 | 19 | Registers |
| `0072FD90` | UnregisterParticle | 100% | 85 | 6 | Registers |
| `007C1F40` | CreateLeaveLevel0Task | 100% | 91 | 8 | Registers |

Of the 106 addresses, 66 have at least one full comparison with equal lengths. The other 40 only have full comparisons of unequal lengths. The closest result was `00402230` with one differing byte out of 101. Ten others had two to four differences. None passes the masked comparison.

## Boundary conflicts

The AOT index and function export agree for all 106. Each address has one consistent target length across its full results. Five explicit scratch `SIZE` annotations select a different span from the index.

| Address | Indexed bytes | Scratch target bytes | Fewest differing bytes |
|---|---:|---:|---:|
| `0050ECE0` | 185 | 194 | 151 |
| `007C3530` | 32 | 253 | 8 |
| `007D5290` | 197 | 208 | 109 |
| `00820770` | 132 | 135 | 16 |
| `00BABCC0` | 232 | 233 | 14 |

The scratch explanations for `0050ECE0` and `007C3530` cite alignment and a split function respectively. Neither explanation establishes a new canonical boundary. No size, annotation or ledger entry was changed.

## Older measurements and incomplete trials

Four WIP comments describe earlier trials. The referenced results preserve the mismatch classification.

| Address | WIP comment | Saved trial | Evidence within the owner's pass33 directory |
|---|---|---|---|
| `0048DCC0` | 84.85% fuzzy | 82.83%, 138 differences | `results.tsv`, `query_reuse.match` |
| `0048D950` | 107/119 bytes, 95 differences | 120/119, 63 differences | `results.tsv`, `last_key.match` |
| `005163F0` | 152/146 bytes, 88.37% | 146/146, 92.86% | `partial.log` |
| `005AE690` | 27 differences | 23 differences | `match.txt` |

The cutscene retry recorded 13 differences at `00827D10` after a transport failure. Vehicle trial `c7` and graphics trials `c06` and `c15` failed compilation. Other trials cover those addresses. For `00668C90`, the baseline and two archived diagnostics all show mismatches. The lowest count is 16.

## How to check a row

1. Resolve the evidence path under `build/spike/<owner>/pass33/`. For `trials.zip/`, read the named archive member. These are local scratch artifacts. The CSV records the measurements independently of their availability.
2. Filter by address. The review found 1,033 text matcher rows, 170 JSON results and 967 diagnostics including 15 in archives. These overlap. All 15 in-scope TSV entries agree with their cited matcher logs.
3. Select a single full result by fewest differences, then smallest length gap, then highest fuzzy score. Prefer a cited TSV log, then text, JSON and diagnostic evidence on ties. Every measurement in the main columns comes from that same trial. The trial may differ from the retained source. The logs do not bind results to a current source hash.
4. Keep the 1,619 abbreviated trial observations separate. The summaries identify functions by address suffix within an owner or by annotation order in the archived trial source. They omit the full verdict and target. Only `006C18C0` shows a lower count there, with 73 differences in `trials.txt` trial `ui5_10` versus 89 in the full log. No summary shows zero differences.

The offline reporting checks require consistent byte counts, lengths, symbol, status and exact flag. The dashboard derives history from function records. Both saved baselines still verify, and the regenerated dashboard JSON is byte-identical to the existing one. The existing failed link remains unresolved.
