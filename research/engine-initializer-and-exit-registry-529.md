# Pass 529 engine initialization and the exit registry

Five functions matched over 256 bytes. The combined live result is 7,507 functions and 583,175 bytes. All 33 new relocation fields verified. Eight previously unproven fields in ObjectPoolTable_Create also verified, bringing the totals to 7,255 verified functions and 20,224 verified fields. There are 252 unproven functions and no failures.

## Engine initialization

At 0x0040A690 the PC executable clears 507 four-byte slots starting at 0x00FE7234 and stopping before 0x00FE7A20. The 0x7EC span is the observed initialization range. The separate cache at 0x00FE7228 is filled by callers. Some partial Engine views expose a larger 0x800 range. The initializer supplies no evidence that those extra slots are cleared or that all service layouts agree.

Plain stores became REP STOSD. Writing each slot through a volatile lvalue preserved individual writes. Saving the current cursor and advancing it before the write reproduced the original loop without an alignment jump. The end relocation uses the same storage base plus 0x7EC. The initializer then installs the callback at 0x00409140 and links the node at 0x00FE722C. It returns the address of the service directory.

The relocation audit associates 1,368 direct calls across 1,127 tracked functions in 91 translation units with the 130-byte provider. The old static method name also occurs on cached accessors. Only callers of the initializer changed, including 208 static-method calls and four replay calls. The eight replay cache references now use g_Engine. Input and replay share the platform-host prefix with the pointer at +0x1C. The logging query uses vtable offset +0x10.

## Exit registry

The original accesses one list head at 0x00FE7220 and one guard at 0x00FE7224. Function-local statics in two internally linked helpers had produced separate storage. One shared definition for each word now serves the engine, boot flag and object pool. The two obsolete file-specific BSS records were removed. The guard sets bit zero before registering the atexit callback at 0x00408390. The walker reads the next link before invoking the current node.

The three exit callbacks at 0x00409140, 0x00791700 and 0x00869B50 have the same observed behavior. Each tests its cache, calls the corresponding initializer if null, stores the result and returns. No additional cleanup is visible in these spans. The shared code retains the original assumptions about initialization order and synchronization.

## Verification

Every pre-existing tracked function retained its exact bytes and every pre-existing relocation retained its target and addend. Six unresolved names disappeared. Unresolved file and name pairs fell from 2,517 to 2,437, including one additional atexit reference in the new translation unit. There are still 1,677 unresolved names, so a full link remains outstanding.

The remote build compiled all 614 headers and 237 translation units with 11 warnings, no duplicate definitions and no confirmed ABI conflicts. The registry reports 1,053 errors and 2,614 warnings. The UB audit retains 63 medium and 320 low findings, with none high or critical.
