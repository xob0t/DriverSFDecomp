# Pass 457 | Vehicle trails, character animation and GLUT

Six functions add 183 bytes. Three previously external calls and all three calls inside the new chains have verified targets.

## Vehicle identity

The GameVehicle caller passes its own address at 0x008D3B8E to the count at 0x008A1C60. Each of the 16 trail records has stride 0x874. The call at 0x008A1C77 reaches 0x008A0E70, which compares a single word at 0x860 without reading the flag at 0x864. Keeping the predicate in the vehicle caller's translation unit preserves the register allocation in the count.

The existing field ledger uses an unsigned word and calls it a vehicle ID. The writer at 0x008A0E90 takes the word from offset 0x64 in a 0x68-byte record. The record builder at 0x008E8C90 stores a vehicle pointer obtained from the player registry. This supports pointer identity. The x86 comparison preserves all 32 bits of the caller's pointer. The field and function records still need reconciliation. Two ABI findings remain uncertain, including whether the source spelled the one-byte result as bool or bool8_t.

## Character animation

The call at 0x00567476 reaches 0x005731E0. Inlining changed 43 bytes in the 143-byte caller. Keeping the method out of line restores the call and tail branch. The call at 0x005731EA reaches 0x0085E110. It clears the state word and the first four bytes of each of the two 56-byte blocks, leaving the owner and the remainder of both blocks intact. The active byte at 0x327 is cleared afterwards. The cockpit and minimap now share the checked controller definition. The existing signed table-offset operation in 0x00564400 was rechecked after the source file grew.

## Packed lookup

The sky-dome call at 0x00595B43 targets 0x0048FF50. The loaded provider calls 0x0048FEC0 at 0x0048FF5D. The table places eight-byte UIDs after a 12-byte header and two bytes per ID. A fixed-size byte copy into an aligned local avoids dereferencing a potentially unaligned UID. This assumes a valid relocated table and count. A missing ID or unloaded provider returns zero.

The two remaining index findings reflect the ledger's 16-bit parameter. The lookup compares the full 32-bit argument with zero-extended 16-bit table entries. The existing provider declaration and its caller use a 32-bit argument. Truncation could turn an out-of-range index into a hit.

## Verification

All 164 focused matches and all 4,578 full matches passed. The standalone and paired comparisons reported no new unresolved names or file and symbol pairs. The raw relocation audit still exits 1 with the existing 546 failed sites. There are 39 confirmed ABI conflicts, nine safe findings and 996 uncertain findings. Type registry errors stayed at 1,344. The UB audit still reports 83 medium and 268 low findings, with none high or critical. Evidence is in `build/spike/integration457/trial01/` and `build/spike/integration457/`.
