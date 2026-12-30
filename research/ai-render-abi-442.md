# Pass 442 | AI, D3D9 and shared call declarations

The private PC 1.04 build adds 22 AI functions from `000F07E2` and eight D3D9 functions from `000F07E8/resume30`. The existing AI and render leaf units already use floating point. Keeping the related functions together avoids adding new compiler runtime references. All 30 new spans (4,426 bytes) pass the full match and relocation checks. The six explicit size boundaries are recorded in the [steering registry](../docs/REMATCH.md).

## Callers and providers

* Both string helpers now use [one declaration header](../decomp/include/common/SafeString.h). All 32 narrow copy and two append calls bind directly to the integer-returning C++ providers. Four obsolete linker aliases were removed.
* The three input status calls and two traffic unlink calls now use the same return type as the existing providers. The callers ignore the result. Both alternate names were removed. For `0x0077D840`, the static ledger still says void while the matched provider returns true. The change aligns the compiled declarations. The original source return type remains uncertain.
* The replay vehicle header's unused declaration of `InsertMappings` returned an iterator from a different map template. The provider retains its own declaration and implementation. Neither map layout changed.

Confirmed ABI findings fell from 50 to 43. The audit also reports 8 safe and 794 uncertain findings. Resolved name count fell by three as callers converged on common names. No unresolved name or file/name reference was added. The standalone paired check and the explicit comparison with pass 441 both found zero issues.

## Rejected trials and remaining work

The first trial matched 145 candidate bodies with relocations masked. Seventeen failed relocation verification and four lacked sufficient evidence. Two existing AI path functions also went from unproven to failed. The final set excludes the problematic virtual tables, the new route request mismatch and the unresolved online insertion helper. Other candidates remain in scratch for separate review.

The standalone geometry result for `0x00BB97B0` conflicted with the independent AOT entry at `0x00BB97CF`. The combined quality check caught the overlap. Neither the function nor an exception was added. Static helpers that required a synthetic anchor were also excluded. Unsigned subtraction in `0x00437810` retains the original mask sequence without signed overflow.

The verifier still exits 1 for existing debt. The set of failed and unproven sites did not grow. The four additional low-severity observations describe verified jump tables. A fresh pre-change registry run and the final run both count 1,376 errors and 2,522 warnings. The archived pass 441 registry reported 1,379 and 2,526, so the difference is not credited to this change. Private raw results and rejected trials are under `build/spike/integration442/`.
