# Pass 486 - Profile progression, garage settings and shared storage

The PC 1.04 gate matched 585 functions across 14 affected translation units. The full run matched all 5,362 tracked functions covering 427,297 bytes (10.3784%). The 31 additions contributed 1,889 bytes and all passed relocation verification.

## Profile and garage calls

The six progression scans count entries with every requested flag set. Each entry stores an ID and flags eight bytes apart from the next pair. The vehicle, garage, ability and collectable arrays begin at +0x38, +0x9B8, +0xA08 and +0x1638. At 0x00507710 the reset clears all ten garage slots before writing -1 at +0x1A50. The meaning of the final ID outside this reset remains uncertain.

The Lua wrappers at 0x006820D0 and 0x006821B0 access engine slot +0x6F0 and call the setters at 0x007F63E0 and 0x007F6410. The setters write three floats each, spanning +0x174 through +0x188. The shared garage header gives both callers the matched definitions. GaragesManager is a size-checked service view with no extra state. The direct calls establish the shared layout at offset zero. The original inheritance hierarchy remains unknown. Replacing the service type in the slot getter changed the generated helper symbol and introduced three unresolved references in an earlier trial.

## Shared storage

Both PC words at 0x00F0507C and 0x00F05080 contain 0x00F0507C. The cockpit, prop and vehicle shadow callbacks now share one RenderListSentinel with next at +0 and prev at +4. This verifies 12 previously unproven references.

The pointer at 0x00FD1610 contains 30 C2 6E 01. Its target at 0x016EC230 lies in zero-filled data. Only the first byte is established. The default constructor at 0x004A3470 reads the pointer and destruction at 0x004A3480 skips release for that value. A common declaration verifies 19 existing references. The four Orbit allocation and release calls target the array operators at 0x00C27A03 and 0x00C296F2 identified in [the VC9 library comparison](wave4-returns-stackchecks-ownership-422.md).

## Additional matches

Network controller code uses four embedded listener nodes and recycles links through prev. The pending command list begins at +0xA50 and the object record list at +0x20D84. The two manager searches return one-pointer handles through hidden result buffers. The sequence reset consumes a second stack argument whose purpose remains unknown.

The replay camera getter falls back to mode 1. Both helicopter timeouts convert seconds to 120 Hz ticks. Other additions cover the fixed block allocator, vehicle horn and bank calls, two vehicle specification vectors and a model block iterator. [Rematch notes](../docs/REMATCH.md) record the frame pointer setting, out-of-line emitter calls and other compiler details.

## Verification and holds

The 35 newly proven existing references and 25 additional verified sites bring the total to 13,520 verified out of 15,038. Another 1,026 are unproven. The 492 failing sites comprise 264 function pointers, 196 calls and 32 virtual table entries. Verified coverage reached 4,729 functions and 367,094 bytes. The raw verifier reports 269 unproven and 364 failed functions. The dashboard reports 251 unproven and 382 failed functions.

All 505 headers and 176 translation units compiled with nine existing warnings and no duplicate definitions. The link still has 1,911 unresolved names and 2,666 file/name pairs, down six and seven respectively. The two shared globals removed two confirmed ABI conflicts, leaving 37 confirmed and 1,103 uncertain findings. The type registry reports 1,240 errors and 2,667 warnings. The undefined behavior audit remains at 83 medium and 282 low findings.

Trial 02 verified 185 disputed allocator calls after separating the localized input array operators. The two new unresolved CRT names failed the link gate. The reset at 0x004EC180 also introduced an unresolved memset. Five profile bit-index wrappers produced unchecked shift findings, and masking the index changed the generated instructions. These changes remain in scratch.

Isolated and private runs agree on relocations, ABI, types and undefined behavior. The link reports agree after normalizing timings and anonymous identifiers. Local evidence is in build/spike/integration486/trial11/ and build/spike/integration486/, including pc.json, other.json, data.json, leaf.json and proof.json.
