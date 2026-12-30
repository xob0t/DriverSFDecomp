# Pass 467 ? Profile records, race routes and prop bindings

The PC 1.04 gate matched 388 focused functions and all 4,778 functions in the full run. The 49 additions account for 1,255 bytes. All 49 passed relocation verification, including five floating-point references and one call. An existing 234-byte Lua wrapper also moved from unproven to verified. Verification now covers 4,063 functions and 335,422 bytes. The raw verifier still reports existing failures.

## Binding evidence

* The Lua wrapper at 0x00669760 now resolves all eleven sites. Its call operand at 0x0066983D names the typed prop-detachment method at 0x0058A270. The world implementation takes the same handle and optional impulse pointer as its caller. It passes the address as a 32-bit word to the existing internal function and replay callback. The landed address mismatch count fell from 26 to 25.
* Both vehicle fragment cleanup paths use the base physics fragment destructor at 0x005933E0. Inlining the empty derived destructor preserves those calls. Keeping the base definition in a separate translation unit prevents VC9 from removing a required call in the sky dome code. Both previously unresolved fragment destructor names are gone.
* The creator table stores typed function pointers. The existing four-byte handle preserves the output argument when invoking a creator. The localized string lookup retains the data pointer across binary search.

## Layout and code generation

The profile accessors use a 0x2C60 statistics record and a 0x1A58 progression record. Race route traversal wraps only on looping routes. The route timer functions match with callee stack cleanup and byte results. Their calling conventions differ from the existing symbol records and remain explicitly uncertain in the ABI audit.

Powertrain computations multiply RPM by a grouped conversion factor. The 0xCC-byte powertrain record has checked offsets for the fields in these methods. Vector upload uses a local copy for D3DX9 slot +0x88. Shader methods depending on the disputed effect extent remain outside this pass.

Registry warnings rose by seven. The ABI audit reports twelve more uncertain findings and no additional confirmed conflicts. Three tiny destructors add low-severity findings. No new medium or higher findings were recorded. No comparison exceptions or aliases were added.

Private evidence is in `build/spike/integration467/trial03/` and `build/spike/integration467/`.
