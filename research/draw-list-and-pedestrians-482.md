# Pass 482 - Draw-list synchronization, pedestrian bounds and AI execution

The focused PC 1.04 gate matched 764 functions across 17 units. The full gate matched all 5,236 tracked functions, covering 420,745 bytes (10.2193%). The 30 additions account for 1,423 bytes. All 15 direct calls, 14 float references and one string reference in the additions verified. No new failed or unproven sites appeared.

## Shared storage

The two draw-list objects at 0x016ED740 and 0x016ED76C each span 0x2C bytes. The second ends at the render queue facade at 0x016ED798. The frame sync argument at both device call sites points to the second object. The first object owns the completion semaphore at +0x0C and the work-dispatched byte at +0x28. Both render units use the same checked layout. Of 27 verified references, five point to the object bases, seven to the completion semaphore and 15 to the dispatch flag. These definitions capture initial zero-filled storage. The original CRT initialization and teardown remain separate.

The query tracker at 0x019B6444 holds a single pointer. The default vehicle configuration starts at 0x0144D5AC. Its 607 parameter words begin at +0x2960 (0x0144FF0C), the catalog address of the VEdit defaults. No separate array was allocated there. The pause map flag at 0x0124A404 and split-screen menu flag at 0x01249B58 are bytes. The original stores at 0x006D8D4A and 0x00706E20 and comparisons at 0x00760BB9 and 0x0079787F establish the access widths. All 31 references to these six definitions have verified base addresses and addends.

## Pedestrians, behaviour trees and camera effects

Cutscene and replay code now share the character manager declaration. The pool at +0x758 has an eight-byte header and 600 records of 0x3B4 bytes. The getter at 0x0055A390 reads the active count as a 16-bit field and zero-extends it to EAX. Returning a 16-bit value instead produced a two-byte mismatch. The pedestrian manager at +0xDE5A0 spans 0x22430 bytes and contains the world-active flag at +0x2234D. The bounds update constructs a 1 by 2 by 1 box with four vectors passed by value to 0x00483E90.

The conditional loop and fallback ticks preserve the order of virtual calls. The timer and dynamic path activations preserve the byte result from the base Start method. The nested behaviour uses slots +0x10 and +0x14. The four camera effect handlers end in RET 0x20. The unused stack arguments are modeled as an opaque 32-byte value. Their individual types remain unknown.

## Verification and holds

All 499 headers and 176 units compiled with nine existing warnings and no duplicate symbols. Six definitions and the removal of three redundant declarations reduced unresolved externals by nine names and eleven unit/name pairs. The link remains incomplete at 1,996 names and 2,756 pairs. There are 24 matched-address mismatches. The traffic event spawner constructor at 0x007F1ED0 matched the bytes but introduced four unresolved virtual methods and an unproven destructor target at 0x007F2290. It was excluded.

The registry reports 1,243 errors and 2,677 warnings, a net increase of two warnings. The ABI audit has 39 confirmed and 1,110 uncertain findings. Three new uncertainties are provisional Gear signatures at 0x00406F60, 0x00407D10 and 0x004080C0. RET 4 confirms the stack cleanup. Two further uncertainties reflect generic pointer types in the catalog for 0x004080C0 and 0x004082B0. The undefined behaviour audit remains at 83 medium and 282 low findings. All 285 size boundaries, 171 steering rows and 18 pointer reviews passed.

Private evidence is in build/spike/integration482/trial05/ and build/spike/integration482/. The relocation, ABI, type and undefined behaviour reports agree. The paired link reports agree after normalization of timings and anonymous identifiers.
