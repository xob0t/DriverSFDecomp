# Pass 502 ? Menu IDs, UI accessors and the spool render pool

The focused gate matched all 270 tracked functions in five translation units. The full gate verified 6,057 functions covering 491,087 bytes. The 31 additions cover 464 bytes and have no code relocations. The four indexed color methods add 19 bytes, leaving indexed coverage at 5,656 functions and 473,851 bytes.

## GUI menu ID

The data word at 0x00F117D8 initially contains 2. The next object is the page callback table at 0x00F117DC. Two calls to the setter at 0x006C9DE0 push 2 and 4 at 0x0048AA17 and 0x0048AACB. At 0x006C4370 the reader compares the word to 2 and passes it to MenuRegistry_GetControllerById. The reader at 0x006C4810 also uses it as the menu ID. This supports uint32_t storage and a one-word cdecl setter. The original archive-handle labels remain as historical aliases. The relocation at 0x006C9DE5 verifies against the new definition and removes one unresolved external.

## Native evidence

- The store at 0x006C858B installs the frontend menu table at 0x00E18DC8. Four slot operations use indirect pointers. The float getter has separate return paths to preserve x87 code generation. Seven other methods access the input driver, resource bridge and three adjacent flag bytes.
- The font table at 0x00E28298 selects ten reads through the existing header pointer at +0x38. Offset +4 is the glyph count. The nine other words retain offset-based names pending evidence of their meanings. The method at 0x0071AD80 pops one unused stack word. The mesh constructor installs 0x00E28168 at 0x0071A75D. Its slot +0x10 accepts values 5 and -2. The prior function ends at 0x0071A850 with no padding.
- The four color methods use MOVZX into EAX. At 0x00B3194A, 0x00B31991, 0x00B319D8 and 0x00B31A1F the caller saves the whole register and clears the next word for conversion. A 32-bit unsigned result captures this behavior. The previous signatures inferred byte returns from the field widths.
- Direct calls at 0x007F57DA, 0x007F59AA and 0x007F5A3A select three distinct decay rates. The PDMD provider returns the model chunk tag at slot +0x10 of 0x00DE3978. The render pool caller compares the count to 64 at 0x00597913 before calling 0x00597B30 at 0x0059791E. The allocator moves an item from the free list to the active list using 16-bit indices and a 0xFFFF sentinel.

## Integration

All 31 additions pass relocation verification. The linker still reports 1,803 unresolved names, 2,517 file/name pairs and 22 matched-address mismatches. No new unresolved site, ABI conflict, type error or medium or higher UB issue was introduced.

The first trial matched both replay writers, including the 288-byte ring implementation. Its singleton, logging and memcpy dependencies added seven unresolved sites. The application flag getter also matched, but its abbreviated receiver conflicted with the registered application layout. Both changes remain in scratch.

The accepted build is under `build/spike/integration502/trial02/paired/`. Native evidence is in `final.json`, `extent.json`, `colors.json`, `archive.json` and `menu-id.json` in the integration directory. The render pool capacity check is recorded with the preceding pass.
