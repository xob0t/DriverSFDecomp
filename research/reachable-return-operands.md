# Pass 297 ? Reachable x86 return operands

The new [return checker](../tools/check_abi_returns.py) tests one property of the marked C++ definitions. Does the callee cleanup predicted by the existing x86 ABI model agree with every reachable near return identified in the original matched span?

Run `python tools/check_abi_returns.py` from the private checkout. Add `--json` to capture all observations. The stricter `--check` exits 1 unless every entry agrees. The recorded run exits 1. The [offline tests](../tests/test_abi_returns.py) use symbolic instructions and do not contact the build host.

## Method

The input digest covers the ABI inventory and progress map. Each marker must identify one exact, non-overlapping span of the recorded size in the same source unit. A read-only program runs on the configured build host and verifies the PE digest, image base and machine type. It decodes forward from each entry, follows direct jumps and both conditional edges, assumes calls return and skips unreachable padding. It records the addresses and operands of near returns. It does not follow callees, infer exception transfers or establish termination. It detects reachable overlapping instructions and stops at unsupported instructions, indirect jumps and edges outside the recorded span.

One entry counts once regardless of aliases. A contradictory return remains visible even if another path is incomplete. The result cannot prove parameter types, register assignments, caller stack balance, or correctness of relocation bindings.

## Measured results

| Status | Definitions | Return sites |
| --- | ---: | ---: |
| Agrees with model | 3,243 | 4,111 |
| Incomplete paths | 257 | 147 |
| Model disagreement | 5 | 7 |
| Unknown prediction | 2 | 2 |

Of 111 comparisons in the independent ledger audit, 108 have agreeing measurements here. Two texture methods have indirect jumps. The single name-only file reader is outside the marked definitions. No existing check or failure was removed.

## Disagreements retained

* `00401A70` has a nominal 12-byte stdcall signature. Eight callers place the receiver in EDX and channel in EBX, leaving four bytes on the stack. `00402180` nominally takes eight bytes. Its callers place the receiver in EDI and push the key. All three exits pop four bytes. Both static functions show VC9 register optimization.
* `00506390` and `00506630` remove twenty bytes. `00506AE0` removes sixteen. The simplified parser models pointers and predicts eight for all three. The supplied VC9 decorations, eight-byte iterator layouts and hidden result slot account for the difference.
* The model abstains on the wide string result at `00504E20` and the iterator tag at `00506720`. The observed operands are four and twelve bytes. Both require care with standard library types.

## Incomplete paths

There are 111 functions with only escaping direct jumps and 76 with both an escaping jump and a local return. Another 65 contain indirect jumps, with 48 switch shapes and 17 dynamic tails. Five contain conditional breakpoints. An independent bounded switch experiment identified 47 candidates for further verification. All 257 remain incomplete here. No callee cleanup is borrowed from a jump destination.

The scratch trial and the integrated checker reproduced the same observations at all 3,507 addresses. Focused matching covered 209 functions in five units. The existing ABI, UB and relocation reports stayed unchanged. The offline suite includes six new tests covering loops, skipped bytes, incomplete paths, overlaps, disagreements and span identity.
