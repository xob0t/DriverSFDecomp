# Scheduler and service calling conventions

Pass 321 checks 23 corrected conventions and 20 associated signature discrepancies. The reports and replays are in `build/spike/000F0498` through `000F0502` under `pass310`. The original calls and returns were measured on dsf-build and checked against the paired VC9 objects. All 23 new cleanup checks join by address.

Six job wrappers load the character scheduler in ECX and supply the pool and output separately. The pedestrian path also passes the zone grid context. Its opaque parameter follows the supplied declaration. Four fragment operations take the manager in ECX and a pool on the stack. The two removal calls pass an owner tag before the pool. The two dispatch jumps into clear operations corroborate their receivers.

The three destruction helpers and road endpoint test use the supplied free-function callee-pop convention. The object is a stack argument. An unused original receiver cannot be ruled out by a return operand. The separate arms callback at `00567840` stays open because the dispatch site is unverified.

Two input lookups take zero-extended codes and a receiver. The profile reset is reached by two transfers restoring ECX. The session callers select the manager at engine offset 0x630. Signed results for `004A69A0` and `004A6D60` come from the VC9 definitions. The machine results alone are insufficient to determine signedness.

The focused build reproduces all 339 functions and 33,095 bytes across eight units. All prior UB, layout, relocation and unresolved reference observations remain. This pass adds no matched functions or bytes.
