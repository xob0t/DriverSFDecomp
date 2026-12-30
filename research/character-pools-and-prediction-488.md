# Pass 488 - Character pools, route searches and shared globals

The focused PC 1.04 gate matched 548 functions in 12 translation units. The full gate matched all 5,425 tracked functions, covering 431,765 bytes (10.4869%). The 31 additions contribute 3,004 bytes and have no relocation sites.

## Containers

Eight character and scheduler pools store two 16-bit links at the end of each slot. Check the free head against 0xFFFF before saving its index. VC9 generates the expected loads when the slot address uses the head and the active list uses the saved index.

Nine list insertions construct the value at node offset +8. A recycled node stores the next free pointer in its first link. Read that link before constructing the value. The fresh path advances the typed free head by one node. In ReplaySeekTrackList at 0x00747140, assigning the saved node plus one instead produces a separate address calculation and store.

The existing callers identify the 16-vehicle specialization at 0x00599620 and the replay list at 0x00747140. The first trial used generic record owners that matched bytes but left both caller symbols unresolved. Defining the vehicle specialization alongside the Shift caller also changed the caller's register allocation. Keeping the specialization in the common container unit preserves both callers and resolves the three file/name pairs. The other record layouts establish sizes and copy widths. Some payload meanings remain unknown.

Seven sorted indices return the first and past-the-end links of the equal range, including VehicleSpecMap_Find at 0x0086BDC0. The catalog stops at byte 70. Each routine ends with a three-byte ret 8 at +0x46, then INT3 padding at +0x49. All seven 73-byte extents passed the remote boundary check.

## AI

The A* pool has a four-byte gap before 1,121 nodes at +0x10. Each node occupies 0x38 bytes and the sentinel starts at +0xF548. Path reconstruction at 0x0045A240 follows parents and sets child links. It returns state 4 when the count reaches 255 and state 3 when it reaches the root earlier.

Prediction scans start at the link at +0x3054 and stop at the embedded sentinel at +0x3050. Both check validity at node +0xBED. On a miss, 0x0044B2D0 returns the sentinel and 0x0044B310 returns null. The pending queue starts at +4, with 24 pointers and a count at manager +0x64. The scan skips the active task at +0x6C. The route manager scan at 0x00459E40 needs the Begin and End iterator pointers to preserve the EBX save order. The surface update at 0x00437870 selects a nibble using the low bit of the cell index.

## Shared data and verification

The eight writable Shift level words at 0x00F2DD70 through 0x00F2DD8C hold 1 through 8. Const definitions moved them to read-only storage. The invalid player ID at 0x00DE2240 is a read-only signed -1. Passing the four-byte UserId by value preserves both service loads. Seven references across 0x004A2A90, 0x004A58B0, 0x00742E70, 0x007901A0 and 0x00790370 now verify. This completes verification of the 143-byte HasActiveOnlineSession.

All 509 headers and 176 units compiled with nine existing warnings and zero duplicate definitions. The link remains incomplete at 1,882 unresolved names and 2,636 file/name pairs, down 19 and 20 respectively. Matched address mismatches remain at 24. Confirmed ABI conflicts fell from 37 to 32, with 1,103 uncertain findings. The type registry reports 1,240 errors and 2,665 warnings. The undefined behavior audit reports 83 medium and 282 low findings.

Of 15,042 sites, 13,546 verify, 1,012 remain unproven and 484 fail (188 calls, 264 function pointers and 32 vtable entries). Verified coverage reached 4,800 functions and 372,783 bytes. The raw verifier reports 266 unproven and 359 failed functions. The dashboard reports 248 unproven and 377 failed. Both live suites passed all 105 tests.

The 52 Lua cleanup methods stayed in scratch because they added 208 unresolved call sites. The listener lifetime trial added pure virtual dependencies and unverified vtable entries. Local evidence is in build/spike/integration488/ and trial18/ under that directory, including leaves.json, tails.json, inspect.json and the paired audit logs. See the [rematch notes](../docs/REMATCH.md) for compiler details.
