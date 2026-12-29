# Replay cache and engine getter

Pass 257 checks three project names against independent uses on dsf-build. Run `python tools/check_ledger_delta.py build/spike/integration255 build/spike/integration257` for the exact change in observed operands. The supporting reports and reproduction commands are in worker directories 0338, 0340 and 0341 under pass252.

## Cache cell

Four ReplayStream callers read the pointer at `00FE7228` and write the result of a previously identified initializer on a miss. Both paths load the host at +1Ch. The replay prefix is used by one translation unit. The new ledger alias covers the eight mapped fields. Two more fields in an unplaced getter lack a PE address. The separate Engine symbol still has 352 unproven operands across eleven incompatible views. The prefix supports a pointer storage relationship only.

## Slow getter

The external getter in ZapCoreExtended and ZapVisualController has 25 mapped calls in 14 callers. Each misses on a null cache, calls `0040A690` with no arguments and stores the pointer returned in EAX. Both static declarations agree on this ABI. Neither partial view is used by value here. All four unplaced calls, the existing multiple-symbol reviews and the separate inline getter with competing definitions remain open. The check preserves all 181 unproven references to that inline getter.

## Migration

The tail jump at `007A3AE7` reaches `004E6950` with the controller and a signed handle. The separate transfer at `007A6087`, the registration path and the controller list support the operation. The callee passes the same handle to `004E6720` and pops four bytes. The shared packet table at `00DDC208` remains unresolved because the serializer requires a destination and returns a byte count.

All 34 changed fields lack linker providers. No other observation changes and no new function body is introduced.
