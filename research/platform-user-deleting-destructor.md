# Platform user service deleting destructor

The supplied VC9 objects identify the weak symbol `??_EPlatformUserService@@UAEPAXI@Z` with the scalar fallback at 00507320 for this build. The slot at 00DE2244 is shared by the destructor at 00507100 and constructor at 00507140. Both have one verified reference to the table. Resolving its sole emitted slot verifies both functions, 35 and 43 bytes respectively. The generated helper has no separate match claim.

## Independent identification

In the profile unit, section 299 contains one zero-addend DIR32 referencing weak external 824. The auxiliary record specifies SEARCH_LIBRARY and fallback 823, `??_GPlatformUserService@@UAEPAXI@Z`. The only supplied provider is section 301, offset zero, 59 bytes, COMDAT checksum 873149290. No competing selection appears among the 105 units. A library definition could supersede this fallback. The original linker spelling is unknown.

On dsf-build, search the file-backed executable sections of PC 1.04 with the unchanged VC9 provider, excluding only the four-byte fields at offsets 05 and 2E. The remaining 51 bytes identify 00507320 uniquely before consulting the slot. Both operands have zero COFF addends. The first installs 00DE2244, also installed by the constructor and destructor. The second calls 00C2875A. The helper resets the fixed pool, tests bit zero of the flags, conditionally frees the receiver, restores the saved receiver in EAX and pops four bytes. VC9 passes an unsigned word of 32 bits. The existing ledger describes the byte tested.

The separate 0050B190 wrapper calls the ordinary destructor and belongs to 00DE22E4. The factory at 0050B1B0 installs that replacement after base construction. The evidence establishes only the emitted slot at offset zero. It leaves the full table extent, global operator delete conflict and failed link open.

## Replay and scope

Run `python -B build/spike/000F0652/pass342/replay.py` with the retained pass 359 evidence. The independent replay in `build/spike/integration363/platform-replay.txt` reproduces the recorded lines, including the two matcher verdicts. Recompilation changed only the debug section size in the two surveyed object inventories. The pass 363 comparison checked the exact weak selection, alias addition, slot, two dependent provider statuses and two function statuses. Every other relocation observation and all ABI findings remained unchanged. The ordinary code-only ledger comparison excludes vtable slots.
