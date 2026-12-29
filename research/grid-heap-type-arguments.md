# Grid heap type arguments

The caller at `00773D93` pushes six words. The first two are the iterator bounds, the next two form the origin predicate, and the last two are zero. The caller removes 24 bytes at `00773DA0`. The supplied body at `00772F30` reads only the first four words and returns without callee cleanup.

The two trailing types are inferred from the VC9 library, since zero values alone do not identify pointer types. The installed algorithm header at lines 2189 and 2207?2208 supplies difference and value type pointers through the two iterator helpers. The paired iterator defines those types as `ptrdiff_t` and `GridCellStdPair`. The related road heap declaration in the same unit also has both pointer parameters. The private replay is in `build/spike/000F0479/pass304`.

The first trial in `build/spike/integration313` preserved the bytes but left a signature disagreement. The ledger parser did not resolve the pointer aliases. Pass 315 keeps the same C++ and spells the corresponding signed 32-bit and pair pointer types directly in the ledger. The audit rules are unchanged.

Focused matching reproduces all 48 functions and 5,385 bytes. The one verified call to the adjustment helper at operand `00772F6D` changes owner spelling only. The 75-byte span, existing size override, binding, target and unresolved references remain unchanged. There is no new coverage.
